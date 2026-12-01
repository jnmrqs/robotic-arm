#include "app/config/parameters.hpp"

#include <Arduino.h>
#include <stddef.h>
#include <string.h>

namespace app::config
{
// offsetof needs the member name as a token, which only a macro can provide
#define ANGLE( name, field ) { name, offsetof( core::config::settings_t, field ), parameter_type_t::angle, 0, 180 }

#define TIME( name, field, lower, upper )                                                                              \
    { name, offsetof( core::config::settings_t, field ), parameter_type_t::milliseconds, lower, upper }

#define FLAG( name, field ) { name, offsetof( core::config::settings_t, field ), parameter_type_t::flag, 0, 1 }

#define PERCENT( name, field ) { name, offsetof( core::config::settings_t, field ), parameter_type_t::percent, 0, 200 }

// D2 to D13 and A0 to A5 (14 to 19). D0/D1 are the serial port, A6/A7 are input only
#define PIN( name, field ) { name, offsetof( core::config::settings_t, field ), parameter_type_t::pin, 2, A5 }

    namespace
    {
        // Names are typed by the user, so they follow the serial language (Portuguese)
        const parameter_t PARAMETERS[] PROGMEM = {
            ANGLE( "base.min", limits[ 0 ].lower ),
            ANGLE( "base.max", limits[ 0 ].upper ),
            ANGLE( "ombro.min", limits[ 1 ].lower ),
            ANGLE( "ombro.max", limits[ 1 ].upper ),
            ANGLE( "cotovelo.min", limits[ 2 ].lower ),
            ANGLE( "cotovelo.max", limits[ 2 ].upper ),
            ANGLE( "garra.min", limits[ 3 ].lower ),
            ANGLE( "garra.max", limits[ 3 ].upper ),
            ANGLE( "inicial.base", home.base ),
            ANGLE( "inicial.ombro", home.arm.shoulder ),
            ANGLE( "inicial.cotovelo", home.arm.elbow ),
            ANGLE( "garra.aberta", gripper_open ),
            ANGLE( "garra.fechada", gripper_closed ),
            ANGLE( "elevado.ombro", raised.shoulder ),
            ANGLE( "elevado.cotovelo", raised.elbow ),
            ANGLE( "torre1", towers[ 0 ] ),
            ANGLE( "torre2", towers[ 1 ] ),
            ANGLE( "torre3", towers[ 2 ] ),
            ANGLE( "t1.n0.ombro", levels[ 0 ][ 0 ].shoulder ),
            ANGLE( "t1.n0.cotovelo", levels[ 0 ][ 0 ].elbow ),
            ANGLE( "t1.n1.ombro", levels[ 0 ][ 1 ].shoulder ),
            ANGLE( "t1.n1.cotovelo", levels[ 0 ][ 1 ].elbow ),
            ANGLE( "t2.n0.ombro", levels[ 1 ][ 0 ].shoulder ),
            ANGLE( "t2.n0.cotovelo", levels[ 1 ][ 0 ].elbow ),
            ANGLE( "t2.n1.ombro", levels[ 1 ][ 1 ].shoulder ),
            ANGLE( "t2.n1.cotovelo", levels[ 1 ][ 1 ].elbow ),
            ANGLE( "t3.n0.ombro", levels[ 2 ][ 0 ].shoulder ),
            ANGLE( "t3.n0.cotovelo", levels[ 2 ][ 0 ].elbow ),
            ANGLE( "t3.n1.ombro", levels[ 2 ][ 1 ].shoulder ),
            ANGLE( "t3.n1.cotovelo", levels[ 2 ][ 1 ].elbow ),
            ANGLE( "t1.acima.ombro", above[ 0 ].shoulder ),
            ANGLE( "t1.acima.cotovelo", above[ 0 ].elbow ),
            ANGLE( "t2.acima.ombro", above[ 1 ].shoulder ),
            ANGLE( "t2.acima.cotovelo", above[ 1 ].elbow ),
            ANGLE( "t3.acima.ombro", above[ 2 ].shoulder ),
            ANGLE( "t3.acima.cotovelo", above[ 2 ].elbow ),
            TIME( "vel", ms_per_degree, 1, 100 ),
            TIME( "pausa.garra", gripper_delay_ms, 0, 5000 ),
            TIME( "pausa.partida", startup_delay_ms, 0, 10000 ),
            TIME( "pausa.seguranca", safety_delay_ms, 1000, 30000 ),
            FLAG( "auto", auto_start ),
            PERCENT( "co.comp", coupling_percent ),
            PIN( "pino.base", pins[ 0 ] ),
            PIN( "pino.ombro", pins[ 1 ] ),
            PIN( "pino.cotovelo", pins[ 2 ] ),
            PIN( "pino.garra", pins[ 3 ] ),
        };

        bool has_valid_limits( const core::config::settings_t &settings )
        {
            for ( const core::config::range_t &range : settings.limits )
            {
                if ( range.lower > range.upper )
                {
                    return false;
                }
            }

            return true;
        }

        bool has_unique_pins( const core::config::settings_t &settings )
        {
            for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
            {
                for ( uint8_t j = i + 1; j < core::config::JOINT_COUNT; ++j )
                {
                    if ( settings.pins[ i ] == settings.pins[ j ] )
                    {
                        return false;
                    }
                }
            }

            return true;
        }

        uint8_t size_of( parameter_type_t type )
        {
            return type == parameter_type_t::milliseconds ? sizeof( uint16_t ) : sizeof( uint8_t );
        }
    } // namespace

    namespace parameters
    {
        uint8_t count( )
        {
            return sizeof( PARAMETERS ) / sizeof( PARAMETERS[ 0 ] );
        }

        parameter_t at( uint8_t index )
        {
            parameter_t parameter;
            memcpy_P( &parameter, &PARAMETERS[ index ], sizeof( parameter_t ) );
            return parameter;
        }

        bool find( const char *name, parameter_t &found )
        {
            for ( uint8_t i = 0; i < count( ); ++i )
            {
                const parameter_t candidate = at( i );
                if ( strcmp( candidate.name, name ) == 0 )
                {
                    found = candidate;
                    return true;
                }
            }

            return false;
        }

        uint16_t read( const core::config::settings_t &settings, const parameter_t &parameter )
        {
            // AVR is little-endian: one-byte fields fill the low byte
            uint16_t value = 0;
            memcpy( &value, reinterpret_cast<const uint8_t *>( &settings ) + parameter.offset,
                    size_of( parameter.type ) );

            return value;
        }

        bool write( core::config::settings_t &settings, const parameter_t &parameter, long value )
        {
            if ( value < parameter.lower || value > parameter.upper )
            {
                return false;
            }

            core::config::settings_t updated = settings;
            const uint16_t           raw     = static_cast<uint16_t>( value );

            memcpy( reinterpret_cast<uint8_t *>( &updated ) + parameter.offset, &raw, size_of( parameter.type ) );
            if ( !has_valid_limits( updated ) || !has_unique_pins( updated ) )
            {
                return false;
            }

            settings = updated;
            return true;
        }
    } // namespace parameters
} // namespace app::config