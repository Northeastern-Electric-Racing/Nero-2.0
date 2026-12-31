#ifndef OFFVIEWCONTROLLER_H
#define OFFVIEWCONTROLLER_H

#include "../models/model.h"
#include "../utils/attributestatus.h"
#include "../utils/descriptioninfo.h"
#include "buttoncontroller.h"
#include <QHash>
#include <QMap>
#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

class OffViewController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(QVariantMap attributeStatus READ attributeStatus NOTIFY
                 attributeStatusChanged)
  Q_PROPERTY(int selectedFlowIndex READ selectedFlowIndex WRITE
                 setSelectedFlowIndex NOTIFY selectedFlowIndexChanged FINAL)
  Q_PROPERTY(bool didSelect READ didSelect WRITE setDidSelect NOTIFY
                 didSelectChanged FINAL)
  Q_PROPERTY(QString selectedName READ selectedName WRITE setSelectedName NOTIFY
                 selectedNameChanged FINAL);
  Q_PROPERTY(
      QString selectedDescription READ selectedDescription WRITE
          setSelectedDescription NOTIFY selectedDescriptionChanged FINAL);
  Q_PROPERTY(QString selectedUrl READ selectedUrl WRITE setSelectedUrl NOTIFY
                 selectedUrlChanged FINAL);

public:
  explicit OffViewController(Model *model, Telemetry *telemetry,
                             QObject *parent = nullptr);

  QVariantMap attributeStatus() const;
  int selectedFlowIndex() const;
  bool didSelect() const;
  QString selectedName() const;
  QString selectedDescription() const;
  QString selectedUrl() const;

signals:
  void attributeStatusChanged(const QVariantMap &attributeStatus);
  void didSelectChanged();
  void selectedFlowIndexChanged();
  void selectedNameChanged();
  void selectedDescriptionChanged();
  void selectedUrlChanged();

public slots:
  void setAttributeStatus(const QString &name, int status);
  void setSelectedFlowIndex(int);
  void setDidSelect(bool);
  void setSelectedName(QString);
  void setSelectedDescription(QString);
  void setSelectedUrl(QString);

  void update();
  void enterButtonPressed() override;
  void downButtonPressed() override;
  void leftButtonPressed() override;
  void rightButtonPressed() override;
  void upButtonPressed() override;

private:
  // The latest value of each topic the shutdown flow reads
  QHash<QString, float> m_heard;
  QVariantMap m_attributeStatus;
  int m_selectedFlowIndex = 0;
  bool m_didSelect = 0;
  QString m_selectedName;
  QString m_selectedDescription;
  QString m_selectedUrl;

  QVector<DescriptionInfo> *m_descriptionInfo = new QVector<DescriptionInfo>{
      DescriptionInfo("GLVMS",
                      "The master switch that allows for 24 volt to power low "
                      "voltage system.",
                      "qrc:/qt/qml/content/images/glv.jpg"),
      DescriptionInfo("Side BRBs",
                      "Emergency shutdown switches to fully and immediately "
                      "power down low voltage and tractive.",
                      "qrc:/qt/qml/content/images/sidebrb.jpg"),
      DescriptionInfo("BMS",
                      "The battery management system to monitor state and "
                      "faults of accumulator.",
                      "qrc:/qt/qml/content/images/imd.jpg"),
      DescriptionInfo(
          "IMD", "Monitors isolation between the high and low voltage systems.",
          "qrc:/qt/qml/content/images/imd.jpg"),
      DescriptionInfo(
          "CAN", "Monitors the status of intercomputer communication system.",
          "qrc:/qt/qml/content/images/imd.jpg"),
      DescriptionInfo("BSPD",
                      "Brake System Plausibility Device which detects "
                      "inconsistencies in the brake sensor.",
                      "qrc:/qt/qml/content/images/bspd.jpg"),
      DescriptionInfo("BOTS",
                      "Brake over travel switch which detects if we have lost "
                      "pressure in the brakes.",
                      "qrc:/qt/qml/content/images/bots.jpg"),
      DescriptionInfo("INERTIA", "Measures if there is a crash.",
                      "qrc:/qt/qml/content/images/inertia.jpg"),
      DescriptionInfo("Pit BRB", "Driver tractive shutdown button.",
                      "qrc:/qt/qml/content/images/cockpitBrb.jpg"),
      DescriptionInfo("INTERLOCKS",
                      "Detects if all high voltage connections are made.",
                      "qrc:/qt/qml/content/images/interlocks.jpg"),
      DescriptionInfo("TSMS", "Toggles tractive system.",
                      "qrc:/qt/qml/content/images/tsms.jpg"),
  };
};

#endif // OFFVIEWCONTROLLER_H
