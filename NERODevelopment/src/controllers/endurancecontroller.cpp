#include "endurancecontroller.h"
#include <cmath>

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

int EnduranceController::currentRegenStrength() const {
  return m_currentRegenStrength;
}
void EnduranceController::setCurrentRegenStrength(int strength) {
  if (strength != m_currentRegenStrength) {
    m_currentRegenStrength = strength;
    emit currentRegenStrengthChanged(strength);
    emit currentRegenPercentageChanged(currentRegenPercentage());
  }
}

float EnduranceController::currentRegenPercentage() const {
  std::optional<float> dcCurrent = m_model->getDCCurrent();
  if (dcCurrent && *dcCurrent < 0 && std::abs(m_maxRegenCapacity) > 0) {
    float percent =
        std::abs(*dcCurrent) / std::abs(m_maxRegenCapacity) * 100.0f;
    if (percent > 100.0f)
      percent = 100.0f;
    return percent;
  }
  return 0.0f;
}

float EnduranceController::maxRegenCapacity() const {
  return m_maxRegenCapacity;
}
void EnduranceController::setMaxRegenCapacity(float capacity) {
  if (capacity != m_maxRegenCapacity) {
    m_maxRegenCapacity = capacity;
    emit maxRegenCapacityChanged(capacity);
    emit currentRegenPercentageChanged(currentRegenPercentage());
  }
}

int EnduranceController::stateOfCharge() const { return m_stateOfCharge; }
void EnduranceController::setStateOfCharge(int charge) {
  if (charge != m_stateOfCharge) {
    m_stateOfCharge = charge;
    emit stateOfChargeChanged(charge);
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

int EnduranceController::powerDrawPercent() const { return m_powerDrawPercent; }
void EnduranceController::setPowerDrawPercent(int percent) {
  if (percent != m_powerDrawPercent) {
    m_powerDrawPercent = percent;
    emit powerDrawPercentChanged(percent);
  }
}

int EnduranceController::maxDCCurrentTarget() const {
  return m_maxDCCurrentTarget;
}
void EnduranceController::setMaxDCCurrentTarget(int target) {
  if (target != m_maxDCCurrentTarget) {
    m_maxDCCurrentTarget = target;
    emit maxDCCurrentTargetChanged(target);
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
  std::optional<float> regen = m_model->getRegenPower();
  std::optional<float> soc = m_model->getStateOfCharge();
  std::optional<float> motorTemp = m_model->getMotorTemp();
  std::optional<float> packTemp = m_model->getPackTemp();
  std::optional<float> speed = m_model->getMph();
  std::optional<float> dcCurrent = m_model->getDCCurrent();
  std::optional<float> maxDCTarget = m_model->getMaxDCCurrentTarget();
  std::optional<float> maxRegen = m_model->getMaxRegenCapacity();

  if (torque) {
    setTorqueLimit(*torque);
  }
  if (regen) {
    setCurrentRegenStrength(*regen);
  }
  if (soc) {
    setStateOfCharge(*soc);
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
  if (maxDCTarget) {
    setMaxDCCurrentTarget(static_cast<int>(std::round(std::abs(*maxDCTarget))));
  }
  if (maxRegen) {
    setMaxRegenCapacity(*maxRegen);
  }
  if (dcCurrent && maxDCTarget && std::abs(*maxDCTarget) > 0) {
    int percent = static_cast<int>(
        std::round(std::abs(*dcCurrent) / std::abs(*maxDCTarget) * 100.0f));
    if (percent > 100)
      percent = 100;
    if (percent < 0)
      percent = 0;
    setPowerDrawPercent(percent);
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
