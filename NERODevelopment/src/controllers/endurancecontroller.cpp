#include "endurancecontroller.h"
#include <QDebug>

EnduranceController::EnduranceController(Model *model, QObject *parent)
    : ButtonController{model, parent}, m_updateTimer(new QTimer(this)),
      m_timerRunning(false) {
  connect(m_updateTimer, &QTimer::timeout, this,
          &EnduranceController::updateCurrentTime);
  // Each tenth, the finest digit the page shows. Precise, since a coarse tick
  // can land just before the tenth it's for and hold the digit back a whole
  // tenth
  m_updateTimer->setTimerType(Qt::PreciseTimer);
  m_updateTimer->setInterval(100);
}

int EnduranceController::currentTime() const { return m_currentTime; }
void EnduranceController::setCurrentTime(int currentTime) {
  if (currentTime != m_currentTime) {
    m_currentTime = currentTime;
    emit currentTimeChanged(currentTime);
  }
}
int EnduranceController::fastestTime() const { return m_fastestTime; }
void EnduranceController::setFastestTime(int fastTime) {
  if (fastTime != m_fastestTime) {
    m_fastestTime = fastTime;
    emit fastestTimeChanged(fastTime);
  }
}
int EnduranceController::lastTime() const { return m_lastTime; }
void EnduranceController::setLastTime(int lastTime) {
  if (lastTime != m_lastTime) {
    m_lastTime = lastTime;
    emit lastTimeChanged(lastTime);
  }
}

void EnduranceController::enterButtonPressed() {
  if (m_timerRunning) {
    int runTime = static_cast<int>(m_timer.elapsed());
    m_timerRunning = false;
    m_updateTimer->stop();

    qDebug() << "Timer stopped. Run time:" << runTime
             << " Last time:" << m_lastTime
             << " Fastest time:" << m_fastestTime;

    setLastTime(runTime);
    // The new lap reads 0 at once, rather than the finished lap until the next
    // tick a tenth later
    setCurrentTime(0);

    if (runTime < fastestTime() || fastestTime() == 0) {
      setFastestTime(runTime);
      qDebug() << "Fastest time overridden:" << runTime;
    }

    m_timerRunning = true;
    m_timer.start();
    m_updateTimer->start();
    qDebug() << "Timer started for new lap.";
  } else {
    m_timerRunning = true;
    m_timer.start();
    m_updateTimer->start();
    qDebug() << "Timer started.";
  }
}

void EnduranceController::updateCurrentTime() {
  if (m_timerRunning) {
    setCurrentTime(static_cast<int>(m_timer.elapsed()));
  }
}
