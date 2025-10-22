#pragma once

#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui { class FinancialWidget; };
QT_END_NAMESPACE

class QChartView;
class QTableWidget;
class QComboBox;
class QPushButton;
class QDateEdit;



class FinancialWidget: public QWidget
{
	Q_OBJECT

public:
	FinancialWidget(QWidget* parent = nullptr);
	~FinancialWidget();

private:
	Ui::FinancialWidget* ui;

	QChartView* pieChartView;
	QTableWidget* tableWidget;
	QComboBox* studentComboBox;
	QPushButton* addButton;
	QPushButton* deleteButton;
	QPushButton* editButton;
	QChartView* chartView;
	QDateEdit* startDateEdit;
	QDateEdit* endDateEdit;

	void setupUI();
};
