#pragma once
#include <QWidget>
#include "emulator/Emulator.h"

#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui { class DetectForm; };
QT_END_NAMESPACE

class DetectForm : public QWidget, public Emulator
{
	Q_OBJECT

public:
	DetectForm(int index, QWidget *parent = nullptr);
	~DetectForm();

public:
	const char* name() override;

	const char* systemName() override;

	QWidget* widget() override;

	Coroutine<void> initStation(const char* path) override;
private:
	Ui::DetectForm *ui;
	int m_index;
};
