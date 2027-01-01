#ifndef VCU_STATE_LABELS_H
#define VCU_STATE_LABELS_H

#include <QList>
#include <QString>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <optional>

#define CAR_STATE_ABSENT_LABEL "No VCU"
#define CAR_STATE_INVALID_LABEL "Invalid"

enum class FunctionalState : int {
  Ready = 0,
  Pit = 1,
  Reverse = 2,
  Performance = 3,
  Efficiency = 4,
  Faulted = 5,
};

// Numbered as the VCU firmware numbers them (Cerberus-2.0 u_statemachine.h,
// state_transition_error_t)
enum class StateRejectionError : int {
  ReverseDisabled = 1 << 0,
  DriveFromFault = 1 << 1,
  EnterDriveShutdownOpen = 1 << 2,
  EnterDriveBrakesNotEngaged = 1 << 3,
  EnterGamesShutdownClosed = 1 << 4,
  EnterGamesWhileMoving = 1 << 5,
  ChangeStateAccelPressed = 1 << 6,
};

struct CarStateLabel {
  int value;
  const char *label;
};

// Named as the home menu names the pages, so Efficiency reads Endurance
inline constexpr std::array<CarStateLabel, 6> FUNCTIONAL_STATE_LABELS = {
    {{static_cast<int>(FunctionalState::Ready), "Ready"},
     {static_cast<int>(FunctionalState::Pit), "Pit"},
     {static_cast<int>(FunctionalState::Reverse), "Reverse"},
     {static_cast<int>(FunctionalState::Performance), "Performance"},
     {static_cast<int>(FunctionalState::Efficiency), "Endurance"},
     {static_cast<int>(FunctionalState::Faulted), "Faulted"}}};

struct RejectionAction {
  StateRejectionError reason;
  const char *action;
  // False for a refusal the driver can't lift by retrying
  bool retry;
};

// What the driver does about each refusal, in the order to do it
inline constexpr std::array<RejectionAction, 7> STATE_REJECTION_ACTIONS = {{
    {StateRejectionError::ChangeStateAccelPressed, "Release the accelerator",
     true},
    {StateRejectionError::EnterGamesWhileMoving, "Stop the car", true},
    {StateRejectionError::DriveFromFault, "Clear the fault", true},
    {StateRejectionError::EnterDriveShutdownOpen, "Close the shutdown circuit",
     true},
    {StateRejectionError::EnterGamesShutdownClosed, "Open the shutdown circuit",
     true},
    {StateRejectionError::EnterDriveBrakesNotEngaged, "Hold the brake", true},
    {StateRejectionError::ReverseDisabled, "Reverse is disabled", false},
}};

inline std::optional<int> carStateWireValue(std::optional<float> raw) {
  if (!raw.has_value() || !std::isfinite(*raw))
    return std::nullopt;
  return static_cast<int>(std::clamp(*raw, -1000.0f, 1000.0f));
}

template <std::size_t N>
inline std::optional<QString>
carStateLookup(const std::array<CarStateLabel, N> &table,
               std::optional<int> wire) {
  if (!wire.has_value())
    return std::nullopt;
  for (const CarStateLabel &entry : table) {
    if (entry.value == *wire)
      return QString::fromUtf8(entry.label);
  }
  return std::nullopt;
}

inline QString functionalStateText(std::optional<int> wire) {
  if (!wire.has_value())
    return QStringLiteral(CAR_STATE_ABSENT_LABEL);
  return carStateLookup(FUNCTIONAL_STATE_LABELS, wire)
      .value_or(QStringLiteral(CAR_STATE_INVALID_LABEL));
}

// One line of what to do, like "Release the accelerator, then hold the brake
// and press ENTER"; a refusal retrying can't lift is said on its own instead,
// and bits newer than this table are skipped while a known one has a step
inline QString stateRejectionAdvice(std::optional<int> wire) {
  if (!wire.has_value() || *wire == 0)
    return {};
  QList<QString> steps;
  for (const RejectionAction &entry : STATE_REJECTION_ACTIONS) {
    if (!(*wire & static_cast<int>(entry.reason)))
      continue;
    if (!entry.retry)
      return QString::fromUtf8(entry.action);
    QString step = QString::fromUtf8(entry.action);
    // Steps after the first continue the sentence, so they start lowercase
    if (!steps.isEmpty())
      step[0] = step[0].toLower();
    steps.append(step);
  }
  if (steps.isEmpty())
    return QStringLiteral("The VCU gave an unknown reason");
  const QString last = steps.size() == 1 ? QStringLiteral(", then press ENTER")
                                         : QStringLiteral(" and press ENTER");
  return steps.join(QStringLiteral(", then ")) + last;
}

inline bool stateRejectionIsActive(std::optional<int> wire) {
  return wire.has_value() && *wire != 0;
}

#endif // VCU_STATE_LABELS_H
