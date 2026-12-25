#ifndef HOMECONTROLLER_H
#define HOMECONTROLLER_H

#include "../models/model.h"
#include "buttoncontroller.h"
#include <QObject>
#include <QtQml/qqmlregistration.h>

/**
 * @brief The HomeController class
 * Controller for the home screen, aka pit and reverse.
 */
class HomeController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(int speed READ speed WRITE setSpeed NOTIFY speedChanged FINAL)
  Q_PROPERTY(bool status READ status WRITE setStatus NOTIFY statusChanged FINAL)
  Q_PROPERTY(bool direction READ direction WRITE setDirection NOTIFY
                 directionChanged FINAL)
  Q_PROPERTY(float packTemp READ packTemp WRITE setPackTemp NOTIFY
                 packTempChanged FINAL)
  Q_PROPERTY(float motorTemp READ motorTemp WRITE setMotorTemp NOTIFY
                 motorTempChanged FINAL)
  Q_PROPERTY(int stateOfCharge READ stateOfCharge WRITE setStateOfCharge NOTIFY
                 stateOfChargeChanged FINAL)
  Q_PROPERTY(float lowVoltage READ lowVoltage WRITE setLowVoltage NOTIFY
                 lowVoltageChanged FINAL)
  // The motor's draw as a signed share of the BMS's limit on it, -1 to 1
  Q_PROPERTY(float powerShare READ powerShare NOTIFY powerShareChanged FINAL)

public:
  explicit HomeController(Model *model, QObject *parent = nullptr);
  int speed() const;
  bool status() const;
  bool direction() const;
  float packTemp() const;
  float motorTemp() const;
  int stateOfCharge() const;
  float lowVoltage() const;
  float powerShare() const;

signals:
  void speedChanged(int);
  void statusChanged(bool);
  void directionChanged(bool);
  void packTempChanged(float);
  void motorTempChanged(float);
  void stateOfChargeChanged(int);
  void lowVoltageChanged(float);
  void powerShareChanged(float);
  void toggleFaultAlertsRequested();

public slots:
  void setSpeed(int);
  void setStatus(bool);
  void setDirection(bool);
  void setPackTemp(float);
  void setMotorTemp(float);
  void currentDataDidChange();
  void setStateOfCharge(int);
  void setLowVoltage(float);
  void rightButtonPressed() override;

private:
  void setPowerShare(float);

  int m_speed;
  bool m_status;
  bool m_direction;
  float m_packTemp;
  float m_motorTemp;
  int m_stateOfCharge;
  float m_lowVoltage;
  float m_powerShare = 0;
};

#endif // HOMECONTROLLER_H
