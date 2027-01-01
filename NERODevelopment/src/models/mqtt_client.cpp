#include "telemetry.h"
#include "transport.h"

#include <QDateTime>
#include <QDebug>
#include <QProtobufSerializer>
#include <QTimer>
#include <QtMqtt/QMqttClient>
#include <serverdata.qpb.h>

// Connects Telemetry to the broker, localhost:1883 unless HOST and CLIENT1_PORT
// say otherwise
void startTransport(Telemetry *telemetry) {
  QMqttClient *client = new QMqttClient(telemetry);
  client->setHostname(qEnvironmentVariable("HOST", "localhost"));
  const int port = qEnvironmentVariableIntValue("CLIENT1_PORT");
  client->setPort(port ? port : 1883);

  // Subscribes to what the objects registered, again after each reconnect
  QObject::connect(client, &QMqttClient::connected, client,
                   [client, telemetry] {
                     for (const QString &key : telemetry->keys())
                       client->subscribe(key);
                   });
  // Hands each message to Telemetry, once however many keys it matches
  QObject::connect(
      client, &QMqttClient::messageReceived, telemetry,
      [telemetry](const QByteArray &payload, const QMqttTopicName &topic) {
        telemetry->receive(topic.name(), payload);
      });
  // Logs each connection state, and retries 5 s after the broker goes away
  QObject::connect(
      client, &QMqttClient::stateChanged, client,
      [](QMqttClient::ClientState state) { qDebug() << "MQTT" << state; });
  QObject::connect(client, &QMqttClient::disconnected, client, [client] {
    QTimer::singleShot(5000, client, [client] { client->connectToHost(); });
  });
  // What Nero sends goes out as ServerData, stamped now, under NERO/
  QObject::connect(telemetry, &Telemetry::sent, client,
                   [client](const QString &topic, float value) {
                     serverdata::v2::ServerData data;
                     data.setValues({value});
                     data.setTimeUs(QDateTime::currentMSecsSinceEpoch() * 1000);
                     QProtobufSerializer serializer;
                     client->publish("NERO/" + topic,
                                     data.serialize(&serializer));
                   });
  client->connectToHost();
}
