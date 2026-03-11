#include "databasemanager.h"
#include <QDebug>

DatabaseManager::DatabaseManager() : db(nullptr) {}
DatabaseManager::~DatabaseManager() { closeDatabase(); }

bool DatabaseManager::openDatabase(const QString &path)
{
    int rc = sqlite3_open(path.toStdString().c_str(), &db);
    if (rc != SQLITE_OK) { qDebug() << "Cannot open database:" << sqlite3_errmsg(db); return false; }
    qDebug() << "Database opened:" << path;
    return createUserTable() && createSessionTable() && createAIInspectionTable() && createLogTable();
}

void DatabaseManager::closeDatabase()
{ if (db) { sqlite3_close(db); db = nullptr; } }

bool DatabaseManager::createUserTable()
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL);";
    char *err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK)
    { qDebug() << "createUserTable:" << err; sqlite3_free(err); return false; }
    qDebug() << "Users table ready.";
    return true;
}

bool DatabaseManager::createSessionTable()
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS sessions ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "session_date TEXT,"
        "start_time TEXT,"
        "end_time TEXT,"
        "total_time_seconds INTEGER,"
        "temperature REAL,"
        "status TEXT,"
        "FOREIGN KEY(user_id) REFERENCES users(id));";
    char *err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK)
    { qDebug() << "createSessionTable:" << err; sqlite3_free(err); return false; }
    qDebug() << "Sessions table ready.";
    return true;
}

bool DatabaseManager::createAIInspectionTable()
{
    // One row per session — saved only when Stop is clicked.
    // No detected_at, no foreign key constraint.
    const char *sql =
        "CREATE TABLE IF NOT EXISTS ai_inspection_results ("
        "id                  INTEGER PRIMARY KEY AUTOINCREMENT,"
        "session_id          INTEGER NOT NULL,"
        "food_category       TEXT,"
        "food_name           TEXT,"
        "total_count         INTEGER DEFAULT 0,"
        "good_count          INTEGER DEFAULT 0,"
        "bad_count           INTEGER DEFAULT 0,"
        "avg_confidence_good REAL    DEFAULT 0.0,"
        "avg_confidence_bad  REAL    DEFAULT 0.0);";
    char *err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK)
    { qDebug() << "createAIInspectionTable:" << err; sqlite3_free(err); return false; }
    qDebug() << "AI Inspection table ready.";
    return true;
}

bool DatabaseManager::checkLogin(const QString &username, const QString &password)
{
    const char *sql = "SELECT id FROM users WHERE username=? AND password=?;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    bool ok = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    return ok;
}

int DatabaseManager::getUserId(const QString &username, const QString &password)
{
    const char *sql = "SELECT id FROM users WHERE username=? AND password=?;";
    sqlite3_stmt *stmt;
    int userId = -1;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, password.toUtf8().constData(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW) userId = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return userId;
}

int DatabaseManager::createSession(int userId, const QString &date,
                                   const QString &startTime, double temperature)
{
    const char *sql =
        "INSERT INTO sessions (user_id, session_date, start_time, temperature, status)"
        " VALUES (?, ?, ?, ?, 'ACTIVE');";
    sqlite3_stmt *stmt;
    int sessionId = -1;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int   (stmt, 1, userId);
        sqlite3_bind_text  (stmt, 2, date.toUtf8().constData(),      -1, SQLITE_TRANSIENT);
        sqlite3_bind_text  (stmt, 3, startTime.toUtf8().constData(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 4, temperature);
        if (sqlite3_step(stmt) == SQLITE_DONE)
            sessionId = static_cast<int>(sqlite3_last_insert_rowid(db));
        else qDebug() << "createSession step failed:" << sqlite3_errmsg(db);
    }
    else qDebug() << "createSession prepare failed:" << sqlite3_errmsg(db);
    sqlite3_finalize(stmt);
    qDebug() << "createSession -> sessionId:" << sessionId;
    return sessionId;
}

bool DatabaseManager::endSession(int sessionId, const QString &endTime, int totalSeconds)
{
    const char *sql =
        "UPDATE sessions SET end_time=?, total_time_seconds=?, status='COMPLETED'"
        " WHERE id=?;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "endSession prepare failed:" << sqlite3_errmsg(db); return false; }
    sqlite3_bind_text(stmt, 1, endTime.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int (stmt, 2, totalSeconds);
    sqlite3_bind_int (stmt, 3, sessionId);
    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok) qDebug() << "endSession step failed:" << sqlite3_errmsg(db);
    sqlite3_finalize(stmt);
    return ok;
}

// One summary row per session — called only from on_btnStop_clicked()
bool DatabaseManager::insertAIResult(int sessionId,
                                     const QString &category,
                                     const QString &foodName,
                                     int total, int good, int bad,
                                     double confGood, double confBad)
{
    if (sessionId <= 0)
    { qDebug() << "insertAIResult: invalid sessionId" << sessionId; return false; }

    const char *sql =
        "INSERT INTO ai_inspection_results"
        " (session_id, food_category, food_name, total_count, good_count, bad_count,"
        "  avg_confidence_good, avg_confidence_bad)"
        " VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "insertAIResult prepare failed:" << sqlite3_errmsg(db); return false; }

    sqlite3_bind_int   (stmt, 1, sessionId);
    sqlite3_bind_text  (stmt, 2, category.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 3, foodName.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int   (stmt, 4, total);
    sqlite3_bind_int   (stmt, 5, good);
    sqlite3_bind_int   (stmt, 6, bad);
    sqlite3_bind_double(stmt, 7, confGood);
    sqlite3_bind_double(stmt, 8, confBad);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
        qDebug() << "insertAIResult FAILED:" << sqlite3_errmsg(db);
    else
        qDebug() << "insertAIResult OK — session:" << sessionId
                 << "food:" << foodName << "total:" << total
                 << "good:" << good << "bad:" << bad;

    sqlite3_finalize(stmt);
    return ok;
}

QList<QMap<QString,QString>> DatabaseManager::getAIResultsForSession(int sessionId)
{
    QList<QMap<QString,QString>> results;
    const char *sql =
        "SELECT food_category, food_name, total_count, good_count, bad_count,"
        " avg_confidence_good, avg_confidence_bad"
        " FROM ai_inspection_results WHERE session_id=? ORDER BY id ASC;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return results;
    sqlite3_bind_int(stmt, 1, sessionId);
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        QMap<QString,QString> row;
        row["category"]  = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)));
        row["food_name"] = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt,1)));
        row["total"]     = QString::number(sqlite3_column_int   (stmt,2));
        row["good"]      = QString::number(sqlite3_column_int   (stmt,3));
        row["bad"]       = QString::number(sqlite3_column_int   (stmt,4));
        row["conf_good"] = QString::number(sqlite3_column_double(stmt,5),'f',2);
        row["conf_bad"]  = QString::number(sqlite3_column_double(stmt,6),'f',2);
        results.append(row);
    }
    sqlite3_finalize(stmt);
    return results;
}

bool DatabaseManager::createLogTable()
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS logs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "action TEXT,"
        "status TEXT,"
        "message TEXT,"
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "FOREIGN KEY(user_id) REFERENCES users(id));";
    char *err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK)
    { qDebug() << "createLogTable:" << err; sqlite3_free(err); return false; }
    qDebug() << "Logs table ready.";
    return true;
}

bool DatabaseManager::insertLog(int userId, const QString &action, const QString &status, const QString &message)
{
    const char *sql =
        "INSERT INTO logs (user_id, action, status, message)"
        " VALUES (?, ?, ?, ?);";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "insertLog prepare failed:" << sqlite3_errmsg(db); return false; }
    
    sqlite3_bind_int (stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, action.toUtf8().constData(),  -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, status.toUtf8().constData(),  -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, message.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    
    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    if (!ok)
        qDebug() << "insertLog FAILED:" << sqlite3_errmsg(db);
    else
        qDebug() << "insertLog OK — userId:" << userId << "action:" << action;
    
    sqlite3_finalize(stmt);
    return ok;
}

QList<QMap<QString,QString>> DatabaseManager::getLogs(int userId)
{
    QList<QMap<QString,QString>> results;
    
    QString sql;
    if (userId == -1) {
        sql = "SELECT id, user_id, action, status, message, timestamp"
              " FROM logs ORDER BY timestamp DESC;";
    } else {
        sql = "SELECT id, user_id, action, status, message, timestamp"
              " FROM logs WHERE user_id=? ORDER BY timestamp DESC;";
    }
    
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql.toUtf8().constData(), -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "getLogs prepare failed:" << sqlite3_errmsg(db); return results; }
    
    if (userId != -1) {
        sqlite3_bind_int(stmt, 1, userId);
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        QMap<QString,QString> row;
        row["id"]        = QString::number(sqlite3_column_int(stmt, 0));
        row["user_id"]   = QString::number(sqlite3_column_int(stmt, 1));
        row["action"]    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        row["status"]    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        row["message"]   = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        row["timestamp"] = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        results.append(row);
    }
    sqlite3_finalize(stmt);
    return results;
}

QList<QMap<QString,QString>> DatabaseManager::getLogsByDateRange(int userId, const QString &startDate, const QString &endDate)
{
    QList<QMap<QString,QString>> results;
    
    const char *sql;
    if (userId == -1) {
        sql = "SELECT id, user_id, action, status, message, timestamp"
              " FROM logs WHERE DATE(timestamp) BETWEEN ? AND ?"
              " ORDER BY timestamp DESC;";
    } else {
        sql = "SELECT id, user_id, action, status, message, timestamp"
              " FROM logs WHERE user_id=? AND DATE(timestamp) BETWEEN ? AND ?"
              " ORDER BY timestamp DESC;";
    }
    
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "getLogsByDateRange prepare failed:" << sqlite3_errmsg(db); return results; }
    
    if (userId != -1) {
        sqlite3_bind_text(stmt, 1, startDate.toUtf8().constData(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, endDate.toUtf8().constData(),   -1, SQLITE_TRANSIENT);
    } else {
        sqlite3_bind_text(stmt, 1, startDate.toUtf8().constData(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, endDate.toUtf8().constData(),   -1, SQLITE_TRANSIENT);
    }
    
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        QMap<QString,QString> row;
        row["id"]        = QString::number(sqlite3_column_int(stmt, 0));
        row["user_id"]   = QString::number(sqlite3_column_int(stmt, 1));
        row["action"]    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        row["status"]    = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        row["message"]   = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        row["timestamp"] = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
        results.append(row);
    }
    sqlite3_finalize(stmt);
    return results;
}

QList<QMap<QString,QString>> DatabaseManager::getSessionsByDateRange(int userId, const QString &startDate, const QString &endDate)
{
    QList<QMap<QString,QString>> results;
    
    const char *sql =
        "SELECT id, user_id, session_date, start_time, end_time, total_time_seconds, temperature, status"
        " FROM sessions WHERE user_id=? AND session_date BETWEEN ? AND ?"
        " ORDER BY session_date DESC, start_time DESC;";
    
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    { qDebug() << "getSessionsByDateRange prepare failed:" << sqlite3_errmsg(db); return results; }
    
    sqlite3_bind_int (stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, startDate.toUtf8().constData(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, endDate.toUtf8().constData(),   -1, SQLITE_TRANSIENT);
    
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        QMap<QString,QString> row;
        row["id"]               = QString::number(sqlite3_column_int(stmt, 0));
        row["user_id"]          = QString::number(sqlite3_column_int(stmt, 1));
        row["date"]             = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        row["start"]            = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        row["end"]              = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
        row["total_seconds"]    = QString::number(sqlite3_column_int(stmt, 5));
        row["temperature"]      = QString::number(sqlite3_column_double(stmt, 6), 'f', 2);
        row["status"]           = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
        results.append(row);
    }
    sqlite3_finalize(stmt);
    return results;
}
