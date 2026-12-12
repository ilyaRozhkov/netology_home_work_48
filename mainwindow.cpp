#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_stopwatch = new Stopwatch(this);

    connect(ui->startStopButton, &QPushButton::clicked,
            this, &MainWindow::onStartStopClicked);
    connect(ui->clearButton,     &QPushButton::clicked,
            this, &MainWindow::onClearClicked);
    connect(ui->lapButton,       &QPushButton::clicked,
            this, &MainWindow::onLapClicked);

    connect(m_stopwatch, &Stopwatch::timeUpdated, this, &MainWindow::updateTime);
    connect(m_stopwatch, &Stopwatch::lapRecorded, this, &MainWindow::addLap);
    connect(m_stopwatch, &Stopwatch::started,     this, &MainWindow::onStarted);
    connect(m_stopwatch, &Stopwatch::stopped,     this, &MainWindow::onStopped);
    connect(m_stopwatch, &Stopwatch::resetDone,   this, &MainWindow::onResetDone);

    ui->lapButton->setEnabled(false);
    updateTime(0);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::onStartStopClicked()
{
    if (m_stopwatch->isRunning())
        m_stopwatch->stop();
    else
        m_stopwatch->start();
}

void MainWindow::onClearClicked()
{
    m_stopwatch->reset();
    ui->lapsBrowser->clear();
}

void MainWindow::onLapClicked()
{
    m_stopwatch->lap();
}

void MainWindow::updateTime(qint64 ms)
{
    qint64 totalSec = ms / 1000;
    qint64 minutes  = totalSec / 60;
    qint64 seconds  = totalSec % 60;
    qint64 tenths   = (ms % 1000) / 100;

    ui->TimeLabel->setText(QString("%1:%2.%3")
                               .arg(minutes, 2, 10, QChar('0'))
                               .arg(seconds, 2, 10, QChar('0'))
                               .arg(tenths));
}

void MainWindow::addLap(int number, qint64 ms)
{
    double sec = ms / 1000.0;
    ui->lapsBrowser->append(QString("Круг %1, время: %2 сек")
                                .arg(number)
                                .arg(sec, 0, 'f', 2));
}

void MainWindow::onStarted()
{
    ui->startStopButton->setText("Стоп");
    ui->lapButton->setEnabled(true);
}

void MainWindow::onStopped()
{
    ui->startStopButton->setText("Старт");
    ui->lapButton->setEnabled(false);
}

void MainWindow::onResetDone()
{
    ui->startStopButton->setText("Старт");
    ui->lapButton->setEnabled(false);
    ui->lapsBrowser->clear();
}