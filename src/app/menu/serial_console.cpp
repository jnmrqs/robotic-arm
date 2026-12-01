#include "app/menu/serial_console.hpp"

#include <string.h>

#include "app/menu/ui.hpp"

namespace app::menu
{
    namespace
    {
        // Tolerant on purpose: "PARAR" or "parar " must stop the arm too
        bool is_stop_line( const char *line )
        {
            while ( *line == ' ' || *line == '\t' )
            {
                ++line;
            }

            const size_t length = strlen( serial_console::STOP_COMMAND );
            if ( strncasecmp( line, serial_console::STOP_COMMAND, length ) != 0 )
            {
                return false;
            }

            line += length;
            while ( *line == ' ' || *line == '\t' )
            {
                ++line;
            }

            return *line == '\0';
        }
    } // namespace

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
                ui::error( F( "Comando muito longo" ) );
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

        if ( !is_stop_line( line ) )
        {
            ui::warn( F( "Em movimento: apenas 'parar' e aceito" ) );
            return false;
        }

        ui::warn( F( "*** PARADA DE EMERGENCIA ***" ) );
        return true;
    }
} // namespace app::menu