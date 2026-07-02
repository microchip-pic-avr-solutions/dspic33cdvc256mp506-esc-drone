<picture>
    <source media="(prefers-color-scheme: dark)" srcset="images/microchip_logo_white_red.png">
    <source media="(prefers-color-scheme: light)" srcset="images/microchip_logo_black_red.png">
    <img alt="Microchip Logo." src="images/microchip_logo_black_red.png">
</picture>

## Sensorless FOC using ATPLL Estimator for a PMSM/BLDC Drone Propeller Motor: Drone Electronic Speed Controller (ESC) Reference Design

## 1. INTRODUCTION
This document describes the setup requirements for driving a Permanent Magnet Synchronous Motor (PMSM) or Brushless DC (BLDC) Drone Propeller motor using Sensorless Field Oriented Control (FOC) and the Angle-Tracking Phase-Locked Loop (ATPLL) Estimator Algorithm on the hardware platform **Drone Electronic Speed Controller (ESC) Reference Design**.

The reference design is a low-cost development and evaluation platform built around the Microchip **dsPIC33CDVC256MP506** motor control System-in-Package (SiP). The SiP integrates a dsPIC33CDVC256MP506 Digital Signal Controller (DSC), an MCP8021 three-phase MOSFET gate driver with LDOs, and an ATA6563 CAN FD transceiver in a single package. The motor speed can be commanded using an external potentiometer, a **PWM/DShot** signal (PWM Speed Control) or over a **CAN** (Controller Area Network) interface, while application variables can be monitored in real time using the X2C-Scope plug-in.

For details about ATPLL estimator, refer to Microchip MCAF documentation [ATPLL](https://microchiptech.github.io/mcaf-doc/7.0.2/algorithms/atpll.html?highlight=atpll) “Angle-tracking Phase-locked Loop”

Enhance your embedded applications with Microchip's high-performance [dsPIC® Digital Signal Controllers (DSCs)](https://www.microchip.com/en-us/products/microcontrollers-and-microprocessors/dspic-dscs). Visit our [Motor Control and Drive page](https://www.microchip.com/en-us/solutions/technologies/motor-control-and-drive) to stay updated on the latest motor control solutions from Microchip.
</br>

## 2. SUGGESTED DEMONSTRATION REQUIREMENTS

### 2.1 Motor Control Application Firmware Required for the Demonstration

To clone or download this application firmware on GitHub,
- Navigate to the [main page of this repository](https://github.com/microchip-pic-avr-solutions/dspic33cdvc256mp506-esc-drone) and
- On the tab **<> Code**, above the list of files in the right-hand corner, click Code, then from the menu, click **Download ZIP** or copy the repository URL to **clone.**
> **Note:** </br>
>In this document, hereinafter this firmware package is referred as **firmware.** The firmware is generated using MPLAB® Code Configurator (MCC) Melody and the motorBench® Development Suite, and implements the Motor Control Application Framework (MCAF). It was modified to add the **PWM Speed Control (PSC)** option, selectable through the project build configurations.

### 2.2 Software Tools Used for Testing the firmware

- MPLAB® X IDE **v6.30**
- Device Family Pack (DFP): **dsPIC33CD-MP_DFP v1.2.151**
- MPLAB® XC-DSC Compiler **v3.31.00**
- MPLAB® Code Configurator (MCC) **v5.6.4** with MCC Melody Core **v2.10.1**
- motorBench® Development Suite **v2.55.0**
- MPLAB® X IDE Plugin: **X2C-Scope v1.7.0**
- MPLAB® PICkit™ 4 In-Circuit Debugger
> **Note:** </br>
>The software used for testing the firmware prior to release is listed above. It is recommended to use these or later versions of the tool for building the firmware. All previous versions of Device Family Packs (DFP) and Tool Packs can be downloaded from [Microchip Packs Repository.](https://packs.download.microchip.com/)

### 2.3 Hardware Tools Required for the Demonstration
- Drone Electronic Speed Controller (ESC) Reference Design
- MPLAB® PICkit™ 4 In-Circuit Debugger [(PG164140)](https://www.microchip.com/en-us/development-tool/pg164140) or MPLAB® PICkit™ 5 In-Circuit Debugger [(PG164150)](https://www.microchip.com/en-us/development-tool/pg164150)
- A serial-to-USB converter, such as the MCP2200 USB to UART Board [(ADM00276)](https://www.microchip.com/en-us/development-tool/adm00276), to interface the **UART header (J3)** with the Host PC for X2CScope
- A three-phase PMSM/BLDC Drone Propeller motor (tested with a 12V, seven pole-pair, 980KV motor fitted with a 9443 propeller)
- 12V DC Power Supply (operating range 11V–15V)
- *(Optional)* A PWM or DShot throttle source — for example, an RC servo tester or flight controller — to drive the **Servo / PWM input (J2)** when using the PWM Speed Control option
- *(Optional)* A CAN bus node or CAN bus analyzer to communicate over the **CAN interface (J4)**

> **Note:** </br>
> The programmer/debugger and communication interface boards for the demonstration are available at [microchip DIRECT](https://www.microchipdirect.com/)
</br>

## 3. HARDWARE SETUP
This section describes the hardware setup required for the demonstration.
> **Note:** </br>
>In this document, hereinafter the Drone Electronic Speed Controller (ESC) Reference Design is referred as **board**.

1. Interface the **MPLAB® PICkit™ 4 In-Circuit Debugger** onto the board through the **ICSP™ header (J6)**. Make sure the programmer/debugger is oriented correctly with respect to **Pin 1**. The ICSP header (J6) is not populated by default; populate it with a suitable 5-pin header before connecting the programmer/debugger.

     <p align="left" >
     <img  src="images/programmer.png" width="400"></p>

2. Connect a **serial-to-USB converter** between the **UART header (J3)** on the board and the Host PC. This serial link is used by the **X2C-Scope** plug-in for real-time data visualization and motor control.

     <p align="left" >
      <img  src="images/uart.png" width="400"></p>

3. Connect the **+12V DC power supply** to the input DC supply connector **(J1)**. The polarity (**+** and **–**) must be ensured while connecting. The board operates over a DC input voltage range of **11V to 15V**.

     <p align="left" >
     <img  src="images/power_supply.png" width="400"></p>


4. Motor phases can be interfaced to the terminals **PHASE A**, **PHASE B** and **PHASE C**. The phase sequence needs to be verified with the desired direction of rotation of the propeller.
      <p align="left">
     <img  src="images/motor.png" width="400"></p>

> **Note:** </br>
> To command the motor speed using the **PWM Speed Control (PSC)** option, connect a PWM or DShot throttle source to the **Servo / PWM input (J2)**. To use the **CAN** interface, connect a CAN bus node to the **CAN header (J4)**.
</br>

## 4. SOFTWARE SETUP AND RUN
### 4.1 Setup: MPLAB X IDE and MPLAB XC-DSC Compiler
Install **MPLAB X IDE** and **MPLAB XC-DSC Compiler** versions that support the device **dsPIC33CDVC256MP506** and **PICkit 4**. The MPLAB X IDE, MPLAB XC-DSC Compiler, and X2C-Scope plug-in used for testing the firmware are mentioned in the [Software Tools Used for Testing the firmware](#22-software-tools-used-for-testing-the-firmware) section.

To get help on

- MPLAB X IDE installation, refer [link](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/install-guide/)
- MPLAB XC-DSC Compiler installation steps, refer [link](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)

If MPLAB IDE v8 or earlier is already installed on your computer, then run the MPLAB driver switcher (Installed when MPLAB®X IDE is installed) to switch from MPLAB IDE v8 drivers to MPLAB X IDE drivers. If you have Windows 8 or 10, you must run the MPLAB driver switcher in **Administrator Mode**. To run the Device Driver Switcher GUI application as administrator, right-click on the executable (or desktop icon) and select **Run as Administrator**. For more details, refer to the MPLAB X IDE help topic **“Before You Begin: Install the USB Device Drivers (For Hardware Tools): USB Driver Installation for Windows Operating Systems.”**

### 4.2 Setup: X2C-SCOPE
X2C-Scope is a MPLAB X IDE plugin that allows developers to interact with an application while it runs. X2C-Scope enables you to read, write, and plot global variables (for motor control) in real-time. It communicates with the target using the UART. To use X2C-Scope, the plugin must be installed. To set up and use X2C-Scope, refer to the instructions provided on the [web page](https://x2cscope.github.io/docs/MPLABX_Plugin.html).

## 5.  BASIC DEMONSTRATION
### 5.1 Firmware Description
The firmware version needed for the demonstration is mentioned in the section [Motor Control Application Firmware Required for the Demonstration](#21-motor-control-application-firmware-required-for-the-demonstration). This firmware is implemented to work on Microchip’s Digital Signal Controller (dsPIC® DSC) **dsPIC33CDVC256MP506**. For more information, see the **dsPIC33CDVC256MP506 Family datasheet** [(DS70005484)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33CDVC256MP506-Family-Data-Sheet-DS70005484.pdf).

The firmware is generated using **MPLAB® Code Configurator (MCC) Melody** and the **motorBench® Development Suite**, and is built on the **Motor Control Application Framework (MCAF)**. It performs Sensorless Field Oriented Control of the PMSM/BLDC drone propeller motor using the **ATPLL estimator**. The motor speed reference can be provided through an external potentiometer / X2C-Scope (**default** configuration) or through the **PWM/DShot** throttle input (**USE_PSC** configuration), and the board can additionally communicate over the **CAN** interface.

> **Note:**</br>
> The project may not build correctly in Windows OS if the Maximum path length of any source file in the project is more than 260 characters. In case the absolute path exceeds or nears the maximum length, do any (or both) of the following:
> - Shorten the directory name containing the firmware used in this demonstration. If you renamed the directory, consider the new name while reading the instructions provided in the upcoming sections of the document.
> - Place firmware in a location such that the total path length of each file included in the projects does not exceed the Maximum Path length specified. </br>
> Refer to MPLAB X IDE help topic **“Path, File, and Folder Name Restrictions”** for details.

### 5.2 Firmware Setup
Follow the below instructions, step by step, to set up the motor control demo application firmware:

1. Start **MPLAB X IDE** and open the project **cdvc_drone_br2212_can_psc.X (File > Open Project)** with device selection **dsPIC33CDVC256MP506.**
    <p align="left">
       <img  src="images/idedeviceselection.png" width="600"></p>

2. Set the project **cdvc_drone_br2212_can_psc.X** as the main project by right-clicking on the project name and selecting **Set as Main Project** as shown. The project name will then appear in **bold.**
    <p align="left">
     <img  src="images/ideprojectsetup.png" width="600"></p>

3. Select the desired **build configuration** from the configuration drop-down in the toolbar:
     - **default** — the motor speed reference is taken from the external potentiometer or from X2C-Scope.
     - **USE_PSC** — the motor speed reference is taken from the **PWM/DShot** throttle signal applied to the **Servo / PWM input (J2)**.

4. Right-click on the project **cdvc_drone_br2212_can_psc.X** and select **Properties** to open its **Project Properties** Dialog. Click the **Conf:[USE_PSC]** (or **Conf:[default]**) category to reveal the general project configuration information. The development tools used for testing the firmware are listed in section [2.2 Software Tools Used for Testing the firmware.](#22-software-tools-used-for-testing-the-firmware)

     In the configuration window:
     - Ensure the selected **Device** is **dsPIC33CDVC256MP506.**
     - Select the **Connected Hardware Tool** to be used for programming and debugging.
     - Select the specific Device Family Pack (DFP) from the available list of **Packs.** In this case, **dsPIC33CD-MP_DFP 1.2.151** is selected.
     - Select the specific **Compiler Toolchain** from the available list of **XC-DSC** compilers. In this case, **XC-DSC (v3.31.00)** is selected.
     - After selecting Hardware Tool, Compiler Toolchain, and Device Pack, click the button **Apply.**

     Please ensure that the selected MPLAB® XC-DSC Compiler and Device Pack support the device configured in the firmware.

     <p align="left">
     <img  src="images/configParam.png" width="600"></p>

5. Ensure that the checkbox **Load symbols when programming or building for production (slows process)** is checked under the **Loading** category of the **Project Properties** window.

      <p align="left">
      <img  src="images/loadvariables.png" width="600"></p>

    

6. To build the project (in this case, **cdvc_drone_br2212_can_psc.X**) and program the device dsPIC33CDVC256MP506, click **Make and Program Device Main project** on the toolbar.
    <p align="left">
    <img  src="images/deviceprogramming.png" width="600"></p>

>**Note:**</br>
>The nominal and maximum speed limits are configured through the motorBench® / MCC project settings. The speed limits are defined as per the Motor manufacturer’s specifications. Exceeding manufacturer specifications may damage the motor or the board or both.

### 5.3 Motor Operation using the PWM Speed Control (PSC) Option
When the firmware is built with the **USE_PSC** configuration, the motor speed reference is derived from a **PWM/DShot** throttle signal applied to the **Servo / PWM input (J2)**.

1. Build and program the project using the **USE_PSC** configuration as described in section [5.2 Firmware Setup](#52-firmware-setup).

2. Connect a PWM or DShot throttle source (for example, an RC servo tester or a flight controller) to the **Servo / PWM input (J2)**.

3. The firmware captures the incoming throttle signal and maps it to a motor velocity command between the configured minimum and maximum speed limits. Increasing the throttle increases the commanded speed of the propeller.

>**Note:**</br>
>Ensure the commanded speed does not exceed the nominal speed configured for the motor in the firmware.

### 5.4 Motor Operation using the CAN Interface
The board integrates an **ATA6563 CAN FD transceiver** as part of the dsPIC33CDVC256MP506 SiP, and the firmware includes a CAN communication sample (`can_application.c`) that exchanges data frames over the **CAN header (J4)**.

1. Connect a CAN bus node or CAN bus analyzer to the **CAN header (J4)**.

2. The firmware listens for an incoming CAN frame and transmits a sample data frame in response, demonstrating bidirectional CAN communication on the board. Refer to `can_application.c` for the implementation of the transmit and receive sample functions.

### 5.5  Data Visualization and Motor Operation through X2C-Scope Plug-in of MPLAB X

X2C-Scope is a third-party plug-in in MPLAB X, which helps in real-time diagnostics. The application firmware comes with the initialization needed to interface the controller with the host PC to enable data visualization through the X2C-Scope plug-in. Ensure the X2C-Scope plug-in is installed. For more information on how to set up a plug-in, refer to either the [Microchip Developer Help page](https://developerhelp.microchip.com/xwiki/bin/view/Main/) or the [web page.](https://x2cscope.github.io/docs/MPLABX_Plugin.html)

1. To establish serial communication with the host PC, connect a serial-to-USB converter between the host PC and the **UART header (J3)** on the board.

2. Ensure the application is configured and programmed as described under section [5.2 Firmware Setup](#52-firmware-setup).

3. Open the **X2C-Scope** window by selecting **Tools > Embedded > X2CScope.**
      <p align="left">
       <img  src="images/x2cselection.png" width="400"></p>

4. **In the X2C-Scope Configuration** window, open the **Connection Setup** tab and click **Select Project.** This opens the drop-down menu **Select Project** with a list of opened projects. Select the specific project **cdvc_drone_br2212_can_psc** from the list of projects and click **OK.**
    <p align="left">
    <img  src="images/x2cprojectselection.png" width="400"></p>

5. To configure and establish the serial communication for **X2C-Scope**, open the **X2CScope Configuration** window, click on the **Connection Setup** tab and:
     - Set **Baudrate** as configured in the application firmware.
     - Click on the **Refresh** button to refresh and update the list of the available Serial COM ports connected to the Host PC.
     - Select the specific **Serial port** detected when interfaced with the development board. The **Serial port** depends on the system settings.

    <p align="left">
     <img  src="images/x2cconnectionsetup.png" width="400"></p>

6. Once the **Serial port** is detected, click on **Disconnected** and turn to **Connected**, to establish serial communication between the Host PC and the board.
     <p align="left">
    <img  src="images/x2cconnectionbutton.png" width="400"></p>

7. Open the **Project Setup** tab in the **X2CScope Configuration** window and,
     - Set **Scope Sampletime** as the interval at which <code>X2CScopeUpdate()</code> is called.
     - Then, click **Set Values** to save the configuration.

      <p align="left">
      <img  src="images/x2cprojectsetup.png" width="400"></p>

8. To control the motor operations using X2CScope,
     - Click on **Open Watch View** (in the **Data Views** tab of the **X2CScope Configuration** Window); this opens the **Watch Window.**
          <p align="left"> <img  src="images/x2cwatch.png" width="400"></p>
     - From the available list of variables, add the motor control variables of interest — such as the hardwareUiEnabled(set to 0), which allows the firmware to control the board without external switches or potentiometer, runMotorRequest/stopMotorRequest command, and the velocityReference, — to start/stop the motor and command the motor speed.
          <p align="left"> <img  src="images/x2cwatchvariable.png" width="400"></p>

9. Click on **Open Scope View** (in the **Data Views** tab of the **X2CScope Configuration** Window); this opens the **Scope Window.**
     <p align="left">
      <img  src="images/x2cscopeview.png" width="400"></p>

10. In the **Scope Window**, select the variables that must be watched. To do this, click on the **Source** against each channel, and a window **Select Variables** opens on the screen. From the available list, the required variable can be chosen. Ensure checkboxes **Enable** and **Visible** are checked for the variables to be plotted.
To view data plots continuously, uncheck **Single-shot.** When **Single-shot** is checked, it captures the data once and stops. The **Sample time factor** value multiplied by **Sample time** decides the time difference between any two consecutive data points on the plot.
    <p align="left">
    <img  src="images/x2cdataselection.png" width="600"></p>

11.	Click on **SAMPLE**, then the X2C-Scope window plots variables in real-time, which updates automatically.
     <p align="left">
     <img  src="images/x2csample.png" width="600"></p>

12.	Click on **ABORT** to stop.
     <p align="left">
     <img  src="images/x2cabort.png" width="600"></p>


 ## 6. REFERENCES:
For additional information, refer following documents or links.
1. ATPLL Documentation “[Angle-tracking Phase-locked Loop (ATPLL)](https://microchiptech.github.io/mcaf-doc/7.0.2/algorithms/atpll.html?highlight=atpll)”
2. [Drone Electronic Speed Controller (ESC) Reference Design](https://www.microchip.com/en-us/tools-resources/reference-designs/drone-propeller-reference-design)
3. dsPIC33CDVC256MP506 Family datasheet [(DS70005484)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33CDVC256MP506-Family-Data-Sheet-DS70005484.pdf)
4. MPLAB® X IDE User’s Guide [(DS50002027)](https://ww1.microchip.com/downloads/en/DeviceDoc/50002027E.pdf) or [MPLAB® X IDE help](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/)
5. [MPLAB® X IDE installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/install-guide/)
6. [MPLAB® XC-DSC Compiler installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)
7. [Installation and setup of X2C-Scope plugin for MPLAB X](https://x2cscope.github.io/docs/MPLABX_Plugin.html)
8. [Motor Control Application Framework (MCAF) documentation](https://microchiptech.github.io/mcaf-doc/)
9. [Microchip Packs Repository](https://packs.download.microchip.com/)
