#include "core/config/settings_store.hpp"

#include <Arduino.h>
#include <EEPROM.h>

namespace core::config
{
    namespace
    {
        // Fletcher-16: detects blank or corrupted EEPROM
        uint16_t checksum_of( const settings_t &settings )
        {
            const auto *bytes = reinterpret_cast<const uint8_t *>( &settings );
            uint16_t    low   = 0;
            uint16_t    high  = 0;

            for ( size_t i = 0; i < sizeof( settings_t ); ++i )
            {
                low  = ( low + bytes[ i ] ) % 255;
                high = ( high + low ) % 255;
            }
            return static_cast<uint16_t>( ( high << 8 ) | low );
        }
    } // namespace

    namespace settings_store
    {
        bool load( settings_t &settings )
        {
            record_t record;
            EEPROM.get( ADDRESS, record );

            const bool is_valid =
                record.magic == MAGIC && record.version == VERSION && record.checksum == checksum_of( record.settings );
            if ( is_valid )
            {
                settings = record.settings;
            }
            return is_valid;
        }

        void save( const settings_t &settings )
        {
            const record_t record{ MAGIC, VERSION, settings, checksum_of( settings ) };
            EEPROM.put( ADDRESS, record ); // only rewrites the bytes that changed
        }
    } // namespace settings_store
} // namespace core::config