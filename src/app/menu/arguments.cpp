#include "app/menu/arguments.hpp"

#include <stdlib.h>
#include <string.h>

namespace app::menu
{
    bool equals( const char *word, const char *expected )
    {
        return word != nullptr && strcmp( word, expected ) == 0;
    }

    bool parse_number( const char *word, long &number )
    {
        if ( word == nullptr || *word == '\0' )
        {
            return false;
        }

        char *end = nullptr;
        number    = strtol( word, &end, 10 );

        return *end == '\0';
    }
} // namespace app::menu