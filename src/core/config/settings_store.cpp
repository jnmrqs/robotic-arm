#include "core/config/settings_store.hpp"

#include <Arduino.h>
#include <EEPROM.h>
#include <stddef.h>
#include <string.h>

#include "core/config/config.hpp"

namespace core::config
{
    namespace
    {
        // Fletcher-16: detects blank or corrupted EEPROM
        uint16_t checksum_of( const void *data, size_t size )
        {
            const auto *bytes = static_cast<const uint8_t *>( data );
            uint16_t    low   = 0;
            uint16_t    high  = 0;

            for ( size_t i = 0; i < size; ++i )
            {
                low  = ( low + bytes[ i ] ) % 255;
                high = ( high + low ) % 255;
            }
            return static_cast<uint16_t>( ( high << 8 ) | low );
        }

        // Layout of versions 2 and 3: the same level poses for every tower.
        // Version 2 ends before coupling_percent.
        struct legacy_settings_t
        {
            range_t     limits[ JOINT_COUNT ];
            home_pose_t home;
            uint8_t     gripper_open;
            uint8_t     gripper_closed;
            arm_pose_t  raised;
            uint8_t     towers[ TOWER_COUNT ];
            arm_pose_t  levels[ LEVEL_COUNT ];
            uint16_t    ms_per_degree;
            uint16_t    gripper_delay_ms;
            uint16_t    startup_delay_ms;
            uint16_t    safety_delay_ms;
            bool        auto_start;
            uint8_t     pins[ JOINT_COUNT ];
            uint8_t     coupling_percent;
        };

        // Keeps a calibration saved by an older version: its levels are copied to all towers
        bool load_legacy( uint8_t version, settings_t &settings )
        {
            if ( version != 2 && version != 3 )
            {
                return false;
            }

            const size_t size    = version == 2 ? offsetof( legacy_settings_t, coupling_percent )
                                                : sizeof( legacy_settings_t );
            const int    address = settings_store::ADDRESS + offsetof( settings_store::record_t, settings );

            legacy_settings_t old;
            EEPROM.get( address, old );

            uint16_t saved_checksum = 0;
            EEPROM.get( address + size, saved_checksum );
            if ( saved_checksum != checksum_of( &old, size ) )
            {
                return false;
            }

            memcpy( settings.limits, old.limits, sizeof( old.limits ) );
            settings.home           = old.home;
            settings.gripper_open   = old.gripper_open;
            settings.gripper_closed = old.gripper_closed;
            settings.raised         = old.raised;
            memcpy( settings.towers, old.towers, sizeof( old.towers ) );
            for ( auto &tower_levels : settings.levels )
            {
                memcpy( tower_levels, old.levels, sizeof( old.levels ) );
            }
            settings.ms_per_degree    = old.ms_per_degree;
            settings.gripper_delay_ms = old.gripper_delay_ms;
            settings.startup_delay_ms = old.startup_delay_ms;
            settings.safety_delay_ms  = old.safety_delay_ms;
            settings.auto_start       = old.auto_start;
            memcpy( settings.pins, old.pins, sizeof( old.pins ) );
            settings.coupling_percent = version == 2 ? DEFAULT_SETTINGS.coupling_percent : old.coupling_percent;
            for ( arm_pose_t &pose : settings.above )
            {
                pose = old.raised;
            }

            return true;
        }

        // Version 4 is the current layout without the poses above the pins. They start at the
        // raised pose, which keeps the old behavior: retract right after picking.
        bool load_version_4( settings_t &settings )
        {
            constexpr size_t size    = offsetof( settings_t, above );
            const int        address = settings_store::ADDRESS + offsetof( settings_store::record_t, settings );

            settings_t old;
            EEPROM.get( address, old );

            uint16_t saved_checksum = 0;
            EEPROM.get( address + size, saved_checksum );
            if ( saved_checksum != checksum_of( &old, size ) )
            {
                return false;
            }

            for ( arm_pose_t &pose : old.above )
            {
                pose = old.raised;
            }

            settings = old;
            return true;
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

            if ( record.version == 4 )
            {
                return load_version_4( settings );
            }

            if ( record.version != VERSION )
            {
                return load_legacy( record.version, settings );
            }

            if ( record.checksum != checksum_of( &record.settings, sizeof( settings_t ) ) )
            {
                return false;
            }

            settings = record.settings;
            return true;
        }

        void save( const settings_t &settings )
        {
            const record_t record{ MAGIC, VERSION, settings, checksum_of( &settings, sizeof( settings_t ) ) };
            EEPROM.put( ADDRESS, record ); // only rewrites the bytes that changed
        }
    } // namespace settings_store
} // namespace core::config