#include "log.h"
#include "ui_log.h"
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QScrollBar>

Log::Log(ApplicationManager *appManager,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Log)
    , totalLogsCount(0)
{
    ui->setupUi(this);

    loadStyleSheet();
    setupTable();

    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &Log::autoRefreshLogs);
    refreshTimer->start(5000);

    connect(ui->btnRefresh, &QPushButton::clicked, this, &Log::onRefreshClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &Log::onClearClicked);
    connect(ui->btnExport, &QPushButton::clicked, this, &Log::onExportClicked);
    connect(ui->searchEdit, &QLineEdit::textChanged, this, &Log::onSearchTextChanged);
    connect(ui->levelFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Log::onLevelFilterChanged);

    updateStatusBar();

    addLog("Info", "System", "Log monitoring initialized successfully");
    addLog("Debug", "Application", "Log page loaded");

    // Create Timer
    dateTimeTimer = new QTimer(this);

    // Connect timer to update function
    connect(dateTimeTimer, &QTimer::timeout, this, &Log::updateDateTime);

    // Start timer (update every 1 second)
    dateTimeTimer->start(1000);

    // Call once immediately
    updateDateTime();
}

Log::~Log()
{
    delete ui;
}

void Log::on_backButton_clicked()
{
    emit goBackHome();
}

void Log::on_btnClose_clicked()
{
    emit close();
}

void Log::on_btnBack_clicked()
{
    emit back();
}
void Log::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime()
            .toString("dddd, dd MMMM yyyy | hh:mm:ss AP");


    ui->lblDateTime->setText(currentDateTime);
}

void Log::setupTable()
{
    ui->logTable->setColumnCount(4);
    QStringList headers;
    headers << "Timestamp" << "Level" << "Source" << "Message";
    ui->logTable->setHorizontalHeaderLabels(headers);

    ui->logTable->horizontalHeader()->setStretchLastSection(true);
    ui->logTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->logTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->logTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    ui->logTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);

    ui->logTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->logTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->logTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->logTable->setAlternatingRowColors(true);
    ui->logTable->verticalHeader()->setVisible(false);
    ui->logTable->setShowGrid(false);

    ui->logTable->verticalHeader()->setDefaultSectionSize(35);
}

void Log::loadStyleSheet()
{
    QFile styleFile(":/stylesheets/log.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        this->setStyleSheet(styleSheet);
        styleFile.close();
    }
}

void Log::addLog(QString level, QString source, QString message)
{
    int row = ui->logTable->rowCount();
    ui->logTable->insertRow(row);

    QString timestamp = getCurrentTimestamp();

    QTableWidgetItem *timeItem = new QTableWidgetItem(timestamp);
    QTableWidgetItem *levelItem = new QTableWidgetItem(level);
    QTableWidgetItem *sourceItem = new QTableWidgetItem(source);
    QTableWidgetItem *messageItem = new QTableWidgetItem(message);

    QColor levelColor = getLogLevelColor(level);
    levelItem->setForeground(levelColor);

    ui->logTable->setItem(row, 0, timeItem);
    ui->logTable->setItem(row, 1, levelItem);
    ui->logTable->setItem(row, 2, sourceItem);
    ui->logTable->setItem(row, 3, messageItem);

    ui->logTable->scrollToBottom();

    totalLogsCount++;
    updateStatusBar();
}

QString Log::getCurrentTimestamp()
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
}

QColor Log::getLogLevelColor(const QString &level)
{
    if (level == "Info") {
        return QColor(100, 181, 246);
    } else if (level == "Warning") {
        return QColor(255, 193, 7);
    } else if (level == "Error") {
        return QColor(244, 67, 54);
    } else if (level == "Debug") {
        return QColor(158, 158, 158);
    }
    return QColor(255, 255, 255);
}

void Log::onRefreshClicked()
{
    addLog("Info", "System", "Manual refresh triggered");
    updateStatusBar();
}

void Log::onClearClicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Clear Logs",
                                   "Are you sure you want to clear all logs?",
                                   QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        ui->logTable->setRowCount(0);
        totalLogsCount = 0;
        updateStatusBar();
        addLog("Warning", "System", "All logs cleared by user");
    }
}

void Log::onExportClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                     "Export Logs",
                                                     "logs_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".txt",
                                                     "Text Files (*.txt);;CSV Files (*.csv)");

    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Export Failed", "Could not open file for writing.");
        return;
    }

    QTextStream out(&file);

    for (int row = 0; row < ui->logTable->rowCount(); ++row) {
        QString line;
        for (int col = 0; col < ui->logTable->columnCount(); ++col) {
            QTableWidgetItem *item = ui->logTable->item(row, col);
            if (item) {
                line += item->text();
                if (col < ui->logTable->columnCount() - 1) {
                    line += " | ";
                }
            }
        }
        out << line << "\n";
    }

    file.close();
    addLog("Info", "System", "Logs exported to " + fileName);
    QMessageBox::information(this, "Export Successful", "Logs exported successfully!");
}

void Log::onSearchTextChanged(const QString &text)
{
    filterLogs();
}

void Log::onLevelFilterChanged(int index)
{
    filterLogs();
}

void Log::filterLogs()
{
    QString searchText = ui->searchEdit->text().toLower();
    QString levelFilter = ui->levelFilter->currentText();

    for (int row = 0; row < ui->logTable->rowCount(); ++row) {
        bool visible = true;

        if (levelFilter != "All") {
            QTableWidgetItem *levelItem = ui->logTable->item(row, 1);
            if (levelItem && levelItem->text() != levelFilter) {
                visible = false;
            }
        }

        if (visible && !searchText.isEmpty()) {
            bool found = false;
            for (int col = 0; col < ui->logTable->columnCount(); ++col) {
                QTableWidgetItem *item = ui->logTable->item(row, col);
                if (item && item->text().toLower().contains(searchText)) {
                    found = true;
                    break;
                }
            }
            visible = found;
        }

        ui->logTable->setRowHidden(row, !visible);
    }
}

void Log::autoRefreshLogs()
{
    updateStatusBar();
}

void Log::updateStatusBar()
{
    int visibleCount = 0;
    for (int row = 0; row < ui->logTable->rowCount(); ++row) {
        if (!ui->logTable->isRowHidden(row)) {
            visibleCount++;
        }
    }

    ui->lblTotalLogs->setText(QString("Total Logs: %1 | Visible: %2").arg(totalLogsCount).arg(visibleCount));
    ui->lblLastUpdated->setText("Last Updated: " + QDateTime::currentDateTime().toString("hh:mm:ss"));
}
