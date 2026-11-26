/*!
 * @file ui.hpp
 * @brief Common look of the serial messages. Plain ASCII, so any monitor shows it.
 */
#ifndef INC_APP_MENU_UI_HPP
#define INC_APP_MENU_UI_HPP

#include <Arduino.h>

namespace app::menu::ui
{
    void banner( );

    /*! Blank line followed by "--- text ------". */
    void title( const __FlashStringHelper *text );

    void ok( const __FlashStringHelper *text );
    void warn( const __FlashStringHelper *text );
    void error( const __FlashStringHelper *text );

    /*! Prints spaces after a column of @p used characters until it is @p width wide. */
    void pad( size_t used, size_t width );
} // namespace app::menu::ui

#endif // !INC_APP_MENU_UI_HPP
