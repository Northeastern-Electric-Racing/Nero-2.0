// What NERO's demos need that a web app's don't: NERO is one canvas driven by the wheel, so a step presses wheel
// buttons through the fake car and holds topics, as the Playwright cases do (../../../mock.mjs). A strip under the
// 800×480 screen shows each press and held topic, since a video has no other sign of them
const path = require("path");

// The screen over the strip
const viewport = { width: 800, height: 528 };
// Wheel button ids from readme "Button Layout"
const BUTTONS = { ESC: 0, LEFT: 1, UP: 3, DOWN: 4, ENTER: 5, RIGHT: 6 };

// A demo's ready: start the fake car once NERO is up, driving its lap so the gauges move
async function start(h) {
  const { connectMock } = await import(path.join(__dirname, "../../../mock.mjs"));
  const { drive } = await import(path.join(__dirname, "../../../../dev-config/stand-in.mjs"));
  await h.page.waitForFunction(() => window.nero);
  await connectMock(h.page);
  await h.page.evaluate(
    ([lap, buttons]) => {
      const moving = new Function(`return ${lap}`)();
      setInterval(() => window.car.set(moving(Date.now() / 1000)), 200);
      const strip = document.body.appendChild(document.createElement("div"));
      strip.style.cssText = "display:flex;gap:8px;align-items:center;height:48px;padding:0 16px;background:#000;color:#9a9aa2;font:16px sans-serif";
      for (const name of buttons) {
        const key = strip.appendChild(document.createElement("span"));
        key.id = name;
        key.textContent = name;
        key.style.cssText = "padding:4px 10px;border:1px solid #55555c;border-radius:6px;transition:background .3s";
      }
      const held = strip.appendChild(document.createElement("span"));
      held.id = "held";
      held.style.marginLeft = "auto";
    },
    [drive.toString(), Object.keys(BUTTONS)],
  );
  await h.wait(1000);
}

// Press wheel buttons by name, one at a time
async function press(h, ...names) {
  for (const name of names) {
    await h.page.evaluate(
      ([name, id]) => {
        window.car.press(id);
        const key = document.getElementById(name);
        key.style.background = "#fff";
        setTimeout(() => (key.style.background = ""), 250);
      },
      [name, BUTTONS[name]],
    );
    await h.dwell(700);
  }
}

// Hold topics at values, as a car in that state would send them: { "VCU/CarState/state_rejection_error": 24 }
async function set(h, topics) {
  await h.page.evaluate((topics) => {
    window.car.set(Object.fromEntries(Object.entries(topics).map(([topic, value]) => [topic, [value]])));
    document.getElementById("held").textContent = Object.entries(topics)
      .map(([topic, value]) => `${topic.split("/").pop()} ${value}`)
      .join(", ");
  }, topics);
  await h.dwell(700);
}

module.exports = { viewport, start, press, set };
