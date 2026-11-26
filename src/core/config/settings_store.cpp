#include "core/config/settings_store.hpp"

#include <Arduino.h>
#include <EEPROM.h>
#include <stddef.h>

#include "core/config/config.hpp"

namespace core::config
{
    namespace
    {
        // Fletcher-16: detects blank or corrupted EEPROM
        uint16_t checksum_of( const settings_t &settings, size_t size = sizeof( settings_t ) )
        {
            const auto *bytes = reinterpret_cast<const uint8_t *>( &settings );
            uint16_t    low   = 0;
            uint16_t    high  = 0;

            for ( size_t i = 0; i < size; ++i )
            {
                low  = ( low + bytes[ i ] ) % 255;
                high = ( high + low ) % 255;
            }
            return static_cast<uint16_t>( ( high << 8 ) | low );
        }

        // Version 2 is the current layout without the last field, so its checksum comes earlier
        bool is_valid_version_2( const settings_store::record_t &record )
        {
            constexpr size_t SIZE = offsetof( settings_t, coupling_percent );

            uint16_t saved_checksum = 0;
            EEPROM.get( settings_store::ADDRESS + offsetof( settings_store::record_t, settings ) + SIZE,
                        saved_checksum );

            return record.version == 2 && saved_checksum == checksum_of( record.settings, SIZE );
        }
    } // namespace

    namespace settings_store
    {
        bool load( settings_t &settings )
        {
            record_t record;
            EEPROM.get( ADDRESS, record );

            if ( record.magic != MAGIC )
            {
                return false;
            }

            if ( record.version == VERSION && record.checksum == checksum_of( record.settings ) )
            {
                settings = record.settings;
                return true;
            }

            if ( is_valid_version_2( record ) )
            {
                settings                  = record.settings; // keeps the calibration saved before "co.comp"
                settings.coupling_percent = DEFAULT_SETTINGS.coupling_percent;
                return true;
            }

            return false;
        }

        void save( const settings_t &settings )
        {
            const record_t record{ MAGIC, VERSION, settings, checksum_of( settings ) };
            EEPROM.put( ADDRESS, record ); // only rewrites the bytes that changed
        }
    } // namespace settings_store
} // namespace core::config