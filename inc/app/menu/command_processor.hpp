/*!
 * @file command_processor.hpp
 * @brief Interprets the serial commands. Send "ajuda" to list them.
 *
 * Serial words and messages are intentionally in Portuguese.
 */
#ifndef INC_APP_MENU_COMMAND_PROCESSOR_HPP
#define INC_APP_MENU_COMMAND_PROCESSOR_HPP

#include "app/config/setup_wizard.hpp"
#include "app/menu/serial_console.hpp"
#include "core/movement/robot_arm.hpp"
#include "core/config/settings.hpp"

namespace app::menu
{
    class command_processor
    {
      public:
        command_processor( core::config::settings_t &settings, core::movement::robot_arm &arm,
                           serial_console &console );

        /*! @param line Modified in place while being split into words. */
        void execute( char *line );

      private:
        core::config::settings_t  &settings;
        core::movement::robot_arm &arm;
        serial_console            &console;
        app::config::setup_wizard  wizard;
    };
} // namespace app::menu

#endif // !INC_APP_MENU_COMMAND_PROCESSOR_HPP