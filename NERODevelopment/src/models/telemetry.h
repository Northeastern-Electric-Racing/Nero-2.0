#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <QMultiHash>
#include <QObject>
#include <QProtobufSerializer>
#include <functional>

/**
 * @brief The only way telemetry gets into Nero and a press gets out. A
 * transport, the WASM bridge or a test calls it, and it hands each topic's
 * value to the objects that registered for that topic.
 */
class Telemetry : public QObject {
  Q_OBJECT

public:
  using Handler = std::function<void(const QString &topic, float value)>;
  using QObject::QObject;

  // Registers a handler for one topic, or for every topic directly under a
  // prefix when the key ends in "/#", as a fault family does
  void on(const QString &topic, Handler handler);
  // Decodes one ServerData message and delivers its first value
  void receive(const QString &topic, const QByteArray &bytes);
  // Calls the handlers of the topic and of its family
  void deliver(const QString &topic, float value);
  // Every registered key, which is what a transport subscribes to
  QStringList keys() const { return m_routes.uniqueKeys(); }
  // Sends a value out, such as a press, through whatever listens to sent
  void send(const QString &topic, float value) { emit sent(topic, value); }

signals:
  void sent(const QString &topic, float value);

private:
  QMultiHash<QString, Handler> m_routes;
  QProtobufSerializer m_serializer;
};

#endif // TELEMETRY_H
