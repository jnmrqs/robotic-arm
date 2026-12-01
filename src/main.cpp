#include <Arduino.h>

#include "core/config/config.hpp"
#include "app/movement/hanoi.hpp"
#include "core/movement/robot_arm.hpp"
#include "app/menu/command_processor.hpp"
#include "app/menu/serial_console.hpp"
#include "app/menu/ui.hpp"
#include "core/config/settings_store.hpp"

namespace
{
    core::config::settings_t     settings = core::config::DEFAULT_SETTINGS;
    app::menu::serial_console    console;
    core::movement::robot_arm    arm{ settings, console };
    app::menu::command_processor commands{ settings, arm, console };
} // namespace

void setup( )
{
    Serial.begin( core::config::SERIAL_BAUD );

    // Load before attaching the servos, so they start at the saved home pose
    const bool has_saved_settings = core::config::settings_store::load( settings );
    arm.begin( );

    app::menu::ui::banner( );
    app::menu::ui::ok( has_saved_settings ? F( "Configuracao carregada da EEPROM" )
                                          : F( "Usando configuracao padrao" ) );
    Serial.println( F( "Digite: ajuda" ) );

    if ( settings.auto_start )
    {
        app::movement::run_hanoi( arm, settings, console );
    }
}

void loop( )
{
    if ( char *line = console.read_line( ) )
    {
        commands.execute( line );
    }

    arm.update( );
}