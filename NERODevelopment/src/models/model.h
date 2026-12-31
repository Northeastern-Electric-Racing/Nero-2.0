#ifndef MODEL_H
#define MODEL_H

#include "telemetry.h"

/**
 * @brief What the games send their scores through, now that Car holds the
 * readings
 */
class Model {
public:
  explicit Model(Telemetry *telemetry) : m_telemetry{telemetry} {}

  // Sends a value out through Telemetry
  void sendMessage(const QString &topic, float value) {
    m_telemetry->send(topic, value);
  }

private:
  Telemetry *m_telemetry;
};

#endif // MODEL_H
