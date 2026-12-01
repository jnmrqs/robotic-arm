/*!
 * @file config.hpp
 * @brief Hardware wiring and factory defaults.
 *
 * Pins, angles and timings can be changed at runtime through the serial interface and
 * saved to EEPROM. The values here are used when nothing has been saved yet, or
 * after the "padrao" command. THEY ARE EXAMPLES: calibrate your own arm.
 */
#ifndef INC_CORE_CONFIG_CONFIG_HPP
#define INC_CORE_CONFIG_CONFIG_HPP

#include <stdint.h>
#include "core/config/settings.hpp"

namespace core::config
{
    // If you change this, also update monitor_speed in platformio.ini
    constexpr uint32_t SERIAL_BAUD = 9600;

    constexpr settings_t DEFAULT_SETTINGS = {
        // Mechanical limits {lower, upper}: base, shoulder, elbow, gripper
        { { 0, 190 }, { 40, 140 }, { 60, 160 }, { 90, 180 } },

        // Home pose: base, {shoulder, elbow}.
        // Do NOT use 180 on the elbow: the arm hits the end stop and the servo stalls
        { 90, { 70, 130 } },

        110, // gripper open
        170, // gripper closed: hold the disk without straining the servo

        // Raised pose {shoulder, elbow}: safe to rotate the base
        { 70, 130 },

        // Base angle of towers 1, 2 and 3
        { 160, 90, 20 },

        // {shoulder, elbow} needed to reach a disk, per tower: level 0 (bottom), level 1 (top)
        {
            { { 100, 115 }, { 90, 125 } }, // tower 1
            { { 100, 115 }, { 90, 125 } }, // tower 2
            { { 100, 115 }, { 90, 125 } }, // tower 3
        },

        15,    // ms per degree: lower is faster
        300,   // pause after opening or closing the gripper (ms)
        1000,  // pause after attaching the servos (ms)
        3000,  // countdown before the sequence starts (ms)
        false, // run the sequence automatically on power-up

        // Servo pins: base, shoulder, elbow, gripper
        { 4, 5, 6, 7 },

        100, // "co" command: shoulder travel as a percentage of the elbow travel

        // {shoulder, elbow} right above each pin after picking a disk. Equal to the raised pose
        // until calibrated, so the arm retracts right away
        { { 70, 130 }, { 70, 130 }, { 70, 130 } },
    };
} // namespace core::config

#endif // !INC_CORE_CONFIG_CONFIG_HPP