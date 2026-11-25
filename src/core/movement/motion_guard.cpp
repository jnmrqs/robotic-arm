#include "core/movement/motion_guard.hpp"

#include <Arduino.h>

namespace core::movement
{
    motion_guard::motion_guard( stop_signal &signal ) : stop_source( signal )
    {
    }

    bool motion_guard::wait( uint16_t duration_ms )
    {
        const uint32_t start = millis( );

        do
        {
            this->stopped = this->stopped || this->stop_source.is_stop_requested( );
        } while ( !this->stopped && millis( ) - start < duration_ms );

        return !this->stopped;
    }

    bool motion_guard::is_stopped( ) const
    {
        return this->stopped;
    }

    void motion_guard::reset( )
    {
        this->stopped = false;
    }
} // namespace core::movement