#include "app/config/setup_wizard.hpp"

#include <Arduino.h>

#include "app/config/config_commands.hpp"
#include "app/menu/ui.hpp"

namespace app::config
{
    namespace
    {
        namespace ui = app::menu::ui;

        // Same order as PART_NAMES
        enum class part_t : uint8_t
        {
            poses,
            towers,
            gripper,
            levels,
            above
        };

        const char *const PART_NAMES[] = { "poses", "torres", "garra", "niveis", "acima" };

        struct step_t
        {
            part_t part;
            char   target[ 8 ]; // arguments of the "capturar" command
            char   number[ 2 ];
            char   level[ 2 ];
            char   hint[ 56 ];
        };

        // Steps of the same part must stay together
        const step_t STEPS[] PROGMEM = {
            { part_t::poses, "elevado", "", "", "Braco erguido, por cima das torres e dos discos" },
            { part_t::poses, "inicial", "", "", "Posicao de repouso, sem encostar em nada" },
            { part_t::towers, "torre", "1", "", "Braco erguido, base alinhada com a torre 1" },
            { part_t::towers, "torre", "2", "", "Braco erguido, base alinhada com a torre 2" },
            { part_t::towers, "torre", "3", "", "Braco erguido, base alinhada com a torre 3" },
            { part_t::gripper, "aberta", "", "", "Garra aberta o bastante para passar pelo disco" },
            { part_t::gripper, "fechada", "", "", "Garra segurando o disco, sem forcar" },
            { part_t::levels, "nivel", "1", "0", "Torre 1, disco de baixo (cotovelo, depois ombro)" },
            { part_t::levels, "nivel", "1", "1", "Torre 1, disco de cima (cotovelo, depois ombro)" },
            { part_t::levels, "nivel", "2", "0", "Torre 2, onde o hanoi 3 pega (cotovelo, depois ombro)" },
            { part_t::levels, "nivel", "2", "1", "Torre 2, onde o hanoi 1 larga (cotovelo, depois ombro)" },
            { part_t::levels, "nivel", "3", "0", "Torre 3, disco de baixo (cotovelo, depois ombro)" },
            { part_t::levels, "nivel", "3", "1", "Torre 3, disco de cima (cotovelo, depois ombro)" },
            { part_t::above, "acima", "1", "", "Torre 1, disco fora do pino (ombro, depois cotovelo)" },
            { part_t::above, "acima", "2", "", "Torre 2, disco fora do pino (ombro, depois cotovelo)" },
            { part_t::above, "acima", "3", "", "Torre 3, disco fora do pino (ombro, depois cotovelo)" },
        };

        constexpr uint8_t STEP_COUNT = sizeof( STEPS ) / sizeof( STEPS[ 0 ] );

        step_t step_at( uint8_t index )
        {
            step_t step;
            memcpy_P( &step, &STEPS[ index ], sizeof( step_t ) );
            return step;
        }
    } // namespace

    setup_wizard::setup_wizard( core::config::settings_t &settings, const core::movement::robot_arm &arm )
        : settings( settings ), arm( arm )
    {
    }

    bool setup_wizard::run( const char *command, const app::menu::arguments_t &args )
    {
        if ( app::menu::equals( command, "configurar" ) )
        {
            start( args.first );
            return true;
        }

        if ( this->current >= this->end )
        {
            return false;
        }

        if ( app::menu::equals( command, "ok" ) )
        {
            capture_step( );
        }
        else if ( app::menu::equals( command, "pular" ) )
        {
            advance( );
        }
        else if ( app::menu::equals( command, "voltar" ) )
        {
            if ( this->current > this->first )
            {
                --this->current;
            }
            print_step( );
        }
        else if ( app::menu::equals( command, "sair" ) )
        {
            this->end = this->current;
            ui::warn( F( "Configuracao encerrada. Use salvar para gravar" ) );
        }
        else
        {
            return false;
        }

        return true;
    }

    void setup_wizard::start( const char *part_name )
    {
        uint8_t from = 0;
        uint8_t to   = STEP_COUNT;

        if ( part_name != nullptr )
        {
            part_t part;
            if ( !app::menu::find_word( part_name, PART_NAMES, part ) )
            {
                ui::error( F( "Uso: configurar [poses | torres | garra | niveis | acima]" ) );
                return;
            }

            while ( step_at( from ).part != part )
            {
                ++from;
            }

            to = from;
            while ( to < STEP_COUNT && step_at( to ).part == part )
            {
                ++to;
            }
        }

        this->first   = from;
        this->current = from;
        this->end     = to;

        ui::title( F( "CONFIGURAR TORRE DE HANOI" ) );
        Serial.println( F( "  Posicione com b/o/c/g, co ou passo. Depois:" ) );
        Serial.println( F( "  ok = guardar   pular   voltar   sair" ) );
        print_step( );
    }

    void setup_wizard::capture_step( )
    {
        const step_t step = step_at( this->current );

        if ( run_config_command( "capturar", { step.target, step.number, step.level }, this->settings, this->arm ) )
        {
            advance( );
        }
    }

    void setup_wizard::advance( )
    {
        ++this->current;
        if ( this->current < this->end )
        {
            print_step( );
            return;
        }

        ui::ok( F( "Configuracao concluida. Use salvar para gravar" ) );
    }

    void setup_wizard::print_step( ) const
    {
        const step_t step = step_at( this->current );

        Serial.println( );
        Serial.print( F( "Passo " ) );
        Serial.print( this->current - this->first + 1 );
        Serial.print( '/' );
        Serial.print( this->end - this->first );
        Serial.print( F( ": " ) );
        Serial.print( step.target );
        Serial.print( ' ' );
        Serial.print( step.number );
        Serial.print( ' ' );
        Serial.println( step.level );
        Serial.print( F( "  " ) );
        Serial.println( step.hint );
    }
} // namespace app::config
