#include "playbackform.h"
#include "ui_playbackform.h"

PlaybackForm::PlaybackForm(int index, QWidget *parent)
	: QWidget(parent)
	, m_index(index)
	, ui(new Ui::PlaybackForm())
{
	ui->setupUi(this);
}

PlaybackForm::~PlaybackForm()
{
	delete ui;
}

const char* PlaybackForm::name()
{
	return "本地回放";
}

const char* PlaybackForm::systemName()
{
	return "本地回放";

}

QWidget* PlaybackForm::widget()
{
	return this;
}

Coroutine<void> PlaybackForm::initStation(const char* path)
{
	co_return;
}
