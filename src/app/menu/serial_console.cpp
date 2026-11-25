#include "app/menu/serial_console.hpp"

#include <string.h>

namespace app::menu
{
    char *serial_console::read_line( )
    {
        while ( Serial.available( ) )
        {
            const char received       = static_cast<char>( Serial.read( ) );
            const bool is_end_of_line = received == '\n' || received == '\r';

            if ( !is_end_of_line )
            {
                if ( this->length < CAPACITY - 1 )
                {
                    this->buffer[ this->length++ ] = received;
                }
                else
                {
                    this->overflowed = true;
                }
                continue;
            }

            const bool is_usable = this->length > 0 && !this->overflowed;
            if ( this->overflowed )
            {
                Serial.println( F( "Comando muito longo" ) );
            }

            this->buffer[ this->length ] = '\0';
            this->length                 = 0;
            this->overflowed             = false;

            if ( is_usable )
            {
                return this->buffer;
            }
        }

        return nullptr;
    }

    bool serial_console::is_stop_requested( )
    {
        const char *line = read_line( );
        if ( line == nullptr )
        {
            return false;
        }

        if ( strcmp( line, STOP_COMMAND ) != 0 )
        {
            Serial.println( F( "Em movimento: apenas 'parar' e aceito" ) );
            return false;
        }

        Serial.println( F( "PARADA DE EMERGENCIA" ) );
        return true;
    }
} // namespace app::menu