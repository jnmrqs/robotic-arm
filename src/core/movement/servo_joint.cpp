#include "core/movement/servo_joint.hpp"

namespace core::movement
{
    servo_joint::servo_joint( const core::config::range_t &limits ) : limits( limits )
    {
    }

    void servo_joint::attach( uint8_t pin, uint8_t initial_angle )
    {
        this->pin           = pin;
        this->current_angle = this->limits.clamp( initial_angle );
        this->servo.write( this->current_angle ); // set the position BEFORE enabling the signal,
        hold( );                                  // which avoids a jerk at startup
    }

    void servo_joint::hold( )
    {
        if ( !this->servo.attached( ) )
        {
            this->servo.attach( this->pin );
        }
    }

    void servo_joint::release( )
    {
        if ( !this->servo.attached( ) )
        {
            return;
        }

        // Detaching in the middle of a pulse would stretch it and twitch the servo
        while ( digitalRead( this->pin ) == HIGH )
        {
        }

        this->servo.detach( );
        digitalWrite( this->pin, LOW ); // a floating pin would pick up noise
    }

    void servo_joint::move_to( int target, uint16_t ms_per_degree, motion_guard &guard )
    {
        const uint8_t goal = this->limits.clamp( target );
        if ( !guard.is_stopped( ) )
        {
            hold( ); // even for the current angle: the servo may have been released
        }

        while ( this->current_angle != goal && !guard.is_stopped( ) )
        {
            step( goal > this->current_angle ? 1 : -1 );
            guard.wait( ms_per_degree );
        }
    }

    void servo_joint::step( int8_t direction )
    {
        this->current_angle += direction;
        this->servo.write( this->current_angle );
    }

    uint8_t servo_joint::angle( ) const
    {
        return this->current_angle;
    }
} // namespace core::movement