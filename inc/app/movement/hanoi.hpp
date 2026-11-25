/*!
 * @file hanoi.hpp
 * @brief Tower of Hanoi sequence with 2 disks.
 */
#ifndef INC_APP_MOVEMENT_HANOI_HPP
#define INC_APP_MOVEMENT_HANOI_HPP

#include "app/menu/serial_console.hpp"
#include "core/movement/robot_arm.hpp"
#include "core/config/settings.hpp"

namespace app::movement
{
    /*!
     * Counts down, takes both disks from Tower 1 to Tower 3 and goes home.
     * Any line received during the countdown cancels the run.
     */
    void run_hanoi( core::movement::robot_arm &arm, const core::config::settings_t &settings,
                    app::menu::serial_console &console );
} // namespace app::movement

#endif // !INC_APP_MOVEMENT_HANOI_HPP