#include "app/movement/hanoi.hpp"

#include <Arduino.h>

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

        void solve( core::movement::robot_arm &arm )
        {
            // Small disk: Tower 1 (top) -> Tower 2 (bottom)
            arm.move_disk( { core::config::tower_t::first, core::config::level_t::top },
                           { core::config::tower_t::second, core::config::level_t::bottom } );

            // Large disk: Tower 1 (bottom) -> Tower 3 (bottom)
            arm.move_disk( { core::config::tower_t::first, core::config::level_t::bottom },
                           { core::config::tower_t::third, core::config::level_t::bottom } );

            // Small disk: Tower 2 (bottom) -> Tower 3 (on the large one)
            arm.move_disk( { core::config::tower_t::second, core::config::level_t::bottom },
                           { core::config::tower_t::third, core::config::level_t::top } );
        }
    } // namespace

    void run_hanoi( core::movement::robot_arm &arm, const core::config::settings_t &settings,
                    app::menu::serial_console &console )
    {
        Serial.println( F( "Afaste a mao! Envie qualquer texto para cancelar..." ) );

        if ( !countdown_completed( settings.safety_delay_ms, console ) )
        {
            Serial.println( F( "Cancelado" ) );
            return;
        }

        // After an emergency stop the remaining movements are ignored by the arm
        solve( arm );
        arm.go_home( );
        Serial.println( arm.is_stopped( ) ? F( "Torre de Hanoi interrompida" ) : F( "Torre de Hanoi concluida" ) );
    }
} // namespace app::movement