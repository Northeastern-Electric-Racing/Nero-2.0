#ifndef SPEEDCONTROLLER_H
#define SPEEDCONTROLLER_H

#include "../models/model.h"
#include "buttoncontroller.h"
#include <QObject>
#include <QtQml/qqmlregistration.h>

class SpeedController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(bool tractionControl READ tractionControl WRITE setTractionControl
                 NOTIFY tractionControlChanged)
  Q_PROPERTY(
      float packTemp READ packTemp WRITE setPackTemp NOTIFY packTempChanged)
  Q_PROPERTY(
      float motorTemp READ motorTemp WRITE setMotorTemp NOTIFY motorTempChanged)
  Q_PROPERTY(float chargeState READ chargeState WRITE setChargeState NOTIFY
                 chargeStateChanged)
  Q_PROPERTY(int currentSpeed READ currentSpeed WRITE setCurrentSpeed NOTIFY
                 currentSpeedChanged)
  Q_PROPERTY(float regen READ regen WRITE setRegen NOTIFY regenChanged)
  Q_PROPERTY(
      int maxSpeed READ maxSpeed WRITE setMaxSpeed NOTIFY maxSpeedChanged)
  Q_PROPERTY(float current READ current WRITE setCurrent NOTIFY currentChanged)
  Q_PROPERTY(float maxCurrent READ maxCurrent WRITE setMaxCurrent NOTIFY
                 maxCurrentChanged)
  Q_PROPERTY(float currentDischarge READ currentDischarge WRITE
                 setCurrentDischarge NOTIFY currentDischargeChanged)
  Q_PROPERTY(float maxCurrentDischarge READ maxCurrentDischarge WRITE
                 setMaxCurrentDischarge NOTIFY maxCurrentDischargeChanged)
  Q_PROPERTY(
      float regenPercentage READ regenPercentage NOTIFY regenPercentageChanged)
  Q_PROPERTY(float maxRegenCapacity READ maxRegenCapacity WRITE
                 setMaxRegenCapacity NOTIFY maxRegenCapacityChanged)
  Q_PROPERTY(int powerDrawPercent READ powerDrawPercent WRITE
                 setPowerDrawPercent NOTIFY powerDrawPercentChanged)
  Q_PROPERTY(int maxDCCurrentTarget READ maxDCCurrentTarget WRITE
                 setMaxDCCurrentTarget NOTIFY maxDCCurrentTargetChanged)
  // The motor's draw as a signed share of the BMS's limit on it, -1 to 1
  Q_PROPERTY(float powerShare READ powerShare NOTIFY powerShareChanged FINAL)
  Q_PROPERTY(
      float inverterTemp READ inverterTemp NOTIFY inverterTempChanged FINAL)
  // The VCU's torque limit as a whole percent
  Q_PROPERTY(int torqueLimit READ torqueLimit NOTIFY torqueLimitChanged FINAL)

public:
  explicit SpeedController(Model *model, QObject *parent = nullptr);

  bool tractionControl() const;
  float packTemp() const;
  float motorTemp() const;
  float chargeState() const;
  int currentSpeed() const;
  int maxSpeed() const;
  float current() const;
  float maxCurrent() const;
  float currentDischarge() const;
  float maxCurrentDischarge() const;
  float regen() const;
  float regenPercentage() const;
  float maxRegenCapacity() const;
  int powerDrawPercent() const;
  int maxDCCurrentTarget() const;
  float powerShare() const;
  float inverterTemp() const;
  int torqueLimit() const;

signals:
  void tractionControlChanged(bool);
  void packTempChanged(float);
  void motorTempChanged(float);
  void chargeStateChanged(float);
  void currentSpeedChanged(int);
  void maxSpeedChanged(int);
  void currentChanged(float);
  void maxCurrentChanged(float);
  void currentDischargeChanged(float);
  void maxCurrentDischargeChanged(float);
  void regenChanged(float);
  void regenPercentageChanged(float);
  void maxRegenCapacityChanged(float);
  void powerDrawPercentChanged(int);
  void maxDCCurrentTargetChanged(int);
  void powerShareChanged(float);
  void inverterTempChanged(float);
  void torqueLimitChanged(int);
  void toggleFaultAlertsRequested();

public slots:
  void setTractionControl(bool);
  void setPackTemp(float);
  void setMotorTemp(float);
  void setChargeState(float);
  void setCurrentSpeed(int);
  void setMaxSpeed(int);
  void setCurrent(float);
  void setMaxCurrent(float);
  void setCurrentDischarge(float);
  void setMaxCurrentDischarge(float);
  void setRegen(float);
  void setMaxRegenCapacity(float);
  void setPowerDrawPercent(int);
  void setMaxDCCurrentTarget(int);

  void rightButtonPressed() override;

  void update();

private:
  void setPowerShare(float);
  void setInverterTemp(float);
  void setTorqueLimit(int);

  bool m_tractionControl = false;
  float m_packTemp = 0;
  float m_motorTemp = 0;
  float m_chargeState = 0;
  int m_currentSpeed = 0;
  int m_maxSpeed = 0;
  float m_current = 0;
  float m_maxCurrent = 0;
  float m_currentDischarge = 0;
  float m_maxCurrentDischarge = 0;
  float m_regen = 0;
  float m_maxRegenCapacity = 0;
  int m_powerDrawPercent = 0;
  int m_maxDCCurrentTarget = 0;
  float m_powerShare = 0;
  float m_inverterTemp = 0;
  int m_torqueLimit = 0;
};

#endif // SPEEDCONTROLLER_H
