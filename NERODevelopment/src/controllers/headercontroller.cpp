#include "headercontroller.h"

HeaderController::HeaderController(Model *model, QObject *parent)
    : QObject{parent} {
  this->m_model = model;
  connect(m_model, &Model::onCurrentDataChange, this,
          &HeaderController::currentDataDidChange);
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
