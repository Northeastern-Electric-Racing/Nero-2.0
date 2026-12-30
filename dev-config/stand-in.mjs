// The fake car, in car units: what the pages show and the stand-in VCU's rules. The Docker mock runs it on the
// broker for the native app (dev-vcu.mjs), and Playwright runs it inside the page (playwright/mock.mjs)

// What Calypso doesn't send
export const VALUES = {
  // Calypso doesn't simulate these
  "BMS/Pack/SoC": [0.57],
  "VCU/CarState/state_rejection_error": [0],
  // The pinned Calypso (compose.nero-dev.yml) predates these
  "VCU/CarState/speed": [23],
  "VCU/CarState/tsms": [1],
  "VCU/CarState/traction_control": [1],
  "VCU/CarState/torque_limit_percentage": [0.8],
  "VCU/CarState/regen_limit": [35],
  "VCU/LV/voltage": [24.6],
  "VCU/eFuses/Shutdown/Enabled": [1],
  "VCU/eFuses/Shutdown/Faulted": [0],
  "VCU/eFuses/MC/Enabled": [1],
  "VCU/eFuses/MC/Faulted": [0],
  "VCU/Shutdown/BMS_GPIO": [1],
  "VCU/Shutdown/IMD_GPIO": [1],
  "VCU/Shutdown/BSPD_GPIO": [1],
  "VCU/Shutdown/BOTS_GPIO": [1],
  "VCU/Shutdown/INERTIA_SW_GPIO": [1],
  "VCU/Shutdown/CKPT_GPIO": [1],
  "VCU/Shutdown/HVD_GPIO": [1],
  "VCU/Shutdown/HV_C_GPIO": [1],
};

// What Calypso sends live in the Docker mock, fixed here for the page, where nothing else sends it
export const LIVE_IN_DOCKER = {
  "DTI/Power/DC_Current": [0],
  "BMS/Commands/Max_DC_Current_Target": [150],
  "BMS/Commands/Max_DC_Brake_Current_Target": [-45],
  "DTI/Temps/Motor_Temperature": [62],
  "DTI/Temps/Controller_Temperature": [48],
  "BMS/Status/Temp_Average": [41],
};

// Stand-in VCU navigation (Cerberus-2.0 u_statemachine.c, without gating). send(topic, values) delivers one
// message. It uses nothing outside itself, since the page runs it from its source text
export function vcu(send, values, index = 0, home = true) {
  const [ESC, LEFT, ENTER, RIGHT] = [0, 1, 5, 6];
  const held = { ...values };
  // The car resends everything each frame, so an app started later gets it and a held value stays
  const frame = () => {
    // A stopped car stays quiet, whatever is pressed or set afterwards
    if (!heartbeat) return;
    // Opening Pit, Reverse, Performance or Endurance enters that functional state, numbered as its slot is;
    // the rest leave the car READY
    const functional = !home && index >= 1 && index <= 4 ? index : 0;
    const state = {
      // Calypso publishes the car state's home_mode before its nero_index
      "VCU/CarState/home_mode": [home ? 1 : 0],
      "VCU/CarState/nero_index": [index],
      "VCU/CarState/not_in_reverse": [functional === 2 ? 0 : 1],
      "VCU/CarState/functional_state": [functional],
    };
    // A held value replaces the rules' own, in its place
    for (const [topic, value] of Object.entries({ ...state, ...held })) send(topic, value);
  };
  let heartbeat = setInterval(frame, 200);
  frame();

  return {
    press(button) {
      if (button === ESC) home = true;
      if (button === ENTER) home = false;
      // Both wrap, over firmware MAX_NERO_STATES: Left at OFF underflows the firmware's unsigned
      // index, which it then clamps to the last slot, EXIT
      if (home && button === RIGHT) index = (index + 1) % 8;
      if (home && button === LEFT) index = (index + 7) % 8;
      // The wheel sends each press to NERO as well
      send("Wheel/Buttons/button_id", [button]);
      frame();
    },
    // Hold topics at these values from now on, any topic
    set(topics) {
      Object.assign(held, topics);
      frame();
    },
    stop() {
      clearInterval(heartbeat);
      heartbeat = null;
    },
  };
}
