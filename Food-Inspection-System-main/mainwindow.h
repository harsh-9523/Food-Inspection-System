#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "login.h"
#include "dashboard.h"
#include "home.h"
#include "report.h"
#include "log.h"
#include "setting.h"
#include "hardware.h"

class ApplicationManager; // forward declaration

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(ApplicationManager *appManager, DatabaseManager *db, QWidget *parent = nullptr);

    QStackedWidget *stack;
    Login *login;
    Dashboard *dashboard;
    Home *home;
    Report *report;
    Log *log;
    Setting *setting;
    Hardware *hardware;
};

#endif
