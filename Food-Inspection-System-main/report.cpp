#include "report.h"
#include "ui_report.h"
#include "applicationmanager.h"

#include <QtCharts/QAbstractAxis>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtDebug>

#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QDateTime>
#include <QDate>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>

using namespace QtCharts;

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────
Report::Report(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Report),
      app(appManager)
{
    ui->setupUi(this);

    QFile file(":/stylesheets/report.qss");
    if (file.open(QFile::ReadOnly | QFile::Text))
    {
        QTextStream stream(&file);
        this->setStyleSheet(stream.readAll());
        file.close();
    }

    drawPieChart();   // draw empty chart on startup

    dateTimeTimer = new QTimer(this);
    connect(dateTimeTimer, &QTimer::timeout, this, &Report::updateDateTime);
    dateTimeTimer->start(1000);
    updateDateTime();
}

// ─────────────────────────────────────────────────────────────────────────────
// Destructor
// ─────────────────────────────────────────────────────────────────────────────
Report::~Report()
{
    delete ui;
}

// ─────────────────────────────────────────────────────────────────────────────
// Button slots
// ─────────────────────────────────────────────────────────────────────────────
void Report::on_backButton_clicked() { emit goBackHome(); }
void Report::on_btnClose_clicked()   { emit close(); }
void Report::on_btnBack_clicked()    { emit back(); }

void Report::updateDateTime()
{
    ui->lblDateTime->setText(
        QDateTime::currentDateTime().toString("dddd, dd MMMM yyyy | hh:mm:ss AP"));
}

// ─────────────────────────────────────────────────────────────────────────────
// Set AI inspection results (called from ApplicationManager)
// ─────────────────────────────────────────────────────────────────────────────
void Report::setReportData(int total, int good, int bad,
                            float avgCG, float avgCB,
                            const QString &foodName,
                            const QString &category)
{
    totalDetected = total;
    goodCount     = good;
    badCount      = bad;
    avgConfGood   = avgCG;
    avgConfBad    = avgCB;
    lastFoodName  = foodName;
    lastCategory  = category;

    updateLabels();
    drawPieChart();
}

// ─────────────────────────────────────────────────────────────────────────────
// Update all stat labels in the UI
// ─────────────────────────────────────────────────────────────────────────────
void Report::updateLabels()
{
    // Total / Good / Bad counts
    ui->lbltotal->setText(
        QString("<html><head/><body><p align=\"center\">📊<br/>"
                "<span style=\"font-size:18pt;\">Total Items</span><br/>"
                "<span style=\"font-size:20pt;\">%1</span></p></body></html>")
            .arg(totalDetected));

    ui->good_2->setText("✅ Good: " + QString::number(goodCount));
    ui->bed_2->setText("❌ Bad: "   + QString::number(badCount));

    // Quality ratio
    double ratio = (totalDetected > 0)
                       ? (goodCount * 100.0 / totalDetected)
                       : 0.0;

    ui->lblGoodPercent->setText(
        QString("Good Rate: %1%").arg(QString::number(ratio, 'f', 1)));

    // Confidence scores
    ui->lblConfGood->setText(
        QString("Avg Conf Good: %1%")
            .arg(QString::number(avgConfGood * 100.0f, 'f', 1)));

    ui->lblConfBad->setText(
        QString("Avg Conf Bad: %1%")
            .arg(QString::number(avgConfBad * 100.0f, 'f', 1)));

    // Food info
    ui->lblFoodName->setText("Food: "     + lastFoodName);
    ui->lblCategory->setText("Category: " + lastCategory);
}

// ─────────────────────────────────────────────────────────────────────────────
// Draw a bar chart: Good vs Bad count
// ─────────────────────────────────────────────────────────────────────────────
// ─────────────────────────────────────────────────────────────────────────────
// Draw a pie chart: Good vs Bad
// ─────────────────────────────────────────────────────────────────────────────
void Report::drawPieChart()
{
    // Clear existing layout content
    if (ui->frameChart_2->layout())
    {
        QLayoutItem *item;
        while ((item = ui->frameChart_2->layout()->takeAt(0)) != nullptr)
        {
            delete item->widget();
            delete item;
        }
        delete ui->frameChart_2->layout();
    }

    QPieSeries *series = new QPieSeries();

    // ── Add slices only if count > 0 ────────────────────────────────────
    if (goodCount > 0)
    {
        QPieSlice *sliceGood = series->append("Good ✅", goodCount);
        sliceGood->setBrush(QColor("#27AE60"));
        sliceGood->setPen(QPen(Qt::white, 2));
        sliceGood->setLabelVisible(true);
        double pct = (totalDetected > 0) ? (goodCount * 100.0 / totalDetected) : 0.0;
        sliceGood->setLabel(QString("Good ✅\n%1%").arg(QString::number(pct, 'f', 1)));
    }

    if (badCount > 0)
    {
        QPieSlice *sliceBad = series->append("Bad ❌", badCount);
        sliceBad->setBrush(QColor("#E74C3C"));
        sliceBad->setPen(QPen(Qt::white, 2));
        sliceBad->setLabelVisible(true);
        double pct = (totalDetected > 0) ? (badCount * 100.0 / totalDetected) : 0.0;
        sliceBad->setLabel(QString("Bad ❌\n%1%").arg(QString::number(pct, 'f', 1)));
    }

    // ── If no data yet, show placeholder slice ───────────────────────────
    if (totalDetected == 0)
    {
        QPieSlice *placeholder = series->append("No Data", 1);
        placeholder->setBrush(QColor("#BDC3C7"));
        placeholder->setPen(QPen(Qt::white, 2));
        placeholder->setLabelVisible(true);
        placeholder->setLabel("No Data");
    }

    series->setLabelsPosition(QPieSlice::LabelOutside);
    series->setHoleSize(0.35);   // donut style — remove this line for solid pie

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("AI Food Inspection – Good vs Bad");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setBackgroundVisible(false);  // transparent background

    m_chartView = new QChartView(chart);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setStyleSheet("background: transparent;");

    QVBoxLayout *layout = new QVBoxLayout(ui->frameChart_2);
    layout->addWidget(m_chartView);
}
// ─────────────────────────────────────────────────────────────────────────────
// Set session timing data (called by Home's liveTimer and on stop)
// ─────────────────────────────────────────────────────────────────────────────
void Report::setSessionData(QDateTime start, QDateTime end,
                             QString total, QString actual)
{
    reportStartTime  = start;
    reportEndTime    = end;
    reportTotalTime  = total;
    reportActualTime = actual;

    ui->startTime->setText("Start Time: " + start.toString("dd-MM-yyyy hh:mm:ss"));
    ui->endTime->setText("End Time: "     + end.toString("dd-MM-yyyy hh:mm:ss"));
    ui->totalTime->setText("Total Time: " + total);
    ui->actualTime->setText("Actual Time: " + actual);

    double temp = getCpuTemperature();
    ui->lblTemperature->setText(
        (temp != -1)
            ? "CPU Temp: " + QString::number(temp, 'f', 1) + " °C"
            : "CPU Temp: Not Available");
}

// ─────────────────────────────────────────────────────────────────────────────
// Export to PDF
// ─────────────────────────────────────────────────────────────────────────────
void Report::on_btnExport_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "Save Report", "Food_AI_Report.pdf", "PDF Files (*.pdf)");

    if (fileName.isEmpty()) return;

    QPdfWriter pdf(fileName);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setResolution(300);

    QPainter painter(&pdf);
    painter.setRenderHint(QPainter::Antialiasing);

    int pageWidth = pdf.width();

    // ── Company Header ───────────────────────────────────────────────────
    QFont companyFont("Arial", 20, QFont::Bold);
    painter.setFont(companyFont);
    painter.setPen(QColor("#0A3D62"));
    painter.drawText(QRect(0, 150, pageWidth, 200),
                     Qt::AlignCenter, "ISHITVA Robotics System");

    QFont subFont("Arial", 14, QFont::Bold);
    painter.setFont(subFont);
    painter.setPen(Qt::black);
    painter.drawText(QRect(0, 320, pageWidth, 200),
                     Qt::AlignCenter, "AI Based Food Inspection Report");

    // Divider
    painter.setPen(QPen(Qt::gray, 2));
    painter.drawLine(200, 480, pageWidth - 200, 480);

    // ── Report title & date ───────────────────────────────────────────────
    QFont titleFont("Arial", 16, QFont::Bold);
    painter.setFont(titleFont);
    painter.setPen(Qt::black);
    painter.drawText(200, 600, "Food Inspection Report – AI Results");

    QFont normalFont("Arial", 10);
    painter.setFont(normalFont);
    QString dateTime = QDateTime::currentDateTime().toString("dd-MM-yyyy hh:mm:ss");
    painter.drawText(200, 750, "Generated: " + dateTime);

    // ── Session info ──────────────────────────────────────────────────────
    int y = 900;
    painter.drawText(200, y,       "Session Start : " + reportStartTime.toString("dd-MM-yyyy hh:mm:ss")); y += 120;
    painter.drawText(200, y,       "Session End   : " + reportEndTime.toString("dd-MM-yyyy hh:mm:ss"));   y += 120;
    painter.drawText(200, y,       "Total Time    : " + reportTotalTime);                                  y += 120;
    painter.drawText(200, y,       "Actual Time   : " + reportActualTime);                                 y += 180;

    // ── AI Results ────────────────────────────────────────────────────────
    QFont boldFont("Arial", 11, QFont::Bold);
    painter.setFont(boldFont);
    painter.drawText(200, y, "AI Inspection Results"); y += 150;

    painter.setFont(normalFont);
    painter.drawText(250, y, "Food Name    : " + lastFoodName);    y += 130;
    painter.drawText(250, y, "Category     : " + lastCategory);    y += 130;
    painter.drawText(250, y, "Total Items  : " + QString::number(totalDetected)); y += 130;
    painter.drawText(250, y, "Good Items   : " + QString::number(goodCount));     y += 130;
    painter.drawText(250, y, "Bad Items    : " + QString::number(badCount));      y += 130;

    double ratio = (totalDetected > 0) ? (goodCount * 100.0 / totalDetected) : 0.0;
    painter.drawText(250, y, "Good Rate    : " + QString::number(ratio, 'f', 1) + "%"); y += 130;
    painter.drawText(250, y, "Avg Conf (Good): " + QString::number(avgConfGood * 100.f, 'f', 1) + "%"); y += 130;
    painter.drawText(250, y, "Avg Conf (Bad) : " + QString::number(avgConfBad  * 100.f, 'f', 1) + "%"); y += 180;

    // ── Chart image ───────────────────────────────────────────────────────
    if (m_chartView)
    {
        QPixmap chartPix = m_chartView->grab();
        painter.drawPixmap(QRect(200, y, 1600, 1200), chartPix);
        y += 1280;
    }

    // ── CPU temperature ───────────────────────────────────────────────────
    double temp = getCpuTemperature();
    if (temp != -1)
        painter.drawText(200, y, "CPU Temperature: " + QString::number(temp, 'f', 1) + " °C");

    // ── Footer ────────────────────────────────────────────────────────────
    painter.setPen(Qt::gray);
    QFont footerFont("Arial", 9);
    painter.setFont(footerFont);
    painter.drawLine(200, pdf.height() - 250, pageWidth - 200, pdf.height() - 250);
    painter.drawText(QRect(0, pdf.height() - 200, pageWidth, 150),
                     Qt::AlignCenter,
                     "Confidential | ISHITVA Robotics System | Food Inspection AI | 2026");

    painter.end();

    QMessageBox::information(this, "Success", "Report exported successfully!");
}

// ─────────────────────────────────────────────────────────────────────────────
// CPU temperature
// ─────────────────────────────────────────────────────────────────────────────
double Report::getCpuTemperature()
{
    QFile file("/sys/class/thermal/thermal_zone0/temp");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Cannot read temperature file";
        return -1;
    }

    QTextStream in(&file);
    QString line = in.readLine();
    file.close();

    bool ok;
    double temp = line.toDouble(&ok);
    return ok ? temp / 1000.0 : -1;
}
// ─────────────────────────────────────────────────────────────────────────────
// Filter and Date-wise Session Viewing
// ─────────────────────────────────────────────────────────────────────────────
void Report::on_applyFilterButton_clicked()
{
    // Get date range from UI (you'll need to add date pickers to UI)
    // For now, using placeholder dates
    QString startDate = "2024-01-01";  // Replace with actual UI value
    QString endDate   = QDate::currentDate().toString("yyyy-MM-dd");
    
    // Request sessions by date range from database worker
    emit fetchSessionsByDateRange(app->currentUserId, startDate, endDate);
    
    qDebug() << "Fetching sessions from" << startDate << "to" << endDate;
}

void Report::on_resetFilterButton_clicked()
{
    // Show all sessions for current user
    showAllSessions();
    qDebug() << "Filter reset - showing all sessions";
}

void Report::handleSessionsByDateRetrieved(QList<QMap<QString,QString>> sessions)
{
    m_sessions = sessions;
    updateSessionsTable();
    qDebug() << "Sessions retrieved - count:" << sessions.count();
}

void Report::updateSessionsTable()
{
    // NOTE: This requires sessionTableWidget to be added to report.ui
    // For now, we check if it exists before using it
    if (!ui) return;
    
    // TODO: Add sessionTableWidget to report.ui file
    // QTableWidget *sessionTableWidget should be created in Qt Designer
    
    // Check if the widget exists in the UI (it may not be added yet)
    QTableWidget *tableWidget = this->findChild<QTableWidget*>("sessionTableWidget");
    if (!tableWidget) {
        qWarning() << "sessionTableWidget not found in UI. Please add it to report.ui";
        qDebug() << "Received sessions for display - count:" << m_sessions.count();
        return;
    }
    
    // Clear existing rows
    tableWidget->setRowCount(0);
    
    // Add sessions grouped by date
    QString currentDate = "";
    int rowCount = 0;
    
    for (const QMap<QString,QString> &session : m_sessions) {
        QString sessionDate = session.value("date", "");
        
        // Add date header if date changed
        if (sessionDate != currentDate) {
            currentDate = sessionDate;
            // Could add a header row here
        }
        
        // Add session row
        tableWidget->insertRow(rowCount);
        
        // Populate columns
        tableWidget->setItem(rowCount, 0, new QTableWidgetItem(sessionDate));
        tableWidget->setItem(rowCount, 1, new QTableWidgetItem(session.value("start", "")));
        tableWidget->setItem(rowCount, 2, new QTableWidgetItem(session.value("end", "")));
        tableWidget->setItem(rowCount, 3, new QTableWidgetItem(session.value("total", "0")));
        tableWidget->setItem(rowCount, 4, new QTableWidgetItem(session.value("good", "0")));
        tableWidget->setItem(rowCount, 5, new QTableWidgetItem(session.value("bad", "0")));
        
        rowCount++;
    }
    
    qDebug() << "Session table updated with" << rowCount << "sessions";
}

void Report::showAllSessions()
{
    // Request all sessions (use very old start date and current date)
    emit fetchSessionsByDateRange(app->currentUserId, "2000-01-01", 
                                 QDate::currentDate().toString("yyyy-MM-dd"));
}