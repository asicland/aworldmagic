README : AWorldMagic
 Copyright (c) 2023-2026 Asicland

## Summary
![AWorldMagic logo](src_qt/Res/asicland_logo.png)

AWorldMagic is a graphical EDA tool for designing SoCs. It packages IP for reuse, edits hardware designs, and drives Verilog project workflows. The tool reads and writes the IEEE 1685-2014 "IP-XACT" standard.

The IP-XACT library, component editors, and design canvas are based on [Kactus2](https://github.com/kactus2/kactus2dev) (Tampere University).

The user manual in this repository covers install, the main window, design editing, simulation, synthesis, and building from source: [doc/www/user-manual/aworldmagic/](doc/www/user-manual/aworldmagic/index.en.html).

### What you can do with AWorldMagic
Package IPs for reuse and exchange
 * Import existing HDL as IP-XACT components
 * Create IP-XACT components and edit general data, file sets, parameters, views, ports, and bus interfaces
 * Reuse IP-XACT files and connect instances with wires and buses
 * Keep a shared Global Library and a library inside each project

Create HW designs with hierarchy
 * Draw multilevel hardware designs on the canvas
 * Configure component instances, bus interfaces, and connections
 * Open a design from the Project Design tree

Run the project flow
 * Create a project from a template (vendor, CPU type, and project version)
 * Drive simulation for a Ver1 project: Verilog list, test bench, build, regression, and break
 * Drive synthesis for a Ver1 project: Verilog list, SDC, run, and break
 * Check port maps and abstraction definitions from the log
 * Script the session from the Designer Shell (`project`, `settings`, `system`, and related commands)

### What you cannot do with AWorldMagic
 * Behavioral logic: IP-XACT describes structure and packaging. Module implementations stay in HDL.
 * A simulator or a synthesizer: Run and Break start external tools. AWorldMagic is the project front end.

### Documentation
Korean and English HTML manuals live under `doc/www/`. Serve them locally:

```powershell
cd doc/www
py -3 -m http.server 8000
```

* User manual (Korean): `http://127.0.0.1:8000/user-manual/aworldmagic/index.html`
* User manual (English): `http://127.0.0.1:8000/user-manual/aworldmagic/index.en.html`
* Developer manual: `doc/www/develop-manual/aworldmagic/`

## Windows install
Download the setup package, extract it, and run **setup.exe**. If .NET Desktop Runtime 8 (x64) is missing, the installer offers it first. **AWorldMagic Launcher** then downloads the app, AMagic core, Global Library, and project packages and starts AWorldMagic.

The steps, including SmartScreen and the Launcher, are in the user manual: [Install App (Windows)](doc/www/user-manual/aworldmagic/getting-started/install-app-windows.en.html).

To build from source, open [build/win11/AWorldMagic.sln](build/win11/AWorldMagic.sln) in Visual Studio 2022 (toolset v143, C++20). The application links Qt **6.9.3**.

## Linux install
On the shared design server, run the launcher. It compares local and remote package versions, updates when needed, and opens the GUI:

```
/soc_home/soc_data2/AWorldMagic/awmlaunch
```

See [Install App (Linux)](doc/www/user-manual/aworldmagic/getting-started/install-app-linux.en.html).

To build from source, install Qt **6.9.3** and use the qmake tree under `build/linux/`. Platform trees are `centos7`, `rocky8`, and `ubuntu22`. Ubuntu 26.04 uses `ubuntu22` (there is no separate `ubuntu26` tree). The user manual records the Ubuntu 26.04 and Rocky 8 sequences under **Build**.

Release build on Ubuntu:

```
cd build/linux/ubuntu22/release
./qmake AWorldMagic.pro
make -j$(nproc)
```

## Settings and configurations

AWorldMagic stores user settings in an INI file. The organization name is **Asicland**. Qt writes `<ini root>/Asicland/<layout name>.ini`.

| Build | Settings file |
| --- | --- |
| Release, Windows | `C:/AWorldMagicGitHub/ini/Asicland/BaseLayOutWin.ini` |
| Release, Linux | `~/AWorldMagic/ini/Asicland/BaseLayOut.ini` |

A debug build uses a machine-specific data root and layout name. In the Designer Shell, `system info` prints `AwmDataRootPath_ini`, `OrganizationName`, and `BaseLayOutName`. The file is `<AwmDataRootPath_ini>/Asicland/<BaseLayOutName>.ini`.

Edit settings in the GUI (theme, library locations, and the `settings` commands). Hand-editing the INI is for advanced use.

**upgrade.cfg**, next to the executable, updates user settings when new options appear. Leave that file unchanged. On Linux, if it is not beside the executable, `/usr/share/kactus2/upgrade.cfg` is also tried.

## Repository layout

| Path | Role |
| --- | --- |
| `src_mvvm/` | Application logic (model, view, view-model, simulation, synthesis) |
| `src_qt/` | IP-XACT models, KactusAPI, AWorldMagicAPI, and Qt UI |
| `build/win11/` | Windows solution (`AWorldMagic.sln`, Visual Studio 2022) |
| `build/linux/` | Linux qmake projects |
| `doc/www/user-manual/aworldmagic/` | User manual |
| `doc/www/develop-manual/aworldmagic/` | Developer manual |

## Licensing
This software is licensed under the [GNU General Public License, version 2](LICENSE).

`src_qt` includes code derived from Kactus2, copyright Tampere University, also under GPL-2.0. See [kactus2/kactus2dev](https://github.com/kactus2/kactus2dev).

AWorldMagic is dynamically linked with Qt 6.9.3 open source libraries (LGPL), copyright The Qt Company. Module licenses are listed in the user manual: [License / Qt](doc/www/user-manual/aworldmagic/license/qt.en.html).

The Designer Shell uses Tcl for command entry.
