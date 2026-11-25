#include "app/config/config_commands.hpp"

#include <Arduino.h>

#include "app/config/parameters.hpp"
#include "core/config/settings_store.hpp"
#include "core/config/config.hpp"

namespace app::config
{
    namespace
    {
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
            Serial.print( parameter.name );
            Serial.print( '=' );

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
                Serial.println( F( "Uso: set <nome> <valor>. Veja os nomes com: listar" ) );
                return;
            }

            const bool is_pin = parameter.type == parameter_type_t::pin;
            if ( !parameters::write( settings, parameter, value ) )
            {
                Serial.println( is_pin ? F( "Pino invalido ou em uso. Use 2 a 13 ou A0 a A5" )
                                       : F( "Valor fora da faixa (ou min maior que max)" ) );
                return;
            }

            print_parameter( parameter, parameters::read( settings, parameter ) );
            if ( is_pin )
            {
                Serial.println( F( "Vale apos: salvar e reiniciar a placa" ) );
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
                    if ( !has_number || number < 0 || number >= core::config::LEVEL_COUNT )
                    {
                        return false;
                    }

                    settings.levels[ number ] = pose;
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
                Serial.println( F( "Capturado. Use salvar para gravar" ) );
                return;
            }

            Serial.println( F( "Uso: capturar torre 1-3 | nivel 0-1 | elevado | inicial | aberta | fechada" ) );
        }

        void print_parameters( const core::config::settings_t &settings )
        {
            for ( uint8_t i = 0; i < parameters::count( ); ++i )
            {
                const parameter_t parameter = parameters::at( i );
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
                Serial.println( F( "Salvo na EEPROM" ) );
            }
            break;

            case config_command_t::load:
            {
                Serial.println( core::config::settings_store::load( settings ) ? F( "Configuracao carregada" )
                                                                               : F( "Nada salvo na EEPROM" ) );
            }
            break;

            case config_command_t::restore_defaults:
            {
                settings = core::config::DEFAULT_SETTINGS;
                Serial.println( F( "Padrao restaurado. Use salvar para gravar" ) );
            }
            break;
        }

        return true;
    }
} // namespace app::config