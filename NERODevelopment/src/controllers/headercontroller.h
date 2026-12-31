#ifndef HEADERCONTROLLER_H
#define HEADERCONTROLLER_H

#include "../constants/fault_names.h"
#include "../models/telemetry.h"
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
  Q_PROPERTY(QList<Fault> faults READ faults NOTIFY faultsChanged FINAL)
  Q_PROPERTY(int criticalCount READ criticalCount NOTIFY faultsChanged FINAL)
  Q_PROPERTY(int warningCount READ warningCount NOTIFY faultsChanged FINAL)

public:
  explicit HeaderController(Telemetry *telemetry, QObject *parent = nullptr);
  // The active faults, critical first, then newest first
  QList<Fault> faults() const { return m_faults; }
  int criticalCount() const;
  int warningCount() const { return m_faults.size() - criticalCount(); }

signals:
  void faultsChanged();
  // A critical fault went active, for the Faults popup to open at
  void criticalFaultRaised(const QString &topic);

private:
  void onFault(const QString &topic, bool active, bool critical);

  QList<Fault> m_faults;
};

#endif // HEADERCONTROLLER_H
