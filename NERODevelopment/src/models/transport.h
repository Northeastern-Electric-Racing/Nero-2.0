#ifndef TRANSPORT_H
#define TRANSPORT_H

class Telemetry;

// Connects Telemetry to the car: MQTT natively (mqtt_client.cpp), and the
// page's JavaScript in the dev-only WASM build (utils/wasm_bridge.cpp). Call it
// once every object has registered its topics, since it subscribes to them
void startTransport(Telemetry *telemetry);

#endif // TRANSPORT_H
