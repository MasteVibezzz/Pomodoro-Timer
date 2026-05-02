#ifndef POMODORO_H
#define POMODORO_H

#include <QWidget>
#include <QLCDNumber>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QStyle>
#include <QSpinBox>

class PomodoroTimer : public QWidget {
    Q_OBJECT

public:
    explicit PomodoroTimer(QWidget *parent = nullptr);
    ~PomodoroTimer();

private slots:
    void handleStartPause();
    void handleReset();
    void updateTimer();
    void applyNewDuration();

private:
    void updateDisplay();
    void setTimerState(bool isWork);

    QLCDNumber *timeDisplay;
    QPushButton *startPauseButton;
    QPushButton *resetButton;
    QLabel *statusLabel;
    
    QLabel *durationLabel;
    QSpinBox *workDurationSpinBox;
    QPushButton *applyDurationButton;

    int workDurationSeconds;
    static constexpr int BREAK_SECONDS = 5 * 60;

    QTimer *timer;
    int remainingSeconds;
    bool isRunning;
    bool isWorkSession;
};

#endif // POMODORO_H
