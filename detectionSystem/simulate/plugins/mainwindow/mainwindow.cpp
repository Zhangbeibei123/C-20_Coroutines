#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "framework/framework_plugin.h"

#include <QCloseEvent>
#include <QDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>

#include "utils/string_utils.h"
#include "utils/file_utils.h"
#include "utils/exe_utils.h"

#include "orm/sqlite/sqlite_mapper.h"

#include "emulator/Emulator.h"

struct MainWindow::Impl
{
    bool stopFlag;
    CoNotify stopNotify;
    std::vector<Coroutine<void>> stopCoros;
};

MainWindow *MainWindow::getInstance()
{
    static MainWindow *g_instance = nullptr;
    if (g_instance == nullptr)
    {
        g_instance = new MainWindow();
    }

    return g_instance;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(QString::fromLocal8Bit("分布式水下生物检测系统"));
    QFont font("Arial", 10);
    qApp->setFont(font);

    m_impl = new Impl();
    m_impl->stopFlag = false;
}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_impl;
}

Coroutine<void> MainWindow::init()
{
    co_return;
}

Coroutine<void> MainWindow::run()
{
    showMaximized();

    co_return;
}

Coroutine<void> MainWindow::stop()
{
    if (m_impl->stopFlag)
    {
        co_return;
    }

    m_impl->stopFlag = true;
    m_impl->stopNotify.notify(true);

    for (auto &coro : m_impl->stopCoros)
    {
        co_await coro;
    }
    m_impl->stopCoros.clear();
    co_return;
}

Coroutine<void> MainWindow::on_pushButtonStationPath_clicked()
{
    QSettings settings("WDTech.Tools.Simulate");
    auto defaultPath = settings.value("openPath", ".").toString();
    
    // 修改下绝对路径
    auto path = QString::fromLocal8Bit("E:/BBDetectProject2/bins/配置文件/车站配置文件/CZ");
    if (path.isEmpty())
    {
        co_return;
    }

    settings.setValue("openPath", path);

    QDir dir(path);
    auto zm = dir.dirName();

    ui->lineEditStaitonPath->setText(zm);

    // 加载分页面,判断地址内是是否有对应的配置文件
    // 有文件则加载数据
    auto manager = EmulatorManager::getInstance();

    manager->clearEmulators();
    auto &builders = manager->emulatorBuilders();
    for (auto &[name, builder] : builders)
    {
        for (int i = 1; i < 256; i++)
        {
            QString jkPath = QString("%1/jk/%2%3.ini").arg(path).arg(QString::fromLocal8Bit(name.c_str())).arg(i);
            if (!QFileInfo::exists(jkPath))
            {
                break;
            }

            auto emulator = builder(i);
            EmulatorManager::getInstance()->addEmulator(emulator);
        }
    }

    while (auto item = ui->verticalLayoutMainPage->takeAt(0))
    {
        delete item->widget();
        delete item;
    }

    while (ui->stackedWidgetMainPage->count() > 0)
    {
        auto widget = ui->stackedWidgetMainPage->widget(0);
        ui->stackedWidgetMainPage->removeWidget(widget);
        delete widget;
    }

    auto &emulators = EmulatorManager::getInstance()->emulators();
    for (auto &emulator : emulators)
    {
        auto btn = new QPushButton(QString::fromLocal8Bit(emulator->name()));
        auto str = emulator->name();
        auto widget = emulator->widget();

        ui->verticalLayoutMainPage->addWidget(btn);
        ui->stackedWidgetMainPage->addWidget(widget);
        widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        connect(btn, &QPushButton::clicked, this,
                [=]()
                {
                    if (widget != ui->stackedWidgetMainPage->currentWidget())
                    {
                        ui->stackedWidgetMainPage->setCurrentWidget(widget);
                    }
                });
    }
    ui->verticalLayoutMainPage->addStretch(1);

    auto zmPath = zm.toLocal8Bit().toStdString();

    ui->statusBar->showMessage(QString::fromLocal8Bit("正在初始化......"));

    std::vector<Coroutine<void>> coros;
    for (auto emulator : emulators)
    {
        coros.emplace_back(emulator->initStation(zmPath.c_str()));
    }

    for (auto &coro : coros)
    {
        co_await coro;
    }

    ui->statusBar->showMessage(QString::fromLocal8Bit("初始化完成!"), 10000);
}
