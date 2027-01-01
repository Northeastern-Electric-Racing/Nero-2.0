#include "buttons.h"
#include "../utils/data_type_names.h"

Buttons::Buttons(Telemetry *telemetry, QObject *parent)
    : QObject{parent}, m_telemetry{telemetry} {
  telemetry->on(BUTTONID, [this](const QString &, float value) {
    // Range check first, so NaN never reaches the int conversion
    if (!(value >= Esc && value <= DownTorque))
      return;
    const int id = value;
    if (id == value)
      emit pressed(static_cast<Button>(id));
  });
}

void Buttons::press(Buttons::Button button) {
  m_telemetry->send(BUTTONID, button);
}
