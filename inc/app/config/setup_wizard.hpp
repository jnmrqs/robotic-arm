/*!
 * @file setup_wizard.hpp
 * @brief Guided Tower of Hanoi configuration, whole or one part at a time.
 *
 * The wizard never moves the arm: the user positions it with the usual commands
 * and sends "ok" to capture each step.
 */
#ifndef INC_APP_CONFIG_SETUP_WIZARD_HPP
#define INC_APP_CONFIG_SETUP_WIZARD_HPP

#include <stdint.h>

#include "app/menu/arguments.hpp"
#include "core/config/settings.hpp"
#include "core/movement/robot_arm.hpp"

namespace app::config
{
    class setup_wizard
    {
      public:
        setup_wizard( core::config::settings_t &settings, const core::movement::robot_arm &arm );

        /*!
         * Handles "configurar [parte]" and, while a step is open, "ok", "pular", "voltar"
         * and "sair". Returns false if @p command is none of them.
         */
        [[nodiscard]] bool run( const char *command, const app::menu::arguments_t &args );

      private:
        void start( const char *part_name );
        void capture_step( );
        void advance( );
        void print_step( ) const;

        core::config::settings_t        &settings;
        const core::movement::robot_arm &arm;

        // Steps [first, end) are being configured. Closed when current == end
        uint8_t first   = 0;
        uint8_t current = 0;
        uint8_t end     = 0;
    };
} // namespace app::config

#endif // !INC_APP_CONFIG_SETUP_WIZARD_HPP
