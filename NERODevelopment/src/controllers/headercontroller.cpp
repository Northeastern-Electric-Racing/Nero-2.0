#include "headercontroller.h"
#include <QDateTime>
#include <algorithm>

HeaderController::HeaderController(Telemetry *telemetry, QObject *parent)
    : QObject{parent} {
  // The fault families of the BMS and the VCU; the BMS's
  // BMS/Faults/Critically_Faulted, a summary rather than a fault, is in none
  for (const QString &board : {"BMS", "VCU"}) {
    for (const bool critical : {true, false}) {
      telemetry->on(
          board + (critical ? "/Faults/Critical/#" : "/Faults/Non-Critical/#"),
          [this, critical](const QString &topic, float value) {
            onFault(topic, value == 1, critical);
          });
    }
  }
}

int HeaderController::criticalCount() const {
  return static_cast<int>(
      std::count_if(m_faults.cbegin(), m_faults.cend(),
                    [](const Fault &fault) { return fault.critical; }));
}

// Updates the active faults as each fault topic arrives, rather than
// rescanning every topic on every message
void HeaderController::onFault(const QString &topic, bool active,
                               bool critical) {
  const QList<Fault>::const_iterator known = std::find_if(
      m_faults.cbegin(), m_faults.cend(),
      [&topic](const Fault &fault) { return fault.topic == topic; });
  if (active == (known != m_faults.cend()))
    return;
  if (!active) {
    m_faults.erase(known);
    emit faultsChanged();
    return;
  }
  // Newest first within its severity, critical ahead of warnings
  m_faults.insert(critical ? 0 : criticalCount(),
                  {topic, critical,
                   static_cast<double>(QDateTime::currentMSecsSinceEpoch())});
  emit faultsChanged();
  if (critical)
    emit criticalFaultRaised(topic);
}
