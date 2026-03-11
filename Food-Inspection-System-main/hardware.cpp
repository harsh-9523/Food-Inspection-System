#include "hardware.h"
#include "ui_hardware.h"
#include "applicationmanager.h"

#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QStorageInfo>
#include <QNetworkInterface>
#include <QDateTime>
#include <QProcess>
#include <QSysInfo>
#include <QHostInfo>
#include <QDebug>

// ─────────────────────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────────────────────
Hardware::Hardware(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Hardware),
      app(appManager)
{
    ui->setupUi(this);

    // ── Stylesheet ──
    QFile file(":/stylesheets/hardware.qss");
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        this->setStyleSheet(stream.readAll());
        file.close();
    }

    // ── Network manager for internet check ──
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &Hardware::onNetworkReply);

    // ── DateTime timer ──
    dateTimeTimer = new QTimer(this);
    connect(dateTimeTimer, &QTimer::timeout, this, &Hardware::updateDateTime);
    dateTimeTimer->start(1000);
    updateDateTime();

    // ── Hardware stats timer (every 2 seconds) ──
    statsTimer = new QTimer(this);
    connect(statsTimer, &QTimer::timeout, this, &Hardware::refreshHardwareStats);
    statsTimer->start(2000);
    refreshHardwareStats();   // populate immediately
}

// ─────────────────────────────────────────────────────────────
//  Destructor
// ─────────────────────────────────────────────────────────────
Hardware::~Hardware()
{
    delete ui;
}

// ─────────────────────────────────────────────────────────────
//  DateTime
// ─────────────────────────────────────────────────────────────
void Hardware::updateDateTime()
{
    ui->lblDateTime->setText(
        QDateTime::currentDateTime()
            .toString("dddd, dd MMMM yyyy | hh:mm:ss AP"));
}

// ─────────────────────────────────────────────────────────────
//  Main stats refresh
// ─────────────────────────────────────────────────────────────
void Hardware::refreshHardwareStats()
{
    // ── CPU Temperature ──
    double cpuTemp = getCpuTemperature();
    if (cpuTemp >= 0) {
        ui->lblCpuTempValue->setText(
            QString::number(cpuTemp, 'f', 1) + " °C");

        // Colour-code: green < 60, orange < 75, red >= 75
        QString colour = cpuTemp < 60.0 ? "#2ecc71"
                       : cpuTemp < 75.0 ? "#f39c12"
                                        : "#e74c3c";
        ui->lblCpuTempValue->setStyleSheet(
            "color:" + colour + "; font-size:28pt; font-weight:700;");

        // Progress bar 0-100°C
        ui->barCpuTemp->setValue(qMin(static_cast<int>(cpuTemp), 100));
    } else {
        ui->lblCpuTempValue->setText("N/A");
    }

    // ── GPU Temperature ──
    QString gpuTemp = getGpuTemperature();
    ui->lblGpuTempValue->setText(gpuTemp);

    // ── CPU Usage ──
    double cpuUsage = getCpuUsage();
    ui->lblCpuUsageValue->setText(
        QString::number(cpuUsage, 'f', 1) + "%");
    ui->barCpuUsage->setValue(static_cast<int>(cpuUsage));

    // ── CPU Frequency ──
    int freqMHz = getCpuFrequencyMHz();
    if (freqMHz > 0)
        ui->lblCpuFreqValue->setText(
            QString::number(freqMHz) + " MHz");
    else
        ui->lblCpuFreqValue->setText("N/A");

    // ── RAM Usage ──
    qint64 usedMB = 0, totalMB = 0;
    double ramPct = getRamUsage(usedMB, totalMB);
    ui->lblRamValue->setText(
        QString("%1 MB / %2 MB  (%3%)")
            .arg(usedMB)
            .arg(totalMB)
            .arg(QString::number(ramPct, 'f', 1)));
    ui->barRam->setValue(static_cast<int>(ramPct));

    // ── Storage ──
    qint64 usedGB = 0, totalGB = 0;
    double storagePct = getStorageUsage(usedGB, totalGB);
    ui->lblStorageValue->setText(
        QString("%1 GB / %2 GB  (%3%)")
            .arg(usedGB)
            .arg(totalGB)
            .arg(QString::number(storagePct, 'f', 1)));
    ui->barStorage->setValue(static_cast<int>(storagePct));

    // ── System Uptime ──
    qint64 upSecs = getSystemUptime();
    ui->lblUptimeValue->setText(formatUptime(upSecs));

    // ── Internet connectivity (async ping) ──
    checkInternetConnectivity();

    // ── Network interfaces ──
    QString ifaceInfo;
    for (const QNetworkInterface &iface : QNetworkInterface::allInterfaces()) {
        if (iface.flags().testFlag(QNetworkInterface::IsUp) &&
            !iface.flags().testFlag(QNetworkInterface::IsLoopBack)) {
            for (const QNetworkAddressEntry &entry : iface.addressEntries()) {
                if (entry.ip().protocol() == QAbstractSocket::IPv4Protocol) {
                    ifaceInfo += iface.name() + "  →  " +
                                 entry.ip().toString() + "\n";
                }
            }
        }
    }
    ui->lblNetworkValue->setText(
        ifaceInfo.isEmpty() ? "No active interface" : ifaceInfo.trimmed());

    // ── System info (populated once, cheap) ──
    ui->lblHostnameValue->setText(QHostInfo::localHostName());
    ui->lblKernelValue->setText(
        QSysInfo::kernelVersion());
    ui->lblArchValue->setText(
        QSysInfo::currentCpuArchitecture());
    ui->lblQtVersionValue->setText(
        QString("Qt %1").arg(QT_VERSION_STR));
}

// ─────────────────────────────────────────────────────────────
//  Internet connectivity check (async HEAD request)
// ─────────────────────────────────────────────────────────────
void Hardware::checkInternetConnectivity()
{
    QNetworkRequest req(QUrl("http://clients3.google.com/generate_204"));

    QNetworkReply *reply = networkManager->head(req);

    // Abort request after 3 seconds
    QTimer::singleShot(3000, reply, &QNetworkReply::abort);

    connect(reply, &QNetworkReply::finished, this, [reply]() {

//        if (reply->error() == QNetworkReply::NoError) {
//            qDebug() << "Internet Connected";
//        } else {
//            qDebug() << "No Internet";
//        }

        reply->deleteLater();
    });
}
void Hardware::onNetworkReply(QNetworkReply *reply)
{
    m_internetConnected =
        (reply->error() == QNetworkReply::NoError);

    if (m_internetConnected) {
        ui->lblInternetValue->setText("🟢  Connected");
        ui->lblInternetValue->setStyleSheet(
            "color:#2ecc71; font-size:20pt; font-weight:700;");
    } else {
        ui->lblInternetValue->setText("🔴  Disconnected");
        ui->lblInternetValue->setStyleSheet(
            "color:#e74c3c; font-size:20pt; font-weight:700;");
    }
    reply->deleteLater();
}

// ─────────────────────────────────────────────────────────────
//  CPU Temperature  (Linux /sys thermal)
// ─────────────────────────────────────────────────────────────
double Hardware::getCpuTemperature()
{
    QFile file("/sys/class/thermal/thermal_zone0/temp");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return -1;
    QTextStream in(&file);
    bool ok;
    double t = in.readLine().toDouble(&ok);
    file.close();
    return ok ? t / 1000.0 : -1;
}

// ─────────────────────────────────────────────────────────────
//  GPU Temperature  (vcgencmd for Raspberry Pi, else N/A)
// ─────────────────────────────────────────────────────────────
QString Hardware::getGpuTemperature()
{
    QProcess proc;
    proc.start("vcgencmd", QStringList() << "measure_temp");
    if (!proc.waitForFinished(1000))
        return "N/A";
    QString out = proc.readAllStandardOutput().trimmed();
    // output: "temp=47.2'C"
    out.remove("temp=").remove("'C");
    bool ok;
    double t = out.toDouble(&ok);
    return ok ? QString::number(t, 'f', 1) + " °C" : "N/A";
}

// ─────────────────────────────────────────────────────────────
//  CPU Usage  (read /proc/stat twice; delta method)
// ─────────────────────────────────────────────────────────────
double Hardware::getCpuUsage()
{
    QFile file("/proc/stat");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return 0.0;

    QString line;
    QTextStream in(&file);
    while (!in.atEnd()) {
        line = in.readLine();
        if (line.startsWith("cpu ")) break;
    }
    file.close();

    QStringList parts = line.split(' ', QString::SkipEmptyParts);
    if (parts.size() < 5) return 0.0;

    double user   = parts[1].toDouble();
    double nice   = parts[2].toDouble();
    double system = parts[3].toDouble();
    double idle   = parts[4].toDouble();
    double iowait = parts.size() > 5 ? parts[5].toDouble() : 0;

    double totalIdle  = idle + iowait;
    double total      = user + nice + system + idle + iowait;

    double diffIdle  = totalIdle - m_lastCpuIdle;
    double diffTotal = total     - m_lastCpuTotal;

    m_lastCpuIdle  = totalIdle;
    m_lastCpuTotal = total;

    if (diffTotal <= 0) return 0.0;
    return (1.0 - diffIdle / diffTotal) * 100.0;
}

// ─────────────────────────────────────────────────────────────
//  CPU Frequency
// ─────────────────────────────────────────────────────────────
int Hardware::getCpuFrequencyMHz()
{
    QFile file("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return -1;
    QTextStream in(&file);
    bool ok;
    int khz = in.readLine().toInt(&ok);
    file.close();
    return ok ? khz / 1000 : -1;
}

// ─────────────────────────────────────────────────────────────
//  RAM Usage  (/proc/meminfo)
// ─────────────────────────────────────────────────────────────
double Hardware::getRamUsage(qint64 &usedMB, qint64 &totalMB)
{
    QFile file("/proc/meminfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return 0.0;

    qint64 memTotal = 0, memAvailable = 0;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.startsWith("MemTotal:"))
            memTotal     = line.split(QRegExp("\\s+"))[1].toLongLong();
        else if (line.startsWith("MemAvailable:"))
            memAvailable = line.split(QRegExp("\\s+"))[1].toLongLong();
    }
    file.close();

    if (memTotal <= 0) return 0.0;
    totalMB = memTotal     / 1024;
    usedMB  = (memTotal - memAvailable) / 1024;
    return (static_cast<double>(usedMB) / totalMB) * 100.0;
}

// ─────────────────────────────────────────────────────────────
//  Storage Usage  (Qt QStorageInfo for root /)
// ─────────────────────────────────────────────────────────────
double Hardware::getStorageUsage(qint64 &usedGB, qint64 &totalGB)
{
    QStorageInfo storage("/");
    if (!storage.isValid() || !storage.isReady())
        return 0.0;

    qint64 total     = storage.bytesTotal();
    qint64 available = storage.bytesAvailable();
    qint64 used      = total - available;

    totalGB = total / (1024LL * 1024 * 1024);
    usedGB  = used  / (1024LL * 1024 * 1024);

    if (total <= 0) return 0.0;
    return (static_cast<double>(used) / total) * 100.0;
}

// ─────────────────────────────────────────────────────────────
//  System Uptime  (/proc/uptime)
// ─────────────────────────────────────────────────────────────
qint64 Hardware::getSystemUptime()
{
    QFile file("/proc/uptime");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return 0;
    QTextStream in(&file);
    bool ok;
    qint64 secs = in.readLine().split(' ')[0].toDouble(&ok);
    file.close();
    return ok ? secs : 0;
}

QString Hardware::formatUptime(qint64 secs)
{
    qint64 days  = secs / 86400;
    qint64 hours = (secs % 86400) / 3600;
    qint64 mins  = (secs % 3600)  / 60;
    qint64 s     = secs % 60;

    if (days > 0)
        return QString("%1d %2h %3m %4s").arg(days).arg(hours).arg(mins).arg(s);
    if (hours > 0)
        return QString("%1h %2m %3s").arg(hours).arg(mins).arg(s);
    return QString("%1m %2s").arg(mins).arg(s);
}

// ─────────────────────────────────────────────────────────────
//  Navigation
// ─────────────────────────────────────────────────────────────
void Hardware::on_btnClose_clicked()   { emit close(); }
void Hardware::on_btnBack_clicked()    { emit back(); }
void Hardware::on_backButton_clicked() { emit goBackHome(); }
