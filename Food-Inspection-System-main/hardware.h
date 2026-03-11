#ifndef HARDWARE_H
#define HARDWARE_H

#include <QWidget>
#include <QTimer>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QProcess>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QDebug>

class ApplicationManager;

namespace Ui {
class Hardware;
}

class Hardware : public QWidget
{
    Q_OBJECT

public:
    explicit Hardware(ApplicationManager *app, QWidget *parent = nullptr);
    ~Hardware();

signals:
    void goBackHome();
    void close();
    void back();

private slots:
    void on_backButton_clicked();
    void on_btnClose_clicked();
    void on_btnBack_clicked();
    void updateDateTime();
    void refreshHardwareStats();
    void onNetworkReply(QNetworkReply *reply);

private:
    Ui::Hardware       *ui;
    ApplicationManager *app;

    QTimer *dateTimeTimer;
    QTimer *statsTimer;

    QNetworkAccessManager *networkManager;

    // ── Hardware reading helpers ──
    double  getCpuTemperature();
    double  getCpuUsage();
    double  getRamUsage(qint64 &usedMB, qint64 &totalMB);
    double  getStorageUsage(qint64 &usedGB, qint64 &totalGB);
    qint64  getSystemUptime();        // returns seconds
    QString formatUptime(qint64 secs);
    QString getGpuTemperature();
    int     getCpuFrequencyMHz();
    void    checkInternetConnectivity();

    // ── State ──
    bool    m_internetConnected = false;
    double  m_lastCpuIdle       = 0.0;
    double  m_lastCpuTotal      = 0.0;
};

#endif // HARDWARE_H
