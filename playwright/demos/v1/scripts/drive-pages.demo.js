// covers: NERODevelopment/content/ dev-config/stand-in.mjs
// drive-pages: the home menu, the drive pages with the fake car driving its lap, the Faults popup and a refused
// state change, run by the demo skill against the WASM build (npx http-server ../NERODevelopment/build-wasm in
// playwright/). Steps press wheel buttons and hold topics through lib.js
const lib = require("./lib");

module.exports = {
  title: "drive-pages",
  route: "/index.html",
  viewport: lib.viewport,
  ready: lib.start,
  steps: [
    {
      name: "Home menu",
      caption: "The menu mirrors the VCU's slot: Left and Right choose, and Left at Off wraps to Exit.",
      run: async (h) => {
        await h.dwell(1500);
        await lib.press(h, "RIGHT", "RIGHT", "LEFT", "LEFT", "LEFT", "RIGHT");
        // The name slides in
        await h.wait(500);
      },
    },
    {
      name: "Pit",
      caption: "Speed inside the power ring, the gear, and motor, pack and LV readings with their limits.",
      run: async (h) => {
        await lib.press(h, "RIGHT", "ENTER");
        await h.dwell(5000);
      },
    },
    {
      name: "Performance",
      caption: "The ring fills clockwise with power drawn and back from the top with regen.",
      run: async (h) => {
        await lib.press(h, "ESC", "RIGHT", "RIGHT", "ENTER");
        await h.dwell(8000);
      },
    },
    {
      name: "Endurance",
      caption: "The lap timer with last and best laps, over the readings that matter on a long run.",
      run: async (h) => {
        await lib.press(h, "ESC", "RIGHT", "ENTER");
        await h.dwell(5000);
      },
    },
    {
      name: "Fault banner and popup",
      caption: "A critical fault on a drive page shows as a banner over the gauges; Right opens the Faults popup.",
      run: async (h) => {
        await lib.set(h, { "BMS/Faults/Critical/Pack_too_hot": 1 });
        await h.dwell(3000);
        await lib.press(h, "RIGHT");
        await h.dwell(4000);
      },
    },
    {
      name: "Refused state change",
      caption: "When the VCU refuses a state, a card says what to do: here shutdown is open and the brake isn't held.",
      run: async (h) => {
        await lib.set(h, { "BMS/Faults/Critical/Pack_too_hot": 0 });
        await lib.press(h, "ESC", "ESC", "LEFT");
        await lib.set(h, { "VCU/CarState/state_rejection_error": 12 });
        await h.dwell(5000);
      },
    },
  ],
};
