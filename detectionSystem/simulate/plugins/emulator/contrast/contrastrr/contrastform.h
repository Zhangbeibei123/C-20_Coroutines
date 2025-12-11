#pragma once
#include <QWidget>
#include "emulator/Emulator.h"

#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui { class ContrastForm; };
QT_END_NAMESPACE

class ContrastForm : public QWidget, public Emulator
{
	Q_OBJECT

public:
	ContrastForm(int index, QWidget *parent = nullptr);
	~ContrastForm();

public:
	const char* name() override;

	const char* systemName() override;

	QWidget* widget() override;

	Coroutine<void> initStation(const char* path) override;

	void setPhotoZQ();

private:
	Ui::ContrastForm *ui;
	int m_index;
};
