/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdio.h>
#include <string>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#include "gucefGUI_CSpinner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSpinner::CSpinner( void )
    : CWidget( "Spinner" ) ,
      m_hoveredPart( PART_NONE ) ,
      m_pressedPart( PART_NONE ) ,
      m_suppressPointerClick( false )
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CSpinner::~CSpinner()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CWidget*
CSpinner::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CSpinner();
}

/*-------------------------------------------------------------------------*/

Float32
CSpinner::Clamp( Float32 value ) const
{GUCEF_TRACE;

    Float32 minimum = GetFloatProperty( EWidgetProperty_Min );
    Float32 maximum = GetFloatProperty( EWidgetProperty_Max );
    if ( value < minimum ) value = minimum;
    if ( value > maximum ) value = maximum;
    return value;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::SetValueUInt32( const UInt32 value )
{GUCEF_TRACE;

    return SetValueFloat32( (Float32) value );
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::SetValueInt32( const Int32 value )
{GUCEF_TRACE;

    return SetValueFloat32( (Float32) value );
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::SetValueFloat32( const Float32 value )
{GUCEF_TRACE;

    return SetFloatProperty( EWidgetProperty_Value, Clamp( value ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CSpinner::GetValueUInt32( void ) const
{GUCEF_TRACE;

    Float32 value = GetValueFloat32();
    return value <= 0.0f ? 0 : (UInt32) ( value + 0.5f );
}

/*-------------------------------------------------------------------------*/

Int32
CSpinner::GetValueInt32( void ) const
{GUCEF_TRACE;

    Float32 value = GetValueFloat32();
    return (Int32) ( value < 0.0f ? value - 0.5f : value + 0.5f );
}

/*-------------------------------------------------------------------------*/

Float32
CSpinner::GetValueFloat32( void ) const
{GUCEF_TRACE;

    return GetFloatProperty( EWidgetProperty_Value );
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::StepValue( Int32 steps )
{GUCEF_TRACE;

    CommitTypedText();
    Float32 value = Clamp( GetValueFloat32() + (Float32) steps * GetFloatProperty( EWidgetProperty_Step ) );
    return ChangeValueByUser( EWidgetProperty_Value, CORE::FloatToString( value ) );
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::SetToLimit( bool maximum )
{GUCEF_TRACE;

    CancelTypedText();
    return ChangeValueByUser( EWidgetProperty_Value, CORE::FloatToString( GetFloatProperty( maximum ? EWidgetProperty_Max : EWidgetProperty_Min ) ) );
}

/*-------------------------------------------------------------------------*/

CString
CSpinner::GetValueText( void ) const
{GUCEF_TRACE;

    Int32 decimals = GetIntProperty( EWidgetProperty_Decimals );
    if ( decimals <= 0 )
        return CORE::Int32ToString( GetValueInt32() );
    char buffer[ 64 ];
    snprintf( buffer, sizeof( buffer ), "%.*f", (int) decimals, (double) GetValueFloat32() );
    return buffer;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::IsTyping( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_CaretVisible );
}

/*-------------------------------------------------------------------------*/

CString
CSpinner::GetDisplayText( void ) const
{GUCEF_TRACE;

    return IsTyping() ? GetProperty( EWidgetProperty_Text ) : GetValueText();
}

/*-------------------------------------------------------------------------*/

void
CSpinner::CancelTypedText( void )
{GUCEF_TRACE;

    if ( !IsTyping() )
        return;
    SetBoolProperty( EWidgetProperty_CaretVisible, false );
    SetProperty( EWidgetProperty_Text, CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::CommitTypedText( void )
{GUCEF_TRACE;

    if ( !IsTyping() )
        return false;
    const CString typed = GetProperty( EWidgetProperty_Text );
    CancelTypedText();

    // a sign or a point alone is no number: the value stays
    bool hasDigit = false;
    const char* chars = typed.C_String();
    for ( UInt32 i=0; GUCEF_NULL != chars && '\0' != chars[ i ]; ++i )
        if ( chars[ i ] >= '0' && chars[ i ] <= '9' )
            hasDigit = true;
    if ( !hasDigit )
        return false;
    ChangeValueByUser( EWidgetProperty_Value, CORE::FloatToString( Clamp( CORE::StringToFloat( typed, GetValueFloat32() ) ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::TypeText( const CString& text )
{GUCEF_TRACE;

    if ( GetBoolProperty( EWidgetProperty_ReadOnly ) )
        return false;

    // digits, a minus sign in front when the value can be below 0, one point when the value has decimals; the first key replaces the number
    static const size_t MaxTypedLength = 15;
    char typed[ MaxTypedLength + 1 ];
    size_t typedLen = 0;
    bool hasDecimal = false;
    if ( IsTyping() )
    {
        const char* existing = GetPropertyRef( EWidgetProperty_Text ).C_String();
        if ( GUCEF_NULL != existing )
        {
            while ( '\0' != existing[ typedLen ] && typedLen < MaxTypedLength )
            {
                if ( '.' == existing[ typedLen ] )
                    hasDecimal = true;
                typed[ typedLen ] = existing[ typedLen ];
                ++typedLen;
            }
        }
    }
    typed[ typedLen ] = '\0';
    const bool negative = GetFloatProperty( EWidgetProperty_Min ) < 0.0f;
    const bool fraction = GetIntProperty( EWidgetProperty_Decimals ) > 0;
    bool accepted = false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; GUCEF_NULL != chars && '\0' != chars[ i ] && typedLen < MaxTypedLength; ++i )
    {
        const char c = chars[ i ];
        if ( c >= '0' && c <= '9' )
            typed[ typedLen++ ] = c;
        else
        if ( '-' == c && negative && 0 == typedLen )
            typed[ typedLen++ ] = c;
        else
        if ( ( '.' == c || ',' == c ) && fraction && !hasDecimal )
        {
            typed[ typedLen++ ] = '.';
            hasDecimal = true;
        }
        else
            continue;
        accepted = true;
    }
    if ( !accepted )
        return false;
    typed[ typedLen ] = '\0';
    SetProperty( EWidgetProperty_Text, typed );
    SetBoolProperty( EWidgetProperty_CaretVisible, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::RemoveLastTyped( void )
{GUCEF_TRACE;

    if ( GetBoolProperty( EWidgetProperty_ReadOnly ) )
        return false;
    CString typed = GetDisplayText();
    if ( typed.Length() > 0 )
        typed = typed.CutChars( 1, false, 0 );
    SetProperty( EWidgetProperty_Text, typed );
    SetBoolProperty( EWidgetProperty_CaretVisible, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CSpinner::EButtonLayout
CSpinner::GetButtonLayout( void ) const
{GUCEF_TRACE;

    const CString& buttons = GetPropertyRef( EWidgetProperty_SpinButtons );
    if ( buttons == "Left" )
        return LAYOUT_LEFT;
    if ( buttons == "Right" )
        return LAYOUT_RIGHT;
    if ( buttons == "None" )
        return LAYOUT_NONE;
    return LAYOUT_SIDES;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::AreButtonsVisible( void ) const
{GUCEF_TRACE;

    const CString& visibility = GetPropertyRef( EWidgetProperty_SpinButtonVisibility );
    if ( visibility == "OnFocus" )
        return HasFocus();
    if ( visibility == "OnHoverOrFocus" )
        return HasFocus() || IsHovered();
    if ( visibility == "Auto" )
    {
        if ( !INPUT::CInputGlobal::Instance()->GetInputController().HasHardwareKeyboard() )
            return true;
        return HasFocus();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CSpinner::EPart
CSpinner::GetHoveredPart( void ) const
{GUCEF_TRACE;

    return m_hoveredPart;
}

/*-------------------------------------------------------------------------*/

CSpinner::EPart
CSpinner::GetPressedPart( void ) const
{GUCEF_TRACE;

    return m_pressedPart;
}

/*-------------------------------------------------------------------------*/

Int32
CSpinner::GetButtonWidth( EButtonLayout layout, bool minMax ) const
{GUCEF_TRACE;

    const Int32 width = GetRect().width, height = GetRect().height;

    // how many buttons lie side by side: the step buttons are one beside the number at each end, or one column; the Max and Min buttons the same
    const Int32 pairs = ( LAYOUT_NONE == layout ? 0 : 1 ) + ( minMax ? 1 : 0 );
    const Int32 columns = LAYOUT_SIDES == layout ? pairs * 2 : pairs;
    if ( 0 == columns )
        return 0;

    Int32 wanted = GetIntProperty( EWidgetProperty_ArrowWidth );
    const bool explicitWidth = wanted > 0;
    if ( !explicitWidth )
    {
        if ( LAYOUT_SIDES == layout && !minMax )
            return width / 4;
        // a button over the whole height is as wide as it is high; half that high it is a little wider than high
        wanted = LAYOUT_SIDES == layout ? height : ( height * 3 ) / 4;
        if ( wanted < 12 )
            wanted = 12;
    }
    // explicit widths keep at least 24 px for the number; automatic widths keep half of the box
    const Int32 most = explicitWidth ? ( width > 24 ? ( width - 24 ) / columns : 0 ) : ( width / 2 ) / columns;
    if ( wanted > most )
        wanted = most;
    return wanted > 0 ? wanted : 0;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::GetPartRect( EPart part, CRect& rect ) const
{GUCEF_TRACE;

    const Int32 width = GetRect().width, height = GetRect().height;
    if ( !AreButtonsVisible() )
    {
        if ( PART_VALUE == part )
        {
            rect = CRect( 0, 0, width, height );
            return rect.width > 0;
        }
        rect = CRect( 0, 0, 0, 0 );
        return false;
    }
    const EButtonLayout layout = GetButtonLayout();
    const bool minMax = GetBoolProperty( EWidgetProperty_MinMaxButtons );
    const Int32 w = GetButtonWidth( layout, minMax );
    const Int32 upper = height / 2, lower = height - upper;
    const bool stepButtons = LAYOUT_NONE != layout && w > 0;
    const bool limitButtons = minMax && w > 0;

    rect = CRect( 0, 0, 0, 0 );
    if ( LAYOUT_SIDES == layout )
    {
        // Min and down at the left, up and Max at the right, the Max and Min buttons at the outside
        const Int32 inset = limitButtons ? w : 0;
        switch ( part )
        {
            case PART_MIN:      if ( !limitButtons ) return false; rect = CRect( 0, 0, w, height ); return true;
            case PART_MAX:      if ( !limitButtons ) return false; rect = CRect( width - w, 0, w, height ); return true;
            case PART_DOWN:     if ( !stepButtons ) return false; rect = CRect( inset, 0, w, height ); return true;
            case PART_UP:       if ( !stepButtons ) return false; rect = CRect( width - inset - w, 0, w, height ); return true;
            case PART_VALUE:    rect = CRect( inset + w, 0, width - 2 * ( inset + w ), height ); return rect.width > 0;
            default:            return false;
        }
    }

    // the buttons in columns at one side: the step buttons next to the number, the Max and Min buttons at the outside
    const bool atLeft = LAYOUT_LEFT == layout;
    const Int32 taken = ( stepButtons ? w : 0 ) + ( limitButtons ? w : 0 );
    const Int32 stepX = atLeft ? ( limitButtons ? w : 0 ) : width - taken;
    const Int32 limitX = atLeft ? 0 : width - w;
    switch ( part )
    {
        case PART_UP:       if ( !stepButtons ) return false; rect = CRect( stepX, 0, w, upper ); return true;
        case PART_DOWN:     if ( !stepButtons ) return false; rect = CRect( stepX, upper, w, lower ); return true;
        case PART_MAX:      if ( !limitButtons ) return false; rect = CRect( limitX, 0, w, upper ); return true;
        case PART_MIN:      if ( !limitButtons ) return false; rect = CRect( limitX, upper, w, lower ); return true;
        case PART_VALUE:    rect = CRect( atLeft ? taken : 0, 0, width - taken, height ); return rect.width > 0;
        default:            return false;
    }
}

/*-------------------------------------------------------------------------*/

CSpinner::EPart
CSpinner::GetPartAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    static const EPart parts[] = { PART_UP, PART_DOWN, PART_MAX, PART_MIN, PART_VALUE };
    for ( UInt32 i=0; i<sizeof( parts ) / sizeof( parts[ 0 ] ); ++i )
    {
        CRect rect;
        if ( GetPartRect( parts[ i ], rect ) && localX >= rect.left && localX < rect.left + rect.width && localY >= rect.top && localY < rect.top + rect.height )
            return parts[ i ];
    }
    return PART_NONE;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    width = height = 0;
    if ( GUCEF_NULL == GetContext() )
        return false;
    GetContext()->MeasureText( GetProperty( EWidgetProperty_Font ), CORE::FloatToString( GetFloatProperty( EWidgetProperty_Max ) ), 0, width, height );
    height += 4;

    // room for the buttons beside the number: the two of the default layout as before, otherwise what the columns take at this height
    const EButtonLayout layout = GetButtonLayout();
    const bool minMax = GetBoolProperty( EWidgetProperty_MinMaxButtons );
    if ( LAYOUT_SIDES == layout && !minMax )
    {
        width += 32;
        return true;
    }
    Int32 button = GetIntProperty( EWidgetProperty_ArrowWidth );
    if ( button <= 0 )
        button = LAYOUT_SIDES == layout ? height : ( height * 3 ) / 4;
    if ( button < 12 )
        button = 12;
    const Int32 pairs = ( LAYOUT_NONE == layout ? 0 : 1 ) + ( minMax ? 1 : 0 );
    width += 8 + button * ( LAYOUT_SIDES == layout ? pairs * 2 : pairs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpinner::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( KeyboardFocusReceivedEvent == eventId )
    {
        const CString& visibility = GetPropertyRef( EWidgetProperty_SpinButtonVisibility );
        const bool autoHidden = visibility == "OnFocus" || ( visibility == "Auto" && INPUT::CInputGlobal::Instance()->GetInputController().HasHardwareKeyboard() );
        if ( autoHidden && GUCEF_NULL != GetContext() && GetContext()->IsAnyMouseButtonDown() )
            m_suppressPointerClick = true;
        Touch( EWidgetProperty_SpinButtonVisibility );
        return false;
    }
    if ( KeyboardFocusLostEvent == eventId )
    {
        m_pressedPart = PART_NONE;
        m_suppressPointerClick = false;
        Touch( EWidgetProperty_SpinButtonVisibility );
        // leaving the box takes what was typed
        CommitTypedText();
        return true;
    }
    if ( MouseMoveEvent == eventId )
    {
        CPointerEventData* pointer = static_cast< CPointerEventData* >( &eventData );
        const EPart part = GetPartAt( pointer->localX, pointer->localY );
        if ( part != m_hoveredPart )
        {
            m_hoveredPart = part;
            Touch( EWidgetProperty_ButtonSkin );
        }
        return false;
    }
    if ( MouseFocusLostEvent == eventId )
    {
        if ( PART_NONE != m_hoveredPart || PART_NONE != m_pressedPart )
        {
            m_hoveredPart = PART_NONE;
            m_pressedPart = PART_NONE;
            Touch( EWidgetProperty_ButtonSkin );
        }
        return false;
    }
    if ( MouseDownEvent == eventId )
    {
        CPointerEventData* pointer = static_cast< CPointerEventData* >( &eventData );
        if ( !m_suppressPointerClick )
        {
            const EPart part = GetPartAt( pointer->localX, pointer->localY );
            if ( part != m_pressedPart )
            {
                m_pressedPart = part;
                Touch( EWidgetProperty_ButtonSkin );
            }
        }
        return false;
    }
    if ( MouseUpEvent == eventId )
    {
        if ( PART_NONE != m_pressedPart )
        {
            m_pressedPart = PART_NONE;
            Touch( EWidgetProperty_ButtonSkin );
        }
        return false;
    }
    if ( MouseClickEvent == eventId )
    {
        if ( m_suppressPointerClick )
        {
            m_suppressPointerClick = false;
            return true;
        }
        CPointerEventData* pointer = static_cast< CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button && MOUSEBUTTON_RIGHT != pointer->button )
            return false;
        Int32 steps = MOUSEBUTTON_RIGHT == pointer->button ? 10 : 1;
        switch ( GetPartAt( pointer->localX, pointer->localY ) )
        {
            case PART_UP:       return StepValue( steps );
            case PART_DOWN:     return StepValue( -steps );
            case PART_MAX:      return SetToLimit( true );
            case PART_MIN:      return SetToLimit( false );
            default:            return false;
        }
    }
    if ( MouseWheelEvent == eventId )
        return StepValue( static_cast< CWheelEventData* >( &eventData )->delta );
    if ( NavigationEvent == eventId )
    {
        TNavigation direction = static_cast< CNavigationEventData* >( &eventData )->direction;
        if ( NAVIGATION_UP == direction || NAVIGATION_RIGHT == direction )
            return StepValue( 1 );
        if ( NAVIGATION_DOWN == direction || NAVIGATION_LEFT == direction )
            return StepValue( -1 );
        return false;
    }
    if ( TextInputEvent == eventId )
        return TypeText( static_cast< CTextEventData* >( &eventData )->text );
    if ( KeyDownEvent == eventId )
    {
        CKeyEventData* key = static_cast< CKeyEventData* >( &eventData );
        if ( INPUT::KEYCODE_BACK == key->keyCode )
            return RemoveLastTyped();
        if ( INPUT::KEYCODE_PGUP == key->keyCode )
            return StepValue( 10 );
        if ( INPUT::KEYCODE_PGDOWN == key->keyCode )
            return StepValue( -10 );
        if ( INPUT::KEYCODE_HOME == key->keyCode )
            return SetToLimit( false );
        if ( INPUT::KEYCODE_END == key->keyCode )
            return SetToLimit( true );
        if ( INPUT::KEYCODE_RETURN == key->keyCode || INPUT::KEYCODE_NUMPADENTER == key->keyCode )
        {
            // Enter takes the number; with nothing typed the key is for whoever else wants it
            if ( !IsTyping() )
                return false;
            CommitTypedText();
            return true;
        }
        if ( INPUT::KEYCODE_ESCAPE == key->keyCode )
        {
            if ( !IsTyping() )
                return false;
            CancelTypedText();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/
const CString&
CSpinner::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CSpinner";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
