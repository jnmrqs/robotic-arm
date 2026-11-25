/*!
 * @file settings_store.hpp
 * @brief Persists the settings in EEPROM.
 */
#ifndef INC_CORE_CONFIG_SETTINGS_STORE_HPP
#define INC_CORE_CONFIG_SETTINGS_STORE_HPP

#include "core/config/settings.hpp"

namespace core::config
{
    namespace settings_store
    {
        inline constexpr int      ADDRESS = 0;
        inline constexpr uint16_t MAGIC   = 0xB4A1;
        inline constexpr uint8_t  VERSION = 2;

        /*! Layout of what is written to the EEPROM. */
        struct record_t
        {
            uint16_t   magic;
            uint8_t    version;
            settings_t settings;
            uint16_t   checksum;
        };

        /*! Fills @p settings with the saved data. Leaves it untouched if there is none. */
        [[nodiscard]] bool load( settings_t &settings );

        void save( const settings_t &settings );
    } // namespace settings_store
} // namespace core::config

#endif // !INC_CORE_CONFIG_SETTINGS_STORE_HPP