#ifndef ENDURANCECONTROLLER_H
#define ENDURANCECONTROLLER_H

#include "buttoncontroller.h"
#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

/**
 * @brief The EnduranceController class
 * Controller for the endurance view
 */
class EnduranceController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  // The VCU's torque limit as a whole percent
  Q_PROPERTY(int torqueLimit READ torqueLimit NOTIFY torqueLimitChanged FINAL)
  Q_PROPERTY(int motorTemp READ motorTemp WRITE setMotorTemp NOTIFY
                 motorTempChanged FINAL)
  Q_PROPERTY(
      int packTemp READ packTemp WRITE setPackTemp NOTIFY packTempChanged FINAL)
  Q_PROPERTY(int speed READ speed WRITE setSpeed NOTIFY speedChanged FINAL)
  Q_PROPERTY(int currentTime READ currentTime WRITE setCurrentTime NOTIFY
                 currentTimeChanged)
  Q_PROPERTY(int fastestTime READ fastestTime WRITE setFastestTime NOTIFY
                 fastestTimeChanged)
  Q_PROPERTY(
      int lastTime READ lastTime WRITE setLastTime NOTIFY lastTimeChanged)
  // The motor's draw as a signed share of the BMS's limit on it, -1 to 1
  Q_PROPERTY(float powerShare READ powerShare NOTIFY powerShareChanged FINAL)
  Q_PROPERTY(
      float inverterTemp READ inverterTemp NOTIFY inverterTempChanged FINAL)
  Q_PROPERTY(float lowVoltage READ lowVoltage NOTIFY lowVoltageChanged FINAL)

public:
  explicit EnduranceController(Model *model, QObject *parent = nullptr);
  int torqueLimit() const;
  int motorTemp() const;
  int packTemp() const;
  int speed() const;
  int currentTime() const;
  int fastestTime() const;
  int lastTime() const;
  float powerShare() const;
  float inverterTemp() const;
  float lowVoltage() const;

signals:
  void torqueLimitChanged(int);
  void motorTempChanged(int);
  void packTempChanged(int);
  void speedChanged(int);
  void currentTimeChanged(int);
  void fastestTimeChanged(int);
  void lastTimeChanged(int);
  void powerShareChanged(float);
  void inverterTempChanged(float);
  void lowVoltageChanged(float);
  void toggleFaultAlertsRequested();

public slots:
  void setMotorTemp(int);
  void setPackTemp(int);
  void setSpeed(int);
  void currentDataDidChange();
  void setCurrentTime(int);
  void setFastestTime(int);
  void setLastTime(int);

  void enterButtonPressed() override;
  void rightButtonPressed() override;
  void updateCurrentTime();

private:
  void setTorqueLimit(int);
  void setPowerShare(float);
  void setInverterTemp(float);
  void setLowVoltage(float);

  int m_torqueLimit = 0;
  int m_motorTemp = 0; // Celsius
  int m_packTemp = 0;  // Celsius
  int m_speed = 0;     // speed in mph
  int m_currentTime = 0;
  int m_fastestTime = 0;
  int m_lastTime = 0;
  float m_powerShare = 0;
  float m_inverterTemp = 0;
  float m_lowVoltage = 0;
  bool m_timerRunning = false;
  QElapsedTimer m_timer;
  QTimer *m_updateTimer;
};

#endif // ENDURANCECONTROLLER_H
