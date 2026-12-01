/*!
 * @file servo_joint.hpp
 * @brief One arm joint: a servo with limits and smooth motion.
 */
#ifndef INC_CORE_MOVEMENT_SERVO_JOINT_HPP
#define INC_CORE_MOVEMENT_SERVO_JOINT_HPP

#include <Arduino.h>
#include <Servo.h>

#include "core/movement/motion_guard.hpp"
#include "core/config/settings.hpp"

namespace core::movement
{
    class servo_joint
    {
      public:
        /*! @param limits Kept by reference, so runtime changes apply immediately. */
        explicit servo_joint( const core::config::range_t &limits );

        /*! Sets the initial position and attaches the servo to the pin. */
        void attach( uint8_t pin, uint8_t initial_angle );

        /*! Resumes the signal at the last commanded angle. */
        void hold( );

        /*! Cuts the signal: the servo stays still, but without holding torque. */
        void release( );

        /*! Moves one degree at a time, within the limits. Blocking until done or stopped. */
        void move_to( int target, uint16_t ms_per_degree, motion_guard &guard );

        /*! Moves one degree (+1 or -1) without checking limits or waiting. The caller does both. */
        void step( int8_t direction );

        /*! Last commanded angle, in degrees. */
        [[nodiscard]] uint8_t angle( ) const;

      private:
        Servo                        servo;
        const core::config::range_t &limits;
        uint8_t                      pin           = 0;
        uint8_t                      current_angle = 0;
    };
} // namespace core::movement

#endif // !INC_CORE_MOVEMENT_SERVO_JOINT_HPP