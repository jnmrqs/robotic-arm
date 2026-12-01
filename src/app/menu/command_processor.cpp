#include "app/menu/command_processor.hpp"

#include <Arduino.h>
#include <string.h>

#include "app/config/config_commands.hpp"
#include "app/menu/ui.hpp"
#include "app/movement/movement_commands.hpp"

namespace app::menu
{
    namespace
    {
        void print_help( )
        {
            ui::title( F( "MOVER" ) );
            Serial.println( F( "  b120 o85 c150 g140     atalho por junta" ) );
            Serial.println( F( "  co140                  cotovelo + ombro" ) );
            Serial.println( F( "  mover <junta> <ang>    move para o angulo" ) );
            Serial.println( F( "  passo <junta> <+-n>    ajuste fino" ) );
            Serial.println( F( "  inicio                 posicao inicial" ) );
            Serial.println( F( "  Juntas: base, ombro, cotovelo, garra" ) );
            Serial.println( F( "          (ou b, o, c, g)" ) );
            ui::title( F( "CONFIGURAR" ) );
            Serial.println( F( "  configurar [parte]     guia da Torre de Hanoi:" ) );
            Serial.println( F( "      poses, torres, garra, niveis, acima" ) );
            Serial.println( F( "  listar                 mostra tudo" ) );
            Serial.println( F( "  set <nome> <valor>     altera um item" ) );
            Serial.println( F( "  set co.comp <%>        ombro no co (100=igual)" ) );
            Serial.println( F( "  capturar <alvo>        guarda a posicao atual:" ) );
            Serial.println( F( "      torre 1-3, elevado," ) );
            Serial.println( F( "      inicial, aberta, fechada," ) );
            Serial.println( F( "      nivel <torre 1-3> <nivel 0-1>," ) );
            Serial.println( F( "      acima <torre 1-3>" ) );
            Serial.println( F( "  salvar | carregar      grava ou le a EEPROM" ) );
            Serial.println( F( "  padrao                 valores de fabrica" ) );
            ui::title( F( "OPERAR" ) );
            Serial.println( F( "  p | status             angulos atuais" ) );
            Serial.println( F( "  segurar | relaxar      com/sem torque parado" ) );
            Serial.println( F( "  hanoi                  Torre de Hanoi completa" ) );
            Serial.println( F( "  hanoi 1 | 2 | 3        um movimento por vez" ) );
            Serial.println( F( "  parar                  PARADA DE EMERGENCIA" ) );
        }
    } // namespace

    command_processor::command_processor( core::config::settings_t  &settings,
                                          core::movement::robot_arm &arm,
                                          serial_console            &console )
        : settings( settings ), arm( arm ), console( console ), wizard( settings, arm )
    {
    }

    void command_processor::execute( char *line )
    {
        char *state = nullptr;

        const char *command = strtok_r( line, " ", &state );
        if ( command == nullptr )
        {
            return;
        }

        const char       *first  = strtok_r( nullptr, " ", &state );
        const char       *second = strtok_r( nullptr, " ", &state );
        const char       *third  = strtok_r( nullptr, " ", &state );
        const arguments_t args{ first, second, third };

        this->arm.clear_stop( ); // a new command re-enables motion

        if ( equals( command, serial_console::STOP_COMMAND ) )
        {
            ui::warn( F( "Nada em movimento" ) );
        }
        else if ( equals( command, "ajuda" ) )
        {
            print_help( );
        }
        else if ( !this->wizard.run( command, args ) &&
                  !app::movement::run_movement_command( command, args, this->arm, this->settings, this->console ) &&
                  !app::config::run_config_command( command, args, this->settings, this->arm ) )
        {
            ui::error( F( "Comando invalido. Digite: ajuda" ) );
        }
    }
} // namespace app::menu