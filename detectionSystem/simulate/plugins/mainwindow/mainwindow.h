#ifndef __MAINWINDOW_H__
#define __MAINWINDOW_H__

// new
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>

#include <memory>
#include <map>

#include "macro.h"
#include "co/co_coroutine.h"
#include "co/sqlite/co_sqlite.h"

#ifdef _MAINWINDOW_API_EXPORT
#define MAINWINDOW_API_EXPORT API_EXPORT
#else
#define MAINWINDOW_API_EXPORT
#endif

namespace Ui
{
    class MainWindow;
};

class MAINWINDOW_API_EXPORT MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    static MainWindow *getInstance();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    Coroutine<void> init();

    Coroutine<void> run();

    Coroutine<void> stop();

private slots:
     Coroutine<void> on_pushButtonStationPath_clicked();

    // Coroutine<void> on_pushButtonStartOrStop_clicked();

private:
    Ui::MainWindow *ui;

    struct Impl;
    Impl *m_impl;
};

#endif // __MAINWINDOW_H__
