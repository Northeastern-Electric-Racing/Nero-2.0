#ifndef HEADERCONTROLLER_H
#define HEADERCONTROLLER_H

#include "../constants/fault_names.h"
#include "../models/model.h"
#include <QObject>
#include <QtQml/qqmlregistration.h>

// One active fault, as the Faults popup lists it
struct Fault {
  Q_GADGET
  QML_VALUE_TYPE(fault)
  Q_PROPERTY(QString topic MEMBER topic FINAL)
  Q_PROPERTY(bool critical MEMBER critical FINAL)
  // When Nero saw it go active, in ms since the epoch like QML's Date.now()
  Q_PROPERTY(double since MEMBER since FINAL)
  Q_PROPERTY(QString name READ name FINAL)
  Q_PROPERTY(QString board READ board FINAL)

public:
  QString topic;
  bool critical = false;
  double since = 0;

  QString name() const { return faultName(topic); }
  // The board that raised it, the topic's first segment
  QString board() const { return topic.section('/', 0, 0); }
};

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
  Q_PROPERTY(QList<Fault> faults READ faults NOTIFY faultsChanged FINAL)
  Q_PROPERTY(int criticalCount READ criticalCount NOTIFY faultsChanged FINAL)
  Q_PROPERTY(int warningCount READ warningCount NOTIFY faultsChanged FINAL)
  Q_PROPERTY(
      int stateOfCharge READ stateOfCharge NOTIFY stateOfChargeChanged FINAL)
  Q_PROPERTY(bool stateOfChargeKnown READ stateOfChargeKnown NOTIFY
                 stateOfChargeChanged FINAL)

public:
  explicit HeaderController(Model *model, QObject *parent = nullptr);
  QList<QString> criticalFaults() const;
  QList<QString> nonCriticalFaults() const;
  bool faultAlertsEnabled() const;
  // The active faults, critical first, then newest first
  QList<Fault> faults() const { return m_faults; }
  int criticalCount() const;
  int warningCount() const { return m_faults.size() - criticalCount(); }
  // Whole percent, 0 until the BMS first sends it
  int stateOfCharge() const {
    return static_cast<int>(m_stateOfCharge.value_or(0));
  }
  bool stateOfChargeKnown() const { return m_stateOfCharge.has_value(); }

signals:
  void criticalFaultsChanged(QList<QString>);
  void nonCriticalFaultsChanged(QList<QString>);
  void faultAlertsEnabledChanged(bool);
  void faultsChanged();
  // A critical fault went active, for the Faults popup to open at
  void criticalFaultRaised(const QString &topic);
  void stateOfChargeChanged();

public slots:
  void setCriticalFaults(QList<QString>);
  void setNonCriticalFaults(QList<QString>);
  void currentDataDidChange();
  void toggleFaultAlerts();

private:
  void onTopic(const QString &topic, float value);

  Model *m_model;
  QList<Fault> m_faults;
  QList<QString> m_criticalFaults;
  QList<QString> m_nonCriticalFaults;
  bool m_faultAlertsEnabled = true;
  std::optional<float> m_stateOfCharge;
};

#endif // HEADERCONTROLLER_H
