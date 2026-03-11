/****************************************************************************
** Meta object code from reading C++ file 'databaseworker.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../Food-Inspection-System-main/databaseworker.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'databaseworker.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DatabaseWorker_t {
    QByteArrayData data[47];
    char stringdata0[576];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DatabaseWorker_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DatabaseWorker_t qt_meta_stringdata_DatabaseWorker = {
    {
QT_MOC_LITERAL(0, 0, 14), // "DatabaseWorker"
QT_MOC_LITERAL(1, 15, 16), // "loginCheckResult"
QT_MOC_LITERAL(2, 32, 0), // ""
QT_MOC_LITERAL(3, 33, 7), // "success"
QT_MOC_LITERAL(4, 41, 6), // "userId"
QT_MOC_LITERAL(5, 48, 14), // "sessionCreated"
QT_MOC_LITERAL(6, 63, 9), // "sessionId"
QT_MOC_LITERAL(7, 73, 12), // "sessionEnded"
QT_MOC_LITERAL(8, 86, 16), // "aiResultInserted"
QT_MOC_LITERAL(9, 103, 18), // "aiResultsRetrieved"
QT_MOC_LITERAL(10, 122, 29), // "QList<QMap<QString,QString> >"
QT_MOC_LITERAL(11, 152, 7), // "results"
QT_MOC_LITERAL(12, 160, 11), // "logInserted"
QT_MOC_LITERAL(13, 172, 13), // "logsRetrieved"
QT_MOC_LITERAL(14, 186, 4), // "logs"
QT_MOC_LITERAL(15, 191, 23), // "sessionsByDateRetrieved"
QT_MOC_LITERAL(16, 215, 8), // "sessions"
QT_MOC_LITERAL(17, 224, 13), // "errorOccurred"
QT_MOC_LITERAL(18, 238, 12), // "errorMessage"
QT_MOC_LITERAL(19, 251, 15), // "checkLoginAsync"
QT_MOC_LITERAL(20, 267, 8), // "username"
QT_MOC_LITERAL(21, 276, 8), // "password"
QT_MOC_LITERAL(22, 285, 18), // "createSessionAsync"
QT_MOC_LITERAL(23, 304, 4), // "date"
QT_MOC_LITERAL(24, 309, 9), // "startTime"
QT_MOC_LITERAL(25, 319, 11), // "temperature"
QT_MOC_LITERAL(26, 331, 15), // "endSessionAsync"
QT_MOC_LITERAL(27, 347, 7), // "endTime"
QT_MOC_LITERAL(28, 355, 12), // "totalSeconds"
QT_MOC_LITERAL(29, 368, 19), // "insertAIResultAsync"
QT_MOC_LITERAL(30, 388, 8), // "category"
QT_MOC_LITERAL(31, 397, 8), // "foodName"
QT_MOC_LITERAL(32, 406, 5), // "total"
QT_MOC_LITERAL(33, 412, 4), // "good"
QT_MOC_LITERAL(34, 417, 3), // "bad"
QT_MOC_LITERAL(35, 421, 8), // "confGood"
QT_MOC_LITERAL(36, 430, 7), // "confBad"
QT_MOC_LITERAL(37, 438, 17), // "getAIResultsAsync"
QT_MOC_LITERAL(38, 456, 14), // "insertLogAsync"
QT_MOC_LITERAL(39, 471, 6), // "action"
QT_MOC_LITERAL(40, 478, 6), // "status"
QT_MOC_LITERAL(41, 485, 7), // "message"
QT_MOC_LITERAL(42, 493, 12), // "getLogsAsync"
QT_MOC_LITERAL(43, 506, 23), // "getLogsByDateRangeAsync"
QT_MOC_LITERAL(44, 530, 9), // "startDate"
QT_MOC_LITERAL(45, 540, 7), // "endDate"
QT_MOC_LITERAL(46, 548, 27) // "getSessionsByDateRangeAsync"

    },
    "DatabaseWorker\0loginCheckResult\0\0"
    "success\0userId\0sessionCreated\0sessionId\0"
    "sessionEnded\0aiResultInserted\0"
    "aiResultsRetrieved\0QList<QMap<QString,QString> >\0"
    "results\0logInserted\0logsRetrieved\0"
    "logs\0sessionsByDateRetrieved\0sessions\0"
    "errorOccurred\0errorMessage\0checkLoginAsync\0"
    "username\0password\0createSessionAsync\0"
    "date\0startTime\0temperature\0endSessionAsync\0"
    "endTime\0totalSeconds\0insertAIResultAsync\0"
    "category\0foodName\0total\0good\0bad\0"
    "confGood\0confBad\0getAIResultsAsync\0"
    "insertLogAsync\0action\0status\0message\0"
    "getLogsAsync\0getLogsByDateRangeAsync\0"
    "startDate\0endDate\0getSessionsByDateRangeAsync"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DatabaseWorker[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      19,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,  109,    2, 0x06 /* Public */,
       5,    1,  114,    2, 0x06 /* Public */,
       7,    1,  117,    2, 0x06 /* Public */,
       8,    1,  120,    2, 0x06 /* Public */,
       9,    1,  123,    2, 0x06 /* Public */,
      12,    1,  126,    2, 0x06 /* Public */,
      13,    1,  129,    2, 0x06 /* Public */,
      15,    1,  132,    2, 0x06 /* Public */,
      17,    1,  135,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      19,    2,  138,    2, 0x0a /* Public */,
      22,    4,  143,    2, 0x0a /* Public */,
      26,    3,  152,    2, 0x0a /* Public */,
      29,    8,  159,    2, 0x0a /* Public */,
      37,    1,  176,    2, 0x0a /* Public */,
      38,    4,  179,    2, 0x0a /* Public */,
      42,    1,  188,    2, 0x0a /* Public */,
      42,    0,  191,    2, 0x2a /* Public | MethodCloned */,
      43,    3,  192,    2, 0x0a /* Public */,
      46,    3,  199,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Bool, QMetaType::Int,    3,    4,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, 0x80000000 | 10,   14,
    QMetaType::Void, 0x80000000 | 10,   16,
    QMetaType::Void, QMetaType::QString,   18,

 // slots: parameters
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   20,   21,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::Double,    4,   23,   24,   25,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Int,    6,   27,   28,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::Double, QMetaType::Double,    6,   30,   31,   32,   33,   34,   35,   36,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString, QMetaType::QString,    4,   39,   40,   41,
    QMetaType::Void, QMetaType::Int,    4,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString,    4,   44,   45,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString,    4,   44,   45,

       0        // eod
};

void DatabaseWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DatabaseWorker *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->loginCheckResult((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->sessionCreated((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->sessionEnded((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->aiResultInserted((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->aiResultsRetrieved((*reinterpret_cast< QList<QMap<QString,QString> >(*)>(_a[1]))); break;
        case 5: _t->logInserted((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 6: _t->logsRetrieved((*reinterpret_cast< QList<QMap<QString,QString> >(*)>(_a[1]))); break;
        case 7: _t->sessionsByDateRetrieved((*reinterpret_cast< QList<QMap<QString,QString> >(*)>(_a[1]))); break;
        case 8: _t->errorOccurred((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 9: _t->checkLoginAsync((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 10: _t->createSessionAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< double(*)>(_a[4]))); break;
        case 11: _t->endSessionAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 12: _t->insertAIResultAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4])),(*reinterpret_cast< int(*)>(_a[5])),(*reinterpret_cast< int(*)>(_a[6])),(*reinterpret_cast< double(*)>(_a[7])),(*reinterpret_cast< double(*)>(_a[8]))); break;
        case 13: _t->getAIResultsAsync((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 14: _t->insertLogAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< const QString(*)>(_a[4]))); break;
        case 15: _t->getLogsAsync((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 16: _t->getLogsAsync(); break;
        case 17: _t->getLogsByDateRangeAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 18: _t->getSessionsByDateRangeAsync((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DatabaseWorker::*)(bool , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::loginCheckResult)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::sessionCreated)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::sessionEnded)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::aiResultInserted)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(QList<QMap<QString,QString>> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::aiResultsRetrieved)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::logInserted)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(QList<QMap<QString,QString>> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::logsRetrieved)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(QList<QMap<QString,QString>> );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::sessionsByDateRetrieved)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (DatabaseWorker::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DatabaseWorker::errorOccurred)) {
                *result = 8;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DatabaseWorker::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_DatabaseWorker.data,
    qt_meta_data_DatabaseWorker,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DatabaseWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DatabaseWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DatabaseWorker.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int DatabaseWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 19)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void DatabaseWorker::loginCheckResult(bool _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DatabaseWorker::sessionCreated(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void DatabaseWorker::sessionEnded(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void DatabaseWorker::aiResultInserted(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void DatabaseWorker::aiResultsRetrieved(QList<QMap<QString,QString>> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void DatabaseWorker::logInserted(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void DatabaseWorker::logsRetrieved(QList<QMap<QString,QString>> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void DatabaseWorker::sessionsByDateRetrieved(QList<QMap<QString,QString>> _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void DatabaseWorker::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
