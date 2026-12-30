#include "raspberry_model.h"
#include "../utils/data_type_names.h"
#include <QDebug>
#ifndef __EMSCRIPTEN__
#include "mqtt_client.h"
#endif
#include <cmath>
#include <cstdlib>

RaspberryModel::RaspberryModel() {}

RaspberryModel::~RaspberryModel() {}

// The WASM build's connectToMQTT and sendMessage are in utils/wasm_bridge.cpp
#ifndef __EMSCRIPTEN__
void RaspberryModel::connectToMQTT() {
  // Determine MQTT broker hostname based on environment
  // Priority: 1. MQTT_HOST env var, 2. Default localhost for development
  QString mqttHost =
      getenv("HOST") ? QString(getenv("HOST")) : QString("localhost");

  qInfo() << "RaspberryModel connecting to MQTT broker:" << mqttHost;

  QList<QString> client_1_topics = {
      MPH,
      STATUS,
      PACKTEMP,
      MOTORTEMP,
      STATEOFCHARGE,
      CURRENT,
      MAXCELLTEMP,
      MAXCELLTEMPCHIP,
      MAXCELLTEMPCELL,
      MAXCELLVOLTAGE,
      MAXCELLVOLTAGECHIP,
      MAXCELLVOLTAGECELL,
      MINCELLTEMP,
      MINCELLTEMPCHIP,
      MINCELLTEMPCELL,
      MINCELLVOLTAGE,
      MINCELLVOLTAGECHIP,
      MINCELLVOLTAGECELL,
      AVECELLTEMP,
      AVECELLVOLTAGE,
      TRACTIONCONTROL,
      INVERTERTEMP,
      BMSSTATE,
      BMSFAULT,
      VCUFAULT,
      DCL,
      CCL,
      REGENPOWER,
      TORQUEPOWER,
      GFORCE,
      SEGMENTTEMP1,
      SEGMENTTEMP2,
      SEGMENTTEMP3,
      SEGMENTTEMP4,
      MOTORPOWER,
      FANPOWER,
      EFUSE_SHUTDOWN_ENABLED,
      EFUSE_SHUTDOWN_FAULTED,
      BMS,
      BSPD,
      EFUSE_MC_ENABLED,
      EFUSE_MC_FAULTED,
      BOTS,
      INERTIA,
      CPBRB,
      TSMS,
      IMD,
      HVDINTRLK,
      HVCNCTR,
      CRITICALFAULTS,
      NONCRITICALFAULTS,
      LVVOLTAGE,
      BUTTONID,
      HOMEBUTTON,
      MODEINDEX,
      FUNCTIONALSTATE,
      STATEREJECTIONERROR,
      DIRECTION,
  };

  const char *client1_port_str = getenv("CLIENT1_PORT");
  // const char *client2_port_str = getenv("CLIENT2_PORT");

  int client1_port = client1_port_str ? atoi(client1_port_str) : 1883;
  // int client2_port = client2_port_str ? atoi(client2_port_str) : 1882;

  MqttClient *client_1 =
      new MqttClient(nullptr, client1_port, client_1_topics, mqttHost);
  connect(client_1, &MqttClient::emitServerData, this,
          &RaspberryModel::receiveServerData);
  client_1->connectToHost();

  // QList<QString> client_2_topics = {

  // };
  // MqttClient *client_2 =
  //     new MqttClient(nullptr, client2_port, client_2_topics, mqttHost);
  // connect(client_2, &MqttClient::emitServerData, this,
  //         &RaspberryModel::receiveServerData);
  // client_2->connectToHost();
  this->m_client = client_1;
}

void RaspberryModel::sendMessage(const QString topic, const float value) {
  this->m_client->sendMessage(topic, value);
}
#endif

void RaspberryModel::receiveServerData(const serverdata::v2::ServerData data,
                                       const QString topic) {
  // qDebug() << "Topic: " << topic << "Data" << data.values();
  this->currentData[topic] = DataInfo(topic, data.unit(), data.values());
  emit this->onCurrentDataChange();
  if (!data.values().isEmpty())
    emit this->topicReceived(topic, data.values().first());
}

std::optional<float> RaspberryModel::getMph() {
  std::optional<float> mph = this->getById(MPH);
  return mph ? std::optional<float>(std::round(*mph)) : std::nullopt;
}

std::optional<float> RaspberryModel::getStatus() {
  std::optional<float> status = this->getById(STATUS);
  return status ? std::optional<float>((*status == 1)) : std::nullopt;
}

std::optional<float> RaspberryModel::getDir() {
  std::optional<float> dir = this->getById(DIRECTION);
  return dir ? std::optional<float>((*dir == 1)) : std::nullopt;
}

std::optional<float> RaspberryModel::getPackTemp() {
  std::optional<float> packTemp = this->getById(PACKTEMP);
  return packTemp ? std::optional<float>(std::round(*packTemp)) : std::nullopt;
}

std::optional<float> RaspberryModel::getMotorTemp() {
  std::optional<float> motorTemp = this->getById(MOTORTEMP);
  return motorTemp ? std::optional<float>(std::round(*motorTemp))
                   : std::nullopt;
}

std::optional<float> RaspberryModel::getMaxRegenCapacity() {
  // CCL ("BMS/Commands/Max_DC_Brake_Current_Target") is the BMS-imposed cap on
  // regen current — i.e. the max regen capacity used to compute regen %.
  std::optional<float> v = this->getById(CCL);
  return v ? std::optional<float>(std::round(*v)) : std::nullopt;
}

// The BMS sends a ratio, and pages show a whole percent
std::optional<float> RaspberryModel::getStateOfCharge() {
  std::optional<float> soc = this->getById(STATEOFCHARGE);
  return soc ? std::optional<float>(std::round(*soc * 100)) : std::nullopt;
}

std::optional<float> RaspberryModel::getCurrent() {
  return this->getById(CURRENT);
}

std::optional<float> RaspberryModel::getDCCurrent() {
  return this->getById(CURRENT);
}

std::optional<float> RaspberryModel::getMaxDCCurrentTarget() {
  return this->getById(DCL);
}

std::optional<float> RaspberryModel::getDcl() { return this->getById(DCL); }

// The DTI inverter's own temperature, in whole degrees like the motor's
std::optional<float> RaspberryModel::getInverterTemp() {
  std::optional<float> inverterTemp = this->getById(INVERTERTEMP);
  return inverterTemp ? std::optional<float>(std::round(*inverterTemp))
                      : std::nullopt;
}

// The VCU sends a ratio, and pages show a whole percent
std::optional<float> RaspberryModel::getTorquePower() {
  std::optional<float> torque = this->getById(TORQUEPOWER);
  return torque ? std::optional<float>(std::round(*torque * 100))
                : std::nullopt;
}

std::optional<float> RaspberryModel::getRegenPower() {
  return this->getById(REGENPOWER);
}

std::optional<float> RaspberryModel::getTractionControl() {
  return this->getById(TRACTIONCONTROL);
}

std::optional<float> RaspberryModel::getLowVoltage() {
  return this->getById(LVVOLTAGE);
}
