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

#include <math.h>

#include "gucefGUI_CMenuMetrics.h"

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

const char* const SizePropertyNames[ CMenuMetrics::CSizes::SIZE_COUNT ] =
{
    "ItemSize", "RingRadius", "HubDiameter", "WedgeInner", "WedgeOuter", "LabelSize", "LabelMaxWidth",
    "HubSubjectSize", "HubLabelSize", "HubHintSize", "RowHeight"
};

/** The defaults per class in the order of ESize, the classes in the order of EMenuSizeClass from Pointer */
const Float32 ClassDefaults[ 4 ][ CMenuMetrics::CSizes::SIZE_COUNT ] =
{
    { 48.0f,  98.0f, 140.0f,  74.0f, 126.0f, 15.0f, 170.0f, 15.0f, 22.0f, 14.0f, 28.0f },     /* Pointer */
    { 58.0f, 118.0f, 164.0f,  86.0f, 150.0f, 18.0f, 190.0f, 18.0f, 26.0f, 17.0f, 40.0f },     /* Gamepad */
    { 80.0f, 146.0f, 186.0f,  98.0f, 184.0f, 20.0f, 200.0f, 20.0f, 28.0f, 18.0f, 52.0f },     /* Touch */
    { 80.0f, 182.0f, 196.0f, 104.0f, 224.0f, 20.0f, 220.0f, 20.0f, 28.0f, 18.0f, 52.0f }      /* TouchPortrait */
};

const char* const SizeClassNames[ MENUSIZECLASS_COUNT ] = { "Auto", "Pointer", "Gamepad", "Touch", "TouchPortrait" };

const Float32 MinimumScale = 0.8f;
const Float32 MaximumScale = 1.5f;
const Float32 TouchBodyMinimumMm = 9.0f;
const Float32 TouchBodyMaximumMm = 12.0f;
const Float32 TouchTextMinimumMm = 1.9f;
const Float32 TouchCloseMarkMinimumMm = 7.0f;
const Float32 GamepadTextMinimumMm = 1.6f;
const Float32 HandheldDiagonalInches = 10.0f;
const Float32 WedgeHalfSectorSine = 0.382683432f;           /**< sin( 22.5 degrees ): half of a compass sector */
const Float32 RoundItemFactor = 1.1f;
const Float32 CloseMarkOfHub = 0.18f;

bool
IsTouchClass( TMenuSizeClass sizeClass )
{
    return MENUSIZECLASS_TOUCH == sizeClass || MENUSIZECLASS_TOUCHPORTRAIT == sizeClass;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuMetrics::CSizes::CSizes( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SIZE_COUNT; ++i )
        m_values[ i ] = ClassDefaults[ 0 ][ i ];
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::CSizes::Set( ESize size, Float32 value )
{GUCEF_TRACE;

    if ( (UInt32) size < SIZE_COUNT )
        m_values[ size ] = value;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::CSizes::Get( ESize size ) const
{GUCEF_TRACE;

    return (UInt32) size < SIZE_COUNT ? m_values[ size ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

const char*
CMenuMetrics::CSizes::GetPropertyName( ESize size )
{GUCEF_TRACE;

    return (UInt32) size < SIZE_COUNT ? SizePropertyNames[ size ] : "";
}

/*-------------------------------------------------------------------------*/

CMenuMetrics::CMenuMetrics( void )
    : m_sizes()
    , m_sizeClass( MENUSIZECLASS_POINTER )
    , m_style( RADIALSTYLE_TILE )
    , m_scale( 1.0f )
    , m_mmPerLogicalPixel( 0.0f )
    , m_windowHeight( 0.0f )
    , m_windowPixelsPerLogicalPixel( 1.0f )
    , m_screenDiagonal( 0.0f )
    , m_closeMarkSize( 140.0f * CloseMarkOfHub )
    , m_measured( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::GetClassDefaults( TMenuSizeClass sizeClass, CSizes& sizes )
{GUCEF_TRACE;

    UInt32 row = 0;
    switch ( sizeClass )
    {
        case MENUSIZECLASS_GAMEPAD: row = 1; break;
        case MENUSIZECLASS_TOUCH: row = 2; break;
        case MENUSIZECLASS_TOUCHPORTRAIT: row = 3; break;
        default: row = 0; break;
    }
    for ( UInt32 i=0; i<CSizes::SIZE_COUNT; ++i )
        sizes.Set( (CSizes::ESize) i, ClassDefaults[ row ][ i ] );
}

/*-------------------------------------------------------------------------*/

const char*
CMenuMetrics::GetSizeClassName( TMenuSizeClass sizeClass )
{GUCEF_TRACE;

    return (UInt32) sizeClass < MENUSIZECLASS_COUNT ? SizeClassNames[ sizeClass ] : SizeClassNames[ 0 ];
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CMenuMetrics::ParseSizeClass( const CString& name )
{GUCEF_TRACE;

    const CString lower = name.Lowercase();
    for ( UInt32 i=1; i<MENUSIZECLASS_COUNT; ++i )
        if ( lower == CString( SizeClassNames[ i ] ).Lowercase() )
            return (TMenuSizeClass) i;
    return MENUSIZECLASS_AUTO;
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::SetScale( Float32 scale )
{GUCEF_TRACE;

    if ( scale < MinimumScale )
        scale = MinimumScale;
    if ( scale > MaximumScale )
        scale = MaximumScale;
    m_scale = scale;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured )
{GUCEF_TRACE;

    m_mmPerLogicalPixel = millimetresPerLogicalPixel > 0.0f ? millimetresPerLogicalPixel : 0.0f;
    m_measured = measured && m_mmPerLogicalPixel > 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::GetMillimetresPerLogicalPixel( void ) const
{GUCEF_TRACE;

    return m_mmPerLogicalPixel;
}

/*-------------------------------------------------------------------------*/

bool
CMenuMetrics::IsMeasured( void ) const
{GUCEF_TRACE;

    return m_measured;
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::SetWindowHeight( Float32 windowPixels, Float32 windowPixelsPerLogicalPixel )
{GUCEF_TRACE;

    m_windowHeight = windowPixels > 0.0f ? windowPixels : 0.0f;
    m_windowPixelsPerLogicalPixel = windowPixelsPerLogicalPixel > 0.0f ? windowPixelsPerLogicalPixel : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::SetScreenDiagonal( Float32 inches )
{GUCEF_TRACE;

    m_screenDiagonal = inches > 0.0f ? inches : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CMenuMetrics::IsHandheldScreen( void ) const
{GUCEF_TRACE;

    return m_screenDiagonal > 0.0f && m_screenDiagonal < HandheldDiagonalInches;
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CMenuMetrics::ChooseSizeClass( TMenuSizeClass requested, TMenuInputDevice device, const CRect& safeArea ) const
{GUCEF_TRACE;

    if ( MENUSIZECLASS_AUTO != requested && (UInt32) requested < MENUSIZECLASS_COUNT )
        return requested;
    switch ( device )
    {
        case MENUINPUTDEVICE_TOUCH:
            return safeArea.height > safeArea.width ? MENUSIZECLASS_TOUCHPORTRAIT : MENUSIZECLASS_TOUCH;
        case MENUINPUTDEVICE_GAMEPAD:
            return MENUSIZECLASS_GAMEPAD;
        default:
            return IsHandheldScreen() ? MENUSIZECLASS_GAMEPAD : MENUSIZECLASS_POINTER;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::ItemBody( const CSizes& sizes ) const
{GUCEF_TRACE;

    switch ( m_style )
    {
        case RADIALSTYLE_ROUND:
            return sizes.Get( CSizes::SIZE_ITEM ) * RoundItemFactor;
        case RADIALSTYLE_WEDGE:
        {
            const Float32 middle = 0.5f * ( sizes.Get( CSizes::SIZE_WEDGEINNER ) + sizes.Get( CSizes::SIZE_WEDGEOUTER ) );
            return 2.0f * middle * WedgeHalfSectorSine;
        }
        default:
            return sizes.Get( CSizes::SIZE_ITEM );
    }
}

/*-------------------------------------------------------------------------*/

void
CMenuMetrics::Apply( TMenuSizeClass sizeClass, TRadialMenuStyle style, const CSizes& baseSizes )
{GUCEF_TRACE;

    m_sizeClass = MENUSIZECLASS_AUTO == sizeClass ? MENUSIZECLASS_POINTER : sizeClass;
    m_style = style;
    for ( UInt32 i=0; i<CSizes::SIZE_COUNT; ++i )
        m_sizes.Set( (CSizes::ESize) i, baseSizes.Get( (CSizes::ESize) i ) * m_scale );
    m_closeMarkSize = m_sizes.Get( CSizes::SIZE_HUBDIAMETER ) * CloseMarkOfHub;

    Float32 textMinimum = 0.0f;
    if ( m_measured )
    {
        const Float32 mm = m_mmPerLogicalPixel;
        if ( IsTouchClass( m_sizeClass ) )
        {
            // the body of an item between 9 and 12 mm: the whole ring scales with it so its shape stays
            const Float32 bodyMm = ItemBody( m_sizes ) * mm;
            Float32 factor = 1.0f;
            if ( bodyMm > 0.0f && bodyMm < TouchBodyMinimumMm )
                factor = TouchBodyMinimumMm / bodyMm;
            else
            if ( bodyMm > TouchBodyMaximumMm )
                factor = TouchBodyMaximumMm / bodyMm;
            const CSizes::ESize geometry[ 6 ] = { CSizes::SIZE_ITEM, CSizes::SIZE_RINGRADIUS, CSizes::SIZE_HUBDIAMETER, CSizes::SIZE_WEDGEINNER, CSizes::SIZE_WEDGEOUTER, CSizes::SIZE_LABELMAXWIDTH };
            for ( UInt32 g=0; g<6; ++g )
                m_sizes.Set( geometry[ g ], m_sizes.Get( geometry[ g ] ) * factor );
            textMinimum = TouchTextMinimumMm / mm;
            m_closeMarkSize = m_sizes.Get( CSizes::SIZE_HUBDIAMETER ) * CloseMarkOfHub;
            if ( m_closeMarkSize < TouchCloseMarkMinimumMm / mm )
                m_closeMarkSize = TouchCloseMarkMinimumMm / mm;
            const Float32 rowMinimum = TouchBodyMinimumMm / mm;
            if ( m_sizes.Get( CSizes::SIZE_ROWHEIGHT ) < rowMinimum )
                m_sizes.Set( CSizes::SIZE_ROWHEIGHT, rowMinimum );
        }
        else
        if ( MENUSIZECLASS_GAMEPAD == m_sizeClass )
        {
            textMinimum = GamepadTextMinimumMm / mm;
            if ( m_windowHeight > 0.0f )
            {
                const Float32 windowRule = 9.0f * m_windowHeight / 800.0f / m_windowPixelsPerLogicalPixel;
                if ( windowRule > textMinimum )
                    textMinimum = windowRule;
            }
        }
        else
        if ( m_windowHeight > 0.0f )
        {
            textMinimum = 18.0f * m_windowHeight / 1080.0f / m_windowPixelsPerLogicalPixel;
        }
    }
    const CSizes::ESize texts[ 4 ] = { CSizes::SIZE_LABEL, CSizes::SIZE_HUBSUBJECT, CSizes::SIZE_HUBLABEL, CSizes::SIZE_HUBHINT };
    for ( UInt32 t=0; t<4; ++t )
        if ( m_sizes.Get( texts[ t ] ) < textMinimum )
            m_sizes.Set( texts[ t ], textMinimum );
    if ( m_sizes.Get( CSizes::SIZE_HUBSUBJECT ) < m_sizes.Get( CSizes::SIZE_LABEL ) )
        m_sizes.Set( CSizes::SIZE_HUBSUBJECT, m_sizes.Get( CSizes::SIZE_LABEL ) );
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CMenuMetrics::GetSizeClass( void ) const
{GUCEF_TRACE;

    return m_sizeClass;
}

/*-------------------------------------------------------------------------*/

const CMenuMetrics::CSizes&
CMenuMetrics::GetSizes( void ) const
{GUCEF_TRACE;

    return m_sizes;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::GetCloseMarkSize( void ) const
{GUCEF_TRACE;

    return m_closeMarkSize;
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::GetItemBodyPixels( void ) const
{GUCEF_TRACE;

    return ItemBody( m_sizes );
}

/*-------------------------------------------------------------------------*/

Float32
CMenuMetrics::GetItemBodyMillimetres( void ) const
{GUCEF_TRACE;

    return ItemBody( m_sizes ) * m_mmPerLogicalPixel;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
