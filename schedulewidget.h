#pragma once

#include <QWidget>
#include <QDate>

QT_BEGIN_NAMESPACE
namespace Ui { class Schedulewidget; };
QT_END_NAMESPACE

class QTableWidget;
class QComboBox;
class QLabel;
class QPushButton;
class QTableWidgetItem;

class Schedulewidget: public QWidget
{
	Q_OBJECT

public:
	Schedulewidget(QWidget* parent = nullptr);
	~Schedulewidget();

private:
	// 初始化控件
	void setupUI();
	// 初始化UI布局表格
	void setupTable();
	// 添加和显示课程安排
	void loadSchedule();
	void addCourse();
	// 编辑课程信息（修改或删除）
	void handleItemChanged(QTableWidgetItem* item);
	// 删除课程
	void deleteCourse();
	// 上一周的课程安排
	void showPreviousWeek();
	// 下一周的课程安排
	void showNextWeek();
	// 获取指定年份和周数的日期范围
	QPair<QDate,QDate> getWeekRange(int year,int week);

	QTableWidget* tableWidget;
	QComboBox* yearComboBox;
	QComboBox* weekComboBox;
	// 显示一周日期范围的标签
	QLabel* dateRangeLabel;
	QPushButton* addButton;
	QPushButton* deleteButton;
	QPushButton* prevWeekBtn;
	QPushButton* nextWeekBtn;
	// 课程数据存储结构：键为 (year, week)，值为课程表数据
	QMap<QPair<int,int>,QVector<QVector<QString>>> scheduleData;
	QStringList times; //上午1，上午2...

	Ui::Schedulewidget* ui;
};
