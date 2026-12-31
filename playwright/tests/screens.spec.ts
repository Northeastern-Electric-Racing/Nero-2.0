import { test as base, expect, type Page } from "@playwright/test";
import { connectMock } from "../mock.mjs";

// Top-level menu slots, and wheel button ids from readme "Button Layout"
const PAGE = { OFF: 0, PIT: 1, REVERSE: 2, PERFORMANCE: 3, ENDURANCE: 4, GAMES: 5, THEMES: 6, EXIT: 7 };
const [ESC, LEFT, DOWN, ENTER, RIGHT] = [0, 1, 4, 5, 6];

// A step presses wheel buttons through the page's stand-in VCU, or holds topics at the values it tests
type Step = number[] | Record<string, number[]>;

const test = base.extend<{ kept: Record<string, string>; sends: Record<string, number[]> | undefined; mock: Awaited<ReturnType<typeof connectMock>> }>({
  // Settings kept from an earlier run, set before NERO starts. Qt for WASM keeps QSettings in localStorage,
  // each under qt-v0-<organization>-<application>-<key>
  kept: [{}, { option: true }],
  // What the fake car sends in place of its own values
  sends: [undefined, { option: true }],
  mock: async ({ page, kept, sends }, use) => {
    await page.addInitScript((kept) => Object.entries(kept).forEach(([key, value]) => localStorage.setItem(key, value)), kept);
    await page.clock.install();
    // Qt's WASM animation driver starts each animation at document.timeline.currentTime, which the fake clock
    // leaves real, so give the timeline the fake time too
    await page.addInitScript(() => Object.defineProperty(document.timeline, "currentTime", { get: () => performance.now() }));
    await page.goto("/index.html");
    await use(await start(page, 0, true, sends));
  },
});

// Once NERO is up, stop the page's clock and start the fake car in it, so only runFor moves time
const start = async (page: Page, index = 0, home = true, sends?: Record<string, number[]>) => {
  await page.waitForFunction(() => (window as any).nero);
  // A second ahead, since a busy page can take over 100 ms to get to it, and a time already past is refused
  await page.clock.pauseAt(await page.evaluate(() => Date.now() + 1000));
  return connectMock(page, index, home, sends);
};

// Every page starts on the menu at OFF, like the VCU after power-up
const select = (page: number) => Array(page).fill(RIGHT);
const open = (page: number) => [...select(page), ENTER];

const cases: Record<string, { steps: Step[]; kept?: Record<string, string>; sends?: Record<string, number[]> }> = {
  // look: Performance large between Reverse and Endurance, 4 / 8; Ready, a green TS and 57% along the top
  home: { steps: [select(PAGE.PERFORMANCE)] },
  // look: Left at Off wraps to Exit, like the firmware: Exit between Themes and Off, 8 / 8
  "home-wrap": { steps: [[LEFT]] },
  // Warnings count in the status bar without opening the Faults popup
  // look: the menu at Off, with an amber chip with 2 left of TS, no popup, and ESC Faults after ENTER Open
  "home-faults": {
    steps: [{ "BMS/Faults/Non-Critical/Segment_Comms_fault": [1], "VCU/Faults/Non-Critical/IMU_GYRO_FAULT": [1] }],
  },
  // On the menu, where the VCU does nothing with Esc, it opens the popup at the first fault
  // look: Faults, an amber chip with 2, 1 / 2; IMU gyro outlined over Segment comms, each with an amber triangle
  "home-faults-esc": {
    steps: [{ "BMS/Faults/Non-Critical/Segment_Comms_fault": [1], "VCU/Faults/Non-Critical/IMU_GYRO_FAULT": [1] }, [ESC]],
  },
  // look: every shutdown step GOOD, charge state 57%
  off: { steps: [open(PAGE.OFF)] },
  // The Pit page's readings, as the mock's: the current is 2/3 of the discharge limit
  // look: Pit top left; 3 mph in a ring filled white from its top tick to 3 o'clock; D lit and R grey;
  // Motor 62° and Pack 41° with 8 of 16 ticks filled and the 13th amber, LV 24.6 V with 10 filled and the 6th amber
  pit: {
    steps: [
      {
        "VCU/CarState/speed": [3],
        "DTI/Power/DC_Current": [100],
        "BMS/Commands/Max_DC_Current_Target": [150],
        "DTI/Temps/Motor_Temperature": [62],
        "BMS/Status/Temp_Average": [41],
      },
      open(PAGE.PIT),
    ],
  },
  // A car that sends only its state, so no reading has been heard
  // look: Performance top left; – – over mph in an empty ring with a dim – – under it for the readout; Pack, Motor, Controller and Torque each – – over
  // unfilled ticks; Top, Max, Regen limit and DCL each – –; – – % beside an empty battery
  "performance-no-readings": { sends: {}, steps: [open(PAGE.PERFORMANCE)] },
  // look: Pit top left; – – over mph in an empty ring; Motor, Pack and LV each – – over unfilled ticks
  "pit-no-readings": { sends: {}, steps: [open(PAGE.PIT)] },
  // look: Pack Temp, Motor Temp and Charge State each – – with no unit, beside an empty thermometer or battery
  "off-no-readings": { sends: {}, steps: [open(PAGE.OFF)] },
  // Regenerating at 2/3 of the regen limit
  // look: Reverse top left; 2 mph in a ring filled green from its top tick back to 9 o'clock; R amber and D grey
  "pit-reverse": {
    steps: [
      {
        "VCU/CarState/speed": [2],
        "DTI/Power/DC_Current": [-30],
        "BMS/Commands/Max_DC_Brake_Current_Target": [-45],
        "DTI/Temps/Motor_Temperature": [62],
        "BMS/Status/Temp_Average": [41],
      },
      open(PAGE.REVERSE),
    ],
  },
  // A hot motor and a low LV battery, past their limits
  // look: the light palette; 23 mph in an empty ring; Motor 95° in amber over 12 filled amber ticks, the 13th amber too;
  // Pack 41° as on pit; LV 21.4 V in amber over 5 filled amber ticks, the 6th amber too
  "pit-light": {
    steps: [
      {
        "DTI/Temps/Motor_Temperature": [95],
        "BMS/Status/Temp_Average": [41],
        "VCU/LV/voltage": [21.4],
        "DTI/Power/DC_Current": [0],
      },
      open(PAGE.THEMES),
      [ENTER, ESC, LEFT, LEFT, LEFT, LEFT, LEFT, ENTER],
    ],
  },
  // The Performance page's readings, as the mock's, after a faster, harder stretch that sets the run's peaks;
  // the current is 2/3 of the discharge limit
  // look: Performance top left, then green TS and TC lamps; 42 mph in a ring filled white from its top tick to 3 o'clock
  // over Power 67 %; Pack 41°, Motor 62° and Controller 48° with 8 ticks filled and the 13th amber; Torque 80 % with
  // 12 filled and none amber; along the bottom Top 61 mph, Max 280 A, Regen limit 40 A, DCL 320 A
  performance: {
    steps: [
      { "VCU/CarState/speed": [61], "DTI/Power/DC_Current": [280] },
      {
        "VCU/CarState/speed": [42],
        "DTI/Power/DC_Current": [214],
        "BMS/Commands/Max_DC_Current_Target": [320],
        "BMS/Status/Temp_Average": [41],
        "DTI/Temps/Motor_Temperature": [62],
        "DTI/Temps/Controller_Temperature": [48],
        "VCU/CarState/regen_limit": [40],
      },
      open(PAGE.PERFORMANCE),
    ],
  },
  // The Endurance page's readings, as the mock's: regenerating at 2/5 of CCL, after two Enters 100 ms apart time a lap
  // look: Endurance top left, then a green TS; 42 mph in a ring filled green from its top tick back to 10 o'clock over
  // Regen 40 %; the running lap at 0:00.5 over Last and Best, both 0:00.1, Best in green; Torque 80 % with 12 filled
  // ticks; green lamps along the bottom for Motor 62°, Pack 52°, Controller 48° and LV 24.6 V
  endurance: {
    steps: [
      {
        "VCU/CarState/speed": [42],
        "DTI/Power/DC_Current": [-20],
        "BMS/Commands/Max_DC_Brake_Current_Target": [-50],
        "DTI/Temps/Motor_Temperature": [62],
        "BMS/Status/Temp_Average": [52],
        "DTI/Temps/Controller_Temperature": [48],
      },
      open(PAGE.ENDURANCE),
      [ENTER],
      [ENTER],
    ],
  },
  // A hot pack and a low LV battery in light mode, before a lap is timed
  // look: the light palette; a ring filled from its top tick to 3 o'clock over Power 67 %; the running lap at 0:00.0
  // over "– –" for Last and Best; Pack 65° and LV 21.4 V lamps amber, Motor 62° and Controller 48° green
  "endurance-light": {
    steps: [
      {
        "DTI/Power/DC_Current": [214],
        "BMS/Commands/Max_DC_Current_Target": [320],
        "DTI/Temps/Motor_Temperature": [62],
        "BMS/Status/Temp_Average": [65],
        "DTI/Temps/Controller_Temperature": [48],
        "VCU/LV/voltage": [21.4],
      },
      open(PAGE.THEMES),
      [ENTER, ESC, LEFT, LEFT, ENTER],
    ],
  },
  // Regenerating at 2/3 of CCL with traction control off, in light mode
  // look: the light palette; a green ring from the top tick back to 9 o'clock over Regen 67 %; TS green and TC grey;
  // Max 0 A, since regen isn't drawn
  "performance-light": {
    steps: [
      {
        "DTI/Power/DC_Current": [-30],
        "BMS/Commands/Max_DC_Brake_Current_Target": [-45],
        "VCU/CarState/traction_control": [0],
      },
      open(PAGE.THEMES),
      [ENTER, ESC, LEFT, LEFT, LEFT, ENTER],
    ],
  },
  "back-home": { steps: [open(PAGE.PERFORMANCE), [ESC]] },
  // The VCU sends a bitmask (Cerberus-2.0 u_statemachine.h); 12 is shutdown open (4) and brakes not engaged (8)
  // look: over the dimmed menu, a red-edged card: Can't enter Performance, Close the shutdown circuit, then hold the
  // brake, and ESC Close
  "vcu-rejected": { steps: [select(PAGE.PERFORMANCE), { "VCU/CarState/state_rejection_error": [12] }] },
  // look: one step: Hold the brake
  "vcu-rejected-brake": { steps: [select(PAGE.PERFORMANCE), { "VCU/CarState/state_rejection_error": [8] }] },
  // Accelerator pressed (64), shutdown open and brakes not engaged
  // look: a taller card: Release the accelerator, then close the shutdown circuit, then hold the brake
  "vcu-rejected-three-steps": {
    steps: [select(PAGE.PERFORMANCE), { "VCU/CarState/state_rejection_error": [76] }],
  },
  // look: Can't enter Reverse, Reverse is disabled
  "vcu-rejected-reverse": { steps: [[RIGHT, RIGHT], { "VCU/CarState/state_rejection_error": [1] }] },
  // Moving (32) with shutdown closed (16)
  // look: Can't enter Games, Stop the car, then open the shutdown circuit
  "vcu-rejected-games": { steps: [select(PAGE.GAMES), { "VCU/CarState/state_rejection_error": [48] }] },
  // Esc closes the card while the VCU still gives the reason
  // look: the menu at Performance as on home, with no card
  "vcu-rejected-closed": { steps: [select(PAGE.PERFORMANCE), { "VCU/CarState/state_rejection_error": [8] }, [ESC]] },
  // Enter after that is a new attempt, so the reason the VCU still gives shows again. The fake VCU refuses nothing,
  // so the case holds it on the menu in Ready
  // look: as vcu-rejected-brake
  "vcu-rejected-again": {
    steps: [
      select(PAGE.PERFORMANCE),
      { "VCU/CarState/state_rejection_error": [8], "VCU/CarState/home_mode": [1], "VCU/CarState/functional_state": [0] },
      [ESC, ENTER],
    ],
  },
  // Leaving a drive page with the accelerator pressed (64) is refused, and the page stays
  // look: the Performance page, its name followed by - Release the accelerator in amber
  "refused-on-page": { steps: [open(PAGE.PERFORMANCE), { "VCU/CarState/state_rejection_error": [64] }] },
  // A critical fault opens the Faults popup, at that fault
  // look: Faults, a red chip with 1, 1 / 1; Cell voltage high outlined by a red dot; Critical · BMS · 0:00 in red over
  // Cell voltage high, Pull off and stop, then switch TS off., and the topic broken after its slashes
  "critical-fault": { steps: [select(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }] },
  // On a drive page it is a banner instead, so the gauges stay in view
  // look: the Performance page with a red chip with 1, and under the status bar a red strip: a white dot, Cell voltage
  // high · Pull off and stop, and ▶ Details at its right
  "fault-banner": { steps: [open(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }] },
  // look: critical-fault's popup
  "fault-banner-right": { steps: [open(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }, [RIGHT]] },
  // Back on the menu with the banner still up, as when the VCU faults, the fault opens in full
  // look: critical-fault's popup
  "fault-banner-home": { steps: [open(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }, [ESC]] },
  // Critical first, then warnings newest first; Right moves to the next, the newest warning
  // look: 2 / 3; Pack too hot with a red dot, then LV low voltage outlined and Segment comms, each with an amber
  // triangle; Warning · VCU · 0:00 in amber over LV low voltage and Finish the run, then have it checked.
  "faults-next": {
    steps: [
      { "BMS/Faults/Non-Critical/Segment_Comms_fault": [1] },
      { "VCU/Faults/Non-Critical/LV_LOW_VOLTAGE_FAULT": [1] },
      { "BMS/Faults/Critical/Pack_too_hot": [1] },
      [RIGHT],
    ],
  },
  // From the first, Left wraps to the last fault, and the list scrolls to keep it in view
  // look: 7 / 7; rows 3 to 7, Cell voltage high, Cell voltage low, Pack too hot, Cell open wire and Charge limit
  // enforced, the last outlined; its detail on the right
  "faults-scrolled": {
    steps: [
      {
        "BMS/Faults/Critical/CCL_Enforce": [1],
        "BMS/Faults/Critical/Cell_open_wire": [1],
        "BMS/Faults/Critical/Pack_too_hot": [1],
        "BMS/Faults/Critical/Cell_Voltage_Low": [1],
        "BMS/Faults/Critical/Cell_Voltage_High": [1],
        "BMS/Faults/Critical/DCL_Enforce": [1],
        "VCU/Faults/Critical/CAN_INCOMING_FAULT": [1],
      },
      [LEFT],
    ],
  },
  // Until the VCU has a button for it, Right on a drive page opens the popup, even for a warning alone. The longest
  // topic still wraps within its column
  // look: Faults, an amber chip with 1, 1 / 1; Accel short circuit outlined by an amber triangle; Warning · VCU ·
  // 0:00; VCU/Faults/Non-Critical/ONBOARD_ACCEL_SHORT_CIRCUIT_FAULT broken after slashes and underscores, left of x 760
  "faults-right": {
    steps: [open(PAGE.PIT), { "VCU/Faults/Non-Critical/ONBOARD_ACCEL_SHORT_CIRCUIT_FAULT": [1] }, [RIGHT]],
  },
  // look: the menu at Performance as on home, with a red chip with 1 left of TS and ESC Faults after ENTER Open
  "faults-closed": { steps: [select(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }, [ESC]] },
  // The page under the popup takes no wheel buttons: Enter on Themes, at LIGHT, changes nothing
  // look: critical-fault's popup, still in the dark palette
  "faults-over-page": { steps: [open(PAGE.THEMES), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }, [ENTER]] },
  // look: the light palette: critical-fault's popup in dark ink on white, the outlined row pale grey, a red dot
  // and Critical · BMS in red
  "faults-light": {
    steps: [open(PAGE.THEMES), [ENTER, ESC], { "BMS/Faults/Critical/Cell_Voltage_High": [1] }],
  },
  // look: Games top left, 1 / 4 top right; Flappy Bird, Snake, 2048 and Doom as icon tiles, Flappy Bird's outlined;
  // Flappy Bird under them over Best – –; ◀ ▶ Choose, ENTER Play and ESC Back along the bottom
  games: { steps: [open(PAGE.GAMES)] },
  // look: LIGHT and DARK listed under Ready, DARK highlighted
  "themes-next": { steps: [open(PAGE.THEMES), [RIGHT]] },
  // One Right moves exactly one tile, as the mock shows, to a game with a best kept from an earlier drive
  // look: 2 / 4; Snake's tile outlined; Snake over Best 54
  "games-right": { kept: { "qt-v0-NER-NERO-scores/snake": "54" }, steps: [open(PAGE.GAMES), [RIGHT]] },
  // From the first tile, Left wraps to the last; Down, a regen button, chooses nothing
  // look: 4 / 4; Doom's crosshair tile outlined; Doom with no best line under it
  "games-left": { steps: [open(PAGE.GAMES), [DOWN, LEFT]] },
  // The page names itself only over Ready, so a fault the VCU enters still shows
  // look: Faulted top left in place of Games, the page otherwise as on games
  "games-faulted": { steps: [open(PAGE.GAMES), { "VCU/CarState/functional_state": [5] }] },
  // look: the Snake game in place of the page
  "games-play": { steps: [open(PAGE.GAMES), [RIGHT, ENTER]] },
  // Leaving a game and reopening Games shows the tiles from the first, not the game
  // look: as games
  "game-cleared": { steps: [open(PAGE.GAMES), [ENTER, ESC, ENTER]] },
  // look: the light palette: the icons and Flappy Bird's outline in dark ink on white, Games 1 / 4 as on games
  "games-light": { steps: [open(PAGE.THEMES), [ENTER, ESC, LEFT, ENTER]] },
  // look: the light palette: Themes between Games and Exit in dark ink on white, 7 / 8, under a light status bar
  "themes-light": { steps: [open(PAGE.THEMES), [ENTER, ESC]] },
  // look: the card in the light palette: a pale red-edged card on white, Can't enter Performance and its two steps
  "vcu-rejected-light": {
    steps: [open(PAGE.THEMES), [ENTER, ESC, LEFT, LEFT, LEFT], { "VCU/CarState/state_rejection_error": [12] }],
  },
  // look: a nero_index firmware has but NERO doesn't keeps the menu up, reading No page 9
  "unknown-page": { steps: [{ "VCU/CarState/nero_index": [9], "VCU/CarState/home_mode": [0] }] },
  // After missed frames, the next frame opens the slot it names (OFF), not the one heard last (EXIT)
  "exit-after-missed-frames": {
    steps: [
      { "VCU/CarState/home_mode": [1], "VCU/CarState/nero_index": [PAGE.EXIT] },
      { "VCU/CarState/home_mode": [0], "VCU/CarState/nero_index": [PAGE.OFF] },
    ],
  },
};

// Each step lands at once, then the page gets 100 ms to take it in
const run = async (page: Page, mock: Awaited<ReturnType<typeof connectMock>>, steps: Step[]) => {
  for (const step of steps) {
    await (Array.isArray(step) ? mock.press(...step) : mock.inject(step));
    await page.clock.runFor(100);
  }
};

// Every value on screen is fixed and time only moves here, so any changed pixel fails
const shows = async (page: Page, name: string) => {
  await page.clock.runFor(500);
  await expect(page).toHaveScreenshot(`${name}.png`, { maxDiffPixels: 0 });
};

for (const [name, { steps, kept = {}, sends }] of Object.entries(cases)) {
  test.describe(() => {
    test.use({ kept, sends });
    test(name, async ({ page, mock }) => {
      await run(page, mock, steps);
      await shows(page, name);
    });
  });
}

// A fault's age counts up each second from when NERO saw it go active
// look: as critical-fault, but Critical · BMS · 0:02
test("faults-aged", async ({ page, mock }) => {
  await run(page, mock, [select(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }]);
  await page.clock.runFor(2000);
  await shows(page, "faults-aged");
});

// The banner leaves after ten seconds, and the chip stays
// look: the Performance page with a red chip with 1 and no strip
test("fault-banner-gone", async ({ page, mock }) => {
  await run(page, mock, [open(PAGE.PERFORMANCE), { "BMS/Faults/Critical/Cell_Voltage_High": [1] }]);
  await page.clock.runFor(10000);
  await shows(page, "fault-banner-gone");
});

// NERO has quit once its window is gone and the page renders like an empty one
const closed = async (page: Page) => {
  const empty = await page.context().newPage();
  const expected = await empty.screenshot();
  await empty.close();
  return (await page.screenshot()).equals(expected);
};

test("exit", async ({ page, mock }) => {
  await mock.press(...open(PAGE.EXIT));
  await page.clock.resume();
  await expect.poll(() => closed(page)).toBe(true);
});

// A NERO started while the VCU already sits on EXIT stays up until the VCU opens EXIT again
test("exit-at-startup", async ({ page, mock }) => {
  await mock.press(...open(PAGE.EXIT));
  // NERO starts and quits on real time
  await page.clock.resume();
  await page.reload();
  const restarted = await start(page, PAGE.EXIT, false);
  await shows(page, "exit-at-startup");
  expect(await closed(page)).toBe(false);
  await restarted.press(ESC, ENTER);
  await page.clock.resume();
  await expect.poll(() => closed(page)).toBe(true);
});

// The state label falls back to No VCU once car state stops
test("vcu-lost", async ({ page, mock }) => {
  await run(page, mock, [select(PAGE.PERFORMANCE)]);
  await shows(page, "home");
  await mock.vcuLost();
  await page.clock.runFor(1000);
  await shows(page, "vcu-lost");
});

// A quiet VCU's readings aren't live, so a page stops showing them
// look: No VCU top left, TS grey; a dim – – over mph; D lit; Motor 62° and Pack 41° as before, LV a dim – –
// over unfilled ticks
test("pit-vcu-lost", async ({ page, mock }) => {
  await run(page, mock, [open(PAGE.PIT)]);
  await mock.vcuLost();
  await page.clock.runFor(1000);
  await shows(page, "pit-vcu-lost");
});

// Games animate on their own, so check Flappy Bird opens and its game loop runs
test("flappy-bird", async ({ page, mock }) => {
  await run(page, mock, [open(PAGE.GAMES)]);
  await page.clock.runFor(500);
  const list = await page.screenshot();
  await mock.press(ENTER);
  await page.clock.runFor(1000);
  expect((await page.screenshot()).equals(list)).toBe(false);
  // It waits for Enter, then runs its game loop
  await mock.press(ENTER);
  const started = await page.screenshot();
  await page.clock.runFor(200);
  expect((await page.screenshot()).equals(started)).toBe(false);
});
