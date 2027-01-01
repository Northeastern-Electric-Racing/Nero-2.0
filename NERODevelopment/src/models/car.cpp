#include "car.h"
#include "../utils/data_type_names.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

namespace {
double asSent(float value) { return value; }
double whole(float value) { return std::round(value); }
// The car sends a ratio, and pages show a whole percent
double wholePercent(float value) { return std::round(value * 100); }

// How far back inside its limit a reading must come before its warning clears,
// so one at its limit doesn't flicker: degrees, and volts
constexpr double TEMP_BAND = 3;
constexpr double LOW_VOLTAGE_BAND = 0.5;

// Where a reading stands, given where it stood; a negative band warns under
// the limit
Car::Level levelOf(Car::Level was, double reading, double limit, double band) {
  if (std::isnan(reading))
    return Car::Missing;
  const double past = band < 0 ? limit - reading : reading - limit;
  return past > 0 || (was == Car::Warn && past > -std::abs(band)) ? Car::Warn
                                                                  : Car::Ok;
}
} // namespace

Car::Car(Telemetry *telemetry, QObject *parent) : QObject{parent} {
  // Routes a topic to its reading, converted to what pages show
  const auto hear =
      [this, telemetry](const QString &topic, double Car::*reading,
                        void (Car::*changed)(), double (*convert)(float)) {
        telemetry->on(topic, [=, this](const QString &, float value) {
          set(this->*reading, convert(value), changed);
          derive();
        });
      };
  hear(MPH, &Car::m_speed, &Car::speedChanged, whole);
  hear(MOTORTEMP, &Car::m_motorTemp, &Car::motorTempChanged, whole);
  hear(PACKTEMP, &Car::m_packTemp, &Car::packTempChanged, whole);
  hear(INVERTERTEMP, &Car::m_inverterTemp, &Car::inverterTempChanged, whole);
  hear(LVVOLTAGE, &Car::m_lowVoltage, &Car::lowVoltageChanged, asSent);
  hear(STATEOFCHARGE, &Car::m_stateOfCharge, &Car::stateOfChargeChanged,
       wholePercent);
  hear(TORQUEPOWER, &Car::m_torqueLimit, &Car::torqueLimitChanged,
       wholePercent);
  hear(REGENPOWER, &Car::m_regenLimit, &Car::regenLimitChanged, asSent);
  hear(DCL, &Car::m_dischargeLimit, &Car::dischargeLimitChanged, asSent);
  // Neither is shown, so a change is announced by what derive works out
  hear(CCL, &Car::m_chargeLimit, nullptr, whole);
  hear(CURRENT, &Car::m_current, nullptr, asSent);

  // 0 on not_in_reverse is reverse
  telemetry->on(DIRECTION, [this](const QString &, float value) {
    if (std::exchange(m_reverse, value != 1) != m_reverse)
      emit reverseChanged();
  });
  telemetry->on(TRACTIONCONTROL, [this](const QString &, float value) {
    if (std::exchange(m_tractionControl, value != 0) != m_tractionControl)
      emit tractionControlChanged();
  });
}

// Stores a reading and announces it if it changed; NaN to NaN is no change
void Car::set(double &reading, double value, void (Car::*changed)()) {
  if (reading == value || (std::isnan(reading) && std::isnan(value)))
    return;
  reading = value;
  if (changed)
    emit(this->*changed)();
}

// Works out what no topic carries, after any reading arrives
void Car::derive() {
  // max and fmax pass a NaN over, so each maximum starts at the first value
  // heard, and neither goes under 0: regen's negative current isn't drawn
  set(m_topSpeed, std::fmax(m_topSpeed, std::max(m_speed, 0.0)),
      &Car::topSpeedChanged);
  set(m_maxDraw, std::fmax(m_maxDraw, std::max(m_current, 0.0)),
      &Car::maxDrawChanged);
  // DC current as a share of DCL, or negatively of CCL while regenerating: all
  // of it past a limit of 0, and not a number until both are heard
  const double limit = m_current < 0 ? m_chargeLimit : m_dischargeLimit;
  double share = qQNaN();
  if (!std::isnan(m_current) && !std::isnan(limit))
    share = m_current == 0 ? 0
            : limit == 0   ? std::copysign(1.0, m_current)
                           : std::clamp(m_current / std::abs(limit), -1.0, 1.0);
  set(m_powerShare, share, &Car::powerShareChanged);

  // Where each limited reading stands now, announced together when any moves
  const std::array<Level, 4> levels{
      levelOf(m_motorTempLevel, m_motorTemp, MOTOR_TEMP_LIMIT, TEMP_BAND),
      levelOf(m_packTempLevel, m_packTemp, PACK_TEMP_LIMIT, TEMP_BAND),
      levelOf(m_inverterTempLevel, m_inverterTemp, INVERTER_TEMP_LIMIT,
              TEMP_BAND),
      levelOf(m_lowVoltageLevel, m_lowVoltage, LOW_VOLTAGE_LIMIT,
              -LOW_VOLTAGE_BAND)};
  if (levels != std::array{m_motorTempLevel, m_packTempLevel,
                           m_inverterTempLevel, m_lowVoltageLevel}) {
    m_motorTempLevel = levels[0];
    m_packTempLevel = levels[1];
    m_inverterTempLevel = levels[2];
    m_lowVoltageLevel = levels[3];
    emit levelsChanged();
  }
}

// A quiet VCU's last values aren't live, so its readings go back to not heard
// and its states to off. The maxima stay, being the run's
void Car::forgetVcu() {
  set(m_speed, qQNaN(), &Car::speedChanged);
  set(m_lowVoltage, qQNaN(), &Car::lowVoltageChanged);
  set(m_torqueLimit, qQNaN(), &Car::torqueLimitChanged);
  set(m_regenLimit, qQNaN(), &Car::regenLimitChanged);
  if (std::exchange(m_reverse, false))
    emit reverseChanged();
  if (std::exchange(m_tractionControl, false))
    emit tractionControlChanged();
  derive();
}

QString Car::text(double reading, const QString &unit, int decimals) {
  if (std::isnan(reading))
    return QStringLiteral("– –");
  // A small negative reading rounds to "-0"; adding 0 to that -0 drops the sign
  const QString number = QString::number(reading, 'f', decimals);
  return QString::number(number.toDouble() + 0.0, 'f', decimals) + unit;
}
