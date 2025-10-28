# Stepper Control with STM32 Nucleo-C031C6


### Features
* Drive mode (wave, half, full) selection via blue push button on nucleo board
* Direction (CW, CCW) selection via encoder push
* Speed control via encoder rotation


### Circuit
![Diagram](static/circuit_image.png)
[Diagram](https://app.cirkitdesigner.com/project/09ed2241-d11d-49ae-ac1e-4f10808e5053)
**NOTE** The board in the diagram is **NOT** a Nucleo C031C6 (component unavailable in Cirkit), but the pin mappings are consistent.


### Hardware
* STM32 Nucleo-C031C6
* 28BYJ-48 stepper
* L293D IC
* Rotary encoder with push button
* Power supply for stepper


### Firmware
* TIM3
	* CH1 and CH2 are configured in encoder mode (encoder rotation)
	* CH3 is configured in input capture mode (encoder push)
* TIM14
    * used to generate PWM signals on four GPIOs that drive the L293D IN pins
    * ARR is updated after encoder rotation to control PWM frequency