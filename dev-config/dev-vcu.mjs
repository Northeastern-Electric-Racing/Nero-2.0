import mqtt from "mqtt";
import { VALUES, drive, vcu } from "./stand-in.mjs";

// The fake car for the native app, run by the dev-vcu service in compose.nero-dev.yml
const broker = await mqtt.connectAsync(process.env.MQTT_URL ?? "mqtt://localhost:1883");

// ServerData with the values packed into field 4. Here the car drives its lap; a value held by hand stays put
const car = vcu(
  (topic, values) => {
    const payload = Buffer.alloc(2 + 4 * values.length);
    payload.writeUInt8(0x22, 0);
    payload.writeUInt8(4 * values.length, 1);
    values.forEach((value, i) => payload.writeFloatLE(value, 2 + 4 * i));
    broker.publish(topic, payload);
  },
  VALUES,
  0,
  true,
  drive,
);

broker.on("message", (topic, payload) => {
  // Anyone holds a value by hand: mosquitto_pub -i set -t set/<topic> -m <value>. Anything but a number is ignored
  const [, name] = topic.match(/^set\/(.+)$/) ?? [];
  const value = parseFloat(payload);
  if (name && Number.isFinite(value)) car.set({ [name]: [value] });
  // NERO publishes its presses under NERO/, with values serialized last
  else if (topic.startsWith("NERO/") && payload.length >= 4) car.press(payload.readFloatLE(payload.length - 4));
});
await broker.subscribeAsync(["NERO/Wheel/Buttons/button_id", "set/#"]);
