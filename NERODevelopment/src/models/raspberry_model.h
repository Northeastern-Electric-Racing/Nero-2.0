#ifndef RASPBERRY_MODEL_H
#define RASPBERRY_MODEL_H

#include "model.h"
#include <serverdata.qpb.h>

class MqttClient;
/**
 * @brief The RaspberryModel class
 * The Production Model that is used when running on the car
 */
class RaspberryModel : public Model {
  Q_OBJECT
  Q_INTERFACES(Model)

public:
  RaspberryModel();
  ~RaspberryModel();

  // Implementations of virtual functions from the Model class
  void connectToMQTT() override;
  std::optional<float> getMph() override;
  std::optional<float> getStatus() override;
  std::optional<float> getDir() override;
  std::optional<float> getPackTemp() override;
  std::optional<float> getMotorTemp() override;
  std::optional<float> getMaxRegenCapacity() override;
  std::optional<float> getStateOfCharge() override;
  std::optional<float> getCurrent() override;
  std::optional<float> getDCCurrent() override;
  std::optional<float> getMaxDCCurrentTarget() override;
  std::optional<float> getTractionControl() override;
  std::optional<float> getInverterTemp() override;
  std::optional<float> getTorquePower() override;
  std::optional<float> getRegenPower() override;
  std::optional<float> getDcl() override;
  std::optional<float> getLowVoltage() override;

  void sendMessage(const QString topic, const float value) override;

public slots:
  void receiveServerData(const serverdata::v2::ServerData, const QString topic);

private:
  MqttClient *m_client;
};
#endif
