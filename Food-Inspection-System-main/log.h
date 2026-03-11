#ifndef LOG_H
#define LOG_H

#include <QWidget>
#include <QTimer>
#include <QDateTime>
#include <QString>
#include <QTableWidgetItem>

namespace Ui {
class Log;
}

class ApplicationManager;

class Log : public QWidget
{
    Q_OBJECT

public:
    explicit Log(ApplicationManager *app, QWidget *parent = nullptr);
    ~Log();

    void addLog(QString level, QString source, QString message);

signals:
    void goBackHome();
    void close();
    void back();

private slots:
    void onRefreshClicked();
    void onClearClicked();
    void onExportClicked();
    void onSearchTextChanged(const QString &text);
    void onLevelFilterChanged(int index);
    void autoRefreshLogs();
    void updateStatusBar();


    void on_backButton_clicked();
    void on_btnClose_clicked();
    void on_btnBack_clicked();
    void updateDateTime();


private:
    Ui::Log *ui;
    QTimer *refreshTimer;
    int totalLogsCount;
    QTimer *dateTimeTimer;

    void setupTable();
    void loadStyleSheet();
    void filterLogs();
    QColor getLogLevelColor(const QString &level);
    QString getCurrentTimestamp();
};

#endif // LOG_H
