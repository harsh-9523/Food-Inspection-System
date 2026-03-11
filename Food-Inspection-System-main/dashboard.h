#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>

namespace Ui {
class Dashboard;
}

class ApplicationManager;

class Dashboard : public QWidget
{
    Q_OBJECT

public:
    explicit Dashboard(ApplicationManager *app, QWidget *parent = nullptr);
    ~Dashboard();


signals:
    void cameraSuccess();
    void reportSuccess();
    void logoutSuccess();
    void close();
    void logSuccess();
    void settingSuccess();
    void hardwareSuccess();


private slots:
    void on_btnHome_clicked();
    void on_btnReports_clicked();
    void on_btnLogout_clicked();
    void on_btnClose_clicked();
    void on_btnLogs_clicked();
    void on_btnSettings_clicked();
    void on_btnHardware_clicked();
    void updateDateTime();


//    void on_btnSettings_clicked();


private:
    Ui::Dashboard *ui;
    QTimer *dateTimeTimer;
    ApplicationManager *app;


};

#endif // DASHBOARD_H
