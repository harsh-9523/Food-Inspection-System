#include "dashboard.h"
#include "ui_dashboard.h"
#include <QDateTime>
#include <QTimer>
#include <QFile>
#include <QTextStream>

//For all File Input
#include "home.h"
#include "ui_home.h"
#include "ui_dashboard.h"
#include "ui_login.h"
#include "ui_report.h"
#include "ui_report.h"
#include "report.h"
#include "dashboard.h"
#include "databasemanager.h"
#include "login.h"
#include "setting.h"

Dashboard::Dashboard(ApplicationManager *appManager,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Dashboard)
{
    {
        ui->setupUi(this);

        QFile file(":/stylesheets/dashboard.qss");
         if(file.open(QFile::ReadOnly | QFile::Text))
             {
                 QTextStream stream(&file);
                 this->setStyleSheet(stream.readAll());
                 file.close();
             }

        // Create Timer
        dateTimeTimer = new QTimer(this);

        // Connect timer to update function
        connect(dateTimeTimer, &QTimer::timeout, this, &Dashboard::updateDateTime);

        // Start timer (update every 1 second)
        dateTimeTimer->start(1000);

        // Call once immediately
        updateDateTime();
    }
}

Dashboard::~Dashboard()
{
    delete ui;
}

void Dashboard::on_btnHome_clicked()
{
     emit cameraSuccess();
}
void Dashboard::on_btnClose_clicked()
{
    emit close();
}
void Dashboard::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime()
            .toString("dddd, dd MMMM yyyy | hh:mm:ss AP");


    ui->lblDateTime->setText(currentDateTime);
}

void Dashboard::on_btnReports_clicked()
{

    emit reportSuccess();
}

void Dashboard::on_btnLogout_clicked()
{
    emit logoutSuccess();
}

void Dashboard::on_btnLogs_clicked()
{
    emit logSuccess();
}

void Dashboard::on_btnSettings_clicked()
{
    emit settingSuccess();
}

void Dashboard::on_btnHardware_clicked()
{
    emit hardwareSuccess();
}
