#include "app/movement/movement_commands.hpp"

#include <Arduino.h>

#include "app/menu/ui.hpp"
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

        void print_joint( const core::movement::robot_arm &arm, core::config::joint_id_t joint )
        {
            Serial.print( JOINT_NAMES[ core::config::index_of( joint ) ] );
            Serial.print( '=' );
            Serial.print( arm.angle_of( joint ) );
        }

        // "[!]  " when the arm did not get where it was asked to go
        void print_result_tag( const core::movement::robot_arm &arm, bool reached )
        {
            Serial.print( !arm.is_stopped( ) && reached ? F( "[OK] " ) : F( "[!]  " ) );
        }

        void print_result_end( const core::movement::robot_arm &arm, bool reached )
        {
            if ( arm.is_stopped( ) )
            {
                Serial.println( F( " (parado)" ) );
                return;
            }

            Serial.println( reached ? F( "" ) : F( " (limitado)" ) );
        }

        void move_and_report( core::movement::robot_arm &arm, core::config::joint_id_t joint, long target )
        {
            arm.move_joint( joint, static_cast<int>( constrain( target, -1000L, 1000L ) ) );

            const bool reached = arm.angle_of( joint ) == target;
            print_result_tag( arm, reached );
            print_joint( arm, joint );
            print_result_end( arm, reached );
        }

        // "co140": elbow to 140, shoulder compensating in the opposite direction
        bool parse_coupled_shortcut( const char *word, long &angle )
        {
            return word[ 0 ] == 'c' && word[ 1 ] == 'o' && app::menu::parse_number( word + 2, angle );
        }

        void move_coupled_and_report( core::movement::robot_arm &arm, long target )
        {
            arm.move_elbow_and_shoulder( static_cast<int>( constrain( target, -1000L, 1000L ) ) );

            const bool reached = arm.angle_of( core::config::joint_id_t::elbow ) == target;
            print_result_tag( arm, reached );
            print_joint( arm, core::config::joint_id_t::elbow );
            Serial.print( F( "  " ) );
            print_joint( arm, core::config::joint_id_t::shoulder );
            print_result_end( arm, reached );
        }

        // One line per joint, with a bar from 0 to 180 degrees
        void print_angles( const core::movement::robot_arm &arm )
        {
            constexpr uint8_t DEGREES_PER_MARK = 10;
            constexpr uint8_t BAR_WIDTH        = 180 / DEGREES_PER_MARK;

            app::menu::ui::title( F( "ANGULOS" ) );
            for ( uint8_t i = 0; i < core::config::JOINT_COUNT; ++i )
            {
                const uint8_t angle = arm.angle_of( static_cast<core::config::joint_id_t>( i ) );

                Serial.print( F( "  " ) );
                app::menu::ui::pad( Serial.print( JOINT_NAMES[ i ] ), 10 );
                app::menu::ui::pad( Serial.print( angle ), 5 );

                Serial.print( '[' );
                for ( uint8_t mark = 0; mark < BAR_WIDTH; ++mark )
                {
                    Serial.print( mark < angle / DEGREES_PER_MARK ? '#' : '.' );
                }
                Serial.println( ']' );
            }
        }

        void move( core::movement::robot_arm &arm, const app::menu::arguments_t &args, bool is_relative )
        {
            core::config::joint_id_t joint;
            long                     value = 0;
            if ( !parse_joint( args.first, joint ) || !app::menu::parse_number( args.second, value ) )
            {
                app::menu::ui::error( F( "Comando invalido. Digite: ajuda" ) );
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

        if ( args.first == nullptr && parse_coupled_shortcut( command, angle ) )
        {
            move_coupled_and_report( arm, angle );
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
                app::menu::ui::ok( F( "Servos energizados parados" ) );
            }
            break;

            case movement_command_t::relax:
            {
                arm.set_hold_when_idle( false );
                app::menu::ui::ok( F( "Servos sem sinal quando parados" ) );
            }
            break;

            case movement_command_t::hanoi:
            {
                // A wrong part must not fall back to the whole sequence
                long part = 0;
                if ( args.first != nullptr &&
                     ( !app::menu::parse_number( args.first, part ) || part < 1 || part > HANOI_MOVES ) )
                {
                    app::menu::ui::error( F( "Uso: hanoi | hanoi 1 | hanoi 2 | hanoi 3" ) );
                    break;
                }

                run_hanoi( arm, settings, console, static_cast<uint8_t>( part ) );
            }
            break;
        }

        return true;
    }
} // namespace app::movement