# NCP SoC

* [Introduction](#intro)
* [Software Prerequisites](#software-prereqs)
* [Hardware Prerequisites](#hardware-prereqs)
* [Functional Description](#functional-desc)
    * [Software Overview](#software-overview)
        * [Application Files](#application)
    * [Vendor-Specific Commands](#vendor-commands)
* [Configuration With SysConfig](#sysconfig)
* [Building and Flashing](#build-flash)
* [UART Link to the Host](#uart-link)
* [Example Usage](#usage)
    * [Connecting a Linux Host](#connect-host)
    * [Forming a Network and Joining a Device](#form-network)
    * [Factory Reset](#factory-reset)
* [Troubleshooting](#troubleshooting)

# <a name="intro"></a> Introduction

This document discusses how to use the NCP SoC example and the different parts that
compose it. In a Network Co-Processor (NCP) architecture the Zigbee stack (ZBOSS R23)
runs on the LPF3 device, and the application runs on a separate **host** processor.
The host controls the stack by exchanging serialized commands, responses and indications
with the LPF3 device over a UART.

The NCP SoC example is the firmware for the LPF3 side of this architecture. It contains
no Zigbee application logic of its own (no clusters, no commissioning): the host decides
what the device does. The example:

- Runs the ZBOSS R23 NCP firmware on the LPF3 device
- Serves host requests over UART: network formation and joining, ZCL, ZDO, APS,
  Finding and Binding, security and NVRAM access
- Supports the roles Zigbee Coordinator (ZC), Zigbee Router (ZR) and Zigbee End
  Device (ZED); the host selects the role at start-up
- Adds a small set of vendor-specific commands that show how to extend the NCP
  firmware with application commands and indications (see
  [Vendor-Specific Commands](#vendor-commands))

# <a name="software-prereqs"></a> Software Prerequisites

- [Code Composer Studio&trade; (CCS)](http://processors.wiki.ti.com/index.php/Download_CCS#Download_the_latest_CCS) v12.7 or newer

- [SimpleLink&trade; LOWPOWER SDK](http://www.ti.com/tool/SIMPLELINK-LOWPOWER-SDK)

- A host application built with the TI Zigbee Linux Host SDK for the NCP variant (ZBOSS R23).
  The On/Off Light (ZC) and On/Off Switch (ZED) NCP host applications from that SDK are
  the ones used in the examples below.

# <a name="hardware-prereqs"></a> Hardware Prerequisites

- One of the following LaunchPad&trade; boards for the NCP:
    - LP_EM_CC2340R53
    - LP_EM_CC2755P10
    - LP_EM_CC2755R10_BG
    - LP_EM_CC2755P20
- A USB cable between the LaunchPad (XDS110 back-channel UART) and the host
- A Linux host (for example a PC, a Raspberry Pi or a BeagleBone)

To run the On/Off example you need two such LaunchPads, each connected to a host
(or both to the same host): one acts as the coordinator and one as the end device.

# <a name="functional-desc"></a> Functional Description

## <a name="software-overview"></a> Software Overview

This section describes the software components and the corresponding source files.

### <a name="application"></a> Application Files

- **ncp_soc.c:** The application entry point (`NCP_APP_MAIN`). It initializes the LEDs
  and buttons, registers the vendor-specific request handler, and then calls
  `zb_ncp_fw_main()`, which starts the NCP firmware and does not return. The NCP
  firmware itself (command dispatcher, UART protocol, signal forwarding to the host)
  is provided by the Zigbee NCP library.
- **ncp_soc.syscfg:** The SysConfig file that configures the drivers (GPIO for LEDs and
  buttons, UART2 for the host link), the device and RF settings, and the Zigbee module
  with device type `ncp`.

## <a name="vendor-commands"></a> Vendor-Specific Commands

The example registers a vendor-specific request handler (`zb_ncp_custom_register_request_cb`)
to show how an application can add its own commands to the NCP protocol. Each request
carries one command byte, and the response carries the current LED state:

| Command | Value | Effect |
|---------|-------|--------|
| `NCP_APP_CMD_LED_OFF` | 0 | Turn LED 1 off |
| `NCP_APP_CMD_LED_ON` | 1 | Turn LED 1 on |
| `NCP_APP_CMD_LED_TOGGLE` | 2 | Toggle LED 1 |
| `NCP_APP_CMD_IND_ENABLE` | 3 | Ask the NCP to send an indication with the LED state every 3 seconds |

Requests with a wrong length or an unknown command are answered with an error status.
These commands are a reference for your own extensions; a host does not need them to
use the Zigbee functionality of the NCP.

# <a name="sysconfig"></a> Configuration With SysConfig

SysConfig is a GUI configuration tool that allows for TI driver and stack configurations.

To configure using SysConfig, import the SysConfig-enabled project into CCS. Double
click the `*.syscfg` file from the CCS project explorer, where `*` is the name of the
example project. The SysConfig GUI window will appear, where Zigbee stack and TI driver
configurations can be adjusted. These settings will be reflected in the generated files.

The example project comes with working default settings for SysConfig. For the purposes
of this README, it is not recommended to change the default driver settings, as any
changes may impact the functionality of the example. The Zigbee stack settings may be
changed as required for your use case. The device type is fixed to `ncp`.

Note that some Zigbee settings are stored in non-volatile storage, and Zigbee
prioritizes stored settings over SysConfig settings. To guarantee SysConfig settings are
applied, perform a factory reset of the device to clear non-volatile storage (see
[Factory Reset](#factory-reset)).

# <a name="build-flash"></a> Building and Flashing

1. Import the `ncp_soc` project for your LaunchPad into CCS.
2. Build the project.
3. Connect the LaunchPad over USB and flash the project (`Run` > `Debug`, or load the
   generated `.out` file with UniFlash).
4. Disconnect the debugger or reset the board, so that the NCP firmware runs freely.

After flashing, the device waits for the host. The LEDs do not indicate a network
state on their own, because the network is controlled by the host.

# <a name="uart-link"></a> UART Link to the Host

The UART of the LaunchPad (`CONFIG_UART2_ZB`, routed through the XDS110 back-channel)
carries the NCP protocol between the host and the device. The baud rate is set by
`ZB_UART_BAUD_RATE` in `zb_vendor_lpf3_ncp.h` and is **115200** by default. The host
library must use the same baud rate.

Because this UART is the host link, this example does **not** provide the UART
logging that other examples offer. Do not open the serial port with a terminal program
(for example `minicom` or `screen`) while a host application is running: it would
consume or inject bytes, and the host and the NCP would lose synchronization.

# <a name="usage"></a> Example Usage

This section describes how to use this sample application together with a Linux host
application.

## <a name="connect-host"></a> Connecting a Linux Host

1. Flash the NCP SoC example to the LaunchPad.
2. Connect the LaunchPad to the host over USB.
3. Find the serial port on the host, for example `ls /dev/ttyACM*` or
   `ls /dev/ttyUSB*`.
4. Reset the LaunchPad, then start the host application with the serial port in the
   `NCP_SLAVE_PTY` environment variable:

```bash
export NCP_SLAVE_PTY=/dev/ttyACM0
./onoff_light_zc
```

If the host application stays silent and does not print any start-up message, the
host did not receive the first message from the NCP. Check the port name, the baud rate
and that the NCP firmware is running (reset the board and start the host application again).

## <a name="form-network"></a> Forming a Network and Joining a Device

The roles are selected by the host application, not by the NCP firmware:

1. Start the **On/Off Light (ZC)** host application on the first LaunchPad. It forms
   the network and becomes the Finding and Binding target. Wait for the
   `Successful steering, start f&b target` message in its log.
2. Start the **On/Off Switch (ZED)** host application on the second LaunchPad. It joins
   the network and runs Finding and Binding as the initiator.
3. After the binding is created, the switch toggles the light periodically and the
   light logs `set ON` / `set OFF`.

```bash
# Terminal 1: coordinator on the first LaunchPad
NCP_SLAVE_PTY=/dev/ttyACM0 ./onoff_light_zc

# Terminal 2: end device on the second LaunchPad
NCP_SLAVE_PTY=/dev/ttyACM1 ./onoff_switch_ed
```

Both host applications create their log files in the directory they are started from.

## <a name="factory-reset"></a> Factory Reset

The network settings are stored in non-volatile storage on the LaunchPad. To start from
a factory-new state, start the host application with the factory reset option:

```bash
./onoff_light_zc --factory-reset
```

Alternatively, set `TI_ZIGBEE_FACTORY_RESET=1` before starting it, or erase the flash
of the LaunchPad when flashing.

# <a name="troubleshooting"></a> Troubleshooting

| Symptom | Possible cause |
|---------|----------------|
| Host application prints nothing | `NCP_SLAVE_PTY` is unset or wrong, the port is used by another program, or the NCP firmware is not running |
| Garbage or framing errors on the UART | The host and the NCP use different baud rates, or the UART lines are noisy or the grounds are not connected |
| The switch does not join | No coordinator is running on the same channel, or another coordinator is in range and the device joined that network |
| The switch joins but toggling does nothing | Finding and Binding did not find the light: start the light first and start the switch while the light is still identifying |
| Old network settings are used | Perform a factory reset (see above) |
