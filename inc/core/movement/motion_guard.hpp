/*!
 * @file motion_guard.hpp
 * @brief Latches an emergency stop and provides interruptible waits.
 */
#ifndef INC_CORE_MOVEMENT_MOTION_GUARD_HPP
#define INC_CORE_MOVEMENT_MOTION_GUARD_HPP

#include <stdint.h>

#include "core/movement/stop_signal.hpp"

namespace core::movement
{
    class motion_guard
    {
      public:
        explicit motion_guard( stop_signal &signal );

        /*! Waits while watching for a stop. Returns false if stopped. */
        bool wait( uint16_t duration_ms );

        [[nodiscard]] bool is_stopped( ) const;

        /*! Allows motion again after a stop. */
        void reset( );

      private:
        stop_signal &stop_source;
        bool         stopped = false;
    };
} // namespace core::movement

#endif // !INC_CORE_MOVEMENT_MOTION_GUARD_HPP