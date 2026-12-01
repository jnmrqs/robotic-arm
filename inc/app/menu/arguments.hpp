/*!
 * @file arguments.hpp
 * @brief The words typed after a command, and how to read them.
 */
#ifndef INC_APP_MENU_ARGUMENTS_HPP
#define INC_APP_MENU_ARGUMENTS_HPP

#include <stddef.h>

namespace app::menu
{
    struct arguments_t
    {
        const char *first;
        const char *second;
        const char *third;
    };

    [[nodiscard]] bool equals( const char *word, const char *expected );

    /*! Accepts only a whole number: "12a" and "" are rejected. */
    [[nodiscard]] bool parse_number( const char *word, long &number );

    /*! Looks @p word up in @p names. @p enum_t must list its values in the same order. */
    template<typename enum_t, size_t size>
    [[nodiscard]] bool find_word( const char *word, const char *const ( &names )[ size ], enum_t &found )
    {
        for ( size_t i = 0; i < size; ++i )
        {
            if ( equals( word, names[ i ] ) )
            {
                found = static_cast<enum_t>( i );
                return true;
            }
        }
        return false;
    }
} // namespace app::menu

#endif // !INC_APP_MENU_ARGUMENTS_HPP