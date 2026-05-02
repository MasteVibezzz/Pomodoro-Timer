#include "pomodoro.h"
#include <QApplication>

PomodoroTimer::PomodoroTimer(QWidget *parent)
    : QWidget(parent),
      isRunning(false),
      isWorkSession(true),
      workDurationSeconds(25 * 60),
      remainingSeconds(25 * 60)
{
    // Setup UI elements
    timeDisplay = new QLCDNumber(this);
    timeDisplay->setDigitCount(5);
    timeDisplay->setSegmentStyle(QLCDNumber::Flat);
    
    statusLabel = new QLabel("Focus Session", this);
    statusLabel->setAlignment(Qt::AlignCenter);

    durationLabel = new QLabel("Set Work Duration:", this);
    durationLabel->setObjectName("durationLabel");

    workDurationSpinBox = new QSpinBox(this);
    workDurationSpinBox->setRange(1, 120);
    workDurationSpinBox->setValue(25);
    workDurationSpinBox->setSuffix(" min");

    applyDurationButton = new QPushButton("Apply", this);

    startPauseButton = new QPushButton("Start", this);
    resetButton = new QPushButton("Reset", this);

    // Layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(statusLabel);
    
    // Timer display gets more space
    mainLayout->addWidget(timeDisplay, 1);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(startPauseButton);
    buttonLayout->addWidget(resetButton);

    QHBoxLayout *settingsLayout = new QHBoxLayout();
    settingsLayout->addWidget(durationLabel);
    settingsLayout->addWidget(workDurationSpinBox);
    settingsLayout->addWidget(applyDurationButton);

    mainLayout->addLayout(settingsLayout);
    mainLayout->addLayout(buttonLayout);

    // Timer setup
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &PomodoroTimer::updateTimer);
    
    connect(startPauseButton, &QPushButton::clicked, this, &PomodoroTimer::handleStartPause);
    connect(resetButton, &QPushButton::clicked, this, &PomodoroTimer::handleReset);
    connect(applyDurationButton, &QPushButton::clicked, this, &PomodoroTimer::applyNewDuration);

    // Setup visual themes (Nord Theme)
    setStyleSheet(
        "QWidget { "
        "  background-color: #2E3440; " // nord0
        "  color: #D8DEE9; "            // nord4
        "  font-family: 'Helvetica Neue', Helvetica, Arial, sans-serif; "
        "} "
        "QLCDNumber { "
        "  color: #88C0D0; "            // nord8
        "  border: 2px solid #4C566A; " // nord3
        "  border-radius: 10px; "
        "  background-color: #3B4252; " // nord1
        "} "
        "QLabel { "
        "  font-size: 24px; "
        "  font-weight: bold; "
        "} "
        "QLabel#durationLabel { "
        "  font-size: 16px; "
        "  font-weight: normal; "
        "} "
        "QSpinBox { "
        "  background-color: #3B4252; "
        "  color: #D8DEE9; "
        "  border: 1px solid #4C566A; "
        "  border-radius: 4px; "
        "  padding: 4px; "
        "  font-size: 16px; "
        "} "
        "QPushButton { "
        "  background-color: #4C566A; " // nord3
        "  color: #ECEFF4; "            // nord6
        "  border: none; "
        "  border-radius: 6px; "
        "  padding: 10px 20px; "
        "  font-size: 16px; "
        "  font-weight: bold; "
        "} "
        "QPushButton:hover { "
        "  background-color: #434C5E; " // nord2
        "} "
        "QPushButton:pressed { "
        "  background-color: #3B4252; " // nord1
        "} "
        "QPushButton#startButton { "
        "  background-color: #A3BE8C; " // nord14 (Green)
        "  color: #2E3440; "
        "} "
        "QPushButton#startButton:hover { "
        "  background-color: #8FBCBB; " // nord7
        "} "
        "QPushButton#stopButton { "
        "  background-color: #BF616A; " // nord11 (Red)
        "} "
    );

    startPauseButton->setObjectName("startButton");
    resetButton->setObjectName("resetButton");

    updateDisplay();
    resize(400, 300);
}

PomodoroTimer::~PomodoroTimer() {}

void PomodoroTimer::handleStartPause()
{
    if (isRunning) {
        timer->stop();
        startPauseButton->setText("Resume");
        startPauseButton->setObjectName("startButton");
        startPauseButton->style()->unpolish(startPauseButton);
        startPauseButton->style()->polish(startPauseButton);
    } else {
        timer->start(1000); // 1 tick per second
        startPauseButton->setText("Pause");
        startPauseButton->setObjectName("stopButton");
        startPauseButton->style()->unpolish(startPauseButton);
        startPauseButton->style()->polish(startPauseButton);
    }
    isRunning = !isRunning;
}

void PomodoroTimer::handleReset()
{
    timer->stop();
    isRunning = false;
    isWorkSession = true;
    remainingSeconds = workDurationSeconds;
    
    startPauseButton->setText("Start");
    startPauseButton->setObjectName("startButton");
    startPauseButton->style()->unpolish(startPauseButton);
    startPauseButton->style()->polish(startPauseButton);
    
    statusLabel->setText("Focus Session");
    updateDisplay();
}

void PomodoroTimer::updateTimer()
{
    if (remainingSeconds > 0) {
        remainingSeconds--;
        updateDisplay();
    } else {
        setTimerState(!isWorkSession);
    }
}

void PomodoroTimer::setTimerState(bool isWork)
{
    isWorkSession = isWork;
    if (isWorkSession) {
        remainingSeconds = workDurationSeconds;
        statusLabel->setText("Focus Session");
        QApplication::alert(this);
    } else {
        remainingSeconds = BREAK_SECONDS;
        statusLabel->setText("Break Time!");
        QApplication::alert(this);
    }
    updateDisplay();
}

void PomodoroTimer::updateDisplay()
{
    int minutes = remainingSeconds / 60;
    int seconds = remainingSeconds % 60;
    QString timeString = QString("%1:%2")
                             .arg(minutes, 2, 10, QChar('0'))
                             .arg(seconds, 2, 10, QChar('0'));
    timeDisplay->display(timeString);
}

void PomodoroTimer::applyNewDuration()
{
    if (!isRunning) {
        workDurationSeconds = workDurationSpinBox->value() * 60;
        if (isWorkSession) {
            remainingSeconds = workDurationSeconds;
            updateDisplay();
        }
    }
}
