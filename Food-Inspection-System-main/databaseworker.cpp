#include "databaseworker.h"
#include <QDebug>

DatabaseWorker::DatabaseWorker(DatabaseManager *db, QObject *parent)
    : QObject(parent), m_db(db)
{
}

DatabaseWorker::~DatabaseWorker()
{
}

void DatabaseWorker::checkLoginAsync(const QString &username, const QString &password)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    int userId = m_db->getUserId(username, password);
    bool success = (userId != -1);
    
    qDebug() << "DatabaseWorker: Login check completed. userId:" << userId << "success:" << success;
    emit loginCheckResult(success, userId);
}

void DatabaseWorker::createSessionAsync(int userId, const QString &date,
                                        const QString &startTime, double temperature)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    int sessionId = m_db->createSession(userId, date, startTime, temperature);
    
    qDebug() << "DatabaseWorker: Session created. sessionId:" << sessionId;
    emit sessionCreated(sessionId);
}

void DatabaseWorker::endSessionAsync(int sessionId, const QString &endTime, int totalSeconds)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    bool success = m_db->endSession(sessionId, endTime, totalSeconds);
    
    qDebug() << "DatabaseWorker: Session ended. success:" << success;
    emit sessionEnded(success);
}

void DatabaseWorker::insertAIResultAsync(int sessionId,
                                         const QString &category, const QString &foodName,
                                         int total, int good, int bad,
                                         double confGood, double confBad)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    bool success = m_db->insertAIResult(sessionId, category, foodName,
                                       total, good, bad, confGood, confBad);
    
    qDebug() << "DatabaseWorker: AI result inserted. success:" << success;
    emit aiResultInserted(success);
}

void DatabaseWorker::getAIResultsAsync(int sessionId)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    QList<QMap<QString,QString>> results = m_db->getAIResultsForSession(sessionId);
    
    qDebug() << "DatabaseWorker: AI results retrieved. count:" << results.size();
    emit aiResultsRetrieved(results);
}

void DatabaseWorker::insertLogAsync(int userId, const QString &action, const QString &status, const QString &message)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    bool success = m_db->insertLog(userId, action, status, message);
    
    qDebug() << "DatabaseWorker: Log inserted. success:" << success << "action:" << action;
    emit logInserted(success);
}

void DatabaseWorker::getLogsAsync(int userId)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    QList<QMap<QString,QString>> logs = m_db->getLogs(userId);
    
    qDebug() << "DatabaseWorker: Logs retrieved. count:" << logs.size();
    emit logsRetrieved(logs);
}

void DatabaseWorker::getLogsByDateRangeAsync(int userId, const QString &startDate, const QString &endDate)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    QList<QMap<QString,QString>> logs = m_db->getLogsByDateRange(userId, startDate, endDate);
    
    qDebug() << "DatabaseWorker: Logs by date range retrieved. count:" << logs.size();
    emit logsRetrieved(logs);
}

void DatabaseWorker::getSessionsByDateRangeAsync(int userId, const QString &startDate, const QString &endDate)
{
    if (!m_db) {
        emit errorOccurred("Database not initialized");
        return;
    }
    
    QList<QMap<QString,QString>> sessions = m_db->getSessionsByDateRange(userId, startDate, endDate);
    
    qDebug() << "DatabaseWorker: Sessions by date range retrieved. count:" << sessions.size();
    emit sessionsByDateRetrieved(sessions);
}

