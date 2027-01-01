#include "endurancecontroller.h"

EnduranceController::EnduranceController(Model *model, QObject *parent)
    : ButtonController{model, parent}, m_updateTimer(new QTimer(this)),
      m_timerRunning(false) {
  connect(m_model, &Model::onCurrentDataChange, this,
          &EnduranceController::currentDataDidChange);
  connect(m_updateTimer, &QTimer::timeout, this,
          &EnduranceController::updateCurrentTime);
  // Each tenth, the finest digit the page shows. Precise, since a coarse tick
  // can land just before the tenth it's for and hold the digit back a whole
  // tenth
  m_updateTimer->setTimerType(Qt::PreciseTimer);
  m_updateTimer->setInterval(100);
}

int EnduranceController::torqueLimit() const { return m_torqueLimit; }
void EnduranceController::setTorqueLimit(int percent) {
  if (percent != m_torqueLimit) {
    m_torqueLimit = percent;
    emit torqueLimitChanged(percent);
  }
}

int EnduranceController::motorTemp() const { return m_motorTemp; }
void EnduranceController::setMotorTemp(int temp) {
  if (temp != m_motorTemp) {
    m_motorTemp = temp;
    emit motorTempChanged(temp);
  }
}

int EnduranceController::packTemp() const { return m_packTemp; }
void EnduranceController::setPackTemp(int temp) {
  if (temp != m_packTemp) {
    m_packTemp = temp;
    emit packTempChanged(temp);
  }
}

int EnduranceController::speed() const { return m_speed; }
void EnduranceController::setSpeed(int speed) {
  if (speed != m_speed) {
    m_speed = speed;
    emit speedChanged(speed);
  }
}

float EnduranceController::powerShare() const { return m_powerShare; }
void EnduranceController::setPowerShare(float share) {
  if (share != m_powerShare) {
    m_powerShare = share;
    emit powerShareChanged(share);
  }
}

float EnduranceController::inverterTemp() const { return m_inverterTemp; }
void EnduranceController::setInverterTemp(float temp) {
  if (temp != m_inverterTemp) {
    m_inverterTemp = temp;
    emit inverterTempChanged(temp);
  }
}

float EnduranceController::lowVoltage() const { return m_lowVoltage; }
void EnduranceController::setLowVoltage(float voltage) {
  if (voltage != m_lowVoltage) {
    m_lowVoltage = voltage;
    emit lowVoltageChanged(voltage);
  }
}

void EnduranceController::currentDataDidChange() {
  std::optional<float> torque = m_model->getTorquePower();
  std::optional<float> motorTemp = m_model->getMotorTemp();
  std::optional<float> packTemp = m_model->getPackTemp();
  std::optional<float> speed = m_model->getMph();

  if (torque) {
    setTorqueLimit(*torque);
  }
  if (motorTemp) {
    setMotorTemp(*motorTemp);
  }
  if (packTemp) {
    setPackTemp(*packTemp);
  }
  if (speed) {
    setSpeed(*speed);
  }
  setPowerShare(m_model->getPowerShare());

  std::optional<float> inverterTemp = m_model->getInverterTemp();
  if (inverterTemp) {
    setInverterTemp(*inverterTemp);
  }
  std::optional<float> lowVoltage = m_model->getLowVoltage();
  if (lowVoltage) {
    setLowVoltage(*lowVoltage);
  }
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

void EnduranceController::rightButtonPressed() {
  emit toggleFaultAlertsRequested();
}

void EnduranceController::updateCurrentTime() {
  if (m_timerRunning) {
    setCurrentTime(static_cast<int>(m_timer.elapsed()));
  }
}
