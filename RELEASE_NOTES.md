## Upgrading from an earlier release

**Keep both previous installers. You need them to uninstall the versions you have installed.** Close Ford Racing 2 and back up your saved games, `FR2Mod/Config.ini` and `Expansion.ini` before updating.

1. **Remove the old expansion first.** Run its original installer and choose **Uninstall**. [Download the Expansion 2.1 installer](https://github.com/danilo199362/espansione-ford-racing-2/releases/download/v2.1/Installa-FR2-Espansione-DLL-2.1.exe).
2. **Remove the old mod next.** Run its original installer and choose **Uninstall**. [Download the public Patch 25.1 installer](https://github.com/danilo199362/mod-ford-racing-2/releases/download/v25.1/Installa-FR2-DLL-25.1-Pubblica.exe).
3. **Install public Patch 25.3** using the new patch installer.
4. **Install Expansion 2.8.9** using the new expansion installer. Select your patched FR2 folder and your local FR3 folder.

If you have a different version, use the installer that matches it. Skip the expansion steps if you only use the mod. On a clean installation, start at step 3. Use matching versions on every LAN PC.

## Changes since 25.1

- Stock Cars can now race on the six original Bay and Florida road circuits as well as all four ovals. Desert and Jungle remain excluded. Track unlocks still apply.
- To restore the oval-only selection, close the game and set `StockRoads=0` under `[Patch]` in `FR2Mod/Config.ini`.
- LAN clients now use the host's lap count for Relay when the expansion is installed.

[Online play with Tailscale](https://github.com/danilo199362/mod-ford-racing-2/blob/v25.3/TAILSCALE_EN.md)

## Downloads and source

For new installations, always use the [latest public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest) and, if desired, the [latest expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest).

Under **Assets**, choose the English installer to play. To reproduce this release, extract **Source code (zip)** and run `.\Compila.ps1 -Verifica` in PowerShell from the extracted folder. See the [installation and build guide](https://github.com/danilo199362/mod-ford-racing-2/blob/v25.3/INSTALL_EN.txt).

Installer SHA-256 `7debbc40ae83570b79c7cc36b840fd69a2a0dfd355f24a7f3b2a8d0307fa5fdc`
