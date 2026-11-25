#include "core/movement/robot_arm.hpp"

namespace core::movement
{
    robot_arm::robot_arm( const core::config::settings_t &settings, stop_signal &source )
        : settings( settings ), guard( source ),
          joints{ servo_joint{ settings.limits[ 0 ] }, servo_joint{ settings.limits[ 1 ] },
                  servo_joint{ settings.limits[ 2 ] }, servo_joint{ settings.limits[ 3 ] } }
    {
    }

    void robot_arm::begin( )
    {
        const uint8_t initial_angles[ core::config::JOINT_COUNT ] = {
            this->settings.home.base,
            this->settings.home.arm.shoulder,
            this->settings.home.arm.elbow,
            this->settings.gripper_open,
        };

        for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
        {
            this->joints[ i ].attach( this->settings.pins[ i ], initial_angles[ i ] );
        }

        delay( this->settings.startup_delay_ms );
        this->last_move_ms = millis( );
    }

    void robot_arm::set_hold_when_idle( bool should_hold )
    {
        this->hold_when_idle = should_hold;
        if ( should_hold )
        {
            for ( servo_joint &joint : this->joints )
            {
                joint.hold( );
            }
        }
    }

    void robot_arm::update( )
    {
        // After an emergency stop the servos keep holding, so a disk is not dropped
        if ( this->hold_when_idle || this->guard.is_stopped( ) || millis( ) - this->last_move_ms < SETTLE_MS )
        {
            return;
        }

        // The gripper stays powered: without torque it would let go of the disk
        for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
        {
            if ( i != core::config::index_of( core::config::joint_id_t::gripper ) )
            {
                this->joints[ i ].release( );
            }
        }
    }

    void robot_arm::go_home( )
    {
        move_joint( core::config::joint_id_t::shoulder, this->settings.home.arm.shoulder );
        move_joint( core::config::joint_id_t::elbow, this->settings.home.arm.elbow );
        move_joint( core::config::joint_id_t::base, this->settings.home.base );
        open_gripper( );
    }

    void robot_arm::move_joint( core::config::joint_id_t id, int angle )
    {
        this->joints[ core::config::index_of( id ) ].move_to( angle, this->settings.ms_per_degree, this->guard );
        this->last_move_ms = millis( );
    }

    bool robot_arm::is_stopped( ) const
    {
        return this->guard.is_stopped( );
    }

    void robot_arm::clear_stop( )
    {
        this->guard.reset( );
    }

    uint8_t robot_arm::angle_of( core::config::joint_id_t id ) const
    {
        return this->joints[ core::config::index_of( id ) ].angle( );
    }

    void robot_arm::move_disk( core::config::disk_position_t from, core::config::disk_position_t to )
    {
        pick_disk( from );
        place_disk( to );
    }

    void robot_arm::open_gripper( )
    {
        move_gripper( this->settings.gripper_open );
    }

    void robot_arm::close_gripper( )
    {
        move_gripper( this->settings.gripper_closed );
    }

    void robot_arm::move_gripper( uint8_t angle )
    {
        move_joint( core::config::joint_id_t::gripper, angle );
        this->guard.wait( this->settings.gripper_delay_ms );
    }

    void robot_arm::raise( )
    {
        move_joint( core::config::joint_id_t::shoulder, this->settings.raised.shoulder );
        move_joint( core::config::joint_id_t::elbow, this->settings.raised.elbow );
    }

    void robot_arm::go_to_tower( core::config::tower_t tower )
    {
        raise( );
        move_joint( core::config::joint_id_t::base, this->settings.towers[ core::config::index_of( tower ) ] );
    }

    void robot_arm::lower_to( core::config::level_t level )
    {
        const core::config::arm_pose_t &pose = this->settings.levels[ core::config::index_of( level ) ];
        move_joint( core::config::joint_id_t::elbow, pose.elbow );
        move_joint( core::config::joint_id_t::shoulder, pose.shoulder );
    }

    void robot_arm::pick_disk( core::config::disk_position_t position )
    {
        go_to_tower( position.tower );
        open_gripper( );
        lower_to( position.level );
        close_gripper( );
        raise( );
    }

    void robot_arm::place_disk( core::config::disk_position_t position )
    {
        go_to_tower( position.tower );
        lower_to( position.level );
        open_gripper( );
        raise( );
    }
} // namespace core::movement