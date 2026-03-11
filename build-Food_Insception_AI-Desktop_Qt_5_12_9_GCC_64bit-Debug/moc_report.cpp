/****************************************************************************
** Meta object code from reading C++ file 'report.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../Food-Inspection-System-main/report.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'report.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Report_t {
    QByteArrayData data[21];
    char stringdata0[340];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Report_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Report_t qt_meta_stringdata_Report = {
    {
QT_MOC_LITERAL(0, 0, 6), // "Report"
QT_MOC_LITERAL(1, 7, 10), // "goBackHome"
QT_MOC_LITERAL(2, 18, 0), // ""
QT_MOC_LITERAL(3, 19, 5), // "close"
QT_MOC_LITERAL(4, 25, 4), // "back"
QT_MOC_LITERAL(5, 30, 24), // "fetchSessionsByDateRange"
QT_MOC_LITERAL(6, 55, 6), // "userId"
QT_MOC_LITERAL(7, 62, 9), // "startDate"
QT_MOC_LITERAL(8, 72, 7), // "endDate"
QT_MOC_LITERAL(9, 80, 21), // "on_backButton_clicked"
QT_MOC_LITERAL(10, 102, 19), // "on_btnClose_clicked"
QT_MOC_LITERAL(11, 122, 18), // "on_btnBack_clicked"
QT_MOC_LITERAL(12, 141, 20), // "on_btnExport_clicked"
QT_MOC_LITERAL(13, 162, 14), // "updateDateTime"
QT_MOC_LITERAL(14, 177, 28), // "on_applyFilterButton_clicked"
QT_MOC_LITERAL(15, 206, 28), // "on_resetFilterButton_clicked"
QT_MOC_LITERAL(16, 235, 29), // "handleSessionsByDateRetrieved"
QT_MOC_LITERAL(17, 265, 29), // "QList<QMap<QString,QString> >"
QT_MOC_LITERAL(18, 295, 8), // "sessions"
QT_MOC_LITERAL(19, 304, 19), // "updateSessionsTable"
QT_MOC_LITERAL(20, 324, 15) // "showAllSessions"

    },
    "Report\0goBackHome\0\0close\0back\0"
    "fetchSessionsByDateRange\0userId\0"
    "startDate\0endDate\0on_backButton_clicked\0"
    "on_btnClose_clicked\0on_btnBack_clicked\0"
    "on_btnExport_clicked\0updateDateTime\0"
    "on_applyFilterButton_clicked\0"
    "on_resetFilterButton_clicked\0"
    "handleSessionsByDateRetrieved\0"
    "QList<QMap<QString,QString> >\0sessions\0"
    "updateSessionsTable\0showAllSessions"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Report[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   84,    2, 0x06 /* Public */,
       3,    0,   85,    2, 0x06 /* Public */,
       4,    0,   86,    2, 0x06 /* Public */,
       5,    3,   87,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       9,    0,   94,    2, 0x08 /* Private */,
      10,    0,   95,    2, 0x08 /* Private */,
      11,    0,   96,    2, 0x08 /* Private */,
      12,    0,   97,    2, 0x08 /* Private */,
      13,    0,   98,    2, 0x08 /* Private */,
      14,    0,   99,    2, 0x08 /* Private */,
      15,    0,  100,    2, 0x08 /* Private */,
      16,    1,  101,    2, 0x08 /* Private */,
      19,    0,  104,    2, 0x08 /* Private */,
      20,    0,  105,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::QString,    6,    7,    8,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 17,   18,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void Report::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Report *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->goBackHome(); break;
        case 1: _t->close(); break;
        case 2: _t->back(); break;
        case 3: _t->fetchSessionsByDateRange((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 4: _t->on_backButton_clicked(); break;
        case 5: _t->on_btnClose_clicked(); break;
        case 6: _t->on_btnBack_clicked(); break;
        case 7: _t->on_btnExport_clicked(); break;
        case 8: _t->updateDateTime(); break;
        case 9: _t->on_applyFilterButton_clicked(); break;
        case 10: _t->on_resetFilterButton_clicked(); break;
        case 11: _t->handleSessionsByDateRetrieved((*reinterpret_cast< QList<QMap<QString,QString> >(*)>(_a[1]))); break;
        case 12: _t->updateSessionsTable(); break;
        case 13: _t->showAllSessions(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Report::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Report::goBackHome)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Report::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Report::close)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Report::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Report::back)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Report::*)(int , const QString & , const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Report::fetchSessionsByDateRange)) {
                *result = 3;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Report::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_Report.data,
    qt_meta_data_Report,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Report::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Report::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Report.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int Report::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void Report::goBackHome()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Report::close()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Report::back()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void Report::fetchSessionsByDateRange(int _t1, const QString & _t2, const QString & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
