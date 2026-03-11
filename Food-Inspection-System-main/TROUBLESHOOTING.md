# Troubleshooting Guide

## Common Issues & Solutions

---

## 🔴 COMPILATION ERRORS

### Error 1: "languagemanager.h: No such file or directory"

**Cause**: Header file not found

**Solution**:
```bash
# Check file exists
ls -la languagemanager.h

# If missing, check .pro file has:
# HEADERS += languagemanager.h
# SOURCES += languagemanager.cpp

# Rebuild
qmake Food_Insception_AI.pro
make clean
make
```

### Error 2: "undefined reference to LanguageManager::instance()"

**Cause**: Source file not compiled

**Solution**:
```bash
# Check .pro file
cat Food_Insception_AI.pro | grep languagemanager

# Should have:
# HEADERS += languagemanager.h
# SOURCES += languagemanager.cpp

# If missing, add lines and rebuild
qmake Food_Insception_AI.pro
make clean
make -j4
```

### Error 3: "TR() is not a function"

**Cause**: Missing translations.h include

**Solution**:
```cpp
// Add to your .cpp file
#include "translations.h"

// Then use
QString text = TR("FOOD_NAME");
```

### Error 4: Multiple definition of LanguageManager::instance()

**Cause**: Inline definition in wrong place

**Solution**:
```cpp
// In languagemanager.h - should be like this:
class LanguageManager {
public:
    static LanguageManager* instance();  // Declaration only
    // ...
};

// In languagemanager.cpp - define it:
LanguageManager* LanguageManager::instance() {
    static LanguageManager inst;
    return &inst;
}
```

### Error 5: "QDate not declared"

**Cause**: Missing include

**Solution**:
```cpp
// Add to report.cpp
#include <QDate>
#include <QDateTime>
```

### Error 6: "linker command failed with exit code 127"

**Cause**: Missing library

**Solution**:
```bash
# Check Qt installation
qmake --version

# Ensure all libraries in .pro:
QT += core gui
QT += sql
QT += widgets
QT += charts
QT += concurrent
```

---

## 🟠 RUNTIME ERRORS

### Error 1: "Database not open" when logging

**Cause**: DatabaseManager not initialized

**Solution**:
```cpp
// In ApplicationManager constructor or setup:
m_databaseManager->initializeDatabase();  // Call this first
m_databaseWorker->setDatabaseManager(m_databaseManager);
```

### Error 2: Logs not saving to database

**Cause**: Log signal not connected

**Solution**:
```cpp
// In ApplicationManager::setupConnections()
connect(m_home, SIGNAL(logRequested(int,QString,QString,QString)),
        m_databaseWorker, SLOT(insertLogAsync(int,QString,QString,QString)));

// Verify signal/slot names match exactly
```

### Error 3: Session filtering returns empty

**Cause**: Date format mismatch

**Solution**:
```cpp
// Date MUST be "yyyy-MM-dd" format
QString date = QDate::currentDate().toString("yyyy-MM-dd");
// Example: "2024-03-09" ✅
// Not:     "03/09/2024" ❌

// Check database directly:
sqlite3 database.db
SELECT * FROM sessions WHERE date = '2024-03-09';
```

### Error 4: Language switch doesn't update UI

**Cause**: UI not connected to language signal (or no signal exists yet)

**Solution**:
```cpp
// For now, manually update UI:
void MainWindow::changeLanguage(LanguageManager::Language lang)
{
    LanguageManager::instance()->setLanguage(lang);
    
    // Manually update widgets
    ui->label->setText(TR("LABEL_KEY"));
    ui->button->setText(TR("BUTTON_KEY"));
    // ... etc
}

// Or emit custom signal from LanguageManager:
// Add to languagemanager.h:
// signals:
//     void languageChanged();
```

### Error 5: Memory leak when using singleton

**Cause**: Singleton not properly managed

**Solution**:
```cpp
// LanguageManager is created as static, cleaned up automatically:
LanguageManager* LanguageManager::instance() {
    static LanguageManager inst;  // Destroyed automatically at program exit
    return &inst;
}

// No manual delete needed!
```

### Error 6: DatePicker not connected to filter

**Cause**: UI widgets don't exist in .ui file

**Solution**:
```cpp
// In Qt Designer, add to report.ui:
// - QDateEdit named: dateEditFrom
// - QDateEdit named: dateEditTo
// - QPushButton named: btnApplyFilter
// - QPushButton named: btnResetFilter
// - QTableWidget named: sessionTableWidget

// Then connect in Report::setupUI():
connect(ui->btnApplyFilter, SIGNAL(clicked()),
        this, SLOT(on_applyFilterButton_clicked()));
```

---

## 🟡 LOGIC ERRORS

### Issue 1: Wrong user logs being fetched

**Cause**: User ID not set correctly

**Solution**:
```cpp
// Always verify user ID:
qDebug() << "Current user ID:" << app->currentUserId;

// Pass correct ID to filter
emit fetchSessionsByDateRange(app->currentUserId, from, to);
```

### Issue 2: Logs showing null/empty messages

**Cause**: Message parameter is empty string

**Solution**:
```cpp
// Always pass descriptive message
emit logRequested(userId, 
                 "SESSION_STARTED",
                 "INFO",
                 "Session started with user " + userName);  // Add details

// Not:
emit logRequested(userId, "SESSION_STARTED", "INFO", "");  // ❌
```

### Issue 3: Filtering returns too many results

**Cause**: Date range too broad

**Solution**:
```cpp
// Check dates being passed:
qDebug() << "Filter from:" << startDate << "to:" << endDate;

// Ensure correct format and range:
// "2024-03-01" to "2024-03-31" for March only
// Not "2024-01-01" to "2024-12-31" for entire year
```

### Issue 4: Session statistics incorrect (total != good + bad)

**Cause**: Query joining wrong tables

**Solution**:
```sql
-- Correct LEFT JOIN:
SELECT sessions.date, 
       COUNT(*) as total,
       SUM(CASE WHEN ai_inspection_results.class = 'good' THEN 1 ELSE 0 END) as good
FROM sessions
LEFT JOIN ai_inspection_results ON sessions.id = ai_inspection_results.session_id
WHERE DATE(sessions.created_at) BETWEEN ? AND ?
GROUP BY sessions.id;
```

### Issue 5: Translation key showing instead of text

**Cause**: Translation not found

**Solution**:
```cpp
// Check if key exists:
QString text = TR("NONEXISTENT_KEY");
// Will return "NONEXISTENT_KEY" (the key itself)

// Add the key:
LanguageManager::instance()->m_translations["NONEXISTENT_KEY"]["en"] = "Text";
```

---

## 🟢 PERFORMANCE ISSUES

### Issue 1: Database queries slow

**Cause**: Missing indexes

**Solution**:
```sql
-- Add indexes to database:
CREATE INDEX idx_logs_user ON logs(user_id);
CREATE INDEX idx_logs_date ON logs(log_date);
CREATE INDEX idx_sessions_user ON sessions(user_id);
CREATE INDEX idx_sessions_date ON sessions(date);
```

### Issue 2: UI freezes when querying

**Cause**: Query blocking UI thread

**Solution**:
```cpp
// WRONG:
sessions = m_db->getSessionsByDateRange(userId, from, to);  // ❌ Blocks UI

// RIGHT:
emit getSessionsByDateRangeAsync(userId, from, to);  // ✅ Non-blocking
```

### Issue 3: Large result sets cause slowdown

**Cause**: Loading too much data at once

**Solution**:
```cpp
// Implement pagination:
void Report::handleSessionsByDateRetrieved(QList<QMap<QString,QString>> sessions)
{
    if (sessions.size() > 1000) {
        // Show first 100, add "Load More" button
        displayPage(sessions, 0, 100);
    } else {
        displayPage(sessions, 0, sessions.size());
    }
}
```

### Issue 4: Logging slows down application

**Cause**: Too frequent logging

**Solution**:
```cpp
// Don't log everything:
// ❌ BAD: Every frame, every data point
for (int i = 0; i < 1000; i++) {
    emit logRequested(...);  // Too many!
}

// ✅ GOOD: Only important events
emit logRequested(userId, "SESSION_START", "INFO", "Started");
// ... process 1000 items ...
emit logRequested(userId, "SESSION_STOP", "SUCCESS", "Processed 1000 items");
```

---

## 🔵 DATABASE ISSUES

### Issue 1: "logs" table doesn't exist

**Cause**: Database schema not updated

**Solution**:
```cpp
// Manually create table:
sqlite3 database.db

CREATE TABLE logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    action TEXT,
    status TEXT,
    message TEXT,
    log_date TEXT,
    log_time TEXT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

### Issue 2: Foreign key constraint error

**Cause**: User ID doesn't exist

**Solution**:
```cpp
// Verify user exists before logging:
bool userExists = m_db->getUserById(userId) != nullptr;
if (userExists) {
    emit logRequested(userId, action, status, message);
}
```

### Issue 3: Corrupted database file

**Cause**: Unexpected shutdown or corruption

**Solution**:
```bash
# Backup old database
cp database.db database.db.backup

# Create new database
rm database.db

# Let application reinitialize
# Then restore data if needed
```

### Issue 4: Date/time stored incorrectly

**Cause**: Format inconsistency

**Solution**:
```cpp
// Always use ISO format:
QString logDate = QDate::currentDate().toString("yyyy-MM-dd");  // ✅
QString logTime = QTime::currentTime().toString("HH:mm:ss");    // ✅
QString timestamp = QDateTime::currentDateTime().toString(Qt::ISODate); // ✅

// In database:
INSERT INTO logs (log_date, log_time, timestamp) 
VALUES ('2024-03-09', '14:30:45', '2024-03-09T14:30:45');
```

---

## 🟣 SIGNAL/SLOT ISSUES

### Issue 1: "No such slot" error

**Cause**: Slot name doesn't match signal

**Solution**:
```cpp
// Signal in report.h:
signals:
    void fetchSessionsByDateRange(int userId, QString startDate, QString endDate);

// Slot in databaseworker.h:
public slots:
    void getSessionsByDateRangeAsync(int userId, QString startDate, QString endDate);
                                      // ↑ types must match exactly

// Connection in applicationmanager.cpp:
connect(m_report, SIGNAL(fetchSessionsByDateRange(int,QString,QString)),
        m_databaseWorker, SLOT(getSessionsByDateRangeAsync(int,QString,QString)));
```

### Issue 2: Signal never emitted

**Cause**: Forgot to emit

**Solution**:
```cpp
// In Report::on_applyFilterButton_clicked():
QString from = ui->dateEditFrom->date().toString("yyyy-MM-dd");
QString to = ui->dateEditTo->date().toString("yyyy-MM-dd");

// ✅ Don't forget emit!
emit fetchSessionsByDateRange(app->currentUserId, from, to);
```

### Issue 3: Slot method private or wrong signature

**Cause**: Access level or signature mismatch

**Solution**:
```cpp
// Slot must be public:
class DatabaseWorker : public QObject {
    Q_OBJECT
public:
    // ✅ This works
    Q_INVOKABLE void insertLogAsync(int userId, QString action, QString status, QString msg);
    
private slots:
    // ❌ This won't work for connections from other objects
    void privateMethod();
};
```

---

## 📱 UI INTEGRATION ISSUES

### Issue 1: "ui is null" error in Report

**Cause**: Report widget not properly initialized

**Solution**:
```cpp
// In report.cpp constructor:
Report::Report(QWidget *parent) : QWidget(parent), ui(new Ui::Report)
{
    ui->setupUi(this);  // Don't forget this!
}
```

### Issue 2: Date picker value not updating

**Cause**: Widget not connected to slot

**Solution**:
```cpp
// In Report::setupConnections():
connect(ui->btnApplyFilter, SIGNAL(clicked()),
        this, SLOT(on_applyFilterButton_clicked()));

// Verify slot is defined:
void Report::on_applyFilterButton_clicked()
{
    // ... implementation
}
```

### Issue 3: Table widget doesn't show results

**Cause**: sessionTableWidget not created in .ui file

**Solution**:
- Open report.ui in Qt Designer
- Add QTableWidget
- Name it: `sessionTableWidget`
- Promote it if using custom class
- Rebuild

### Issue 4: Filter buttons not visible

**Cause**: Not added to layout

**Solution**:
- Open report.ui in Qt Designer
- Check buttons are in layout
- Set proper size policy
- Apply layout
- Save and rebuild

---

## 🧪 TESTING CHECKLIST

### Before Reporting Issue

- [ ] Run `qmake clean && qmake && make -j4`
- [ ] Check no compilation errors
- [ ] Verify database.db exists
- [ ] Check all .h/.cpp files are compilable
- [ ] Test with fresh user login
- [ ] Clear database if old schema
- [ ] Check date format (yyyy-MM-dd)
- [ ] Verify signals connected (add debug output)
- [ ] Check user ID is not null/0

### Debug Print Statements

```cpp
// Add temporary debug output:
qDebug() << "User ID:" << userId;
qDebug() << "Filter from:" << from << "to:" << to;
qDebug() << "Sessions found:" << sessions.count();
qDebug() << "Language set to:" << LanguageManager::instance()->currentLanguage();

// Check signal emission:
qDebug() << "Emitting fetchSessionsByDateRange signal";
emit fetchSessionsByDateRange(userId, from, to);

// Verify slot called:
void DatabaseWorker::getSessionsByDateRangeAsync(...)
{
    qDebug() << "Slot called with:" << userId << from << to;
}
```

---

## 📞 NEED MORE HELP?

### Check These Files First

1. **QUICK_REFERENCE.md** - Examples and usage
2. **FEATURES_GUIDE.md** - Detailed feature doc
3. **IMPLEMENTATION_REPORT.md** - Implementation details
4. **Code Examples**
   - home.cpp (logging integration)
   - report.cpp (filtering logic)
   - databaseworker.cpp (async operations)

### Common Fixes

| Problem | Fix | File |
|---------|-----|------|
| Translation not working | Add TR() include | languagemanager.h |
| Logs not saving | Check signal connection | applicationmanager.cpp |
| Filter not working | Verify date format | report.cpp |
| Crash on startup | Check DB initialization | databasemanager.cpp |
| UI not updating | Emit signal with data | home.cpp |

---

## ✅ Validation Checklist

After implementing a feature, verify:

- [ ] Code compiles without errors
- [ ] No warnings during compilation  
- [ ] Application starts without crashes
- [ ] Feature works as expected
- [ ] No memory leaks (check with valgrind)
- [ ] Response time acceptable (<1 second)
- [ ] Database writes correctly
- [ ] All signals properly connected
- [ ] Error handling in place
- [ ] Tested with edge cases

---

**Version**: 1.0
**Last Updated**: March 9, 2024
**Status**: ✅ Complete

For more help, check the console output and database directly!
