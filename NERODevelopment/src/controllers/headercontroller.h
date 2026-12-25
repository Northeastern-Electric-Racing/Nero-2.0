#ifndef HEADERCONTROLLER_H
#define HEADERCONTROLLER_H

#include "../models/model.h"
#include <QObject>
#include <QtQml/qqmlregistration.h>

/**
 * @brief The HeaderController class
 * Controller for the views.
 */
class HeaderController : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(QList<QString> criticalFaults READ criticalFaults WRITE
                 setCriticalFaults NOTIFY criticalFaultsChanged FINAL)
  Q_PROPERTY(QList<QString> nonCriticalFaults READ nonCriticalFaults WRITE
                 setNonCriticalFaults NOTIFY nonCriticalFaultsChanged FINAL)
  Q_PROPERTY(bool faultAlertsEnabled READ faultAlertsEnabled NOTIFY
                 faultAlertsEnabledChanged FINAL)
  Q_PROPERTY(
      int stateOfCharge READ stateOfCharge NOTIFY stateOfChargeChanged FINAL)
  Q_PROPERTY(bool stateOfChargeKnown READ stateOfChargeKnown NOTIFY
                 stateOfChargeChanged FINAL)

public:
  explicit HeaderController(Model *model, QObject *parent = nullptr);
  QList<QString> criticalFaults() const;
  QList<QString> nonCriticalFaults() const;
  bool faultAlertsEnabled() const;
  // Whole percent, 0 until the BMS first sends it
  int stateOfCharge() const {
    return static_cast<int>(m_stateOfCharge.value_or(0));
  }
  bool stateOfChargeKnown() const { return m_stateOfCharge.has_value(); }

signals:
  void criticalFaultsChanged(QList<QString>);
  void nonCriticalFaultsChanged(QList<QString>);
  void faultAlertsEnabledChanged(bool);
  void stateOfChargeChanged();

public slots:
  void setCriticalFaults(QList<QString>);
  void setNonCriticalFaults(QList<QString>);
  void currentDataDidChange();
  void toggleFaultAlerts();

private:
  Model *m_model;
  QList<QString> m_criticalFaults;
  QList<QString> m_nonCriticalFaults;
  bool m_faultAlertsEnabled = true;
  std::optional<float> m_stateOfCharge;
};

#endif // HEADERCONTROLLER_H
