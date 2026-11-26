/*!
 * @file parameters.hpp
 * @brief Names, types and valid ranges of every setting editable by serial.
 */
#ifndef INC_APP_CONFIG_PARAMETERS_HPP
#define INC_APP_CONFIG_PARAMETERS_HPP

#include <stdint.h>

#include "core/config/settings.hpp"

namespace app::config
{
    enum class parameter_type_t : uint8_t
    {
        angle,
        milliseconds,
        flag,
        pin,
        percent
    };

    struct parameter_t
    {
        char             name[ 18 ];
        uint8_t          offset; // position of the field inside settings_t
        parameter_type_t type;
        uint16_t         lower;
        uint16_t         upper;
    };

    namespace parameters
    {
        [[nodiscard]] uint8_t     count( );
        [[nodiscard]] parameter_t at( uint8_t index );
        [[nodiscard]] bool        find( const char *name, parameter_t &found );
        [[nodiscard]] uint16_t    read( const core::config::settings_t &settings, const parameter_t &parameter );

        /*! Rejects out of range values, inverted limits and two joints sharing a pin. */
        [[nodiscard]] bool write( core::config::settings_t &settings, const parameter_t &parameter, long value );
    } // namespace parameters
} // namespace app::config

#endif // !INC_APP_CONFIG_PARAMETERS_HPP