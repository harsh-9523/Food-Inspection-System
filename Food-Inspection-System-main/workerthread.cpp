#include "workerthread.h"

WorkerThread::WorkerThread(QObject *parent)
    : QObject(parent), m_thread(nullptr)
{
}

WorkerThread::~WorkerThread()
{
    stopWorker();
}

void WorkerThread::startWorker()
{
    if (!m_thread) {
        m_thread = new QThread;
        moveToThread(m_thread);
        connect(m_thread, &QThread::finished, this, &QObject::deleteLater);
        m_thread->start();
    }
}

void WorkerThread::stopWorker()
{
    if (m_thread) {
        m_thread->quit();
        m_thread->wait();
        m_thread = nullptr;
    }
}
