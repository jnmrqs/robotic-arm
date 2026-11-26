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
    /*! Disk moves needed to solve the puzzle. */
    inline constexpr uint8_t HANOI_MOVES = 3;

    /*!
     * Counts down, takes both disks from Tower 1 to Tower 3 and goes home.
     * Any line received during the countdown cancels the run.
     *
     * @param part 1 to HANOI_MOVES runs only that move, expecting the disks where the previous
     *             ones leave them. 0 runs them all.
     */
    void run_hanoi( core::movement::robot_arm &arm, const core::config::settings_t &settings,
                    app::menu::serial_console &console, uint8_t part = 0 );
} // namespace app::movement

#endif // !INC_APP_MOVEMENT_HANOI_HPP