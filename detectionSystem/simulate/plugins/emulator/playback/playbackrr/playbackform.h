#pragma once
#include <QWidget>
#include "emulator/Emulator.h"

#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui { class PlaybackForm; };
QT_END_NAMESPACE

class PlaybackForm : public QWidget, public Emulator
{
	Q_OBJECT

public:
	PlaybackForm(int index, QWidget *parent = nullptr);
	~PlaybackForm();

public:
	const char* name() override;

	const char* systemName() override;

	QWidget* widget() override;

	Coroutine<void> initStation(const char* path) override;

private:
	Ui::PlaybackForm *ui;
	int m_index;
};
