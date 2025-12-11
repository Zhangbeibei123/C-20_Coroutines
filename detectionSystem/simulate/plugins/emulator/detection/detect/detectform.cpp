#include "detectform.h"
#include "ui_detectform.h"

DetectForm::DetectForm(int index, QWidget *parent)
	: QWidget(parent)
	, m_index(index)
	, ui(new Ui::DetectForm())
{
	ui->setupUi(this);
}

DetectForm::~DetectForm()
{
	delete ui;
}

const char* DetectForm::name()
{
	return "ºÏ≤‚“≥√Ê";
}

const char* DetectForm::systemName()
{
	return "ºÏ≤‚“≥√Ê";

}

QWidget* DetectForm::widget()
{
	return this;
}

Coroutine<void> DetectForm::initStation(const char* path)
{
	co_return;
}
