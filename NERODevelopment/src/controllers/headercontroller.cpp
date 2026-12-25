#include "headercontroller.h"
#include "../utils/data_type_names.h"
#include <QDateTime>
#include <QRegularExpression>
#include <algorithm>

HeaderController::HeaderController(Model *model, QObject *parent)
    : QObject{parent} {
  this->m_model = model;
  connect(m_model, &Model::onCurrentDataChange, this,
          &HeaderController::currentDataDidChange);
  connect(m_model, &Model::topicReceived, this, &HeaderController::onTopic);
}

int HeaderController::criticalCount() const {
  return static_cast<int>(
      std::count_if(m_faults.cbegin(), m_faults.cend(),
                    [](const Fault &fault) { return fault.critical; }));
}

// Updates the active faults as each fault topic arrives, rather than
// rescanning every topic on every message
void HeaderController::onTopic(const QString &topic, float value) {
  static const QRegularExpression faultTopic(FAULTTOPICPATTERN);
  const QRegularExpressionMatch match = faultTopic.match(topic);
  if (!match.hasMatch())
    return;
  const QList<Fault>::const_iterator known = std::find_if(
      m_faults.cbegin(), m_faults.cend(),
      [&topic](const Fault &fault) { return fault.topic == topic; });
  const bool active = value == 1;
  if (active == (known != m_faults.cend()))
    return;
  if (!active) {
    m_faults.erase(known);
    emit faultsChanged();
    return;
  }
  // Newest first within its severity, critical ahead of warnings
  const bool critical = match.capturedView(2) == u"Critical";
  m_faults.insert(critical ? 0 : criticalCount(),
                  {topic, critical,
                   static_cast<double>(QDateTime::currentMSecsSinceEpoch())});
  emit faultsChanged();
  if (critical)
    emit criticalFaultRaised(topic);
}

QList<QString> HeaderController::criticalFaults() const {
  return m_criticalFaults;
}
void HeaderController::setCriticalFaults(QList<QString> criticalFaults) {
  if (m_criticalFaults.length() != criticalFaults.length()) {
    m_criticalFaults = criticalFaults;
    emit criticalFaultsChanged(criticalFaults);
  }
}

QList<QString> HeaderController::nonCriticalFaults() const {
  return m_nonCriticalFaults;
}
void HeaderController::setNonCriticalFaults(QList<QString> nonCriticalFaults) {
  if (m_nonCriticalFaults.length() != nonCriticalFaults.length()) {
    m_nonCriticalFaults = nonCriticalFaults;
    emit nonCriticalFaultsChanged(nonCriticalFaults);
  }
}

void HeaderController::currentDataDidChange() {
  setCriticalFaults(m_model->getCriticalFaults());
  setNonCriticalFaults(m_model->getNonCriticalFaults());
  // Keep the last value heard, so a message on another topic doesn't blank it
  const std::optional<float> stateOfCharge = m_model->getStateOfCharge();
  if (stateOfCharge && stateOfCharge != m_stateOfCharge) {
    m_stateOfCharge = stateOfCharge;
    emit stateOfChargeChanged();
  }
}

bool HeaderController::faultAlertsEnabled() const {
  return m_faultAlertsEnabled;
}

void HeaderController::toggleFaultAlerts() {
  m_faultAlertsEnabled = !m_faultAlertsEnabled;
  emit faultAlertsEnabledChanged(m_faultAlertsEnabled);
}
