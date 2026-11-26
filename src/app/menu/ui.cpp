#include "app/menu/ui.hpp"

namespace app::menu::ui
{
    namespace
    {
        constexpr uint8_t LINE_WIDTH = 46;

        void message( const __FlashStringHelper *tag, const __FlashStringHelper *text )
        {
            Serial.print( tag );
            Serial.println( text );
        }
    } // namespace

    void banner( )
    {
        Serial.println( );
        Serial.println( F( "+--------------------------------------------+" ) );
        Serial.println( F( "|        BRACO ROBOTICO  -  4 SERVOS         |" ) );
        Serial.println( F( "|          Torre de Hanoi, 2 discos          |" ) );
        Serial.println( F( "+--------------------------------------------+" ) );
    }

    void title( const __FlashStringHelper *text )
    {
        Serial.println( );
        size_t used = Serial.print( F( "--- " ) );
        used += Serial.print( text );
        used += Serial.print( ' ' );

        for ( ; used < LINE_WIDTH; ++used )
        {
            Serial.print( '-' );
        }

        Serial.println( );
    }

    void ok( const __FlashStringHelper *text )
    {
        message( F( "[OK] " ), text );
    }

    void warn( const __FlashStringHelper *text )
    {
        message( F( "[!]  " ), text );
    }

    void error( const __FlashStringHelper *text )
    {
        message( F( "[ERRO] " ), text );
    }

    void pad( size_t used, size_t width )
    {
        for ( ; used < width; ++used )
        {
            Serial.print( ' ' );
        }
    }
} // namespace app::menu::ui
