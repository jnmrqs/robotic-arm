#include "app/menu/command_processor.hpp"

#include <Arduino.h>
#include <string.h>

#include "app/config/config_commands.hpp"
#include "app/movement/movement_commands.hpp"

namespace app::menu
{
    namespace
    {
        void print_help( )
        {
            Serial.println( F( "Juntas: base, ombro, cotovelo, garra (ou b, o, c, g)" ) );
            Serial.println( F( "  b120                 atalho para mover" ) );
            Serial.println( F( "  mover <junta> <ang>  move para o angulo" ) );
            Serial.println( F( "  passo <junta> <+-n>  ajuste fino" ) );
            Serial.println( F( "  p | status           angulos atuais" ) );
            Serial.println( F( "  inicio               vai para a posicao inicial" ) );
            Serial.println( F( "  relaxar | segurar    sem sinal (padrao) ou com torque quando parado" ) );
            Serial.println( F( "  capturar <alvo>      usa a posicao atual: torre 1-3, nivel 0-1," ) );
            Serial.println( F( "                       elevado, inicial, aberta, fechada" ) );
            Serial.println( F( "  listar               mostra a configuracao" ) );
            Serial.println( F( "  set <nome> <valor>   altera um item" ) );
            Serial.println( F( "  salvar | carregar    grava ou le a EEPROM" ) );
            Serial.println( F( "  padrao               volta aos valores de fabrica" ) );
            Serial.println( F( "  hanoi                executa a Torre de Hanoi" ) );
            Serial.println( F( "  parar                PARADA DE EMERGENCIA" ) );
        }
    } // namespace

    command_processor::command_processor( core::config::settings_t  &settings,
                                          core::movement::robot_arm &arm,
                                          serial_console            &console )
        : settings( settings ), arm( arm ), console( console )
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
        const arguments_t args{ first, second };

        this->arm.clear_stop( ); // a new command re-enables motion

        if ( equals( command, serial_console::STOP_COMMAND ) )
        {
            Serial.println( F( "Nada em movimento" ) );
        }
        else if ( equals( command, "ajuda" ) )
        {
            print_help( );
        }
        else if ( !app::movement::run_movement_command( command, args, this->arm, this->settings, this->console ) &&
                  !app::config::run_config_command( command, args, this->settings, this->arm ) )
        {
            Serial.println( F( "Comando invalido. Digite: ajuda" ) );
        }
    }
} // namespace app::menu