#include "app/config/config_commands.hpp"

#include <Arduino.h>
#include <string.h>

#include "app/config/parameters.hpp"
#include "app/menu/ui.hpp"
#include "core/config/settings_store.hpp"
#include "core/config/config.hpp"

namespace app::config
{
    namespace
    {
        namespace ui = app::menu::ui;

        /*! Pins may be written as numbers or as analog names, e.g. "a0". */
        bool parse_value( const char *word, parameter_type_t type, long &value )
        {
            const bool is_analog_name =
                type == parameter_type_t::pin && word != nullptr && ( word[ 0 ] == 'a' || word[ 0 ] == 'A' );
            if ( !is_analog_name )
            {
                return app::menu::parse_number( word, value );
            }

            if ( !app::menu::parse_number( word + 1, value ) || value < 0 || value > A5 - A0 )
            {
                return false;
            }

            value += A0;
            return true;
        }

        void print_parameter( const parameter_t &parameter, uint16_t value )
        {
            Serial.print( F( "  " ) );
            ui::pad( Serial.print( parameter.name ), 18 );
            Serial.print( F( "= " ) );

            if ( parameter.type == parameter_type_t::pin && value >= A0 )
            {
                Serial.print( 'A' );
                value -= A0;
            }

            Serial.println( value );
        }

        void set( core::config::settings_t &settings, const app::menu::arguments_t &args )
        {
            parameter_t parameter;

            long value = 0;
            if ( args.first == nullptr || !parameters::find( args.first, parameter ) ||
                 !parse_value( args.second, parameter.type, value ) )
            {
                ui::error( F( "Uso: set <nome> <valor>. Veja os nomes com: listar" ) );
                return;
            }

            const bool is_pin = parameter.type == parameter_type_t::pin;
            if ( !parameters::write( settings, parameter, value ) )
            {
                ui::error( is_pin ? F( "Pino invalido ou em uso. Use 2 a 13 ou A0 a A5" )
                                  : F( "Valor fora da faixa (ou min maior que max)" ) );
                return;
            }

            ui::ok( F( "Alterado. Use salvar para gravar" ) );
            print_parameter( parameter, parameters::read( settings, parameter ) );
            if ( is_pin )
            {
                ui::warn( F( "Vale apos: salvar e reiniciar a placa" ) );
            }
        }

        bool capture_target( core::config::settings_t &settings, const app::menu::arguments_t &args,
                             const core::movement::robot_arm &arm )
        {
            capture_target_t target;
            if ( !app::menu::find_word( args.first, CAPTURE_TARGETS, target ) )
                return false;

            const core::config::arm_pose_t pose = { arm.angle_of( core::config::joint_id_t::shoulder ),
                                                    arm.angle_of( core::config::joint_id_t::elbow ) };

            const uint8_t base       = arm.angle_of( core::config::joint_id_t::base );
            const uint8_t gripper    = arm.angle_of( core::config::joint_id_t::gripper );
            long          number     = 0;
            const bool    has_number = app::menu::parse_number( args.second, number );

            switch ( target )
            {
                case capture_target_t::tower:
                {
                    if ( !has_number || number < 1 || number > core::config::TOWER_COUNT )
                    {
                        return false;
                    }

                    settings.towers[ number - 1 ] = base;
                }
                break;

                case capture_target_t::level:
                {
                    long level = 0;
                    if ( !has_number || number < 1 || number > core::config::TOWER_COUNT ||
                         !app::menu::parse_number( args.third, level ) || level < 0 ||
                         level >= core::config::LEVEL_COUNT )
                    {
                        return false;
                    }

                    settings.levels[ number - 1 ][ level ] = pose;
                }
                break;

                case capture_target_t::above:
                {
                    if ( !has_number || number < 1 || number > core::config::TOWER_COUNT )
                    {
                        return false;
                    }

                    settings.above[ number - 1 ] = pose;
                }
                break;

                case capture_target_t::raised:
                {
                    settings.raised = pose;
                }
                break;

                case capture_target_t::home:
                {
                    settings.home = { base, pose };
                }
                break;

                case capture_target_t::gripper_open:
                {
                    settings.gripper_open = gripper;
                }
                break;

                case capture_target_t::gripper_closed:
                {
                    settings.gripper_closed = gripper;
                }
                break;
            }

            return true;
        }

        void capture( core::config::settings_t &settings, const app::menu::arguments_t &args,
                      const core::movement::robot_arm &arm )
        {
            if ( capture_target( settings, args, arm ) )
            {
                ui::ok( F( "Capturado. Use salvar para gravar" ) );
                return;
            }

            ui::error( F( "Uso: capturar torre 1-3 | nivel 1-3 0-1 | acima 1-3 | elevado | inicial | aberta | fechada" ) );
        }

        // A title goes before the first parameter of each group in the table
        void print_group_title( const char *name )
        {
            if ( strcmp_P( name, PSTR( "base.min" ) ) == 0 )
            {
                ui::title( F( "LIMITES" ) );
            }
            else if ( strcmp_P( name, PSTR( "inicial.base" ) ) == 0 )
            {
                ui::title( F( "POSICOES" ) );
            }
            else if ( strcmp_P( name, PSTR( "vel" ) ) == 0 )
            {
                ui::title( F( "AJUSTES" ) );
            }
            else if ( strcmp_P( name, PSTR( "pino.base" ) ) == 0 )
            {
                ui::title( F( "PINOS" ) );
            }
        }

        void print_parameters( const core::config::settings_t &settings )
        {
            for ( uint8_t i = 0; i < parameters::count( ); ++i )
            {
                const parameter_t parameter = parameters::at( i );
                print_group_title( parameter.name );
                print_parameter( parameter, parameters::read( settings, parameter ) );
            }
        }
    } // namespace

    bool run_config_command( const char *command, const app::menu::arguments_t &args,
                             core::config::settings_t &settings, const core::movement::robot_arm &arm )
    {
        config_command_t found;
        if ( !app::menu::find_word( command, CONFIG_COMMANDS, found ) )
        {
            return false;
        }

        switch ( found )
        {
            case config_command_t::capture:
            {
                capture( settings, args, arm );
            }
            break;

            case config_command_t::list:
            {
                print_parameters( settings );
            }
            break;

            case config_command_t::set:
            {
                set( settings, args );
            }
            break;

            case config_command_t::save:
            {
                core::config::settings_store::save( settings );
                ui::ok( F( "Salvo na EEPROM" ) );
            }
            break;

            case config_command_t::load:
            {
                if ( core::config::settings_store::load( settings ) )
                {
                    ui::ok( F( "Configuracao carregada" ) );
                }
                else
                {
                    ui::warn( F( "Nada salvo na EEPROM" ) );
                }
            }
            break;

            case config_command_t::restore_defaults:
            {
                settings = core::config::DEFAULT_SETTINGS;
                ui::ok( F( "Padrao restaurado. Use salvar para gravar" ) );
            }
            break;
        }

        return true;
    }
} // namespace app::config