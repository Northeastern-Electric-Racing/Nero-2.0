// Browser-only: the dev WASM build has no MQTT client, so Playwright's mock.mjs
// feeds Telemetry (window.nero.publish) and receives NERO's presses
// (window.neroSend). Compiles to nothing on desktop and on the car.
#ifdef __EMSCRIPTEN__
#include "../models/telemetry.h"
#include "../models/transport.h"
#include <emscripten/bind.h>

static Telemetry *telemetry = nullptr;

static void publish(const std::string &topic, const emscripten::val &values) {
  const std::vector<float> list = emscripten::vecFromJSArray<float>(values);
  if (!list.empty())
    telemetry->deliver(QString::fromStdString(topic), list.front());
}

void startTransport(Telemetry *started) {
  telemetry = started;
  QObject::connect(telemetry, &Telemetry::sent, telemetry,
                   [](const QString &topic, float value) {
                     const emscripten::val send =
                         emscripten::val::global("neroSend");
                     if (send.typeOf().as<std::string>() == "function")
                       send(topic.toStdString(), value);
                   });
}

EMSCRIPTEN_BINDINGS(wasm_bridge) { emscripten::function("publish", &publish); }
#endif
