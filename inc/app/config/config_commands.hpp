/*!
 * @file config_commands.hpp
 * @brief Serial commands that show, change, capture and persist the settings.
 */
#ifndef INC_APP_CONFIG_CONFIG_COMMANDS_HPP
#define INC_APP_CONFIG_CONFIG_COMMANDS_HPP

#include <stdint.h>

#include "app/menu/arguments.hpp"
#include "core/config/settings.hpp"
#include "core/movement/robot_arm.hpp"

namespace app::config
{
    // Same order as CAPTURE_TARGETS
    enum class capture_target_t : uint8_t
    {
        tower,
        level,
        above,
        raised,
        home,
        gripper_open,
        gripper_closed
    };

    inline constexpr const char *CAPTURE_TARGETS[] = { "torre", "nivel", "acima", "elevado", "inicial", "aberta", "fechada" };

    // Same order as CONFIG_COMMANDS
    enum class config_command_t : uint8_t
    {
        capture,
        list,
        set,
        save,
        load,
        restore_defaults
    };

    inline constexpr const char *CONFIG_COMMANDS[] = { "capturar", "listar", "set", "salvar", "carregar", "padrao" };

    /*! Returns false if @p command is not a configuration command. */
    [[nodiscard]] bool run_config_command( const char *command, const app::menu::arguments_t &args,
                                           core::config::settings_t &settings, const core::movement::robot_arm &arm );
} // namespace app::config

#endif // !INC_APP_CONFIG_CONFIG_COMMANDS_HPP