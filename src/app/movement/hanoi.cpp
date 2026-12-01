#include "app/movement/hanoi.hpp"

#include <Arduino.h>

#include "app/menu/ui.hpp"

namespace app::movement
{
    namespace
    {
        bool countdown_completed( uint16_t duration_ms, app::menu::serial_console &console )
        {
            const uint32_t start = millis( );

            while ( millis( ) - start < duration_ms )
            {
                if ( console.read_line( ) != nullptr )
                {
                    return false;
                }
            }

            return true;
        }

        struct disk_move_t
        {
            core::config::disk_position_t from;
            core::config::disk_position_t to;
        };

        constexpr disk_move_t SOLUTION[ HANOI_MOVES ] = {
            // Small disk: Tower 1 (top) -> Tower 2 (level 1: where move 1 drops it)
            { { core::config::tower_t::first, core::config::level_t::top },
              { core::config::tower_t::second, core::config::level_t::top } },

            // Large disk: Tower 1 (bottom) -> Tower 3 (bottom)
            { { core::config::tower_t::first, core::config::level_t::bottom },
              { core::config::tower_t::third, core::config::level_t::bottom } },

            // Small disk: Tower 2 (level 0: where move 3 picks it up) -> Tower 3 (on the large one)
            { { core::config::tower_t::second, core::config::level_t::bottom },
              { core::config::tower_t::third, core::config::level_t::top } },
        };

        // "Movimento 2/3: torre 1 -> torre 3"
        void print_move( uint8_t index )
        {
            Serial.print( F( "Movimento " ) );
            Serial.print( index + 1 );
            Serial.print( '/' );
            Serial.print( HANOI_MOVES );
            Serial.print( F( ": torre " ) );
            Serial.print( core::config::index_of( SOLUTION[ index ].from.tower ) + 1 );
            Serial.print( F( " -> torre " ) );
            Serial.println( core::config::index_of( SOLUTION[ index ].to.tower ) + 1 );
        }

        /*!
         * Runs the moves in [first, end). Returns false as soon as the arm is stopped,
         * without starting the next move.
         */
        bool solve( core::movement::robot_arm &arm, uint8_t first, uint8_t end )
        {
            for ( uint8_t i = first; i < end; ++i )
            {
                print_move( i );
                arm.move_disk( SOLUTION[ i ].from, SOLUTION[ i ].to );
                if ( arm.is_stopped( ) )
                {
                    return false;
                }
            }

            return true;
        }
    } // namespace

    void run_hanoi( core::movement::robot_arm &arm, const core::config::settings_t &settings,
                    app::menu::serial_console &console, uint8_t part )
    {
        const uint8_t first = part == 0 ? 0 : part - 1;
        const uint8_t end   = part == 0 ? HANOI_MOVES : part;

        app::menu::ui::title( F( "TORRE DE HANOI" ) );
        if ( part != 0 )
        {
            print_move( first ); // lets the user check the disks during the countdown
        }

        app::menu::ui::warn( F( "Afaste a mao! Envie qualquer texto para cancelar..." ) );
        Serial.println( F( "Durante o movimento, envie: parar" ) );

        if ( !countdown_completed( settings.safety_delay_ms, console ) )
        {
            app::menu::ui::warn( F( "Cancelado" ) );
            return;
        }

        if ( solve( arm, first, end ) )
        {
            arm.go_home( );
        }

        if ( arm.is_stopped( ) )
        {
            app::menu::ui::warn( F( "Torre de Hanoi interrompida" ) );
            return;
        }

        if ( end < HANOI_MOVES )
        {
            app::menu::ui::ok( F( "Parte concluida" ) );
            Serial.print( F( "Proxima: hanoi " ) );
            Serial.println( end + 1 );
            return;
        }

        app::menu::ui::ok( F( "Torre de Hanoi concluida" ) );
    }
} // namespace app::movement