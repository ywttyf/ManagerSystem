#ifndef STUDENTINFOWIDGET_H
#define STUDENTINFOWIDGET_H

#include <QWidget>
#include <QByteArray>

namespace Ui
{
	class StudentInfoWidget;
}
class QGroupBox;
class QTableWidgetItem;

class StudentInfoWidget : public QWidget
{
	Q_OBJECT

public:
	explicit StudentInfoWidget( QWidget* parent = nullptr );
	~StudentInfoWidget( );

private slots:
	// 添加学生信息
	void on_btnAdd_clicked( );
	// 删除单元格
	void on_btnDeleteItem_clicked( );
	// 删除行
	void on_btnDeleteLine_clicked( );

	// 单元格内容改变
	void handleItemChanged( QTableWidgetItem* item );


private:
	Ui::StudentInfoWidget* ui;

	// 刷新表
	void refreshTable( );
	//学生基本信息
	QGroupBox* createFormGroup( );
	//学生图片
	QGroupBox* createPhotoGroup( );
	//存学生信息和图片到数据库
	void handleDialogAccepted( QGroupBox* formGroup , QGroupBox* photoGroup );
	// 用QByteArray好处是，可以方便转二进制格式存数据库
	QByteArray photoData;

	
};

#endif // STUDENTINFOWIDGET_H
