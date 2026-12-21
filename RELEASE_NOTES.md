# Public Patch 25.94

Changes since **25.3**, the previous public release.

## LAN lobby and chat

- The lobby uses the Ford Racing 2 menu renderer and lists connected drivers by their pilot names. A host can start alone with at least one bot, reserve human seats for later races, or race another human with zero bots. Elimination requires at least three cars.
- The host can select a guest and press **Delete** twice to remove them. A 30-second delay applies before they can rejoin. Once the host confirms a car, new arrivals wait for the next race.
- The car selection list shows which drivers have confirmed. The host can see their selected models. A client can press **F8** to check the list while choosing a car.
- **Esc** on the race mode screen returns the host to the lobby with the drivers still connected. Pressing Esc in the lobby opens the game's exit confirmation with **Cancel** selected. Changing the selection plays the menu sound once.
- Press **Enter** on the LAN results screen to return directly to the lobby. The client connection check uses the original Ford menu layout.
- Press **T** in the lobby to write up to **120 characters**, **Enter** to send, or **Esc** to cancel. Host and guest messages show their senders. **Page Up / Page Down** scroll through the last 32 messages.
- Chat retries unacknowledged messages and filters duplicate deliveries. Sending a message also consumes the Enter press so it cannot advance the menu. **25.94 fixes the blank line below the sender's name**, including when the host is alone.

## Race setup, scoring and cars

- **Drafting (Inseguimento), single-player Ford Collection.** Choose **2–9 opponents** and **Same** or **Mixed** vehicles. The race has a fixed nine-lap limit and ends as soon as the last opponent is caught. The finishing total counts every capture.
- **Duel, single-player Ford Collection.** Choose **2–9 opponents**, with one lap per opponent and a choice of **Same** or **Mixed** vehicles. The results use the configured lap count. Position and distance use the same active rival, including on laps eight and nine, so the indicators agree during close passes.
- **Mixed grids.** Bots shuffle the eligible models in their class and take recent grids into account before repeating a car. Drafting and Duel can include the player's own model in another available colour. In LAN the host selects and shares the grid.
- **LAN standings.** Clients receive the running order and finish results from the host. A Relay car exchange preserves the driver's place. A client can still display the confirmed result when the host has returned to the lobby. This fixes incorrect first places and false retirement reports.
- **Stock Cars.** The host chooses the class in LAN. Guests can change the paint colour and the other classes are dimmed. All four Taurus classes have track-dependent headlights and tail lights, daytime brake lights and reversing lights.
- **Stability.** Fixed the LAN race-start crash with only the host and bots, including the case that produced a SCHEDULE 509 error.

## Install or update

Download **`Installa-FR2-DLL-25.94-Pubblica.exe`** under **Assets**. Close Ford Racing 2 PC (2004), select the folder containing `fr2.exe` and choose **Install / Update**. Public 25.3 supports a direct upgrade. The installer preserves saved games and settings and can restore missing patch files from a recognized installation.

If you also have **Expansion 2.8.9**, keep its backup folder. Update the patch first, then run the [Expansion 3.0.8 installer](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.0.8) with your local Ford Racing 3 folder. This upgrade path was tested on a separate game installation. Use matching versions on every LAN PC.

**Installer SHA-256** `96098a80e582dfe8310330cf94632379d363a29a53c6173fdc09ba439e5c38d8`

Download **Source code (zip)** from this release and run `.\Compila.ps1 -Verifica` to rebuild and compare the files. [Installation and build guide](https://github.com/danilo199362/mod-ford-racing-2/blob/v25.94/INSTALL_EN.txt) · [Play over Tailscale](https://github.com/danilo199362/mod-ford-racing-2/blob/v25.94/TAILSCALE_EN.md)
