#include "stopwatch.h"

Stopwatch::Stopwatch(QObject *parent) : QObject(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(100);

    connect(m_timer, &QTimer::timeout, this, [this]() {
        emit timeUpdated(currentTime());
    });
}

bool Stopwatch::isRunning() const { return m_timer->isActive(); }

qint64 Stopwatch::currentTime() const
{
    if (m_timer->isActive())
        return m_accumulated + m_elapsed.elapsed();
    return m_accumulated;
}

void Stopwatch::start()
{
    if (m_timer->isActive()) return;
    m_elapsed.start();
    m_timer->start();
    emit started();
}

void Stopwatch::stop()
{
    if (!m_timer->isActive()) return;
    m_accumulated += m_elapsed.elapsed();
    m_timer->stop();
    emit timeUpdated(m_accumulated);
    emit stopped();
}

void Stopwatch::reset()
{
    m_timer->stop();
    m_accumulated = 0;
    m_lastLapTime = 0;
    m_lapCount    = 0;
    emit timeUpdated(0);
    emit resetDone();
}

void Stopwatch::lap()
{
    if (!m_timer->isActive()) return;

    qint64 total  = currentTime();
    qint64 lapMs  = total - m_lastLapTime;
    m_lastLapTime = total;
    ++m_lapCount;

    emit lapRecorded(m_lapCount, lapMs);
}