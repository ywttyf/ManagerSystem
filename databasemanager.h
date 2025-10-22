#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QCoreApplication>  // 需包含此头文件获取程序路径
#include <QDir>              // 用于路径处理

//单例
class DataBaseManager : public QObject
{
    Q_OBJECT
public:
    static DataBaseManager& instance();//单例
    bool openDatabase(const QString& path);
    void closeDatabase();
    QString getDatabasePath() const;//获取地址
    void setDatabasePath(const QString& path);//设置地址
    ~DataBaseManager();

private:
    explicit DataBaseManager(QObject *parent = nullptr);
    QSqlDatabase db;

    // 初始化数据库绝对路径
    QString dbPath="D:/ql/QtCreatorPro/ManagerSystem/sqlite/dbManSys.db";

    // 相对路径
    // 1. 获取可执行文件所在目录（绝对路径）
    //QString appPath = QCoreApplication::applicationDirPath();
    //QString dbPath=QDir(appPath).filePath("sqlite/dbManSys.db");

signals:
};

#endif // DATABASEMANAGER_H
