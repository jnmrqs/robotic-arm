/*!
 * @file settings.hpp
 * @brief Everything that can be tuned at runtime.
 */
#ifndef INC_CORE_CONFIG_SETTINGS_HPP
#define INC_CORE_CONFIG_SETTINGS_HPP

#include <stdint.h>

namespace core::config
{
    enum class joint_id_t : uint8_t
    {
        base,
        shoulder,
        elbow,
        gripper
    };

    enum class tower_t : uint8_t
    {
        first,
        second,
        third
    };

    enum class level_t : uint8_t
    {
        bottom,
        top
    };

    constexpr uint8_t JOINT_COUNT = 4;
    constexpr uint8_t TOWER_COUNT = 3;
    constexpr uint8_t LEVEL_COUNT = 2;

    struct disk_position_t
    {
        tower_t tower;
        level_t level;
    };

    template<typename enum_t> constexpr uint8_t index_of( enum_t value )
    {
        return static_cast<uint8_t>( value );
    }

    struct range_t
    {
        uint8_t lower;
        uint8_t upper;

        constexpr uint8_t clamp( int value ) const
        {
            return value < lower ? lower : ( value > upper ? upper : static_cast<uint8_t>( value ) );
        }
    };

    struct arm_pose_t
    {
        uint8_t shoulder;
        uint8_t elbow;
    };

    struct home_pose_t
    {
        uint8_t    base;
        arm_pose_t arm;
    };

    // Stored byte by byte in EEPROM: bump the version in settings_store.cpp
    // whenever this layout changes.
    struct settings_t
    {
        range_t     limits[ JOINT_COUNT ];
        home_pose_t home;
        uint8_t     gripper_open;
        uint8_t     gripper_closed;
        arm_pose_t  raised;
        uint8_t     towers[ TOWER_COUNT ];
        arm_pose_t  levels[ TOWER_COUNT ][ LEVEL_COUNT ]; // per tower: they are not equally far
        uint16_t    ms_per_degree;
        uint16_t    gripper_delay_ms;
        uint16_t    startup_delay_ms;
        uint16_t    safety_delay_ms;
        bool        auto_start;
        uint8_t     pins[ JOINT_COUNT ]; // only applied on startup
        uint8_t     coupling_percent;    // shoulder travel per elbow travel in "co", 100 = equal
        arm_pose_t  above[ TOWER_COUNT ]; // per tower: holding a disk just lifted off the pin
    };
} // namespace core::config

#endif // !INC_CORE_CONFIG_SETTINGS_HPP