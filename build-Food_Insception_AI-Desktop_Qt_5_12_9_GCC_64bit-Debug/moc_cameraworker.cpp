/****************************************************************************
** Meta object code from reading C++ file 'cameraworker.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../Food-Inspection-System-main/cameraworker.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'cameraworker.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CameraWorker_t {
    QByteArrayData data[24];
    char stringdata0[291];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CameraWorker_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CameraWorker_t qt_meta_stringdata_CameraWorker = {
    {
QT_MOC_LITERAL(0, 0, 12), // "CameraWorker"
QT_MOC_LITERAL(1, 13, 13), // "frameCaptured"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 5), // "frame"
QT_MOC_LITERAL(4, 34, 15), // "detectionResult"
QT_MOC_LITERAL(5, 50, 8), // "AIResult"
QT_MOC_LITERAL(6, 59, 6), // "result"
QT_MOC_LITERAL(7, 66, 17), // "cameraInitialized"
QT_MOC_LITERAL(8, 84, 7), // "success"
QT_MOC_LITERAL(9, 92, 19), // "detectorInitialized"
QT_MOC_LITERAL(10, 112, 11), // "cameraError"
QT_MOC_LITERAL(11, 124, 5), // "error"
QT_MOC_LITERAL(12, 130, 16), // "initializeCamera"
QT_MOC_LITERAL(13, 147, 18), // "initializeDetector"
QT_MOC_LITERAL(14, 166, 7), // "cfgPath"
QT_MOC_LITERAL(15, 174, 11), // "weightsPath"
QT_MOC_LITERAL(16, 186, 9), // "namesPath"
QT_MOC_LITERAL(17, 196, 16), // "initializeResnet"
QT_MOC_LITERAL(18, 213, 9), // "modelPath"
QT_MOC_LITERAL(19, 223, 12), // "captureFrame"
QT_MOC_LITERAL(20, 236, 13), // "releaseCamera"
QT_MOC_LITERAL(21, 250, 15), // "releaseDetector"
QT_MOC_LITERAL(22, 266, 12), // "startCapture"
QT_MOC_LITERAL(23, 279, 11) // "stopCapture"

    },
    "CameraWorker\0frameCaptured\0\0frame\0"
    "detectionResult\0AIResult\0result\0"
    "cameraInitialized\0success\0detectorInitialized\0"
    "cameraError\0error\0initializeCamera\0"
    "initializeDetector\0cfgPath\0weightsPath\0"
    "namesPath\0initializeResnet\0modelPath\0"
    "captureFrame\0releaseCamera\0releaseDetector\0"
    "startCapture\0stopCapture"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CameraWorker[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   79,    2, 0x06 /* Public */,
       4,    2,   82,    2, 0x06 /* Public */,
       7,    1,   87,    2, 0x06 /* Public */,
       9,    1,   90,    2, 0x06 /* Public */,
      10,    1,   93,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      12,    0,   96,    2, 0x0a /* Public */,
      13,    3,   97,    2, 0x0a /* Public */,
      17,    1,  104,    2, 0x0a /* Public */,
      19,    0,  107,    2, 0x0a /* Public */,
      20,    0,  108,    2, 0x0a /* Public */,
      21,    0,  109,    2, 0x0a /* Public */,
      22,    0,  110,    2, 0x0a /* Public */,
      23,    0,  111,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QImage,    3,
    QMetaType::Void, QMetaType::QImage, 0x80000000 | 5,    3,    6,
    QMetaType::Void, QMetaType::Bool,    8,
    QMetaType::Void, QMetaType::Bool,    8,
    QMetaType::Void, QMetaType::QString,   11,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString,   14,   15,   16,
    QMetaType::Void, QMetaType::QString,   18,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CameraWorker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CameraWorker *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->frameCaptured((*reinterpret_cast< const QImage(*)>(_a[1]))); break;
        case 1: _t->detectionResult((*reinterpret_cast< const QImage(*)>(_a[1])),(*reinterpret_cast< const AIResult(*)>(_a[2]))); break;
        case 2: _t->cameraInitialized((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->detectorInitialized((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->cameraError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->initializeCamera(); break;
        case 6: _t->initializeDetector((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 7: _t->initializeResnet((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: _t->captureFrame(); break;
        case 9: _t->releaseCamera(); break;
        case 10: _t->releaseDetector(); break;
        case 11: _t->startCapture(); break;
        case 12: _t->stopCapture(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< AIResult >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CameraWorker::*)(const QImage & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CameraWorker::frameCaptured)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CameraWorker::*)(const QImage & , const AIResult & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CameraWorker::detectionResult)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CameraWorker::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CameraWorker::cameraInitialized)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CameraWorker::*)(bool );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CameraWorker::detectorInitialized)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CameraWorker::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CameraWorker::cameraError)) {
                *result = 4;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CameraWorker::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_CameraWorker.data,
    qt_meta_data_CameraWorker,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CameraWorker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CameraWorker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CameraWorker.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int CameraWorker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void CameraWorker::frameCaptured(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void CameraWorker::detectionResult(const QImage & _t1, const AIResult & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void CameraWorker::cameraInitialized(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void CameraWorker::detectorInitialized(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void CameraWorker::cameraError(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
