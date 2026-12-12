#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>

class Stopwatch : public QObject
{
    Q_OBJECT
public:
    explicit Stopwatch(QObject *parent = nullptr);

    bool isRunning() const;
    qint64 currentTime() const;

public slots:
    void start();
    void stop();
    void reset();
    void lap();

signals:
    void timeUpdated(qint64 ms);
    void lapRecorded(int lapNumber, qint64 ms);
    void started();
    void stopped();
    void resetDone();

private:
    QTimer        *m_timer;
    QElapsedTimer  m_elapsed;
    qint64         m_accumulated = 0;
    qint64         m_lastLapTime = 0;
    int            m_lapCount    = 0;
};

#endif // STOPWATCH_H