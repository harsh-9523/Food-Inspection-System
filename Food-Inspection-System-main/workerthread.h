#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include <QThread>
#include <QObject>

class WorkerThread : public QObject
{
    Q_OBJECT

public:
    explicit WorkerThread(QObject *parent = nullptr);
    ~WorkerThread();

    void startWorker();
    void stopWorker();

protected:
    QThread *m_thread;
};

#endif // WORKERTHREAD_H
