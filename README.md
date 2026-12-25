
![OLEYA 欧乐亚标识](/resources/icons/QinfenPPS.png?raw=true)

# 勤奋PPS系统

**勤奋打印准备与切片系统**

**Qinfen Print Preparation and Slicing System**

See the [project releases](https://github.com/NianBroken/QF_PrusaSlicer/releases) for published installers.

勤奋PPS系统 takes 3D models (STL, OBJ, AMF) and converts them into G-code
instructions for FFF printers or PNG layers for mSLA 3D printers. It's
compatible with any modern printer based on the RepRap toolchain, including all
those based on the Marlin, Prusa, Sprinter and Repetier firmware. It also works
with Mach3, LinuxCNC and Machinekit controllers.

This version is published by 广东欧乐亚智能科技有限公司.

See the [documentation directory](doc/) for more information.

### What language is it written in?

All user facing code is written in C++.
The slicing core is the `libslic3r` library, which can be built and used in a standalone way.
The command line interface is a thin wrapper over `libslic3r`.

### Main features

Key features are:

* **multi-platform** (Linux/Mac/Win) and packaged as standalone-app with no dependencies required
* complete **command-line interface** to use it with no GUI
* multi-material **(multiple extruders)** object printing
* multiple G-code flavors supported (RepRap, Makerbot, Mach3, Machinekit etc.)
* ability to plate **multiple objects having distinct print settings**
* **multithread** processing
* **STL auto-repair** (tolerance for broken models)
* wide automated unit testing

Other major features are:

* combine infill every 'n' perimeters layer to speed up printing
* **3D preview** (including multi-material files)
* **multiple layer heights** in a single print
* **spiral vase** mode for bumpless vases
* fine-grained configuration of speed, acceleration, extrusion width
* several infill patterns including honeycomb, spirals, Hilbert curves
* support material, raft, brim, skirt
* **standby temperature** and automatic wiping for multi-extruder printing
* [customizable **G-code macros**](https://github.com/prusa3d/PrusaSlicer/wiki/PrusaSlicer-Macro-Language) and output filename with variable placeholders
* support for **post-processing scripts**
* **cooling logic** controlling fan speed and dynamic print speed

### Development

If you want to compile the source yourself, follow the instructions on one of
these documentation pages:
* [Linux](doc/How%20to%20build%20-%20Linux%20et%20al.md)
* [macOS](doc/How%20to%20build%20-%20Mac%20OS.md)
* [Windows](doc/How%20to%20build%20-%20Windows.md)

### Can I help?

Sure! You can do the following to find things that are available to help with:
* Report current project issues in the [project issue tracker](https://github.com/NianBroken/QF_PrusaSlicer/issues).

### License

勤奋PPS系统 is licensed under the [GNU Affero General Public License, version 3](LICENSE).
This edition includes modifications to PrusaSlicer and Slic3r. Their original
copyright and contributor notices remain in the source and the offline Legal
Notices dialog. The Windows installer includes the license and third-party
notices, and its build record identifies the source used for the package.

### Command line

Run `勤奋PPS系统-控制台.exe --help` on Windows or `qinfen-pps --help` on Linux. The [upstream command-line guide](https://github.com/prusa3d/PrusaSlicer/wiki/Command-Line-Interface) describes the common options.
