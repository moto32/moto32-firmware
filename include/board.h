#pragma once

// ============================================================================
// BOARD DEFINITION
//
// Everything that depends on the PCB lives here: which GPIO drives which
// output channel, which GPIO reads which input channel, and how the outputs
// are switched. main.cpp only uses the function names (PIN_TURNL_OUT, ...).
//
// Select the board with a build flag (see platformio.ini):
//   -DMOTO32_BOARD_V1            moto32-hardware v1.0 (Schematic_Canarin_MUX)
//   -DMOTO32_OUTPUT_ACTIVE_HIGH  outputs driven through a ULN2803 (the v1
//                                rework from moto32-hardware issue #5)
// ============================================================================

#define PIN_NC (-1)  // function has no channel on this board

#if defined(MOTO32_BOARD_V1)

// --- Physical channels (Schematic_Canarin_MUX.pdf, sheet "Controller") -----
// Inputs: connector CN2 pins 1-8, wired straight to the ESP32, no external
// pull-up. Switches to ground, so the firmware enables the internal pull-up.
#define BOARD_IN1   4
#define BOARD_IN2   5
#define BOARD_IN3   6
#define BOARD_IN4   7
#define BOARD_IN5  15
#define BOARD_IN6  16
#define BOARD_IN7  17
#define BOARD_IN8  18

// Outputs: connector CN1 O1-O8, each a P-channel MOSFET (DMP4015SK3Q) that
// switches +12 V to the load. The gate has a 100k pull-up to 12 V, so a
// floating GPIO (during reset/boot) leaves the output off.
#define BOARD_OUT1 10
#define BOARD_OUT2 11
#define BOARD_OUT3 12
#define BOARD_OUT4 13
#define BOARD_OUT5 14
#define BOARD_OUT6 21
#define BOARD_OUT7 47
#define BOARD_OUT8 48

// Status LED1 (red, 200R to GND): on when the GPIO is HIGH.
#define BOARD_LED_STATUS 41

// The KEY pin (CN2 pin 9) switches the board's own 12 V supply; it is not
// connected to the ESP32. If the firmware runs from 12 V, the key is on.
#define BOARD_HAS_LOCK_INPUT 0

// Stock v1 drives the MOSFET gate directly: LOW = on. Note that a stock v1
// cannot switch its outputs OFF on 12 V (3.3 V cannot lift the gate to 12 V,
// see moto32-hardware issue #5); it only works on the bench at ~4 V.
#ifndef MOTO32_OUTPUT_ACTIVE_HIGH
#define BOARD_OUTPUT_ACTIVE_LOW 1
#else
#define BOARD_OUTPUT_ACTIVE_LOW 0
#endif

// --- Function -> channel assignment ----------------------------------------
// v1 has 8 inputs and 8 outputs, fewer than the feature set. Functions
// without a channel are PIN_NC and are ignored by the firmware.
#define PIN_LOCK        PIN_NC      // see BOARD_HAS_LOCK_INPUT
#define PIN_TURNL       BOARD_IN1   // turn left button
#define PIN_TURNR       BOARD_IN2   // turn right button
#define PIN_LIGHT       BOARD_IN3   // light button
#define PIN_START       BOARD_IN4   // starter button
#define PIN_HORN        BOARD_IN5   // horn button
#define PIN_BRAKE       BOARD_IN6   // brake switch (front/rear in parallel)
#define PIN_KILL        BOARD_IN7   // kill switch
#define PIN_STAND       BOARD_IN8   // side stand switch
#define PIN_AUX1        PIN_NC
#define PIN_AUX2        PIN_NC
#define PIN_SPEED       PIN_NC

#define PIN_TURNL_OUT   BOARD_OUT1  // left indicator
#define PIN_TURNR_OUT   BOARD_OUT2  // right indicator
#define PIN_LIGHT_OUT   BOARD_OUT3  // low beam
#define PIN_HIBEAM_OUT  BOARD_OUT4  // high beam
#define PIN_BRAKE_OUT   BOARD_OUT5  // brake light
#define PIN_HORN_OUT    BOARD_OUT6  // horn
#define PIN_START_OUT1  BOARD_OUT7  // starter relay (never the motor itself)
#define PIN_START_OUT2  PIN_NC
#define PIN_IGN_OUT     BOARD_OUT8  // ignition
#define PIN_AUX1_OUT    PIN_NC
#define PIN_AUX2_OUT    PIN_NC

#define LED_STATUS      BOARD_LED_STATUS

#else
#error "No board selected: build with -DMOTO32_BOARD_V1 (see platformio.ini)"
#endif
