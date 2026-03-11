#include "mainwindow.h"
#include "applicationmanager.h"

MainWindow::MainWindow(ApplicationManager *appManager, DatabaseManager *db, QWidget *parent)
    : QMainWindow(parent)
{
    stack = new QStackedWidget(this);

    // Pass the pointers required by each widget
    login = new Login(db, this);
    dashboard = new Dashboard(appManager, this);
    home = new Home(appManager, this);
    report = new Report(appManager, this);
    log = new Log(appManager, this);
    setting = new Setting(appManager, this);
    hardware = new Hardware(appManager, this);

    stack->addWidget(login);
    stack->addWidget(dashboard);
    stack->addWidget(home);
    stack->addWidget(report);
    stack->addWidget(log);
    stack->addWidget(setting);
    stack->addWidget(hardware);

    setCentralWidget(stack);
    stack->setCurrentWidget(login);
}
