#pragma once

#include "input_math.hpp"

#include <borealis.hpp>
#include <chiaki/controller.h>
#include <chiaki/orientation.h>
#include <switch.h>

namespace ounce
{

// B/A/Y/X are Cross/Circle/Square/Triangle unless A and B are swapped.
// ZL/ZR are L2/R2, Plus is Options and Minus the
// touchpad click. Of the taken-over system buttons, Chat is the PS button,
// Capture is Create/Share and Home opens the quick menu.
struct SystemButtons
{
    bool chat = false, capture = false;
};

// Everything the console gets from player 1 in a stream: buttons and sticks,
// plus (when enabled) motion as a DualSense/DualShock gyro and the
// touchscreen as the touchpad, where a tap is a touchpad click. UI thread only.
class ControllerInput
{
  public:
    ControllerInput(bool motion, bool touchpad);
    ~ControllerInput();

    ChiakiControllerState read(const brls::ControllerState& pad, const SystemButtons& system);
    void setSwapAB(bool on);
    // The game asked for the motion origin to be reset (CHIAKI_EVENT_MOTION_RESET).
    void resetMotion();
    // Keep menu A/B presses and touches out of the game until released.
    void suspendForMenu();

  private:
    ChiakiControllerState mapController(const brls::ControllerState& pad, const SystemButtons& system);
    void onSensor(const brls::SensorEvent& event);
    void readTouches(uint64_t now);

    ABMapping ab;
    bool motion, touchpad;
    brls::Event<brls::SensorEvent>::Subscription sensorSubscription;
    bool subscribed = false;
    ChiakiOrientationTracker tracker {};
    ChiakiAccelNewZero accelZero {}, realAccel {};
    bool motionSeen = false;
    // Motion comes from the console in handheld (held upright): see uprightToFlat.
    bool handheld = false, handheldKnown = false;
    HidSixAxisSensorHandle handheldSensor {};

    // Touches: chiaki's touches live in touchState between frames.
    ChiakiControllerState touchState {};
    struct Finger
    {
        uint32_t id;
        int8_t touchId; // chiaki's id for this touch
        uint64_t downUs;
        uint32_t x0, y0, x, y;
    };
    Finger fingers[CHIAKI_CONTROLLER_TOUCHES_MAX] {};
    unsigned fingerCount = 0;
    uint64_t clickUntilUs = 0;
    bool waitForLift = false;
    uint64_t motionSamples = 0, touchesStarted = 0, taps = 0;
};

}
