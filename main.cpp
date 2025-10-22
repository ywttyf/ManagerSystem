#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include "databasemanager.h"

#include <iostream>
#include <windows.h>


int main(int argc,char* argv[])
{
	//SetConsoleOutputCP(CP_UTF8);
	//std::setlocale(LC_ALL,".UTF8");
	//std::cout << u8"测试：中文输出\n";

	QApplication a(argc,argv);

	//加载数据库单例
	DataBaseManager::instance();

	//加载样式
	//QFile styleFile( "D:/ql/VS2022QT/ManagerSystem/style/style.qss" );
	// 
	// 获取应用程序所在目录的路径
	QString appDir = QCoreApplication::applicationDirPath();
	// 构造QDir对象用于路径操作
	QDir dir(appDir);
	// 向上跳转3级目录（根据实际目录结构调整级数）
	dir.cdUp();   // 从debug → build
	dir.cdUp();   // 从build → out
	dir.cdUp();   // 从out → ManagerSystem（项目根目录）
	// 拼接style.qss的路径
	QString stylePath = dir.filePath("style/style.qss");
	QFile styleFile(stylePath);
	if ( styleFile.open(QFile::ReadOnly) )
	{
		QString styleSheet = QString(styleFile.readAll());
		a.setStyleSheet(styleSheet);//应用样式表
		styleFile.close();
	}
	else
	{
		qWarning() << "Faile to load styleSheet:" << styleFile.errorString();
	}
	MainWindow w;
	w.show();
	return a.exec();
}

