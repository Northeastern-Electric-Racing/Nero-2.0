// What the pages show that the mock doesn't send, in car units: Playwright injects it into each page
// (playwright/mock.mjs), and the stand-in VCU publishes it to the native app (dev-vcu.mjs)
export const GAP_FILL = {
  // Calypso doesn't simulate these
  "BMS/Pack/SoC": [0.57],
  "VCU/CarState/state_rejection_error": [0],
  // The pinned Calypso (compose.nero-dev.yml) predates these. When it goes back to :Develop, move the
  // ones a case's look: note names into that case's steps, and drop the rest
  "VCU/CarState/speed": [23],
  "VCU/CarState/tsms": [1],
  "VCU/CarState/not_in_reverse": [1],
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
