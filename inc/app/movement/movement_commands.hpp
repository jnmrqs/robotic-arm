/*!
 * @file movement_commands.hpp
 * @brief Serial commands that move the arm or report where it is.
 */
#ifndef INC_APP_MOVEMENT_MOVEMENT_COMMANDS_HPP
#define INC_APP_MOVEMENT_MOVEMENT_COMMANDS_HPP

#include <stdint.h>

#include "app/menu/arguments.hpp"
#include "app/menu/serial_console.hpp"
#include "core/config/settings.hpp"
#include "core/movement/robot_arm.hpp"

namespace app::movement
{
    inline constexpr const char *JOINT_NAMES[ core::config::JOINT_COUNT ] = { "base", "ombro", "cotovelo", "garra" };

    // Same order as MOVEMENT_COMMANDS
    enum class movement_command_t : uint8_t
    {
        angles,
        status,
        move,
        step,
        home,
        hold,
        relax,
        hanoi
    };

    inline constexpr const char *MOVEMENT_COMMANDS[] = { "p",      "status",  "mover",   "passo",
                                                         "inicio", "segurar", "relaxar", "hanoi" };

    /*! Returns false if @p command is not a movement command. */
    [[nodiscard]] bool run_movement_command( const char *command, const app::menu::arguments_t &args,
                                             core::movement::robot_arm &arm, const core::config::settings_t &settings,
                                             app::menu::serial_console &console );
} // namespace app::movement

#endif // !INC_APP_MOVEMENT_MOVEMENT_COMMANDS_HPP