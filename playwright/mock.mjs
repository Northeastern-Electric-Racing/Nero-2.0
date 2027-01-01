import { VALUES, vcu } from "../dev-config/stand-in.mjs";

// The WASM build has no MQTT client, so this runs the fake car (dev-config/stand-in.mjs) inside the page, on the
// page's clock: its messages go in through window.nero.publish and NERO's presses come back through neroSend.
// index and home start the stand-in VCU somewhere other than the menu at OFF, and values replaces what the fake car
// sends, such as {} for a car that sends no readings
export async function connectMock(page, index = 0, home = true, values = VALUES) {
  await page.evaluate(
    ([rules, values, index, home]) => {
      window.car = new Function(`return ${rules}`)()((topic, values) => window.nero.publish(topic, values), values, index, home);
      // NERO's own presses (the keyboard) arrive through wasm_bridge.cpp
      window.neroSend = (topic, value) => topic === "Wheel/Buttons/button_id" && window.car.press(value);
    },
    [vcu.toString(), values, index, home],
  );

  return {
    // Hold topics at these values, any topic
    inject: (topics) => page.evaluate((topics) => window.car.set(topics), topics),
    // Press wheel buttons like NERO would
    press: (...buttons) => page.evaluate((buttons) => buttons.forEach(window.car.press), buttons),
    vcuLost: () => page.evaluate(() => window.car.stop()),
    // Nothing to hold still or disconnect now; kept for the callers that step the page's clock themselves
    freeze: async () => {},
    close: async () => {},
  };
}
