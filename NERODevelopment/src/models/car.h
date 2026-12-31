#ifndef CAR_H
#define CAR_H

#include "telemetry.h"
#include <QObject>
#include <QtNumeric>
#include <QtQml/qqmlregistration.h>

/**
 * @brief Every reading the pages show, each held once. A reading is NaN until
 * the car first sends it, and again once the VCU that sends it goes quiet, so
 * a page can tell a 0 from no data.
 */
class Car : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  // Whole mph
  Q_PROPERTY(double speed READ speed NOTIFY speedChanged FINAL)
  // Whole °C; the inverter is what pages label Controller
  Q_PROPERTY(double motorTemp READ motorTemp NOTIFY motorTempChanged FINAL)
  Q_PROPERTY(double packTemp READ packTemp NOTIFY packTempChanged FINAL)
  Q_PROPERTY(
      double inverterTemp READ inverterTemp NOTIFY inverterTempChanged FINAL)
  // Volts
  Q_PROPERTY(double lowVoltage READ lowVoltage NOTIFY lowVoltageChanged FINAL)
  // Whole percents
  Q_PROPERTY(
      double stateOfCharge READ stateOfCharge NOTIFY stateOfChargeChanged FINAL)
  Q_PROPERTY(
      double torqueLimit READ torqueLimit NOTIFY torqueLimitChanged FINAL)
  // Amps: the regen current the VCU allows, and the BMS's DCL
  Q_PROPERTY(double regenLimit READ regenLimit NOTIFY regenLimitChanged FINAL)
  Q_PROPERTY(double dischargeLimit READ dischargeLimit NOTIFY
                 dischargeLimitChanged FINAL)
  // The motor's draw as a signed share of the BMS's limit on it, -1 to 1, and
  // not a number until both arrive
  Q_PROPERTY(double powerShare READ powerShare NOTIFY powerShareChanged FINAL)
  // The fastest speed and the most current drawn since Nero started
  Q_PROPERTY(double topSpeed READ topSpeed NOTIFY topSpeedChanged FINAL)
  Q_PROPERTY(double maxDraw READ maxDraw NOTIFY maxDrawChanged FINAL)
  // Where each limited reading stands against the limit Nero picks for it,
  // since the car publishes none. LV warns under its limit, the temperatures
  // over theirs
  Q_PROPERTY(
      Level motorTempLevel READ motorTempLevel NOTIFY levelsChanged FINAL)
  Q_PROPERTY(Level packTempLevel READ packTempLevel NOTIFY levelsChanged FINAL)
  Q_PROPERTY(
      Level inverterTempLevel READ inverterTempLevel NOTIFY levelsChanged FINAL)
  Q_PROPERTY(
      Level lowVoltageLevel READ lowVoltageLevel NOTIFY levelsChanged FINAL)
  Q_PROPERTY(double motorTempLimit MEMBER MOTOR_TEMP_LIMIT CONSTANT FINAL)
  Q_PROPERTY(double packTempLimit MEMBER PACK_TEMP_LIMIT CONSTANT FINAL)
  Q_PROPERTY(double inverterTempLimit MEMBER INVERTER_TEMP_LIMIT CONSTANT FINAL)
  Q_PROPERTY(double lowVoltageLimit MEMBER LOW_VOLTAGE_LIMIT CONSTANT FINAL)
  // States rather than readings: false until the VCU says otherwise
  Q_PROPERTY(bool reverse READ reverse NOTIFY reverseChanged FINAL)
  Q_PROPERTY(bool tractionControl READ tractionControl NOTIFY
                 tractionControlChanged FINAL)

public:
  // Missing while the reading is NaN
  enum Level { Missing, Ok, Warn };
  Q_ENUM(Level)

  static constexpr double MOTOR_TEMP_LIMIT = 90;
  static constexpr double PACK_TEMP_LIMIT = 60;
  static constexpr double INVERTER_TEMP_LIMIT = 70;
  static constexpr double LOW_VOLTAGE_LIMIT = 21.5;

  explicit Car(Telemetry *telemetry, QObject *parent = nullptr);

  double speed() const { return m_speed; }
  double motorTemp() const { return m_motorTemp; }
  double packTemp() const { return m_packTemp; }
  double inverterTemp() const { return m_inverterTemp; }
  double lowVoltage() const { return m_lowVoltage; }
  double stateOfCharge() const { return m_stateOfCharge; }
  double torqueLimit() const { return m_torqueLimit; }
  double regenLimit() const { return m_regenLimit; }
  double dischargeLimit() const { return m_dischargeLimit; }
  double powerShare() const { return m_powerShare; }
  double topSpeed() const { return m_topSpeed; }
  double maxDraw() const { return m_maxDraw; }
  Level motorTempLevel() const { return m_motorTempLevel; }
  Level packTempLevel() const { return m_packTempLevel; }
  Level inverterTempLevel() const { return m_inverterTempLevel; }
  Level lowVoltageLevel() const { return m_lowVoltageLevel; }
  bool reverse() const { return m_reverse; }
  bool tractionControl() const { return m_tractionControl; }

  // A reading as a page shows it, with its unit, or "– –" until it's heard
  Q_INVOKABLE static QString text(double reading, const QString &unit = {},
                                  int decimals = 0);

public slots:
  // Forgets what only the VCU sends, for when it goes quiet
  void forgetVcu();

signals:
  void speedChanged();
  void motorTempChanged();
  void packTempChanged();
  void inverterTempChanged();
  void lowVoltageChanged();
  void stateOfChargeChanged();
  void torqueLimitChanged();
  void regenLimitChanged();
  void dischargeLimitChanged();
  void powerShareChanged();
  void topSpeedChanged();
  void maxDrawChanged();
  void levelsChanged();
  void reverseChanged();
  void tractionControlChanged();

private:
  void set(double &reading, double value, void (Car::*changed)());
  void derive();

  double m_speed = qQNaN();
  double m_motorTemp = qQNaN();
  double m_packTemp = qQNaN();
  double m_inverterTemp = qQNaN();
  double m_lowVoltage = qQNaN();
  double m_stateOfCharge = qQNaN();
  double m_torqueLimit = qQNaN();
  double m_regenLimit = qQNaN();
  double m_dischargeLimit = qQNaN();
  // The BMS's CCL and the inverter's DC current, which only power share and
  // max draw read
  double m_chargeLimit = qQNaN();
  double m_current = qQNaN();
  double m_powerShare = qQNaN();
  double m_topSpeed = qQNaN();
  double m_maxDraw = qQNaN();
  Level m_motorTempLevel = Missing;
  Level m_packTempLevel = Missing;
  Level m_inverterTempLevel = Missing;
  Level m_lowVoltageLevel = Missing;
  bool m_reverse = false;
  bool m_tractionControl = false;
};

#endif // CAR_H
