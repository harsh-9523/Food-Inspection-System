#include "login.h"
#include "ui_login.h"
#include <QMessageBox>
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
#include "databaseworker.h"
#include "login.h"

#include "applicationmanager.h"

Login::Login(DatabaseManager *dbManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Login),
      m_db(dbManager)
{
    ui->setupUi(this);

    QFile file(":/stylesheets/login.qss");
     if(file.open(QFile::ReadOnly | QFile::Text))
         {
             QTextStream stream(&file);
             this->setStyleSheet(stream.readAll());
             file.close();
         }
}

Login::~Login()
{
    delete ui;
}


void Login::on_loginButton_clicked()
{
    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();

    // Request login check in worker thread
    emit loginCheckRequested(username, password);
}

void Login::handleLoginCheckResult(bool success, int userId)
{
    qDebug() << "Login check result: success=" << success << "userId=" << userId;
    
    if (success) {
        m_pendingUserId = userId;
        emit loginSuccess(userId);
    } else {
        QMessageBox::warning(this, "Login",
                             "Invalid Username or Password!");
    }
}

void Login::clearFields()
{
    ui->usernameLineEdit->clear();
    ui->passwordLineEdit->clear();

    ui->usernameLineEdit->setFocus();

    ApplicationManager a;

    a.currentUserId=-1;
    a.currentSessionId=-1;

}

