# Ford Racing 2 - Public DLL Patch v26.02

## Changes since 25.97

- Choose **Original**, **Dynamic** or **Adaptive** under **Options → Game → Bot Balance**. The setting is shared by the drivers on this installation. The LAN host chooses for the session.
- **Dynamic** is the default for new installations. It adjusts AI pace on Medium and Hard, with extra help on off-road tracks and near overtakes.
- **Adaptive** checks how fast you are closing the gap. It gradually restores the original AI pace as you catch up. In Duel and Elimination it also considers the distance to the finish, and in Drafting it considers the remaining time.
- Both settings apply to Standard Race, Elimination, Duel, Drafting, Relay and Turbo. Easy and Super Hard keep their previous behavior. Choose **Original** to disable pace adjustments while keeping the other fixes.

## Installation

Close Ford Racing 2 (PC 2004). Run the public patch installer, choose the folder containing `fr2.exe` and select **Install / Update**. The patch also works on its own. Use matching versions on all LAN computers.

[Public Patch 26.02](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v26.02) → [Expansion 3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.98) → [Ford Challenge 0.8.40](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.40)

## Downloads and source

- `Installa-FR2-DLL-26.02-Pubblica.exe` is the installer.
- `FR2-Patch-DLL-26.02-Public.zip` includes the installer, guides, build scripts and full source.
- [Browse the source for v26.02](https://github.com/danilo199362/mod-ford-racing-2/tree/v26.02/Sorgenti). Run `.\Compila.ps1 -Verifica` in PowerShell with Python 3.12 x64. See [build instructions](README.md) for prerequisites. The build compares its output with `Riferimento.sha256`.
