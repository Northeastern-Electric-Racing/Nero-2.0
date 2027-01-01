# Nero-2.0

The Cars Dashboard Written in C++ With Qt Framework

### Onboarding

> For initial installation, visit here: https://nerdocs.atlassian.net/wiki/x/CIBORQ

#### Opening the Project

Clone This repository to a directory of your choosing

Select the cmakelists.txt file inside the NERO Development to open in qt creator

It should generate the project

Select the kit for your respective desktop and press build and run

The car runs the Qt that Odysseus builds, 6.9.1 for now, which can be older than the kit the build scripts name, so use only what Qt 6.9 has until Odysseus moves.

## Development with Mock Telemetry

### Quick Start

1. Start mock telemetry and the stand-in VCU (Docker required)

```bash
docker compose -f compose.nero-dev.yml up -d
```

2. Run NERO in Qt Creator, then navigate with the keyboard (see Button Layout). The top-right label shows READY while the stand-in VCU is running and NO VCU when it isn't.

3. Stop mock data when done

```bash
docker compose -f compose.nero-dev.yml down
```

### Mock data

The fake car is `dev-config/stand-in.mjs`: the stand-in VCU's navigation rules and a value for everything a page shows. The Docker mock runs it on the broker and resends it all every 200 ms, driving a one-minute lap so speed, current and the temperatures move. Calypso's simulator runs beside it for every other topic, with the fake car's topics turned off, since a topic has one sender. The Playwright tests run the same file inside the page with fixed values, so they need no Docker.

Hold any topic at a value, such as a fault, while the mock is up (`-m 0` clears a fault):

```bash
docker compose -f compose.nero-dev.yml exec siren-dev mosquitto_pub -i set -t set/BMS/Faults/Critical/Cell_Voltage_High -m 1
```

The value stays until the mock restarts, and a held value stops the lap for that topic.

### Troubleshooting

Make sure you don't have any env vars set if running locally.

```bash
# View logs
docker compose -f compose.nero-dev.yml logs -f

# Check status
docker ps | grep nero
```

### Formatting

We use clang-format and QML format for formatting our files

#### Mac

brew install clang-format

#### Linux

sudo apt-get install clang-format

#### Windows

Visit the LLVM Download page: https://releases.llvm.org/download.html
Choose the appropriate version for Windows. Look for the "Pre-Built Binaries" section.
Download the Windows installer (MSVC) for the desired LLVM version.

Follow the installation instructions. You can usually go with the default settings, but make sure to select "clang-format" as one of the components to install.

Right-click on "This PC" (or "Computer") on your desktop or in the File Explorer.
Choose "Properties" from the context menu.
Click on "Advanced system settings" on the left sidebar.
In the System Properties window, click the "Environment Variables" button.
Under "System variables," find and select the "Path" variable, then click the "Edit" button.
Click the "New" button and add the path to the bin directory of your LLVM installation (e.g., C:\Program Files\LLVM\bin).
Click OK to close all the windows.

Type clang-format --version and press Enter. You should see the version information for clang-format if the installation was successful.
### Running Formats
`qmlformat` is the Qt kit's, which the setup script puts on PATH.
#### Mac/Linux Format C++ files
```bash
git ls-files "*.cpp" "*.h" ":!deps/*" | xargs clang-format -i
```
#### Mac/Linux Format QML files
```bash
git ls-files "*.qml" ":!deps/*" | xargs qmlformat -i
```
#### Windows Format C++ files
```bash
for /f %f in ('git ls-files "*.cpp" "*.h" ":!deps/*"') do clang-format -i "%f"
```
#### Windows Format QML files
```bash
for /f %f in ('git ls-files "*.qml" ":!deps/*"') do qmlformat -i "%f"
```

## Button Layout

MQTT topic `Wheel/Buttons/button_id` carries the 0-indexed button ordinal,
matching the VCU `button_t` enum in `Cerberus-2.0/Core/Inc/u_buttons.h`.

| ID | Button                  | Desktop key |
|----|-------------------------|-------------|
| 0  | ESC                     | Esc         |
| 1  | LEFT                    | Left        |
| 2  | LAUNCH_CONTROL_TOGGLE   |             |
| 3  | UP_REGEN                | Up          |
| 4  | DOWN_REGEN              | Down        |
| 5  | ENTER                   | Enter       |
| 6  | RIGHT                   | Right       |
| 7  | TRACTION_CONTROL_TOGGLE |             |
| 8  | UP_TORQUE               |             |
| 9  | DOWN_TORQUE             |             |

Confluence reference (silkscreen is 1-indexed; wire = silkscreen − 1):
https://nerdocs.atlassian.net/wiki/spaces/NER/pages/1526988828/Button+IO+25

### Testing out Enviornment Variables (Locally)

Go into Projects, go into Run, go into Enviornment, and add variables named `ClIENT1_PORT` and `CLIENT2_PORT`.

Then, change the option from Build Enviornment to System Enviornment.

Finally, save and run it.

### Test (Dev)

`tst_main` (`NERODevelopment/tests/tst_main.cpp`, Qt Test) builds the C++ objects and hands them messages with no app, broker or window. It builds with the app wherever Qt Test is installed. After a build:

```bash
ctest --test-dir NERODevelopment/build --output-on-failure
```

### Playwright (Dev)

Automated QA and Claude drive a dev-only WebAssembly build; the car and desktop builds are unchanged. Tests and the view run the fake car (Mock data, above) inside the page, with no Docker, and tests stop the page's clock, so every screenshot must match its baseline exactly. Each case presses wheel buttons through the stand-in VCU and holds the topics it tests at its own values. Cases live in `playwright/tests/screens.spec.ts`, each with a `// look:` note saying what its screen should show.

The setup script installs Playwright and the Emscripten the Qt WebAssembly kit was built with, and does the first build (`build-scripts/compile-qt-wasm.sh` or `.bat`). It needs the WebAssembly (single-threaded) kit of the Qt version the build scripts name, Node 20+ and Google Chrome, plus Python 3 on Windows. Then, from `playwright/`:

```bash
npm test         # rebuild, compare against the baselines
npm run update   # rebuild, accept new baselines
npm run view     # rebuild, open the 800x480 display in Chrome
```

Baselines are local and git-ignored. In a new worktree, run `npm run update` before changing the UI.

### Testing Out Enviornment Variables (On the Car)

First, ssh into godzilla: `ssh godzilla2@192.168.100.57 password <LINUX SERVER PASSWORD>`

Next, update the NERO code: `./update_bin.sh nero <ODY_TPU_ROOT_PASSWORD>`

After it's updated, exit out and ssh into the car: `ssh root@192.168.100.12, use <ODY_TPU_ROOT_PASSWORD>`

Then, nano into the ENV variables: `nano /etc/init.d/S99nero2`

Then, go to the ENV variables and change `CLIENT1_PORT`, `CLIENT2_PORT`, and `HOST`.
(Correct: `CLIENT1_PORT=1883, CLIENT2_PORT=1882, HOST="92.168.100.12"`)

After, exit out and save all the changed variables.

Then, exit out of the car. In `~/Projects/Odysseus`, run `./update_bin.sh nero <ODY_TPU_ROOT_PASSWORD>`.

If correct port and host variables, buttons should work. Else, no buttons should work.
