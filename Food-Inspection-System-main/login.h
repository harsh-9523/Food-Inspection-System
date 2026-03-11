#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QWidget>
#include "databasemanager.h"

namespace Ui {
class Login;
}

class ApplicationManager;  // Forward declaration
class DatabaseWorker;      // Forward declaration

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(DatabaseManager *dbManager, QWidget *parent = nullptr);
    ~Login();
    void clearFields();
    void handleLoginCheckResult(bool success, int userId);


signals:
    void loginSuccess(int userId);   // 🔥 important
    void loginCheckRequested(const QString &username, const QString &password);


private slots:
    void on_loginButton_clicked();


private:
    Ui::Login *ui;
    DatabaseManager *m_db;
    DatabaseWorker *m_dbWorker = nullptr;
    int m_pendingUserId = -1;
};

#endif // LOGIN_H
