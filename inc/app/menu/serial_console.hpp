/*!
 * @file serial_console.hpp
 * @brief Non-blocking line reader for the serial port.
 */
#ifndef INC_APP_MENU_SERIAL_CONSOLE_HPP
#define INC_APP_MENU_SERIAL_CONSOLE_HPP

#include <Arduino.h>
#include "core/movement/stop_signal.hpp"

namespace app::menu
{
    class serial_console : public core::movement::stop_signal
    {
      public:
        static constexpr const char *STOP_COMMAND = "parar";

        /*! Consumes pending input: other commands are rejected while moving. */
        [[nodiscard]] bool is_stop_requested( ) override;

        /*!
         * Returns a complete non-empty line, or nullptr if none is ready yet.
         * The line is only valid until the next call.
         */
        [[nodiscard]] char *read_line( );

      private:
        static constexpr uint8_t CAPACITY = 48;

        char    buffer[ CAPACITY ] = { };
        uint8_t length             = 0;
        bool    overflowed         = false;
    };
} // namespace app::menu

#endif // !INC_APP_MENU_SERIAL_CONSOLE_HPP