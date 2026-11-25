#include "app/movement/movement_commands.hpp"

#include <Arduino.h>

#include "app/movement/hanoi.hpp"

namespace app::movement
{
    namespace
    {
        bool parse_joint( const char *word, core::config::joint_id_t &joint )
        {
            if ( word == nullptr )
            {
                return false;
            }

            for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
            {
                const bool is_initial = word[ 0 ] == JOINT_NAMES[ i ][ 0 ] && word[ 1 ] == '\0';
                if ( is_initial || app::menu::equals( word, JOINT_NAMES[ i ] ) )
                {
                    joint = static_cast<core::config::joint_id_t>( i );
                    return true;
                }
            }
            return false;
        }

        bool parse_shortcut( const char *word, core::config::joint_id_t &joint, long &angle )
        {
            const char initial[] = { word[ 0 ], '\0' };
            return parse_joint( initial, joint ) && app::menu::parse_number( word + 1, angle );
        }

        void move_and_report( core::movement::robot_arm &arm, core::config::joint_id_t joint, long target )
        {
            arm.move_joint( joint, static_cast<int>( constrain( target, -1000L, 1000L ) ) );

            Serial.print( F( "OK -> " ) );
            Serial.print( JOINT_NAMES[ core::config::index_of( joint ) ] );
            Serial.print( '=' );
            Serial.print( arm.angle_of( joint ) );

            if ( arm.is_stopped( ) )
            {
                Serial.println( F( " (parado)" ) );
                return;
            }

            Serial.println( arm.angle_of( joint ) == target ? F( "" ) : F( " (limitado)" ) );
        }

        void print_angles( const core::movement::robot_arm &arm )
        {
            for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
            {
                Serial.print( JOINT_NAMES[ i ] );
                Serial.print( '=' );
                Serial.print( arm.angle_of( static_cast<core::config::joint_id_t>( i ) ) );
                Serial.print( ' ' );
            }

            Serial.println( );
        }

        void move( core::movement::robot_arm &arm, const app::menu::arguments_t &args, bool is_relative )
        {
            core::config::joint_id_t joint;
            long                     value = 0;
            if ( !parse_joint( args.first, joint ) || !app::menu::parse_number( args.second, value ) )
            {
                Serial.println( F( "Comando invalido. Digite: ajuda" ) );
                return;
            }

            value = constrain( value, -1000L, 1000L );
            move_and_report( arm, joint, is_relative ? arm.angle_of( joint ) + value : value );
        }
    } // namespace

    bool run_movement_command( const char *command, const app::menu::arguments_t &args, core::movement::robot_arm &arm,
                               const core::config::settings_t &settings, app::menu::serial_console &console )
    {
        core::config::joint_id_t joint;
        long                     angle = 0;

        // The shortcut ("b120") has no fixed word, so it is checked before the list
        if ( args.first == nullptr && parse_shortcut( command, joint, angle ) )
        {
            move_and_report( arm, joint, angle );
            return true;
        }

        movement_command_t found;
        if ( !app::menu::find_word( command, MOVEMENT_COMMANDS, found ) )
            return false;

        switch ( found )
        {
            case movement_command_t::angles:
            case movement_command_t::status:
            {
                print_angles( arm );
            }
            break;

            case movement_command_t::move:
            {
                move( arm, args, false );
            }
            break;

            case movement_command_t::step:
            {
                move( arm, args, true );
            }
            break;

            case movement_command_t::home:
            {
                arm.go_home( );
                print_angles( arm );
            }
            break;

            case movement_command_t::hold:
            {
                arm.set_hold_when_idle( true );
                Serial.println( F( "Servos energizados parados" ) );
            }
            break;

            case movement_command_t::relax:
            {
                arm.set_hold_when_idle( false );
                Serial.println( F( "Servos sem sinal quando parados" ) );
            }
            break;

            case movement_command_t::hanoi:
            {
                run_hanoi( arm, settings, console );
            }
            break;
        }

        return true;
    }
} // namespace app::movement