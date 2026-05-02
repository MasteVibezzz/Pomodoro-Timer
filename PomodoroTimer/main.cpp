#include "pomodoro.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  PomodoroTimer timer;
  timer.setWindowTitle("Pomodoro Timer");
  timer.show();

  return app.exec();
}
