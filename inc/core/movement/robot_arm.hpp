/*!
 * @file robot_arm.hpp
 * @brief The whole arm and its high-level movements.
 */
#ifndef INC_CORE_MOVEMENT_ROBOT_ARM_HPP
#define INC_CORE_MOVEMENT_ROBOT_ARM_HPP

#include "core/movement/servo_joint.hpp"
#include "core/config/settings.hpp"

namespace core::movement
{
    class robot_arm
    {
      public:
        robot_arm( const core::config::settings_t &settings, stop_signal &source );

        /*! After an emergency stop every movement is ignored until clear_stop(). */
        [[nodiscard]] bool is_stopped( ) const;
        void               clear_stop( );

        /*! Attaches the servos at the home position. */
        void begin( );

        /*! Retracts the arm, centers the base and opens the gripper. */
        void go_home( );

        void                  move_joint( core::config::joint_id_t id, int angle );
        [[nodiscard]] uint8_t angle_of( core::config::joint_id_t id ) const;

        /*!
         * Moves the elbow to @p elbow_target while the shoulder travels in the opposite direction,
         * both at once. The shoulder travels coupling_percent of the elbow travel.
         * Stops early if either one reaches its limit.
         */
        void move_elbow_and_shoulder( int elbow_target );

        void move_disk( core::config::disk_position_t from, core::config::disk_position_t to );

        /*! true keeps all servos powered while idle; false (default) releases all but the gripper. */
        void set_hold_when_idle( bool should_hold );

        /*! Releases idle servos. Call continuously from the main loop. */
        void update( );

      private:
        // Time for a servo to reach the last commanded angle before being released
        static constexpr uint16_t SETTLE_MS = 500;

        void open_gripper( );
        void close_gripper( );
        void move_gripper( uint8_t angle );
        void raise( );                                   // up and retracted, safe to rotate
        void go_to_tower( core::config::tower_t tower ); // rotates the base with the arm raised
        void lower_to( core::config::disk_position_t position ); // extends and lowers to the disk
        void lift_above( core::config::tower_t tower );          // lifts the disk off the pin
        void pick_disk( core::config::disk_position_t position );
        void place_disk( core::config::disk_position_t position );

        const core::config::settings_t &settings;
        motion_guard                    guard;
        servo_joint                     joints[ core::config::JOINT_COUNT ];
        uint32_t                        last_move_ms   = 0;
        bool                            hold_when_idle = false;
    };
} // namespace core::movement

#endif // !INC_CORE_MOVEMENT_ROBOT_ARM_HPP