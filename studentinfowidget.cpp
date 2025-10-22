#include "studentinfowidget.h"
#include "ui_studentinfowidget.h"
#include <QSqlQuery>
#include <QDialog>
#include <QGroupBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QFileDialog>
#include <QStandardPaths>
#include <QBuffer>
#include <QMessageBox>
#include <QSqlError>
#include "tabledelegates.h"
#include <QTableWidget> 
#include <QTableWidgetItem>

StudentInfoWidget::StudentInfoWidget(QWidget* parent): QWidget(parent),ui(new Ui::StudentInfoWidget)
{
	ui->setupUi(this);
	//把tableWidget表的 表头垂直方向 设置为100，就等于所有列都是100
	ui->tableWidget->verticalHeader()->setDefaultSectionSize(100);

	// 交替行的背景颜色
	ui->tableWidget->setAlternatingRowColors(true);

	// 性别列代理
	ComboBoxDelegate* genderDelegate = new ComboBoxDelegate(this);
	genderDelegate->setItems(QStringList() << "男" << "女");
	ui->tableWidget->setItemDelegateForColumn(2,genderDelegate);
	// 进度列代理
	ComboBoxDelegate* progressDelegate = new ComboBoxDelegate(this);
	progressDelegate->setItems(QStringList() << "0%" << "20%" << "40%" << "60%" << "80%" << "100%");
	ui->tableWidget->setItemDelegateForColumn(6,progressDelegate);
	// 日期列代理
	ui->tableWidget->setItemDelegateForColumn(3,new DateEditDelegate(this));
	ui->tableWidget->setItemDelegateForColumn(4,new DateEditDelegate(this));
	// 图片列代理
	ui->tableWidget->setItemDelegateForColumn(7,new ImageDelegate(this));

	// 刷新表格数据
	refreshTable();

	// 监听单元格内容改变信号
	connect(ui->tableWidget,&QTableWidget::itemChanged,this,&StudentInfoWidget::handleItemChanged);

}

StudentInfoWidget::~StudentInfoWidget()
{
	delete ui;
}

void StudentInfoWidget::on_btnDeleteItem_clicked()
{
	// 获取选中的单元格
	auto selected = ui->tableWidget->selectedItems();
	if ( selected.isEmpty() )
	{
		QMessageBox::warning(this,"警告","请先选择要删除的单元格！");
		return;
	}

	// 开启事务
	QSqlDatabase::database().transaction();
	foreach(QTableWidgetItem * item,selected)
	{
		int row = item->row();
		int col = item->column();
		// 获取该行的id，用于定位数据库记录
		QString id = ui->tableWidget->item(row,0)->text();

		const QStringList columns = {"id","name","gender","birthday",
			"join_date","study_goal","progress","photo"};
		QSqlQuery query;
		// 构建更新语句，将对应列设置为空
		// 其中 %1 会被列名替换
		query.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id = ?").arg(columns[col]));

		query.addBindValue("");
		query.addBindValue(id);

		if ( !query.exec() )
		{
			QSqlDatabase::database().rollback();// 回滚事务
			QMessageBox::critical(this,"错误","更新失败：" + query.lastError().text());
			return;
		}
	}
	// 提交事务
	QSqlDatabase::database().commit();
	refreshTable();
}

void StudentInfoWidget::on_btnDeleteLine_clicked()
{
	auto selected = ui->tableWidget->selectionModel()->selectedRows();
	if ( selected.isEmpty() )
	{
		QMessageBox::warning(this,"警告","请先选择要删除的行！");
		return;
	}

	QSqlDatabase::database().transaction();
	foreach(const QModelIndex & index,selected)
	{
		QString id = ui->tableWidget->item(index.row(),0)->text();
		QSqlQuery query;
		query.prepare("DELETE FROM studentInfo WHERE id = ?");
		query.addBindValue(id);
		if ( !query.exec() )
		{
			QSqlDatabase::database().rollback();
			QMessageBox::critical(this,"错误","删除失败：" + query.lastError().text());
			return;
		}
	}
	QSqlDatabase::database().commit();
	refreshTable();
}

void StudentInfoWidget::handleItemChanged(QTableWidgetItem* item)
{
	// 获取当前修改项信息
	const int row = item->row();
	const int col = item->column();
	// 如果尝试修改 id 列，直接恢复原始值并提示用户
	if ( col == 0 )
	{
		refreshTable();
		QMessageBox::warning(this,tr("错误"),tr("学号不可修改！"));
		return;
	}
	const QString originalId = ui->tableWidget->item(row,0)->text(); // 原始学号
	const QString columnName = QStringList{"id","name","gender","birthday","join_date",
		"study_goal","progress","photo"} [col] ;

	// 事务开始
	QSqlDatabase::database().transaction();
	try
	{
		// 准备更新语句
		QSqlQuery updateQuery;
		updateQuery.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id = ?").arg(columnName));
		// 绑定参数
		if ( columnName == "photo" ) // 照片列
		{
			updateQuery.addBindValue(item->data(Qt::UserRole).toByteArray());
		}
		else
		{
			updateQuery.addBindValue(item->text().trimmed());
		}
		updateQuery.addBindValue(originalId);
		// 执行更新
		if ( !updateQuery.exec() )
		{
			throw std::runtime_error("更新失败" + updateQuery.lastError().text().toStdString());
		}
		// 提交事务
		QSqlDatabase::database().commit();
	}
	catch ( const std::exception& e )
	{
		// 回滚事务
		QSqlDatabase::database().rollback();
		// 恢复原始值
		refreshTable();
		// 提示错误
		QMessageBox::critical(this,tr("操作失败"),tr("更新失败：%1").arg(e.what()));
	}
}

void StudentInfoWidget::refreshTable()
{
	ui->tableWidget->blockSignals(true);//在加载数据时，阻止表格发出itemchanged等信号，避免不必要的信号处理
	ui->tableWidget->setRowCount(0);//清空表格，行数设置为0
	// Sql语句
	QSqlQuery query("SELECT * FROM studentInfo");

	while ( query.next() )
	{
		//执行一行操作
		int row = ui->tableWidget->rowCount();//查询当前已经有多少行
		ui->tableWidget->insertRow(row);//从多少行插入

		//每行里面，每一列
		for ( int col = 0; col < ui->tableWidget->columnCount(); ++col )
		{
			QTableWidgetItem* item = new QTableWidgetItem();
			item->setTextAlignment(Qt::AlignCenter);//设置居中对齐
			//看是不是最后一列，最后一列是处理照片列
			if ( col == ui->tableWidget->columnCount() - 1 )
			{
				QByteArray photoData = query.value(col).toByteArray();//转换为二进制数组
				if ( !photoData.isEmpty() )
				{
					QPixmap photo;
					photo.loadFromData(photoData);//转为QPixmap类型
					// 展示在表格里面
					item->setData(Qt::DecorationRole,photo.scaled(100,100,Qt::KeepAspectRatio));
					item->setData(Qt::UserRole,photoData);//二进制数据存到Qt::UserRole供以后使用
				}
			}
			else
			{
				item->setText(query.value(col).toString());
			}
			ui->tableWidget->setItem(row,col,item);// 展示内容
		}
	}
	ui->tableWidget->blockSignals(false);
}

QGroupBox* StudentInfoWidget::createFormGroup()
{
	QGroupBox* formGroup = new QGroupBox(tr("基本信息"));
	// formLayout 被设置为 formGroup 的内部布局管理器。
	QFormLayout* formLayout = new QFormLayout(formGroup);//表单控件
	// 初始化控件
	QLineEdit* idEdit = new QLineEdit();//编号
	idEdit->setObjectName("idEdit");//设置控件名称
	QLineEdit* nameEdit = new QLineEdit();//姓名
	nameEdit->setObjectName("nameEdit");
	QComboBox* genderCombo = new QComboBox();//性别
	genderCombo->setObjectName("genderCombo");
	QDateEdit* birthdayEdit = new QDateEdit(QDate::currentDate());//出生日期
	birthdayEdit->setObjectName("birthdayEdit");
	QDateEdit* joinDateEdit = new QDateEdit(QDate::currentDate());//入学日期
	joinDateEdit->setObjectName("joinDateEdit");
	QLineEdit* goalEdit = new QLineEdit();//学习目标
	goalEdit->setObjectName("goalEdit");
	QComboBox* progressCombo = new QComboBox();//当前进度
	progressCombo->setObjectName("progressCombo");
	// 配置控件
	genderCombo->addItems({tr("男"),tr("女")});
	progressCombo->addItems({tr("0%"),tr("20%"),tr("40%"),tr("60%"),tr("80%"),tr("100%")});
	birthdayEdit->setDisplayFormat("yyyy-MM-dd");
	joinDateEdit->setDisplayFormat("yyyy-MM-dd");
	birthdayEdit->setCalendarPopup(true);// 启用日历弹窗选择功能
	joinDateEdit->setCalendarPopup(true);

	// 添加控件到表单
	formLayout->addRow(tr("编号："),idEdit);
	formLayout->addRow(tr("姓名："),nameEdit);
	formLayout->addRow(tr("性别："),genderCombo);
	formLayout->addRow(tr("出生日期："),birthdayEdit);
	formLayout->addRow(tr("入学日期："),joinDateEdit);
	formLayout->addRow(tr("学习目标："),goalEdit);
	formLayout->addRow(tr("当前进度："),progressCombo);

	return formGroup;
}

QGroupBox* StudentInfoWidget::createPhotoGroup()
{
	QGroupBox* photoGroup = new QGroupBox(tr("照片上传"));
	QVBoxLayout* photoLayout = new QVBoxLayout(photoGroup);
	// 初始化控件
	QLabel* lblPhotoPreview = new QLabel();
	QPushButton* btnSelectPhoto = new QPushButton(tr("选择照片"));
	// 配置控件
	lblPhotoPreview->setAlignment(Qt::AlignCenter);//居中
	lblPhotoPreview->setMinimumSize(200,200);
	btnSelectPhoto->setFixedSize(100,40);//按钮位置
	// 添加控件到布局
	photoLayout->addWidget(lblPhotoPreview);
	photoLayout->addWidget(btnSelectPhoto,0,Qt::AlignHCenter);
	// 连接照片选择功能
	connect(btnSelectPhoto,&QPushButton::clicked,[this,lblPhotoPreview] ()
		{
			QString fileName = QFileDialog::getOpenFileName(this,tr("选择学生照片"),
				QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),tr("图片文件 (*.png *.jpg *.jpeg)"));
			if ( !fileName.isEmpty() )
			{
				QPixmap pixmap(fileName);
				if ( !pixmap.isNull() )
				{
					pixmap = pixmap.scaled(// 智能缩放
						lblPhotoPreview->width() - 30,
						lblPhotoPreview->height() - 30,
						Qt::KeepAspectRatio
					);
					lblPhotoPreview->setPixmap(pixmap);
					QBuffer buffer(&photoData);// 转换为字节数组
					buffer.open(QIODevice::WriteOnly);
					pixmap.save(&buffer,"PNG");
				}
				else QMessageBox::warning(this,tr("错误"),tr("无法加载图片文件！"));
			}
		});
	return photoGroup;
}

void StudentInfoWidget::handleDialogAccepted(QGroupBox* formGroup,QGroupBox* photoGroup)
{
	// 获取表单数据
	QLineEdit* idEdit = formGroup->findChild<QLineEdit*>("idEdit");
	QLineEdit* nameEdit = formGroup->findChild<QLineEdit*>("nameEdit");
	QComboBox* genderCombo = formGroup->findChild<QComboBox*>("genderCombo");
	QDateEdit* birthdayEdit = formGroup->findChild<QDateEdit*>("birthdayEdit");
	QDateEdit* joinDateEdit = formGroup->findChild<QDateEdit*>("joinDateEdit");
	QLineEdit* goalEdit = formGroup->findChild<QLineEdit*>("goalEdit");
	QComboBox* progressCombo = formGroup->findChild<QComboBox*>("progressCombo");
	// 数据校验
	if ( idEdit->text().isEmpty() || nameEdit->text().isEmpty() )
	{
		QMessageBox::warning(this,tr("错误"),tr("学号和姓名不能为空！"));
		return;
	}
	// 检查学号唯一性
	QSqlQuery checkQuery;
	checkQuery.prepare("SELECT id FROM studentInfo WHERE id = ?");
	checkQuery.addBindValue(idEdit->text());
	if ( checkQuery.exec() && checkQuery.next() )
	{
		QMessageBox::warning(this,tr("错误"),tr("学号 %1 已存在！").arg(idEdit->text()));
		return;
	}

	//-------------------------- 插入数据

	// 开启数据库事务
	// QSqlDatabase::database() 获取默认数据库连接（需提前通过 addDatabase 初始化）
	// transaction() 启动事务：在事务内的所有数据库操作会被视为一个整体，要么全部成功提交，要么全部失败回滚
	// 用于保证多步操作的原子性，避免部分操作成功、部分失败导致的数据不一致
	QSqlDatabase::database().transaction();
	// 创建 SQL 查询对象，用于执行 SQL 语句
	QSqlQuery insertQuery;
	// 准备一条 INSERT 插入语句（参数化查询方式）
	// 优势：1. 防止 SQL 注入攻击；2. 提高重复执行相同语句的效率；3. 简化不同类型参数（如字符串、日期）的处理
	insertQuery.prepare(
		"INSERT INTO studentInfo "// 向 studentInfo 表插入数据
		"(id, name, gender, birthday, join_date, study_goal, progress, photo) "// 指定要插入的字段列表
		"VALUES (?, ?, ?, ?, ?, ?, ?, ?)"// 用占位符 "?" 表示待填充的参数，数量与字段一一对应
	);

	// 绑定参数
	insertQuery.addBindValue(idEdit->text());
	insertQuery.addBindValue(nameEdit->text());
	insertQuery.addBindValue(genderCombo->currentText());
	insertQuery.addBindValue(birthdayEdit->date().toString("yyyy-MM-dd"));
	insertQuery.addBindValue(joinDateEdit->date().toString("yyyy-MM-dd"));
	insertQuery.addBindValue(goalEdit->text());
	insertQuery.addBindValue(progressCombo->currentText());
	insertQuery.addBindValue(photoData.isEmpty() ? QVariant() : photoData);

	if ( !insertQuery.exec() )
	{
		QSqlDatabase::database().rollback();
		QMessageBox::critical(this,tr("错误"),tr("添加失败：") + insertQuery.lastError().text());
	}
	else
	{
		QSqlDatabase::database().commit();
		refreshTable();
		QMessageBox::information(this,tr("成功"),tr("已成功添加学生：%1").arg(nameEdit->text()));
	}

}




void StudentInfoWidget::on_btnAdd_clicked()
{
	QDialog dlg(this);//使用aDialog创建模态对话框.会阻塞当前Widget
	dlg.setWindowTitle(tr("添加学生信息"));//设置对话框Title
	dlg.setMinimumSize(600,400);
	// 初始化对话框布局
	QVBoxLayout* mainLayout = new QVBoxLayout(&dlg);//垂直
	QHBoxLayout* contentLayout = new QHBoxLayout();//水平
	mainLayout->addLayout(contentLayout);
	// 添加表单和照片区域
	QGroupBox* formGroup = createFormGroup();
	QGroupBox* photoGroup = createPhotoGroup();
	contentLayout->addWidget(formGroup,1);
	contentLayout->addWidget(photoGroup,1);

	// 添加按钮区域
	QHBoxLayout* btnLayout = new QHBoxLayout();
	QPushButton* btnConfirm = new QPushButton(tr("确认"));
	QPushButton* btnCancel = new QPushButton(tr("取消"));
	// 配置按钮
	btnConfirm->setFixedWidth(150);
	btnCancel->setFixedWidth(150);
	// 添加按钮到布局
	btnLayout->addStretch();//弹簧
	btnLayout->addWidget(btnConfirm);
	btnLayout->addWidget(btnCancel);
	btnLayout->addStretch();
	// 连接按钮信号
	connect(btnConfirm,&QPushButton::clicked,&dlg,&QDialog::accept);
	connect(btnCancel,&QPushButton::clicked,&dlg,&QDialog::reject);
	mainLayout->addLayout(btnLayout);
	// 执行对话框
	if ( dlg.exec() == QDialog::Accepted )
		handleDialogAccepted(formGroup,photoGroup);

}






