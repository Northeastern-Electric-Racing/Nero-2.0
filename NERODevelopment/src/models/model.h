#ifndef MODEL_H
#define MODEL_H

#include "../utils/server_data.h"
#include "telemetry.h"
#include <QMap>
#include <QObject>

/**
 * @brief The Model class
 * Abstract Class For The mock model and raspberry pi model
 * Unimplementable
 */
class Model : public QObject {
  Q_OBJECT

public:
  explicit Model(Telemetry *telemetry);
  virtual ~Model() {}

  virtual std::optional<float> getMph() = 0;
  virtual std::optional<float> getStatus() = 0;
  virtual std::optional<float> getDir() = 0;
  virtual std::optional<float> getPackTemp() = 0;
  virtual std::optional<float> getMotorTemp() = 0;
  virtual std::optional<float> getMaxRegenCapacity() = 0;
  virtual std::optional<float> getStateOfCharge() = 0;
  virtual std::optional<float> getCurrent() = 0;
  virtual std::optional<float> getDCCurrent() = 0;
  virtual std::optional<float> getMaxDCCurrentTarget() = 0;
  virtual std::optional<float> getTractionControl() = 0;
  virtual std::optional<float> getInverterTemp() = 0;
  virtual std::optional<float> getTorquePower() = 0;
  virtual std::optional<float> getRegenPower() = 0;
  virtual std::optional<float> getDcl() = 0;
  virtual std::optional<float> getLowVoltage() = 0;

  // Sends a value out through Telemetry
  void sendMessage(const QString &topic, float value);

  int getMaxSpeed();
  float getMaxDraw();
  float getPowerShare();

  std::optional<float> getById(QString id, int valueIndex = 0);

signals:
  void onCurrentDataChange();
  void topicReceived(const QString &topic, float value);

private slots:
  void updateStoredValues();

protected:
  Telemetry *m_telemetry;
  QMap<QString, DataInfo> currentData;
  int m_maxSpeed = 0;
  float m_maxDraw = 0;
};

#define ModelInterfaceId "com.ner.model"
Q_DECLARE_INTERFACE(Model, ModelInterfaceId);

#endif // MODEL_H
