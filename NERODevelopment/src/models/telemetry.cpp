#include "telemetry.h"
#include <QDebug>
#include <serverdata.qpb.h>

void Telemetry::on(const QString &topic, Handler handler) {
  m_routes.insert(topic, std::move(handler));
}

void Telemetry::receive(const QString &topic, const QByteArray &bytes) {
  serverdata::v2::ServerData data;
  if (!m_serializer.deserialize(&data, bytes)) {
    qWarning() << "Failed to decode the message on" << topic;
    return;
  }
  if (!data.values().isEmpty())
    deliver(topic, data.values().first());
}

void Telemetry::deliver(const QString &topic, float value) {
  const QString family = topic.left(topic.lastIndexOf('/') + 1) + '#';
  for (const QString &key : {topic, family}) {
    const auto [first, last] = m_routes.equal_range(key);
    for (QMultiHash<QString, Handler>::const_iterator route = first;
         route != last; ++route)
      (*route)(topic, value);
  }
}
