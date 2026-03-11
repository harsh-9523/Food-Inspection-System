#ifndef REPORT_H
#define REPORT_H

#include <QWidget>
#include <QTimer>
#include <QDateTime>
#include <QtCharts>
using namespace QtCharts;

namespace Ui {
class Report;
}

class ApplicationManager;

class Report : public QWidget
{
    Q_OBJECT

public:
    explicit Report(ApplicationManager *appManager, QWidget *parent = nullptr);
    ~Report();

    // Called by ApplicationManager when opening Report from Home
    void setReportData(int total, int good, int bad,
                       float avgConfGood, float avgConfBad,
                       const QString &foodName,
                       const QString &category);

    // Called by Home liveTimer and on stop
    void setSessionData(QDateTime start, QDateTime end,
                        QString total, QString actual);

    double getCpuTemperature();

signals:
    void goBackHome();
    void close();
    void back();
    void fetchSessionsByDateRange(int userId, const QString &startDate, const QString &endDate);
private slots:
    void on_backButton_clicked();
    void on_btnClose_clicked();
    void on_btnBack_clicked();
    void on_btnExport_clicked();
    void updateDateTime();
    void on_applyFilterButton_clicked();
    void on_resetFilterButton_clicked();
    void handleSessionsByDateRetrieved(QList<QMap<QString,QString>> sessions);
    void updateSessionsTable();
    void showAllSessions();

private:
    Ui::Report *ui;
    ApplicationManager *app;
    QTimer *dateTimeTimer;

    // ── Stored data for PDF export ──────────────────────────────────────
    int     totalDetected = 0;
    int     goodCount     = 0;
    int     badCount      = 0;
    float   avgConfGood   = 0.0f;
    float   avgConfBad    = 0.0f;
    QString lastFoodName  = "--";
    QString lastCategory  = "--";

    QDateTime reportStartTime;
    QDateTime reportEndTime;
    QString   reportTotalTime;
    QString   reportActualTime;

    // ── Chart helpers ───────────────────────────────────────────────────
    QChartView *m_chartView = nullptr;
    void updateLabels();
    void drawPieChart();

    // ── Session data ─────────────────────────────────────────────────────
    QList<QMap<QString,QString>> m_sessions;
};

#endif // REPORT_H
