#include "speedcontroller.h"

SpeedController::SpeedController(Model *model, QObject *parent)
    : ButtonController{model, parent} {
  connect(m_model, &Model::onCurrentDataChange, this, &SpeedController::update);
}

bool SpeedController::tractionControl() const { return m_tractionControl; }
void SpeedController::setTractionControl(bool tractionStatus) {
  if (tractionStatus != m_tractionControl) {
    m_tractionControl = tractionStatus;
    emit tractionControlChanged(tractionStatus);
  }
}

float SpeedController::regen() const { return m_regen; }
void SpeedController::setRegen(float regen) {
  if (regen != m_regen) {
    m_regen = regen;
    emit regenChanged(regen);
  }
}

float SpeedController::packTemp() const { return m_packTemp; }
void SpeedController::setPackTemp(float packTemp) {
  if (packTemp != m_packTemp) {
    m_packTemp = packTemp;
    emit packTempChanged(packTemp);
  }
}
float SpeedController::motorTemp() const { return m_motorTemp; }
void SpeedController::setMotorTemp(float motorTemp) {
  if (motorTemp != m_motorTemp) {
    m_motorTemp = motorTemp;
    emit motorTempChanged(motorTemp);
  }
}
int SpeedController::currentSpeed() const { return m_currentSpeed; }
void SpeedController::setCurrentSpeed(int currentSpeed) {
  if (currentSpeed != m_currentSpeed) {
    m_currentSpeed = currentSpeed;
    emit currentSpeedChanged(currentSpeed);
  }
}
int SpeedController::maxSpeed() const { return m_maxSpeed; }
void SpeedController::setMaxSpeed(int maxSpeed) {
  if (maxSpeed != m_maxSpeed) {
    m_maxSpeed = maxSpeed;
    emit maxSpeedChanged(maxSpeed);
  }
}
float SpeedController::maxCurrent() const { return m_maxCurrent; }
void SpeedController::setMaxCurrent(float maxCurrent) {
  if (maxCurrent != m_maxCurrent) {
    m_maxCurrent = maxCurrent;
    emit maxCurrentChanged(maxCurrent);
  }
}
float SpeedController::currentDischarge() const { return m_currentDischarge; }
void SpeedController::setCurrentDischarge(float currentDischarge) {
  if (currentDischarge != m_currentDischarge) {
    m_currentDischarge = currentDischarge;
    emit currentDischargeChanged(currentDischarge);
  }
}

float SpeedController::powerShare() const { return m_powerShare; }
void SpeedController::setPowerShare(float share) {
  if (share != m_powerShare) {
    m_powerShare = share;
    emit powerShareChanged(share);
  }
}

float SpeedController::inverterTemp() const { return m_inverterTemp; }
void SpeedController::setInverterTemp(float temp) {
  if (temp != m_inverterTemp) {
    m_inverterTemp = temp;
    emit inverterTempChanged(temp);
  }
}

int SpeedController::torqueLimit() const { return m_torqueLimit; }
void SpeedController::setTorqueLimit(int percent) {
  if (percent != m_torqueLimit) {
    m_torqueLimit = percent;
    emit torqueLimitChanged(percent);
  }
}

void SpeedController::rightButtonPressed() {
  emit toggleFaultAlertsRequested();
}

void SpeedController::update() {
  // Skip values that haven't arrived yet, since reading one aborts Debug builds
  std::optional<float> tractionControl = m_model->getTractionControl();
  std::optional<float> packTemp = m_model->getPackTemp();
  std::optional<float> motorTemp = m_model->getMotorTemp();
  std::optional<float> speed = m_model->getMph();
  std::optional<float> dischargeLimit = m_model->getDcl();
  std::optional<float> regen = m_model->getRegenPower();

  if (tractionControl) {
    setTractionControl(*tractionControl);
  }
  if (packTemp) {
    setPackTemp(*packTemp);
  }
  if (motorTemp) {
    setMotorTemp(*motorTemp);
  }
  if (speed) {
    setCurrentSpeed(*speed);
  }
  setMaxSpeed(m_model->getMaxSpeed());
  setMaxCurrent(m_model->getMaxDraw());
  if (dischargeLimit) {
    setCurrentDischarge(*dischargeLimit);
  }
  if (regen) {
    setRegen(*regen);
  }

  setPowerShare(m_model->getPowerShare());

  std::optional<float> inverterTemp = m_model->getInverterTemp();
  if (inverterTemp) {
    setInverterTemp(*inverterTemp);
  }
  std::optional<float> torqueLimit = m_model->getTorquePower();
  if (torqueLimit) {
    setTorqueLimit(*torqueLimit);
  }
}
