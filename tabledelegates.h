#ifndef TABLEDELEGATES_H
#define TABLEDELEGATES_H
#include <QStyledItemDelegate>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QBuffer>
#include <QPainter>
#include <QEvent>
#include <QMouseEvent>
#include <QFileDialog>

class ComboBoxDelegate : public QStyledItemDelegate
{
	Q_OBJECT
public:
	// 构造函数
	ComboBoxDelegate( QObject* parent = nullptr ) : QStyledItemDelegate( parent )
	{ }
	// 设置下拉菜单的选项
	void setItems( const QStringList& items )
	{
		m_items = items; // 设置下拉菜单的选项
	}
	// 创建编辑器
	QWidget* createEditor( QWidget* parent , const QStyleOptionViewItem& option , const QModelIndex& index ) const override
	{
		Q_UNUSED( option );
		Q_UNUSED( index );
		QComboBox* editor = new QComboBox( parent );
		editor->addItems( m_items ); // 添加选项到下拉菜单
		return editor;
	}
private:
	QStringList m_items; // 存储下拉菜单的选项
};

/// 日期编辑器代理
class DateEditDelegate : public QStyledItemDelegate
{
public:
	// 构造函数
	explicit DateEditDelegate( QObject* parent = nullptr ) : QStyledItemDelegate( parent )
	{ }
	// 创建编辑器
	QWidget* createEditor( QWidget* parent , const QStyleOptionViewItem& option , const QModelIndex& index ) const override
	{
		QDateEdit* editor = new QDateEdit( parent );
		editor->setDisplayFormat( "yyyy-MM-dd" ); // 设置日期格式
		editor->setCalendarPopup( true );        // 启用日历弹出
		return editor;
	}
};

// 图片编辑器代理
class ImageDelegate : public QStyledItemDelegate
{
public:
	// 构造函数
	explicit ImageDelegate( QObject* parent = nullptr ) : QStyledItemDelegate( parent )
	{ }
	// 创建编辑器
	QWidget* createEditor( QWidget* parent , const QStyleOptionViewItem& option , const QModelIndex& index ) const override
	{
		Q_UNUSED( option );
		Q_UNUSED( index );
		QLabel* editor = new QLabel( parent );
		return editor;
	}
	// 设置编辑器数据
	void setModelData( QWidget* editor , QAbstractItemModel* model , const QModelIndex& index ) const override
	{
		QLabel* label = qobject_cast< QLabel* >( editor );
		if ( label )
		{
			QByteArray imageData;
			QPixmap pixmap = label->pixmap( ); // 直接获取 QPixmap 对象
			if ( !pixmap.isNull( ) )
			{
				QBuffer buffer( &imageData );
				buffer.open( QIODevice::WriteOnly );
				pixmap.save( &buffer , "PNG" ); // 将图片保存为 PNG 格式的二进制数据
			}
			model->setData( index , imageData , Qt::UserRole );// 将二进制数据保存到模型中
		}
	}

	// 绘制图片
	void paint( QPainter* painter , const QStyleOptionViewItem& option , const QModelIndex& index ) const override
	{
		QByteArray imageData = index.data( Qt::UserRole ).toByteArray( );
		if ( imageData.isEmpty( ) )
		{
			QStyledItemDelegate::paint( painter , option , index );// 执行基类的绘制方法
			return;
		}
		QPixmap pixmap;
		pixmap.loadFromData( imageData );
		if ( pixmap.isNull( ) )
		{
			QStyledItemDelegate::paint( painter , option , index );
			return;
		}
		// 绘制图片
		QRect rect = option.rect;// 获取绘制区域
		QPixmap scaledPixmap = pixmap.scaled( 100 , 100 , Qt::KeepAspectRatio ); // 缩放图片
		painter->drawPixmap( rect , scaledPixmap );
	}

	// 处理双击事件以弹出文件对话框选择新图片
	bool editorEvent( QEvent* event , QAbstractItemModel* model , const QStyleOptionViewItem& option , const QModelIndex& index ) override
	{
		if ( event->type( ) == QEvent::MouseButtonDblClick )// 双击事件
		{
			QMouseEvent* mouseEvent = static_cast< QMouseEvent* >( event );
			if ( mouseEvent->button( ) == Qt::LeftButton )
			{
				// 弹出文件对话框选择新图片
				QString imagePath = QFileDialog::getOpenFileName(
					nullptr , "选择图片" , "" , "图片文件 (*.png *.jpg *.bmp)" );
				if ( !imagePath.isEmpty( ) )
				{
					// 如果用户选择了有效的图片路径
					// 将图片文件加载为二进制数据
					QFile file( imagePath );
					if ( file.open( QIODevice::ReadOnly ) )
					{
						QByteArray imageData = file.readAll( );
						file.close( );
						model->setData( index , imageData , Qt::UserRole );// 将二进制数据保存到模型中
					}
				}
				// 如果用户取消选择，保留原来的图片
				return true; // 事件已处理
			}
		}
		return QStyledItemDelegate::editorEvent( event , model , option , index );
	}
};

#endif // TABLEDELEGATES_H
