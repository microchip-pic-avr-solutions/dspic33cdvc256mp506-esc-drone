# dspic33cdvc256mp506-esc-drone v1.0.0
### Release Highlights
This is the first version of code for Sensorless Field Oriented Control (FOC) of a PMSM/BLDC Drone Propeller motor using the ATPLL estimator on the Drone Electronic Speed Controller (ESC) Reference Design, based on the dsPIC33CDVC256MP506 motor control System-in-Package (SiP).

The firmware is generated using MPLAB� Code Configurator (MCC) Melody and the motorBench� Development Suite, and is built on the Motor Control Application Framework (MCAF). The motor speed reference can be commanded through the external potentiometer / X2C-Scope (**default** configuration) or through a PWM/DShot throttle signal (**USE_PSC** configuration). The board also includes a CAN communication sample over the integrated ATA6563 CAN FD transceiver.

### Features Added\Updated

