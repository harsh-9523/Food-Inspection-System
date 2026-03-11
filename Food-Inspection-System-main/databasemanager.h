#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QList>
#include <QMap>
#include <sqlite3.h>

class DatabaseManager
{
public:
    DatabaseManager();
    ~DatabaseManager();

    bool openDatabase(const QString &path);
    void closeDatabase();

    bool checkLogin(const QString &username, const QString &password);
    int  getUserId (const QString &username, const QString &password);

    int  createSession(int userId, const QString &date,
                       const QString &startTime, double temperature);
    bool endSession(int sessionId, const QString &endTime, int totalSeconds);

    // One summary row saved per session on Stop
    bool insertAIResult(int sessionId,
                        const QString &category, const QString &foodName,
                        int total, int good, int bad,
                        double confGood, double confBad);

    // Fetch summary for a session (used by Log view)
    QList<QMap<QString,QString>> getAIResultsForSession(int sessionId);
    
    // Logging operations
    bool insertLog(int userId, const QString &action, const QString &status, const QString &message);
    QList<QMap<QString,QString>> getLogs(int userId = -1);
    QList<QMap<QString,QString>> getLogsByDateRange(int userId, const QString &startDate, const QString &endDate);
    QList<QMap<QString,QString>> getSessionsByDateRange(int userId, const QString &startDate, const QString &endDate);

private:
    sqlite3 *db;

    bool createUserTable();
    bool createSessionTable();
    bool createAIInspectionTable();
    bool createLogTable();
};

#endif // DATABASEMANAGER_H
