#include "contrastform.h"
#include "ui_contrastform.h"
#include <QPixmap>
#include <QSize>
#include <QTableWidgetItem>
#include <QIcon>
#include <QDebug>

ContrastForm::ContrastForm(int index, QWidget *parent)
	: QWidget(parent)
	, m_index(index)
	, ui(new Ui::ContrastForm())
{
	ui->setupUi(this);
	setPhotoZQ();
}

ContrastForm::~ContrastForm()
{
	delete ui;
}

const char* ContrastForm::name()
{
	return "模型对比";
}

const char* ContrastForm::systemName()
{
	return "模型对比";
}

QWidget* ContrastForm::widget()
{
	return this;
}

Coroutine<void> ContrastForm::initStation(const char* path)
{
	co_return;
}

void ContrastForm::setPhotoZQ()
{
	//auto table = ui->tableWidget_zqdx;
	//table->setRowCount(4);  // 设置行数
	//table->setColumnCount(6);  // 设置列数

	//QStringList columnLabels;
	//columnLabels << QString::fromLocal8Bit("黄色色调") << QString::fromLocal8Bit("绿色色调") << QString::fromLocal8Bit("蓝色色调")
	//	<< QString::fromLocal8Bit("低亮度") << QString::fromLocal8Bit("浅水区") << QString::fromLocal8Bit("深水区");
	//table->setHorizontalHeaderLabels(columnLabels);

	//// 设置行标签
	//QStringList rowLabels;
	//rowLabels << "Water-Net" << "Ucolor" << "U-Shape" << "MARM-GAN";  // 行标签
	//table->setVerticalHeaderLabels(rowLabels);

	//QSize iconSize(200, 200);  // 设置图片的统一大小


	//for (int row = 0; row < 4; ++row) {
	//	// 构造图片路径：例如 "E:/myGraPhotos/b01.jpg"
	//	QString imagePath = QString("E:/myGraPhotos/y%1%2.jpg").arg(row).arg(0);

	//	// 加载图片
	//	QPixmap pixmap(imagePath);

	//	if (pixmap.isNull()) {
	//		qDebug() << "Failed to load image:" << imagePath;
	//	}
	//	else {
	//		// 创建 QTableWidgetItem
	//		QTableWidgetItem* item = new QTableWidgetItem;
	//		item->setText("");  // 设置为空文本
	//		// item->setIcon(QIcon(pixmap.scaled(iconSize, Qt::KeepAspectRatio)));  // 设置图标

	//		item->setIcon(QIcon(pixmap));  // 设置图标为图片

	//		// 设置图标适应单元格大小
	//		item->setSizeHint(pixmap.size());

	//		// 将 item 插入到表格的指定单元格（第一列，行逐个插入）
	//		table->setItem(row, 0, item);
	//	}
	//}



	//table->resizeColumnsToContents();
	//table->resizeRowsToContents();
}

