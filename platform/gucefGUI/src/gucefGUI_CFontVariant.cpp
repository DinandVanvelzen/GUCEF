/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CLAYOUTSLOT_H
#include "gucefGUI_CLayoutSlot.h"
#define GUCEF_GUI_CLAYOUTSLOT_H
#endif /* GUCEF_GUI_CLAYOUTSLOT_H ? */

#include "gucefGUI_CFontVariant.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_styleWords[] = { "bold", "italic", "underline", "strike", "lower", "upper", "smallcaps" };
const UInt32 g_styleFlags[] = { CFontVariant::STYLE_BOLD, CFontVariant::STYLE_ITALIC, CFontVariant::STYLE_UNDERLINE, CFontVariant::STYLE_STRIKETHROUGH,
                                CFontVariant::STYLE_LOWERCASE, CFontVariant::STYLE_UPPERCASE, CFontVariant::STYLE_SMALLCAPS };
const UInt32 g_styleWordCount = sizeof( g_styleFlags ) / sizeof( g_styleFlags[ 0 ] );

/** The parts of a value separated by one of the characters, empty parts skipped */
CString::StringVector
SplitAny( const CString& value, const char* separators )
{
    CString::StringVector parts;
    CString current;
    for ( UInt32 i=0; i<value.Length(); ++i )
    {
        bool isSeparator = false;
        for ( const char* s=separators; '\0' != *s; ++s )
            if ( value[ i ] == *s )
                isSeparator = true;
        if ( isSeparator )
        {
            if ( !current.IsNULLOrEmpty() )
                parts.push_back( current );
            current.Clear();
        }
        else
        {
            current += value[ i ];
        }
    }
    if ( !current.IsNULLOrEmpty() )
        parts.push_back( current );
    return parts;
}

UInt32
ToUpperCodePoint( UInt32 c )
{
    if ( c >= 'a' && c <= 'z' )
        return c - 0x20;
    if ( c < 0xB5 )
        return c;
    if ( c >= 0xE0 && c <= 0xFE && 0xF7 != c )
        return c - 0x20;
    if ( 0xFF == c )
        return 0x178;
    if ( c >= 0x100 && c <= 0x137 )
        return 0 != ( c & 1 ) ? c - 1 : c;
    if ( c >= 0x139 && c <= 0x148 )
        return 0 == ( c & 1 ) ? c - 1 : c;
    if ( c >= 0x14A && c <= 0x177 )
        return 0 != ( c & 1 ) ? c - 1 : c;
    if ( c >= 0x179 && c <= 0x17E )
        return 0 == ( c & 1 ) ? c - 1 : c;
    if ( 0x3C2 == c )
        return 0x3A3;
    if ( c >= 0x3B1 && c <= 0x3C9 )
        return c - 0x20;
    if ( c >= 0x430 && c <= 0x44F )
        return c - 0x20;
    if ( c >= 0x450 && c <= 0x45F )
        return c - 0x50;
    return c;
}

UInt32
ToLowerCodePoint( UInt32 c )
{
    if ( c >= 'A' && c <= 'Z' )
        return c + 0x20;
    if ( c < 0xC0 )
        return c;
    if ( c >= 0xC0 && c <= 0xDE && 0xD7 != c )
        return c + 0x20;
    if ( 0x178 == c )
        return 0xFF;
    if ( c >= 0x100 && c <= 0x137 )
        return 0 == ( c & 1 ) ? c + 1 : c;
    if ( c >= 0x139 && c <= 0x148 )
        return 0 != ( c & 1 ) ? c + 1 : c;
    if ( c >= 0x14A && c <= 0x177 )
        return 0 == ( c & 1 ) ? c + 1 : c;
    if ( c >= 0x179 && c <= 0x17E )
        return 0 != ( c & 1 ) ? c + 1 : c;
    if ( c >= 0x391 && c <= 0x3A9 && 0x3A2 != c )
        return c + 0x20;
    if ( c >= 0x410 && c <= 0x42F )
        return c + 0x20;
    if ( c >= 0x400 && c <= 0x40F )
        return c + 0x50;
    return c;
}

UInt32
HexValue( char c )
{
    if ( c >= '0' && c <= '9' ) return (UInt32) ( c - '0' );
    if ( c >= 'a' && c <= 'f' ) return (UInt32) ( c - 'a' + 10 );
    if ( c >= 'A' && c <= 'F' ) return (UInt32) ( c - 'A' + 10 );
    return 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFontVariant::CFontVariant( void )
    : baseName()
    , size( 0 )
    , letterSpacing( 0 )
    , style( STYLE_NONE )
    , fitMinimum( 0 )
    , fitMaximum( 0 )
    , hasShadow( false )
    , shadowOffsetX( 1 )
    , shadowOffsetY( 1 )
    , shadowColour( 0, 0, 0, 255 )
    , outlineWidth( 0 )
    , outlineColour( 0, 0, 0, 255 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::FormatColour( const CColour& colour )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    CString text( "#" );
    const UInt8 channels[ 4 ] = { colour.r, colour.g, colour.b, colour.a };
    for ( UInt32 i=0; i<4; ++i )
    {
        text += digits[ channels[ i ] >> 4 ];
        text += digits[ channels[ i ] & 15 ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

UInt32
CFontVariant::ParseStyle( const CString& style )
{GUCEF_TRACE;

    UInt32 flags = STYLE_NONE;
    CString::StringVector words = SplitAny( style.Lowercase(), ",+; " );
    for ( UInt32 w=0; w<(UInt32)words.size(); ++w )
        for ( UInt32 i=0; i<g_styleWordCount; ++i )
            if ( words[ w ] == g_styleWords[ i ] )
                flags |= g_styleFlags[ i ];
    for ( UInt32 w=0; w<(UInt32)words.size(); ++w )
    {
        if ( "lowercase" == words[ w ] )
            flags |= STYLE_LOWERCASE;
        else
        if ( "uppercase" == words[ w ] )
            flags |= STYLE_UPPERCASE;
        else
        if ( "strikethrough" == words[ w ] )
            flags |= STYLE_STRIKETHROUGH;
    }
    return flags;
}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::FormatStyle( UInt32 style )
{GUCEF_TRACE;

    CString text;
    for ( UInt32 i=0; i<g_styleWordCount; ++i )
    {
        if ( 0 == ( style & g_styleFlags[ i ] ) )
            continue;
        if ( !text.IsNULLOrEmpty() )
            text += '+';
        text += g_styleWords[ i ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CFontVariant::Parse( const CString& fontName, CFontVariant& variant )
{GUCEF_TRACE;

    variant = CFontVariant();
    if ( fontName.HasChar( '|' ) < 0 )
    {
        variant.baseName = fontName;
        return false;
    }

    CString::StringVector parts = fontName.ParseElements( '|', true );
    if ( parts.empty() )
        return false;
    variant.baseName = parts[ 0 ];
    for ( UInt32 i=1; i<(UInt32)parts.size(); ++i )
    {
        const Int32 equals = parts[ i ].HasChar( '=' );
        if ( equals <= 0 )
            continue;
        const CString key = parts[ i ].SubstrFromRange( 0, (UInt32) equals );
        const CString value = parts[ i ].SubstrFromRange( (UInt32) equals + 1, parts[ i ].Length() );
        if ( "s" == key )
        {
            variant.size = CORE::StringToUInt32( value );
        }
        else
        if ( "ls" == key )
        {
            variant.letterSpacing = CORE::StringToInt32( value );
        }
        else
        if ( "st" == key )
        {
            variant.style = ParseStyle( value );
        }
        else
        if ( "af" == key )
        {
            CString::StringVector range = value.ParseElements( ',', false );
            if ( 2 == range.size() )
            {
                variant.fitMinimum = CORE::StringToUInt32( range[ 0 ] );
                variant.fitMaximum = CORE::StringToUInt32( range[ 1 ] );
            }
        }
        else
        if ( "sh" == key )
        {
            CString::StringVector fields = value.ParseElements( ',', false );
            if ( 3 == fields.size() && CColour::FromString( fields[ 2 ], variant.shadowColour ) )
            {
                variant.hasShadow = true;
                variant.shadowOffsetX = CORE::StringToInt32( fields[ 0 ] );
                variant.shadowOffsetY = CORE::StringToInt32( fields[ 1 ] );
            }
        }
        else
        if ( "ol" == key )
        {
            CString::StringVector fields = value.ParseElements( ',', false );
            if ( 2 == fields.size() && CColour::FromString( fields[ 1 ], variant.outlineColour ) )
                variant.outlineWidth = CORE::StringToInt32( fields[ 0 ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::FormatFont( void ) const
{GUCEF_TRACE;

    CString text = baseName;
    if ( size > 0 )
        text += CString( "|s=" ) + CORE::UInt32ToString( size );
    if ( 0 != letterSpacing )
        text += CString( "|ls=" ) + CORE::Int32ToString( letterSpacing );
    const UInt32 face = style & ( STYLE_BOLD | STYLE_ITALIC );
    if ( 0 != face )
        text += CString( "|st=" ) + FormatStyle( face );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::Format( void ) const
{GUCEF_TRACE;

    CString text = baseName;
    if ( size > 0 )
        text += CString( "|s=" ) + CORE::UInt32ToString( size );
    if ( 0 != letterSpacing )
        text += CString( "|ls=" ) + CORE::Int32ToString( letterSpacing );
    if ( STYLE_NONE != style )
        text += CString( "|st=" ) + FormatStyle( style );
    if ( HasAutomaticFit() )
        text += CString( "|af=" ) + CORE::UInt32ToString( fitMinimum ) + ',' + CORE::UInt32ToString( fitMaximum );
    if ( hasShadow )
        text += CString( "|sh=" ) + CORE::Int32ToString( shadowOffsetX ) + ',' + CORE::Int32ToString( shadowOffsetY ) + ',' + FormatColour( shadowColour );
    if ( outlineWidth > 0 )
        text += CString( "|ol=" ) + CORE::Int32ToString( outlineWidth ) + ',' + FormatColour( outlineColour );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::FormatWithSize( UInt32 pixelSize ) const
{GUCEF_TRACE;

    CFontVariant fixed( *this );
    fixed.size = pixelSize;
    fixed.fitMinimum = 0;
    fixed.fitMaximum = 0;
    return fixed.Format();
}

/*-------------------------------------------------------------------------*/

bool
CFontVariant::HasFontChanges( void ) const
{GUCEF_TRACE;

    return size > 0 || 0 != letterSpacing || 0 != ( style & ( STYLE_BOLD | STYLE_ITALIC ) );
}

/*-------------------------------------------------------------------------*/

bool
CFontVariant::HasEffects( void ) const
{GUCEF_TRACE;

    return hasShadow || outlineWidth > 0 || 0 != ( style & ( STYLE_UNDERLINE | STYLE_STRIKETHROUGH ) );
}

/*-------------------------------------------------------------------------*/

bool
CFontVariant::HasAutomaticFit( void ) const
{GUCEF_TRACE;

    return fitMaximum > 0 && fitMaximum >= fitMinimum;
}

/*-------------------------------------------------------------------------*/

CString
CFontVariant::ApplyCase( const CString& text, UInt32 style )
{GUCEF_TRACE;

    const bool upper = 0 != ( style & ( STYLE_UPPERCASE | STYLE_SMALLCAPS ) );
    const bool lower = !upper && 0 != ( style & STYLE_LOWERCASE );
    if ( !upper && !lower )
        return text;

    TCodePointVector codePoints;
    DecodeUtf8( text, codePoints );
    CString result;
    for ( UInt32 i=0; i<(UInt32)codePoints.size(); ++i )
        result.Append( upper ? ToUpperCodePoint( codePoints[ i ] ) : ToLowerCodePoint( codePoints[ i ] ) );
    return result;
}

/*-------------------------------------------------------------------------*/

const CString&
CFontVariant::NameOf( const CWidget& widget, CString& storage )
{GUCEF_TRACE;

    const CString& base = widget.GetPropertyRef( EWidgetProperty_Font );
    if ( !widget.HasProperty( EWidgetProperty_FontSize ) )
        return base;

    // the scale of the canvases and scale boxes above the widget: a length of the text follows the smaller of the two factors
    Float32 scale = 1.0f;
    const CGUIContext* context = widget.GetContext();
    if ( GUCEF_NULL != context )
    {
        Float32 scaleX = 1.0f, scaleY = 1.0f;
        context->GetLayoutScale( widget, scaleX, scaleY );
        scale = scaleX < scaleY ? scaleX : scaleY;
    }

    CFontVariant variant;
    variant.baseName = base;
    const Int32 size = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_FontSize ), scale );
    variant.size = size > 0 ? (UInt32) size : 0;
    variant.letterSpacing = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_LetterSpacing ), scale );
    variant.style = ParseStyle( widget.GetPropertyRef( EWidgetProperty_TextStyle ) );

    CString::StringVector fit = widget.GetPropertyRef( EWidgetProperty_AutoFit ).ParseElements( ',', false );
    if ( 2 == fit.size() )
    {
        variant.fitMinimum = (UInt32) CLayoutSlot::ScaleLength( (Int32) CORE::StringToUInt32( fit[ 0 ] ), scale );
        variant.fitMaximum = (UInt32) CLayoutSlot::ScaleLength( (Int32) CORE::StringToUInt32( fit[ 1 ] ), scale );
    }

    if ( widget.TryGetColourProperty( EWidgetProperty_TextShadowColour, variant.shadowColour ) )
    {
        variant.hasShadow = true;
        CString::StringVector offset = widget.GetPropertyRef( EWidgetProperty_TextShadowOffset ).ParseElements( ',', false );
        if ( 2 == offset.size() )
        {
            variant.shadowOffsetX = CLayoutSlot::ScaleLength( CORE::StringToInt32( offset[ 0 ] ), scale );
            variant.shadowOffsetY = CLayoutSlot::ScaleLength( CORE::StringToInt32( offset[ 1 ] ), scale );
        }
    }
    if ( widget.TryGetColourProperty( EWidgetProperty_TextOutlineColour, variant.outlineColour ) )
    {
        const Int32 outline = widget.GetIntProperty( EWidgetProperty_TextOutlineWidth );
        variant.outlineWidth = CLayoutSlot::ScaleLength( outline, scale );
        if ( outline > 0 && variant.outlineWidth < 1 )
            variant.outlineWidth = 1;
    }

    if ( !variant.HasFontChanges() && !variant.HasEffects() && !variant.HasAutomaticFit() && 0 == ( variant.style & ( STYLE_LOWERCASE | STYLE_UPPERCASE | STYLE_SMALLCAPS ) ) )
        return base;
    storage = variant.Format();
    return storage;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
