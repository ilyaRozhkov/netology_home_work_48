#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "stopwatch.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartStopClicked();
    void onClearClicked();
    void onLapClicked();

    void updateTime(qint64 ms);
    void addLap(int number, qint64 ms);
    void onStarted();
    void onStopped();
    void onResetDone();

private:
    Ui::MainWindow *ui;
    Stopwatch      *m_stopwatch;
};

#endif // MAINWINDOW_H