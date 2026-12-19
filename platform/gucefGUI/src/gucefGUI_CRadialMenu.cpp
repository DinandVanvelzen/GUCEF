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

#ifndef GUCEF_MATH_ANGLEFUNCTIONS_H
#include "gucefMATH_AngleFunctions.h"
#define GUCEF_MATH_ANGLEFUNCTIONS_H
#endif /* GUCEF_MATH_ANGLEFUNCTIONS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#ifndef GUCEF_GUI_CVECTORSKIN_H
#include "gucefGUI_CVectorSkin.h"
#define GUCEF_GUI_CVECTORSKIN_H
#endif /* GUCEF_GUI_CVECTORSKIN_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#ifndef GUCEF_GUI_CFONTVARIANT_H
#include "gucefGUI_CFontVariant.h"
#define GUCEF_GUI_CFONTVARIANT_H
#endif /* GUCEF_GUI_CFONTVARIANT_H ? */

#include "gucefGUI_CRadialMenu.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CRadialMenu::MenuOpenedEvent = "GUCEF::GUI::CRadialMenu::MenuOpenedEvent";
const CORE::CEvent CRadialMenu::MenuClosedEvent = "GUCEF::GUI::CRadialMenu::MenuClosedEvent";
const CORE::CEvent CRadialMenu::FocusChangedEvent = "GUCEF::GUI::CRadialMenu::FocusChangedEvent";
const CORE::CEvent CRadialMenu::ItemRefusedEvent = "GUCEF::GUI::CRadialMenu::ItemRefusedEvent";
const CORE::CEvent CRadialMenu::HoldStartedEvent = "GUCEF::GUI::CRadialMenu::HoldStartedEvent";
const CORE::CEvent CRadialMenu::HoldCompletedEvent = "GUCEF::GUI::CRadialMenu::HoldCompletedEvent";
const CORE::CEvent CRadialMenu::HoldCanceledEvent = "GUCEF::GUI::CRadialMenu::HoldCanceledEvent";
const CORE::CEvent CRadialMenu::SubMenuRequestedEvent = "GUCEF::GUI::CRadialMenu::SubMenuRequestedEvent";
const CORE::CEvent CRadialMenu::SoundCueEvent = "GUCEF::GUI::CRadialMenu::SoundCueEvent";
const CORE::CEvent CRadialMenu::AnnouncementEvent = "GUCEF::GUI::CRadialMenu::AnnouncementEvent";
const CORE::CEvent CRadialMenu::HapticRequestedEvent = "GUCEF::GUI::CRadialMenu::HapticRequestedEvent";

const UInt32 CRadialMenu::DoubleActivationTimeMs = 400;
const Int32 CRadialMenu::DoubleActivationSlop = 4;
const UInt32 CRadialMenu::SubMenuPauseMs = 300;
const UInt32 CRadialMenu::OpenAnimationMs = 140;
const UInt32 CRadialMenu::OpenStaggerMs = 12;
const UInt32 CRadialMenu::ReducedMotionFadeMs = 60;
const UInt32 CRadialMenu::RefusalMs = 120;
const Float32 CRadialMenu::DefaultAngularHysteresis = 8.0f;
const Float32 CRadialMenu::LabelGrowFactor = 1.5f;
const Float32 CRadialMenu::HubTextRadius = 0.9f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CPropertyDescriptor PD;

const Float32 Pi = 3.14159265358979f;

/** The properties of the skin parts, in the order of CRadialMenu::EPart */
const char* const PartProperties[] = { "ItemSkin", "WedgeSkin", "HubSkin", "LabelSkin", "HoldSkin", "TetherSkin", "IconDrawing", "NeutralSkin" };

/** The properties of the fonts, in the order of CRadialMenu::EFont */
const char* const FontProperties[] = { "LabelFont", "HubFont", "HubLabelFont" };

/** The slot action ids, in the order of the compass directions N .. NW */
const char* const SlotActions[] = { "ui.slot.n", "ui.slot.ne", "ui.slot.e", "ui.slot.se", "ui.slot.s", "ui.slot.sw", "ui.slot.w", "ui.slot.nw" };

const char* const DirectionParameters[] = { "n", "ne", "e", "se", "s", "sw", "w", "nw" };

/** The control id of the press of a pointer, apart from the controls of gamepads */
const UInt32 PointerControlBase = 0x10000;

/*-------------------------------------------------------------------------*/

PD
EnumProperty( const char* name, const char* defaultValue, const char* values, const char* category, const char* description )
{GUCEF_TRACE;

    PD descriptor( name, PD::VALUETYPE_ENUM, defaultValue, PD::FLAG_DEFAULT, category, description );
    CString::StringVector parts = CString( values ).ParseElements( ',', false );
    for ( UInt32 i=0; i<(UInt32)parts.size(); ++i )
        descriptor.enumValues.push_back( parts[ i ] );
    return descriptor;
}

/*-------------------------------------------------------------------------*/

void
AppendParameter( CString& parameters, const char* name, const char* value )
{GUCEF_TRACE;

    if ( !parameters.IsNULLOrEmpty() )
        parameters += ';';
    parameters += name;
    parameters += '=';
    parameters += value;
}

/*-------------------------------------------------------------------------*/

void
AppendParameter( CString& parameters, const char* name, const CString& value )
{GUCEF_TRACE;

    AppendParameter( parameters, name, value.C_String() );
}

/*-------------------------------------------------------------------------*/

void
AppendParameter( CString& parameters, const char* name, Int32 value )
{GUCEF_TRACE;

    AppendParameter( parameters, name, CORE::Int32ToString( value ) );
}

/*-------------------------------------------------------------------------*/

/** Appends a number with one decimal to a buffer */
void
AppendNumber( char* buffer, UInt32& position, UInt32 capacity, Float32 value )
{GUCEF_TRACE;

    if ( position + 16 >= capacity )
        return;
    Int32 tenths = (Int32) floor( value * 10.0f + 0.5f );
    if ( tenths < 0 )
    {
        buffer[ position++ ] = '-';
        tenths = -tenths;
    }
    char digits[ 12 ];
    UInt32 count = 0;
    Int32 whole = tenths / 10;
    do
    {
        digits[ count++ ] = (char) ( '0' + whole % 10 );
        whole /= 10;
    }
    while ( whole > 0 && count < 11 );
    while ( count > 0 )
        buffer[ position++ ] = digits[ --count ];
    buffer[ position++ ] = '.';
    buffer[ position++ ] = (char) ( '0' + tenths % 10 );
}

/*-------------------------------------------------------------------------*/

void
AppendText( char* buffer, UInt32& position, UInt32 capacity, const char* text )
{GUCEF_TRACE;

    while ( '\0' != *text && position + 1 < capacity )
        buffer[ position++ ] = *text++;
}

/*-------------------------------------------------------------------------*/

/**
 *  The path of the hold progress: an arc around (cx, cy) of the radius from north clockwise over 'fraction' of the circle,
 *  in two halves so no arc is wider than half a circle
 */
void
MakeArcPath( Float32 cx, Float32 cy, Float32 radius, Float32 fraction, CString& path )
{GUCEF_TRACE;

    char buffer[ 256 ];
    UInt32 position = 0;
    if ( fraction > 0.9999f )
        fraction = 0.9999f;
    const Float32 end = fraction * 2.0f * Pi;
    AppendText( buffer, position, sizeof( buffer ), "M" );
    AppendNumber( buffer, position, sizeof( buffer ), cx );
    AppendText( buffer, position, sizeof( buffer ), " " );
    AppendNumber( buffer, position, sizeof( buffer ), cy - radius );
    const Float32 half = end > Pi ? Pi : end;
    const Float32 points[ 2 ] = { half, end };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( 1 == i && end <= Pi )
            break;
        AppendText( buffer, position, sizeof( buffer ), " A" );
        AppendNumber( buffer, position, sizeof( buffer ), radius );
        AppendText( buffer, position, sizeof( buffer ), " " );
        AppendNumber( buffer, position, sizeof( buffer ), radius );
        AppendText( buffer, position, sizeof( buffer ), " 0 0 1 " );
        AppendNumber( buffer, position, sizeof( buffer ), cx + radius * MATH::Sin( MATH::CTRadian< Float32 >( points[ i ] ) ) );
        AppendText( buffer, position, sizeof( buffer ), " " );
        AppendNumber( buffer, position, sizeof( buffer ), cy - radius * MATH::Cos( MATH::CTRadian< Float32 >( points[ i ] ) ) );
    }
    path.Set( buffer, position );
}

/*-------------------------------------------------------------------------*/

CRect
Offset( const CRect& rect, Int32 dx, Int32 dy )
{GUCEF_TRACE;

    return CRect( rect.left + dx, rect.top + dy, rect.width, rect.height );
}

/*-------------------------------------------------------------------------*/

CColour
WithAlpha( const CColour& colour, Float32 alpha )
{GUCEF_TRACE;

    CColour result = colour;
    result.a = (UInt8) ( (Float32) colour.a * ( alpha < 0.0f ? 0.0f : ( alpha > 1.0f ? 1.0f : alpha ) ) + 0.5f );
    return result;
}

/*-------------------------------------------------------------------------*/

TMenuTriState
ParseTriState( const CString& value )
{GUCEF_TRACE;

    if ( value.Equals( "On", false ) )
        return MENUTRISTATE_ON;
    if ( value.Equals( "Off", false ) )
        return MENUTRISTATE_OFF;
    return MENUTRISTATE_AUTO;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRadialMenu::RegisterEvents( void )
{GUCEF_TRACE;

    MenuOpenedEvent.Initialize();
    MenuClosedEvent.Initialize();
    FocusChangedEvent.Initialize();
    ItemRefusedEvent.Initialize();
    HoldStartedEvent.Initialize();
    HoldCompletedEvent.Initialize();
    HoldCanceledEvent.Initialize();
    SubMenuRequestedEvent.Initialize();
    SoundCueEvent.Initialize();
    AnnouncementEvent.Initialize();
    HapticRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::RegisterWidgetType( CWidgetTypeRegistry& registry )
{GUCEF_TRACE;

    const UInt32 flags = PD::FLAG_DEFAULT;
    CWidgetTypeInfo info;
    info.typeName = GetRegisteredTypeName();
    info.baseTypeName = "DrawSurface";
    info.category = "Menus";
    info.creator = &CRadialMenu::Create;
    info.description = "A radial menu: the items of a menu model on a ring around a hub, as tiles, circles or wedges; for mouse, keys, gamepad and touch";

    CMenuInteraction::RegisterSharedProperties( info );
    info.AddProperty( EnumProperty( "RadialStyle", "Tile", "Tile,Round,Wedge", "Menu", "The look: boxes, circles or sectors on the ring" ) );
    info.AddProperty( EnumProperty( "Placement", "Compass8", "Compass8,Even", "Menu", "The fixed compass directions of the items, or the items evenly from north clockwise" ) );
    info.AddProperty( EnumProperty( "CloseItem", "None", "None,Always,TouchOnly", "Menu", "Adds an item that closes the menu" ) );
    info.AddProperty( EnumProperty( "CloseItemDirection", "S", "N,NE,E,SE,S,SW,W,NW", "Menu", "Where the close item goes; the next free direction clockwise when taken" ) );
    info.AddProperty( EnumProperty( "HubClick", "Close", "Close,Nothing", "Input", "What a click or tap in the hub does" ) );
    info.AddProperty( PD( "FlickGestures", PD::VALUETYPE_BOOL, "true", flags, "Input", "A press-drag-release in a direction runs the item there (menus opened on a press)" ) );
    info.AddProperty( EnumProperty( "GamepadSelect", "Tap", "Tap,HoldRelease", "Input", "Tap: the stick focuses, accept runs; HoldRelease: releasing the opening button runs the focused item" ) );
    info.AddProperty( PD( "DoubleActivation", PD::VALUETYPE_BOOL, "true", flags, "Input", "A second press at the opening point soon after the open runs the primary item" ) );
    info.AddProperty( PD( "AngularTakeover", PD::VALUETYPE_FLOAT, "-1", flags, "Input", "Degrees beyond its sector an item takes from empty neighbours; -1: 22.5 for tiles and circles, 0 for wedges" ) );
    info.AddProperty( PD( "ShowTether", PD::VALUETYPE_BOOL, "true", flags, "Look", "A line from the subject to the hub when the ring had to move" ) );
    for ( UInt32 i=0; i<(UInt32)PART_COUNT; ++i )
        info.AddProperty( PD( PartProperties[ i ], PD::VALUETYPE_STRING, "", flags, "Skin", "The skin of a part of the menu, by name (theme Skin nodes); IconDrawing may also name a vector drawing" ) );
    for ( UInt32 i=0; i<(UInt32)FONT_COUNT; ++i )
        info.AddProperty( PD( FontProperties[ i ], PD::VALUETYPE_FONT, "", flags, "Text", "A font of the menu; empty for the Font of the widget" ) );
    info.AddProperty( PD( "MinimumTextScale", PD::VALUETYPE_FLOAT, "0.75", flags, "Text", "The smallest size, as a part of the size of its font, a label or a hub text gets to fit its room (fonts registered as font files)" ) );
    for ( UInt32 i=0; i<(UInt32)CMenuMetrics::CSizes::SIZE_COUNT; ++i )
        info.AddProperty( PD( CMenuMetrics::CSizes::GetPropertyName( (CMenuMetrics::CSizes::ESize) i ), PD::VALUETYPE_FLOAT, "0", flags, "Size", "A size of the size class in logical pixels (theme Style with the class of the size class); 0 for the default" ) );
    info.AddProperty( PD( "ItemColour", PD::VALUETYPE_COLOUR, "44,48,56,235", flags, "Look", "The body of an item without a skin" ) );
    info.AddProperty( PD( "FocusColour", PD::VALUETYPE_COLOUR, "90,190,230,255", flags, "Look", "The focus without a skin" ) );
    info.AddProperty( PD( "RimColour", PD::VALUETYPE_COLOUR, "120,128,140,255", flags, "Look", "The rim of an item without a skin" ) );

    return registry.RegisterType( info );
}

/*-------------------------------------------------------------------------*/

CRadialMenu::CRadialMenu( void )
    : CDrawSurface( GetRegisteredTypeName() )
    , CIMenuInteractionHost()
    , m_interaction()
    , m_metrics()
    , m_layout()
    , m_selector()
    , m_slotKeys()
    , m_numpadSlotKeys()
    , m_parameters()
    , m_itemParameters()
    , m_acceptGlyph()
    , m_text()
    , m_hubLineCount( 0 )
    , m_hubFitHint()
    , m_hubFitFocus( -1 )
    , m_hubFitWarning( false )
    , m_hubFitValid( false )
    , m_minimumTextScale( 0.75f )
    , m_skinCommands()
    , m_labelColour( 235, 235, 240, 255 )
    , m_hintColour( 170, 176, 186, 255 )
    , m_warningColour( 240, 150, 50, 255 )
    , m_itemColour( 44, 48, 56, 235 )
    , m_focusColour( 90, 190, 230, 255 )
    , m_rimColour( 120, 128, 140, 255 )
    , m_subject( 0.0f, 0.0f )
    , m_insets()
    , m_nowMs( 0 )
    , m_restMs( 0 )
    , m_takeover( 22.5f )
    , m_mmPerLogicalPixel( 0.0f )
    , m_screenDiagonal( 0.0f )
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_lastX( 0 )
    , m_lastY( 0 )
    , m_openX( 0 )
    , m_openY( 0 )
    , m_pressedItem( -1 )
    , m_trackedPointer( 0 )
    , m_closeItemDirection( (UInt32) CMenuItem::COMPASS_S )
    , m_openingDevice( MENUINPUTDEVICE_NONE )
    , m_trackedDevice( MENUINPUTDEVICE_NONE )
    , m_sizeClass( MENUSIZECLASS_POINTER )
    , m_requestedSizeClass( MENUSIZECLASS_AUTO )
    , m_style( RADIALSTYLE_TILE )
    , m_placement( RADIALPLACEMENT_COMPASS8 )
    , m_keyHints( MENUKEYHINTS_AUTO )
    , m_closeItem( CLOSEITEM_NONE )
    , m_gamepadSelect( GAMEPADSELECT_TAP )
    , m_previousFocus( GUCEF_NULL )
    , m_measured( false )
    , m_reducedMotion( false )
    , m_hubCloses( true )
    , m_outsidePasses( false )
    , m_flickGestures( true )
    , m_doubleActivation( true )
    , m_showTether( true )
    , m_hasSubject( true )
    , m_tracking( false )
    , m_pressedHub( false )
    , m_flick( false )
    , m_doubleActivationUsed( false )
    , m_openingPressHeld( false )
    , m_closeItemAdded( false )
    , m_closing( false )
    , m_inRoutedMouse( false )
    , m_baseDirty( false )
    , m_overlayDirty( false )
    , m_animating( false )
{GUCEF_TRACE;

    m_interaction.SetWidget( this, this );
    m_skinCommands.reserve( 8 );
    for ( UInt32 i=0; i<(UInt32)CRadialLayout::MAX_ITEMS; ++i )
        m_labelShortened[ i ] = false;
    for ( UInt32 i=0; i<(UInt32)HUB_MAX_LINES; ++i )
        m_hubLineTones[ i ] = HUBTONE_LABEL;

    // the slot actions by key position and on the numpad, clockwise from north
    static const INPUT::KeyCode letters[ 8 ] = { INPUT::KEYCODE_W, INPUT::KEYCODE_E, INPUT::KEYCODE_D, INPUT::KEYCODE_C,
                                                 INPUT::KEYCODE_X, INPUT::KEYCODE_Z, INPUT::KEYCODE_A, INPUT::KEYCODE_Q };
    static const INPUT::KeyCode numpad[ 8 ] = { INPUT::KEYCODE_NUMPAD8, INPUT::KEYCODE_NUMPAD9, INPUT::KEYCODE_NUMPAD6, INPUT::KEYCODE_NUMPAD3,
                                                INPUT::KEYCODE_NUMPAD2, INPUT::KEYCODE_NUMPAD1, INPUT::KEYCODE_NUMPAD4, INPUT::KEYCODE_NUMPAD7 };
    for ( UInt32 i=0; i<8; ++i )
    {
        m_slotKeys.Bind( SlotActions[ i ], letters[ i ], 0 );
        m_numpadSlotKeys.Bind( SlotActions[ i ], numpad[ i ], 0 );
    }
}

/*-------------------------------------------------------------------------*/

CRadialMenu::~CRadialMenu()
{GUCEF_TRACE;

    m_interaction.SetWidget( GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CWidget*
CRadialMenu::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CRadialMenu();
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::GetCapabilities( GUCEF::set< CString >& capabilities )
{GUCEF_TRACE;

    capabilities.insert( "RadialMenu" );
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialMenu::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CRadialMenu";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetModel( const CMenuModel& model )
{GUCEF_TRACE;

    if ( m_interaction.IsOpen() )
        m_interaction.Close( MENUCLOSE_REPLACED );
    m_interaction.SetModel( model );
    m_closeItemAdded = false;

    CString problem;
    if ( !model.Validate( problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRadialMenu: the model of menu \"" << GetName() << "\": " << problem );
    Warm();
}

/*-------------------------------------------------------------------------*/

const CMenuModel&
CRadialMenu::GetModel( void ) const
{GUCEF_TRACE;

    return m_interaction.GetModel();
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::SetSubMenu( const CString& itemId, const CMenuModel* subMenu )
{GUCEF_TRACE;

    return m_interaction.SetSubMenu( itemId, subMenu );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetOpeningInputDevice( TMenuInputDevice device )
{GUCEF_TRACE;

    m_openingDevice = device;
}

/*-------------------------------------------------------------------------*/

TMenuInputDevice
CRadialMenu::DeviceOfTrigger( TMenuOpenTrigger trigger ) const
{GUCEF_TRACE;

    switch ( trigger )
    {
        case MENUOPENTRIGGER_KEY: return MENUINPUTDEVICE_KEYBOARD;
        case MENUOPENTRIGGER_GAMEPAD: return MENUINPUTDEVICE_GAMEPAD;
        default: break;
    }
    if ( MENUINPUTDEVICE_TOUCH == m_openingDevice || MENUINPUTDEVICE_PEN == m_openingDevice )
        return m_openingDevice;
    return MENUINPUTDEVICE_MOUSE;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::ShowAtPoint( Int32 x, Int32 y, TMenuOpenTrigger trigger, UInt32 pointerId )
{GUCEF_TRACE;

    return Open( CRadialLayout::TPoint( (Float32) x, (Float32) y ), true, trigger, pointerId );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::ShowForRect( const CRect& subjectRect, TMenuOpenTrigger trigger )
{GUCEF_TRACE;

    const bool hasSubject = !subjectRect.IsEmpty();
    CRadialLayout::TPoint centre( (Float32) subjectRect.left + 0.5f * (Float32) subjectRect.width,
                                  (Float32) subjectRect.top + 0.5f * (Float32) subjectRect.height );
    return Open( centre, hasSubject, trigger, 0 );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::ReadSettings( void )
{GUCEF_TRACE;

    const CString& style = GetPropertyRef( "RadialStyle" );
    m_style = style.Equals( "Wedge", false ) ? RADIALSTYLE_WEDGE : ( style.Equals( "Round", false ) ? RADIALSTYLE_ROUND : RADIALSTYLE_TILE );
    m_placement = GetPropertyRef( "Placement" ).Equals( "Even", false ) ? RADIALPLACEMENT_EVEN : RADIALPLACEMENT_COMPASS8;
    m_requestedSizeClass = CMenuMetrics::ParseSizeClass( GetPropertyRef( "SizeClass" ) );
    m_metrics.SetScale( GetFloatProperty( "MenuScale" ) );
    const CString& closeItem = GetPropertyRef( "CloseItem" );
    m_closeItem = closeItem.Equals( "Always", false ) ? CLOSEITEM_ALWAYS : ( closeItem.Equals( "TouchOnly", false ) ? CLOSEITEM_TOUCH_ONLY : CLOSEITEM_NONE );
    CMenuItem::ECompassDirection closeDirection = CMenuItem::ParseDirection( GetPropertyRef( "CloseItemDirection" ) );
    m_closeItemDirection = CMenuItem::COMPASS_AUTO == closeDirection ? (UInt32) CMenuItem::COMPASS_S : (UInt32) closeDirection;
    m_hubCloses = !GetPropertyRef( "HubClick" ).Equals( "Nothing", false );
    m_outsidePasses = GetPropertyRef( "OutsideClick" ).Equals( "CloseAndPass", false );
    m_flickGestures = GetBoolProperty( "FlickGestures" );
    m_doubleActivation = GetBoolProperty( "DoubleActivation" );
    m_showTether = GetBoolProperty( "ShowTether" );
    const CString& keyHints = GetPropertyRef( "KeyHints" );
    m_keyHints = keyHints.Equals( "Always", false ) ? MENUKEYHINTS_ALWAYS : ( keyHints.Equals( "Never", false ) ? MENUKEYHINTS_NEVER : MENUKEYHINTS_AUTO );
    m_gamepadSelect = GetPropertyRef( "GamepadSelect" ).Equals( "HoldRelease", false ) ? GAMEPADSELECT_HOLD_RELEASE : GAMEPADSELECT_TAP;
    // Auto follows the preferences of the user; until the input layer offers them it means off
    m_reducedMotion = MENUTRISTATE_ON == ParseTriState( GetPropertyRef( "ReducedMotion" ) );

    m_interaction.ReadSharedSettings();
}

/*-------------------------------------------------------------------------*/

CRect
CRadialMenu::GetSafeArea( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    Int32 width = 0;
    Int32 height = 0;
    if ( GUCEF_NULL != context )
    {
        width = (Int32) context->GetLogicalWidth();
        height = (Int32) context->GetLogicalHeight();
    }
    // m_insets holds the left, top, right and bottom insets in its left, top, width and height
    return CRect( m_insets.left, m_insets.top, width - m_insets.left - m_insets.width, height - m_insets.top - m_insets.height );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::LayOut( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();

    // the style class of the style and of the size class, so the theme's sizes and parts of both apply
    CString styleClass = 0 == m_style ? "Tile" : ( RADIALSTYLE_ROUND == m_style ? "Round" : "Wedge" );
    styleClass += ' ';
    styleClass += CMenuMetrics::GetSizeClassName( m_sizeClass );
    CString current;
    if ( !GetExplicitProperty( EWidgetProperty_StyleClass, current ) || current != styleClass )
        SetProperty( EWidgetProperty_StyleClass, styleClass );

    for ( UInt32 i=0; i<(UInt32)PART_COUNT; ++i )
        m_parts[ i ] = GetPropertyRef( PartProperties[ i ] );
    for ( UInt32 i=0; i<(UInt32)FONT_COUNT; ++i )
    {
        m_fonts[ i ] = GetPropertyRef( FontProperties[ i ] );
        if ( m_fonts[ i ].IsNULLOrEmpty() )
            m_fonts[ i ] = GetPropertyRef( EWidgetProperty_Font );
    }
    m_labelColour = GetColourProperty( "LabelColour" );
    m_hintColour = GetColourProperty( "HintColour" );
    m_warningColour = GetColourProperty( "WarningColour" );
    m_itemColour = GetColourProperty( "ItemColour" );
    m_focusColour = GetColourProperty( "FocusColour" );
    m_rimColour = GetColourProperty( "RimColour" );

    CMenuMetrics::CSizes sizes;
    CMenuMetrics::GetClassDefaults( m_sizeClass, sizes );
    for ( UInt32 i=0; i<(UInt32)CMenuMetrics::CSizes::SIZE_COUNT; ++i )
    {
        const Float32 value = GetFloatProperty( CMenuMetrics::CSizes::GetPropertyName( (CMenuMetrics::CSizes::ESize) i ) );
        if ( value > 0.0f )
            sizes.Set( (CMenuMetrics::CSizes::ESize) i, value );
    }
    if ( GUCEF_NULL != context )
        m_metrics.SetWindowHeight( (Float32) context->GetLogicalHeight() * (Float32) context->GetRenderScale(), (Float32) context->GetRenderScale() );
    m_metrics.Apply( m_sizeClass, m_style, sizes );

    const Float32 takeover = GetFloatProperty( "AngularTakeover" );
    m_takeover = takeover >= 0.0f ? takeover : ( RADIALSTYLE_WEDGE == m_style ? 0.0f : 22.5f );

    const CMenuModel& model = m_interaction.GetModel();
    m_layout.SetGeometry( m_metrics.GetSizes(), m_style, m_placement );
    m_layout.SetItems( model, m_closeItemDirection, CLOSEITEM_NONE != m_closeItem || m_closeItemAdded );
    const Float32 maxLabel = m_metrics.GetSizes().Get( CMenuMetrics::CSizes::SIZE_LABELMAXWIDTH );
    const Float32 minimumTextScale = GetFloatProperty( "MinimumTextScale" );
    m_minimumTextScale = minimumTextScale > 0.0f && minimumTextScale <= 1.0f ? minimumTextScale : 0.75f;
    m_hubFitValid = false;
    for ( UInt32 i=0; i<model.GetItemCount() && i<(UInt32)CRadialLayout::MAX_ITEMS; ++i )
        FitLabel( i, maxLabel );
    m_layout.Place( m_subject, GetSafeArea(), MENUSIZECLASS_TOUCHPORTRAIT == m_sizeClass, m_hasSubject );
    m_selector.Configure( m_layout, m_takeover, DefaultAngularHysteresis );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::Open( const CRadialLayout::TPoint& subject, bool hasSubject, TMenuOpenTrigger trigger, UInt32 pointerId )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CRadialMenu: the menu \"" << GetName() << "\" has no context and cannot open" );
        return false;
    }
    if ( m_interaction.IsOpen() )
        m_interaction.Close( MENUCLOSE_REPLACED );
    if ( m_closeItemAdded )
    {
        m_interaction.GetRootModel().RemoveItem( m_interaction.GetRootModel().GetItemCount() - 1 );
        m_closeItemAdded = false;
    }

    ReadSettings();
    const TMenuInputDevice device = DeviceOfTrigger( trigger );
    m_interaction.Open( trigger, device, m_nowMs );

    // the close item, when the menu asks for one and the model has none
    CMenuModel& root = m_interaction.GetRootModel();
    const bool wantCloseItem = CLOSEITEM_ALWAYS == m_closeItem || ( CLOSEITEM_TOUCH_ONLY == m_closeItem && MENUINPUTDEVICE_TOUCH == device );
    if ( wantCloseItem )
    {
        bool hasCloseItem = false;
        for ( UInt32 i=0; i<root.GetItemCount(); ++i )
            hasCloseItem = hasCloseItem || CMenuItem::ROLE_CLOSE == root.GetItem( i ).GetRole();
        if ( !hasCloseItem && root.GetItemCount() < (UInt32) CRadialLayout::MAX_ITEMS )
        {
            CMenuItem closeItem;
            closeItem.SetId( "close" );
            closeItem.SetLabel( GetProperty( "CloseText" ) );
            closeItem.SetIcon( "close" );
            closeItem.SetRole( CMenuItem::ROLE_CLOSE );
            root.AddItem( closeItem );
            m_closeItemAdded = true;
        }
    }
    else
    if ( CLOSEITEM_TOUCH_ONLY == m_closeItem )
    {
        // TouchOnly on another device: no close item is placed
        m_closeItem = CLOSEITEM_NONE;
    }

    m_subject = subject;
    m_hasSubject = hasSubject;
    m_openX = (Int32) subject.x;
    m_openY = (Int32) subject.y;
    m_sizeClass = m_metrics.ChooseSizeClass( m_requestedSizeClass, device, GetSafeArea() );
    LayOut();
    if ( m_layout.IsNoRoom() || 0 == m_layout.GetItemCount() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRadialMenu: no room for the ring of menu \"" << GetName() << "\" in the safe area, it is not opened" );
        m_interaction.Close( MENUCLOSE_NOROOM );
        return false;
    }

    m_previousFocus = context->GetFocus();
    SetSize( CUVector( CUDim( 1.0f, 0 ), CUDim( 1.0f, 0 ) ) );
    if ( !context->ShowPopup( this, 0, 0 ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CRadialMenu: the context did not show menu \"" << GetName() << "\" as a popup; it must be a root widget" );
        m_interaction.Close( MENUCLOSE_HOST );
        return false;
    }
    context->SetFocus( this );

    m_tracking = false;
    m_pressedHub = false;
    m_pressedItem = -1;
    m_flick = false;
    m_doubleActivationUsed = false;
    m_openingPressHeld = MENUOPENTRIGGER_PRESSED == trigger || ( MENUOPENTRIGGER_GAMEPAD == trigger && GAMEPADSELECT_HOLD_RELEASE == m_gamepadSelect );
    m_lastX = m_openX;
    m_lastY = m_openY;
    if ( MENUOPENTRIGGER_PRESSED == trigger )
    {
        // the menu follows the press that opened it: the press point is where the flick is measured from
        context->CancelPointerCapture( "a radial menu opened on the press" );
        m_flick = true;
        m_tracking = true;
        m_trackedPointer = pointerId;
        m_trackedDevice = device;
        m_pressX = m_openX;
        m_pressY = m_openY;
        m_restMs = m_nowMs;
    }

    // keys and gamepads open with a focus, because accept runs it; pointers show none until they point
    m_selector.ResetStick( -1 );
    if ( MENUOPENTRIGGER_KEY == trigger || MENUOPENTRIGGER_GAMEPAD == trigger )
    {
        const Int32 opening = m_interaction.GetModel().GetOpeningFocusIndex();
        m_interaction.SetFocus( opening, MENUFOCUSSOURCE_OPEN, device );
        m_selector.ResetStick( opening );
    }

    m_animating = true;
    MarkDirty( true );
    m_interaction.RaiseOpened( m_sizeClass, m_style, m_layout.IsMoved() );
    if ( !m_interaction.IsOpen() )
        return false;
    FlushDrawing();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::EndOpeningPress( void )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() || !m_openingPressHeld )
        return;
    m_openingPressHeld = false;

    if ( MENUOPENTRIGGER_PRESSED == m_interaction.GetOpenTrigger() )
    {
        ReleaseOpeningPress( m_trackedDevice, m_lastX, m_lastY );
        return;
    }
    if ( MENUOPENTRIGGER_GAMEPAD == m_interaction.GetOpenTrigger() && GAMEPADSELECT_HOLD_RELEASE == m_gamepadSelect )
    {
        // the release runs the focused item; a release with the stick at rest cancels
        const Int32 focus = m_interaction.GetFocus();
        if ( m_selector.IsStickAtRest() || focus < 0 )
        {
            m_interaction.Close( MENUCLOSE_CANCELKEY );
            return;
        }
        m_interaction.RequestRun( focus, MENUACTIVATION_HOLDRELEASE, MENUINPUTDEVICE_GAMEPAD );
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::Close( void )
{GUCEF_TRACE;

    m_interaction.Close( MENUCLOSE_HOST );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::IsOpen( void ) const
{GUCEF_TRACE;

    return m_interaction.IsOpen();
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::SetFocusedItem( const CString& itemId )
{GUCEF_TRACE;

    const Int32 index = m_interaction.GetModel().FindItemIndex( itemId );
    if ( index < 0 || !m_layout.IsItemPlaced( (UInt32) index ) )
        return false;
    m_interaction.SetFocus( index, MENUFOCUSSOURCE_HOST, m_interaction.GetLastInputDevice() );
    m_selector.ResetStick( index );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CRadialMenu::GetFocusedIndex( void ) const
{GUCEF_TRACE;

    return m_interaction.GetFocus();
}

/*-------------------------------------------------------------------------*/

Int32
CRadialMenu::HitTest( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    const CRadialLayout::TPoint hub = m_layout.GetHubCentre();
    return m_selector.SelectPointer( (Float32) x - hub.x, (Float32) y - hub.y, -1 );
}

/*-------------------------------------------------------------------------*/

Int32
CRadialMenu::SelectByVector( Float32 x, Float32 y ) const
{GUCEF_TRACE;

    return m_selector.SelectNearest( x, y );
}

/*-------------------------------------------------------------------------*/

const CRadialLayout&
CRadialMenu::GetLayout( void ) const
{GUCEF_TRACE;

    return m_layout;
}

/*-------------------------------------------------------------------------*/

const CMenuMetrics&
CRadialMenu::GetMetrics( void ) const
{GUCEF_TRACE;

    return m_metrics;
}

/*-------------------------------------------------------------------------*/

TMenuSizeClass
CRadialMenu::GetSizeClass( void ) const
{GUCEF_TRACE;

    return m_sizeClass;
}

/*-------------------------------------------------------------------------*/

TRadialMenuStyle
CRadialMenu::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::GetPromptActions( GUCEF::vector< CString >& actionIds, GUCEF::vector< CString >& labels ) const
{GUCEF_TRACE;

    m_interaction.GetPromptActions( actionIds, labels );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::AreKeyHintsShown( void ) const
{GUCEF_TRACE;

    if ( MENUKEYHINTS_ALWAYS == m_keyHints )
        return true;
    if ( MENUKEYHINTS_NEVER == m_keyHints )
        return false;
    const TMenuInputDevice device = m_interaction.GetLastInputDevice();
    return MENUINPUTDEVICE_KEYBOARD == device || MENUINPUTDEVICE_MOUSE == device;
}

/*-------------------------------------------------------------------------*/

CString
CRadialMenu::GetKeyBadge( Int32 index ) const
{GUCEF_TRACE;

    const CMenuModel& model = m_interaction.GetModel();
    if ( index < 0 || index >= (Int32) model.GetItemCount() )
        return CString::Empty;
    const CMenuItem& item = model.GetItem( (UInt32) index );
    if ( !item.GetShortcutText().IsNULLOrEmpty() )
        return item.GetShortcutText();
    if ( RADIALPLACEMENT_COMPASS8 != m_placement || !m_layout.IsItemPlaced( (UInt32) index ) )
        return CString::Empty;
    const Int32 sector = m_layout.GetItemSector( (UInt32) index );
    if ( sector < 0 || sector >= 8 )
        return CString::Empty;
    return m_slotKeys.GetShortcutText( SlotActions[ sector ] );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::GetHubHint( CString& hint, bool& warning ) const
{GUCEF_TRACE;

    const Int32 focus = m_interaction.GetFocus();
    const bool keyHints = AreKeyHintsShown();
    if ( focus >= 0 )
    {
        m_interaction.GetHint( hint, warning, keyHints ? GetKeyBadge( focus ) : CString::Empty, keyHints, m_acceptGlyph );
        return;
    }

    // no focus (a pointer in the hub): the primary item, with its key and the double activation for keyboard users
    warning = false;
    hint.Clear();
    const Int32 primary = m_interaction.GetModel().GetPrimaryIndex();
    if ( primary < 0 )
        return;
    hint = m_interaction.GetText( "PrimaryText" );
    hint += ": ";
    hint += m_interaction.GetModel().GetItem( (UInt32) primary ).GetLabel();
    if ( keyHints )
    {
        const CString badge = GetKeyBadge( primary );
        hint += " (";
        if ( !badge.IsNULLOrEmpty() )
        {
            hint += badge;
            hint += ", ";
        }
        hint += m_interaction.GetText( "DoubleClickText" );
        hint += ')';
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetAcceptGlyph( const CString& glyph )
{GUCEF_TRACE;

    m_acceptGlyph = glyph;
    MarkDirty( false );
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap&
CRadialMenu::GetSlotKeys( void )
{GUCEF_TRACE;

    return m_slotKeys;
}

/*-------------------------------------------------------------------------*/

CKeyboardShortcutMap&
CRadialMenu::GetNumpadSlotKeys( void )
{GUCEF_TRACE;

    return m_numpadSlotKeys;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetPhysicalMetrics( Float32 millimetresPerLogicalPixel, bool measured, Float32 screenDiagonalInches )
{GUCEF_TRACE;

    m_mmPerLogicalPixel = millimetresPerLogicalPixel;
    m_measured = measured;
    m_screenDiagonal = screenDiagonalInches;
    m_metrics.SetPhysicalMetrics( millimetresPerLogicalPixel, measured );
    m_metrics.SetScreenDiagonal( screenDiagonalInches );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetSafeAreaInsets( Int32 left, Int32 top, Int32 right, Int32 bottom )
{GUCEF_TRACE;

    m_insets = CRect( left, top, right, bottom );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::Relayout( void )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return;
    const Int32 focus = m_interaction.GetFocus();
    LayOut();
    if ( focus >= 0 )
        m_selector.ResetStick( focus );
    MarkDirty( true );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::MarkDirty( bool base )
{GUCEF_TRACE;

    if ( base )
        m_baseDirty = true;
    m_overlayDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::SetFocusTo( Int32 index, TMenuFocusSource source, TMenuInputDevice device )
{GUCEF_TRACE;

    m_interaction.SetFocus( index, source, device );
    if ( MENUFOCUSSOURCE_STICK != source && m_interaction.IsOpen() )
        m_selector.ResetStick( index );
    if ( index != m_interaction.GetFocus() )
        return;
    m_restMs = m_nowMs;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::PressOutside( TMenuInputDevice device, TMouseButton button )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    const bool pass = m_outsidePasses;
    const bool routedMouse = m_inRoutedMouse;
    m_interaction.Close( MENUCLOSE_OUTSIDE );
    if ( !pass )
        return true;
    if ( routedMouse && GUCEF_NULL != context && MOUSEBUTTON_NONE != button )
    {
        // the press goes to what is under it now that the menu is gone
        context->InjectMouseButton( button, true );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::ReleaseOpeningPress( TMenuInputDevice device, Int32 x, Int32 y )
{GUCEF_TRACE;

    m_flick = false;
    m_tracking = false;
    m_openingPressHeld = false;
    const Float32 dx = (Float32) ( x - m_pressX );
    const Float32 dy = (Float32) ( y - m_pressY );
    if ( dx * dx + dy * dy <= m_layout.GetHubRadius() * m_layout.GetHubRadius() )
    {
        // within the hub's distance: the ring stays open as a clicked ring
        return;
    }
    if ( !m_flickGestures )
        return;
    const Int32 item = m_selector.SelectNearest( dx, dy );
    if ( item >= 0 )
        m_interaction.RequestRun( item, MENUACTIVATION_FLICK, device );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::HandlePointer( TMenuPointerPhase phase, TMenuInputDevice device, UInt32 pointerId, Int32 x, Int32 y, TMouseButton button )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;

    const CRadialLayout::TPoint hub = m_layout.GetHubCentre();
    const Float32 dx = (Float32) x - hub.x;
    const Float32 dy = (Float32) y - hub.y;
    const UInt32 control = PointerControlBase + pointerId;
    const bool otherPointer = m_tracking && pointerId != m_trackedPointer;

    switch ( phase )
    {
        case MENUPOINTER_DOWN:
        {
            m_interaction.NoteInput( device );
            if ( otherPointer )
            {
                // another finger: outside it closes, on the menu it is ignored while the first one is down
                if ( CRadialSelector::HIT_OUTSIDE == m_selector.SelectPointer( dx, dy, -1 ) )
                    return PressOutside( device, button );
                return true;
            }
            if ( ( MENUINPUTDEVICE_MOUSE == device || MENUINPUTDEVICE_PEN == device ) && MOUSEBUTTON_RIGHT == button )
            {
                m_interaction.Close( MENUCLOSE_SECONDARYCLICK );
                return true;
            }
            if ( MOUSEBUTTON_RIGHT == button || MOUSEBUTTON_MIDDLE == button )
                return true;

            // a second press at the opening point runs the primary item, before the hub would close the ring
            const Int32 slop = MENUINPUTDEVICE_TOUCH == device ? 3 * DoubleActivationSlop : DoubleActivationSlop;
            if ( m_doubleActivation && !m_doubleActivationUsed && MENUOPENTRIGGER_PRESSED != m_interaction.GetOpenTrigger() &&
                 m_nowMs - m_interaction.GetOpenTimeMs() <= (UInt64) DoubleActivationTimeMs &&
                 x - m_openX >= -slop && x - m_openX <= slop && y - m_openY >= -slop && y - m_openY <= slop )
            {
                m_doubleActivationUsed = true;
                const Int32 primary = m_interaction.GetModel().GetPrimaryIndex();
                if ( primary >= 0 )
                {
                    m_interaction.RequestRun( primary, MENUACTIVATION_DOUBLEACTIVATION, device );
                    return true;
                }
            }

            const Int32 hit = m_selector.SelectPointer( dx, dy, m_interaction.GetFocus() );
            if ( CRadialSelector::HIT_OUTSIDE == hit )
                return PressOutside( device, button );

            m_tracking = true;
            m_trackedPointer = pointerId;
            m_trackedDevice = device;
            m_pressedItem = -1;
            m_pressedHub = false;
            m_lastX = x;
            m_lastY = y;
            if ( hit >= 0 )
            {
                m_pressedItem = hit;
                SetFocusTo( hit, MENUFOCUSSOURCE_POINTER, device );
                if ( !m_interaction.IsOpen() )
                    return true;
                m_interaction.PressConfirm( hit, device, control );
                if ( !m_interaction.IsOpen() )
                    return true;
                m_interaction.SetPressed( hit );
            }
            else
            if ( CRadialSelector::HIT_HUB == hit )
            {
                m_pressedHub = true;
                MarkDirty( false );
            }
            return true;
        }
        case MENUPOINTER_MOVE:
        {
            if ( otherPointer )
                return true;
            m_lastX = x;
            m_lastY = y;
            if ( m_flick && m_tracking )
            {
                // the drag of a press that opened the ring focuses what its release would run
                const Float32 fdx = (Float32) ( x - m_pressX );
                const Float32 fdy = (Float32) ( y - m_pressY );
                if ( fdx * fdx + fdy * fdy > m_layout.GetHubRadius() * m_layout.GetHubRadius() )
                {
                    const Int32 item = m_selector.SelectNearest( fdx, fdy );
                    if ( item >= 0 && item != m_interaction.GetFocus() )
                        SetFocusTo( item, MENUFOCUSSOURCE_POINTER, device );
                }
                return true;
            }
            if ( m_tracking && m_pressedItem >= 0 )
            {
                // sliding off the item before the release cancels its press
                const Int32 hit = m_selector.SelectPointer( dx, dy, m_pressedItem );
                if ( hit != m_pressedItem )
                {
                    m_pressedItem = -1;
                    m_interaction.SetPressed( -1 );
                    if ( m_interaction.IsHolding() )
                        m_interaction.CancelConfirm();
                    if ( MENUINPUTDEVICE_TOUCH == device )
                        return true;
                }
                else
                {
                    return true;
                }
            }
            if ( MENUINPUTDEVICE_TOUCH == device )
                return true;

            // hover of a mouse or pen
            const Int32 hit = m_selector.SelectPointer( dx, dy, m_interaction.GetFocus() );
            if ( hit >= 0 )
            {
                if ( hit != m_interaction.GetFocus() )
                    SetFocusTo( hit, MENUFOCUSSOURCE_POINTER, device );
            }
            else
            if ( CRadialSelector::HIT_HUB == hit && m_interaction.GetFocus() >= 0 && MENUFOCUSSOURCE_POINTER == m_interaction.GetFocusSource() )
            {
                SetFocusTo( -1, MENUFOCUSSOURCE_POINTER, device );
            }
            return true;
        }
        case MENUPOINTER_UP:
        {
            if ( otherPointer )
                return true;
            if ( !m_tracking )
                return true;
            m_lastX = x;
            m_lastY = y;
            if ( m_flick )
            {
                ReleaseOpeningPress( device, x, y );
                return true;
            }
            m_tracking = false;

            const Int32 pressedItem = m_pressedItem;
            const bool pressedHub = m_pressedHub;
            m_pressedItem = -1;
            m_pressedHub = false;
            if ( m_interaction.ReleaseConfirm( control ) )
            {
                m_interaction.SetPressed( -1 );
                return true;
            }
            const Int32 hit = m_selector.SelectPointer( dx, dy, pressedItem );
            if ( pressedItem >= 0 )
            {
                m_interaction.SetPressed( -1 );
                if ( hit != pressedItem )
                    return true;
                // the first of two presses only arms the item
                if ( m_interaction.IsAwaitingSecondPress() )
                    return true;
                m_interaction.RequestRun( pressedItem, MENUINPUTDEVICE_TOUCH == device ? MENUACTIVATION_TAP : MENUACTIVATION_CLICK, device );
                return true;
            }
            if ( pressedHub )
            {
                MarkDirty( false );
                if ( CRadialSelector::HIT_HUB == hit && m_hubCloses )
                    m_interaction.Close( MENUCLOSE_HUB );
            }
            return true;
        }
        case MENUPOINTER_CANCEL:
        default:
        {
            if ( otherPointer )
                return true;
            m_tracking = false;
            m_flick = false;
            m_pressedHub = false;
            m_pressedItem = -1;
            if ( m_interaction.IsHolding() )
                m_interaction.CancelConfirm();
            m_interaction.SetPressed( -1 );
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

Int32
CRadialMenu::ItemAtDirection( CMenuItem::ECompassDirection direction ) const
{GUCEF_TRACE;

    if ( CMenuItem::COMPASS_AUTO == direction )
        return -1;
    if ( RADIALPLACEMENT_COMPASS8 == m_placement )
        return m_layout.GetSectorItem( (UInt32) direction - 1 );
    const CRadialLayout::TPoint vector = CRadialLayout::DirectionOf( CMenuItem::GetDirectionAngle( direction ) );
    return m_selector.SelectNearest( vector.x, vector.y );
}

/*-------------------------------------------------------------------------*/

Int32
CRadialMenu::NextItem( Int32 from, bool clockwise ) const
{GUCEF_TRACE;

    const Int32 count = (Int32) m_layout.GetSectorCount();
    if ( 0 == count )
        return -1;
    Int32 sector = from >= 0 ? m_layout.GetItemSector( (UInt32) from ) : -1;
    if ( sector < 0 )
        sector = clockwise ? count - 1 : 0;
    for ( Int32 step=1; step<=count; ++step )
    {
        const Int32 next = ( ( sector + ( clockwise ? step : -step ) ) % count + count ) % count;
        const Int32 item = m_layout.GetSectorItem( (UInt32) next );
        if ( item >= 0 )
            return item;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::FocusDirection( Float32 dx, Float32 dy, TMenuFocusSource source, TMenuInputDevice device )
{GUCEF_TRACE;

    const Int32 item = m_selector.SelectNearest( dx, dy );
    if ( item >= 0 )
        SetFocusTo( item, source, device );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::HandleNavigation( TNavigation navigation, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    const TMenuFocusSource source = MENUINPUTDEVICE_GAMEPAD == device ? MENUFOCUSSOURCE_DPAD : MENUFOCUSSOURCE_KEY;
    switch ( navigation )
    {
        case NAVIGATION_UP: FocusDirection( 0.0f, -1.0f, source, device ); return true;
        case NAVIGATION_DOWN: FocusDirection( 0.0f, 1.0f, source, device ); return true;
        case NAVIGATION_LEFT: FocusDirection( -1.0f, 0.0f, source, device ); return true;
        case NAVIGATION_RIGHT: FocusDirection( 1.0f, 0.0f, source, device ); return true;
        case NAVIGATION_NEXT: SetFocusTo( NextItem( m_interaction.GetFocus(), true ), MENUFOCUSSOURCE_CYCLE, device ); return true;
        case NAVIGATION_PREVIOUS: SetFocusTo( NextItem( m_interaction.GetFocus(), false ), MENUFOCUSSOURCE_CYCLE, device ); return true;
        case NAVIGATION_ACCEPT:
        {
            const Int32 focus = m_interaction.GetFocus();
            if ( focus >= 0 )
                m_interaction.RequestRun( focus, MENUINPUTDEVICE_KEYBOARD == device ? MENUACTIVATION_KEY : MENUACTIVATION_ACCEPT, device );
            return true;
        }
        case NAVIGATION_CANCEL:
        {
            m_interaction.Back( device );
            return true;
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::HandleSlotAction( CMenuItem::ECompassDirection direction, TMenuInputDevice device )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    const Int32 item = ItemAtDirection( direction );
    if ( item >= 0 )
        m_interaction.RequestRun( item, MENUACTIVATION_SLOT, device );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::HandleAccept( bool down, TMenuInputDevice device, UInt32 control )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( device );
    if ( !down )
    {
        m_interaction.ReleaseConfirm( control );
        return true;
    }
    const Int32 focus = m_interaction.GetFocus();
    if ( focus < 0 )
        return true;
    if ( m_interaction.PressConfirm( focus, device, control ) )
        return true;
    m_interaction.RequestRun( focus, MENUINPUTDEVICE_KEYBOARD == device ? MENUACTIVATION_KEY : MENUACTIVATION_ACCEPT, device );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::HandleStickSample( const INPUT::CInputAxisSample& sample )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() )
        return false;
    m_interaction.NoteInput( MENUINPUTDEVICE_GAMEPAD );
    const Int32 item = m_selector.SelectStick( sample );
    if ( item >= 0 && item != m_interaction.GetFocus() )
        SetFocusTo( item, MENUFOCUSSOURCE_STICK, MENUINPUTDEVICE_GAMEPAD );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::AdvanceTime( UInt32 deltaInMs )
{GUCEF_TRACE;

    m_nowMs += deltaInMs;
    if ( !m_interaction.IsOpen() )
        return;

    if ( m_interaction.Update( m_nowMs ) )
        MarkDirty( false );
    if ( !m_interaction.IsOpen() )
        return;

    // a drag that rests on an item with a sub-menu opens it, and the drag goes on from there
    const Int32 focus = m_interaction.GetFocus();
    if ( m_flick && focus >= 0 && m_nowMs - m_restMs >= (UInt64) SubMenuPauseMs &&
         ( m_interaction.GetModel().GetItem( (UInt32) focus ).HasSubMenu() ) )
    {
        m_pressX = m_lastX;
        m_pressY = m_lastY;
        m_interaction.RequestRun( focus, MENUACTIVATION_FLICK, m_trackedDevice );
        if ( !m_interaction.IsOpen() )
            return;
    }

    if ( m_animating )
    {
        m_animating = IsAnimating();
        MarkDirty( true );
    }
    FlushDrawing();
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::IsAnimating( void ) const
{GUCEF_TRACE;

    const UInt64 elapsed = m_nowMs - m_interaction.GetOpenTimeMs();
    const UInt32 count = m_layout.GetSectorCount();
    const UInt64 length = m_reducedMotion ? ReducedMotionFadeMs : OpenAnimationMs + OpenStaggerMs * ( count > 0 ? count - 1 : 0 );
    if ( elapsed <= length )
        return true;
    return m_interaction.GetRefusedItem() >= 0 && m_nowMs - m_interaction.GetRefusedTimeMs() <= (UInt64) RefusalMs;
}

/*-------------------------------------------------------------------------*/

Float32
CRadialMenu::ItemAlpha( UInt32 index, Float32& slide ) const
{GUCEF_TRACE;

    slide = 0.0f;
    const Float32 elapsed = (Float32) ( m_nowMs - m_interaction.GetOpenTimeMs() );
    if ( m_reducedMotion )
    {
        const Float32 t = elapsed / (Float32) ReducedMotionFadeMs;
        return t > 1.0f ? 1.0f : t;
    }
    const Int32 sector = m_layout.GetItemSector( index );
    const Float32 start = (Float32) OpenStaggerMs * (Float32) ( sector < 0 ? 0 : sector );
    Float32 t = ( elapsed - start ) / (Float32) OpenAnimationMs;
    t = t < 0.0f ? 0.0f : ( t > 1.0f ? 1.0f : t );
    const Float32 eased = 1.0f - ( 1.0f - t ) * ( 1.0f - t );
    slide = 1.0f - eased;
    return eased;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( m_interaction.IsOpen() )
    {
        if ( MouseMoveEvent == eventId || MouseDownEvent == eventId || MouseUpEvent == eventId )
        {
            const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
            const TMenuPointerPhase phase = MouseMoveEvent == eventId ? MENUPOINTER_MOVE : ( MouseDownEvent == eventId ? MENUPOINTER_DOWN : MENUPOINTER_UP );
            m_inRoutedMouse = true;
            HandlePointer( phase, MENUINPUTDEVICE_MOUSE, 0, pointer->x, pointer->y, pointer->button );
            m_inRoutedMouse = false;
            return true;
        }
        if ( KeyDownEvent == eventId )
        {
            // the compass slot keys; the other keys become navigation
            const CKeyEventData* key = static_cast< const CKeyEventData* >( &eventData );
            CString action = m_slotKeys.FindAction( key->keyCode, key->modifiers );
            if ( action.IsNULLOrEmpty() )
                action = m_numpadSlotKeys.FindAction( key->keyCode, key->modifiers );
            for ( UInt32 i=0; i<8 && !action.IsNULLOrEmpty(); ++i )
            {
                if ( action == SlotActions[ i ] )
                {
                    HandleSlotAction( (CMenuItem::ECompassDirection) ( i + 1 ), MENUINPUTDEVICE_KEYBOARD );
                    return true;
                }
            }
            m_interaction.NoteInput( MENUINPUTDEVICE_KEYBOARD );
            return false;
        }
        if ( NavigationEvent == eventId )
        {
            const CNavigationEventData* navigation = static_cast< const CNavigationEventData* >( &eventData );
            return HandleNavigation( navigation->direction, MENUINPUTDEVICE_KEYBOARD );
        }
    }
    return CDrawSurface::OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::SetVisibility( const bool isVisible )
{GUCEF_TRACE;

    const bool result = CDrawSurface::SetVisibility( isVisible );
    if ( !isVisible && !m_closing && m_interaction.IsOpen() )
    {
        // hidden by someone else, for example another popup that replaced it
        m_interaction.Close( MENUCLOSE_REPLACED );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return m_interaction.IsOpen();
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( m_interaction.IsOpen() && GUCEF_NULL != context && context->GetPopup() != this )
    {
        m_interaction.Close( MENUCLOSE_REPLACED );
        return;
    }
    AdvanceTime( deltaInMs );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::OnMenuInteractionClose( TMenuCloseReason reason )
{GUCEF_TRACE;

    m_closing = true;
    m_tracking = false;
    m_flick = false;
    m_pressedItem = -1;
    m_pressedHub = false;
    m_openingPressHeld = false;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context && context->GetPopup() == this )
        context->ClosePopup();
    else
    if ( IsVisible() )
        CDrawSurface::SetVisibility( false );
    if ( GUCEF_NULL != context && GUCEF_NULL != m_previousFocus && MENUCLOSE_OUTSIDE != reason )
        context->SetFocus( m_previousFocus );
    m_previousFocus = GUCEF_NULL;
    Clear();
    Commit();
    m_baseDirty = false;
    m_overlayDirty = false;
    m_closing = false;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::OnMenuInteractionChanged( void )
{GUCEF_TRACE;

    MarkDirty( false );
    // a refusal shakes the item for a moment: drawn every frame until it is over
    if ( m_interaction.GetRefusedItem() >= 0 && m_nowMs - m_interaction.GetRefusedTimeMs() <= (UInt64) RefusalMs )
        m_animating = true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::OnMenuInteractionLevelChanged( TMenuInputDevice device )
{GUCEF_TRACE;

    // the sub-menu opens at the same hub; keys and gamepads get its opening focus
    LayOut();
    m_selector.ResetStick( -1 );
    if ( MENUINPUTDEVICE_KEYBOARD == device || MENUINPUTDEVICE_GAMEPAD == device )
    {
        const Int32 opening = m_interaction.GetModel().GetOpeningFocusIndex();
        m_interaction.SetFocus( opening, MENUFOCUSSOURCE_OPEN, device );
        m_selector.ResetStick( opening );
    }
    m_restMs = m_nowMs;
    MarkDirty( true );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::FlushDrawing( void )
{GUCEF_TRACE;

    if ( !m_interaction.IsOpen() || ( !m_baseDirty && !m_overlayDirty ) )
        return;
    Draw();
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::Draw( void )
{GUCEF_TRACE;

    if ( m_baseDirty )
    {
        Clear();
        DrawBase();
        BeginOverlay();
        DrawOverlay();
        Commit();
    }
    else
    {
        BeginOverlay();
        DrawOverlay();
        CommitOverlay();
    }
    m_baseDirty = false;
    m_overlayDirty = false;
}

/*-------------------------------------------------------------------------*/

const char*
CRadialMenu::FormName( void ) const
{GUCEF_TRACE;

    switch ( m_sizeClass )
    {
        case MENUSIZECLASS_GAMEPAD: return "gamepad";
        case MENUSIZECLASS_TOUCH:
        case MENUSIZECLASS_TOUCHPORTRAIT: return "touch";
        default: return "pointer";
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::ComposeItemParameters( UInt32 index, const char* state, CString& parameters ) const
{GUCEF_TRACE;

    const CMenuItem& item = m_interaction.GetModel().GetItem( index );
    const bool consequential = item.IsConsequential();
    parameters.Clear();
    AppendParameter( parameters, "state", state );
    AppendParameter( parameters, "accent", consequential ? "warn" : "none" );
    AppendParameter( parameters, "holdMark", consequential && m_interaction.NeedsConfirm( (Int32) index, MENUINPUTDEVICE_GAMEPAD ) && !m_interaction.IsPressTwice() &&
                                             MENUSIZECLASS_POINTER != m_sizeClass ? "on" : "off" );
    AppendParameter( parameters, "checked", item.IsChecked() ? "on" : "off" );
    const bool badge = AreKeyHintsShown() && !GetKeyBadge( (Int32) index ).IsNULLOrEmpty();
    AppendParameter( parameters, "badge", badge ? "on" : "off" );
    if ( RADIALSTYLE_WEDGE == m_style )
    {
        const Int32 sector = m_layout.GetItemSector( index );
        if ( sector >= 0 )
        {
            const CRect box = m_layout.GetWedgeRect();
            AppendParameter( parameters, "outline", m_layout.GetSectorOutline( (UInt32) sector ) );
            AppendParameter( parameters, "well", m_layout.GetSectorWell( (UInt32) sector ) );
            AppendParameter( parameters, "edge", m_layout.GetSectorEdge( (UInt32) sector ) );
            AppendParameter( parameters, "width", box.width );
            AppendParameter( parameters, "height", box.height );
            const CRect itemRect = m_layout.GetItemRect( index );
            AppendParameter( parameters, "itemX", itemRect.left + itemRect.width / 2 - box.left );
            AppendParameter( parameters, "itemY", itemRect.top + itemRect.height / 2 - box.top );
            AppendParameter( parameters, "itemSize", itemRect.width );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::DrawPart( EPart part, const CRect& rect, const CString& parameters, const CColour& tint, bool warm )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    const CString& name = m_parts[ part ];
    if ( GUCEF_NULL == context || name.IsNULLOrEmpty() || rect.IsEmpty() )
        return false;

    const CString* drawing = GUCEF_NULL;
    CDrawSurface::EVectorFit fit = CDrawSurface::VECTORFIT_STRETCH;
    const CISkin* skin = context->FindSkin( name );
    const CString* skinParameters = GUCEF_NULL;
    if ( GUCEF_NULL != skin )
    {
        if ( skin->GetKind() == "vector" )
        {
            const CVectorSkin* vectorSkin = static_cast< const CVectorSkin* >( skin );
            drawing = &vectorSkin->GetDrawing();
            fit = vectorSkin->GetFit();
            skinParameters = &vectorSkin->GetParameters();
        }
        else
        {
            if ( warm )
                return true;
            // a skin of pictures paints itself; its commands are added as they are
            m_skinCommands.clear();
            if ( !skin->PaintInState( *this, *context, rect, m_skinCommands, 0 ) )
                return false;
            for ( UInt32 i=0; i<(UInt32)m_skinCommands.size(); ++i )
            {
                const TCommand& command = m_skinCommands[ i ];
                switch ( command.type )
                {
                    case COMMAND_IMAGE: DrawImage( command.image, command.rect, command.source, command.colour ); break;
                    case COMMAND_FILLRECT: FillRect( command.rect, command.colour ); break;
                    case COMMAND_STROKERECT: StrokeRect( command.rect, command.colour, command.thickness ); break;
                    case COMMAND_VECTOR: DrawVector( command.image, command.rect, command.text, (EVectorFit) command.x0, command.colour ); break;
                    default: break;
                }
            }
            return true;
        }
    }
    else
    if ( PART_ICON == part && context->HasVectorDrawing( name ) )
    {
        // IconDrawing may name a drawing directly
        drawing = &name;
        fit = CDrawSurface::VECTORFIT_CONTAIN;
    }
    if ( GUCEF_NULL == drawing || !context->HasVectorDrawing( *drawing ) )
        return false;

    m_parameters.Clear();
    if ( GUCEF_NULL != skinParameters )
        m_parameters = *skinParameters;
    if ( !parameters.IsNULLOrEmpty() )
    {
        if ( !m_parameters.IsNULLOrEmpty() )
            m_parameters += ';';
        m_parameters += parameters;
    }
    if ( warm )
    {
        // the mesh at the real pixel size, as the drivers ask for it when they draw
        const Int32 scale = (Int32) context->GetRenderScale();
        context->GetVectorMesh( *drawing, m_parameters, fit, rect.width * scale, rect.height * scale );
        return true;
    }
    DrawVector( *drawing, rect, m_parameters, fit, tint );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawItem( UInt32 index, const char* state, Float32 alpha, Int32 dx, Int32 dy, bool warm )
{GUCEF_TRACE;

    const CMenuItem& item = m_interaction.GetModel().GetItem( index );
    const CColour tint = WithAlpha( CColour( 255, 255, 255, 255 ), alpha );
    const CRect rect = Offset( m_layout.GetItemRect( index ), dx, dy );
    ComposeItemParameters( index, state, m_itemParameters );

    bool drawn = false;
    if ( RADIALSTYLE_WEDGE == m_style )
        drawn = DrawPart( PART_WEDGE, Offset( m_layout.GetWedgeRect(), dx, dy ), m_itemParameters, tint, warm );
    else
        drawn = DrawPart( PART_ITEM, rect, m_itemParameters, tint, warm );
    if ( !drawn && !warm )
    {
        // no skin: a plain box with a rim; focus and pressed in the focus colour, a second frame for consequential items
        const bool focus = 0 == strcmp( state, "focus" ) || 0 == strcmp( state, "pressed" );
        FillRect( rect, WithAlpha( 0 == strcmp( state, "pressed" ) ? m_focusColour : m_itemColour, alpha ) );
        StrokeRect( rect, WithAlpha( focus ? m_focusColour : m_rimColour, alpha ), focus ? 2 : 1 );
        if ( item.IsConsequential() )
            StrokeRect( CRect( rect.left - 3, rect.top - 3, rect.width + 6, rect.height + 6 ), WithAlpha( m_warningColour, alpha ), 1 );
    }

    if ( !item.GetIcon().IsNULLOrEmpty() )
    {
        const Int32 side = RADIALSTYLE_WEDGE == m_style ? ( rect.width * 17 ) / 20 : rect.width / 2;
        const CRect iconRect( rect.left + ( rect.width - side ) / 2, rect.top + ( rect.height - side ) / 2, side, side );
        m_parameters.Clear();
        CString iconParameters = "icon=";
        iconParameters += item.GetIcon();
        iconParameters += ";state=";
        iconParameters += state;
        DrawPart( PART_ICON, iconRect, iconParameters, tint, warm );
    }

    if ( !warm && AreKeyHintsShown() )
    {
        const CString badge = GetKeyBadge( (Int32) index );
        if ( !badge.IsNULLOrEmpty() )
        {
            CGUIContext* context = GetContext();
            Int32 width = 0;
            Int32 height = 0;
            if ( GUCEF_NULL != context )
                context->MeasureText( m_fonts[ FONT_LABEL ], badge, 0, width, height );
            // in a wedge the icon fills the item: the badge sits at its lower right corner, with a rim
            const Int32 top = RADIALSTYLE_WEDGE == m_style ? rect.Bottom() - height + 2 : rect.top + 1;
            const Int32 right = RADIALSTYLE_WEDGE == m_style ? rect.Right() + 3 : rect.Right() - 2;
            const CRect box( right - width - 4, top, width + 4, height );
            FillRect( box, WithAlpha( CColour( 0, 0, 0, 160 ), alpha ) );
            if ( RADIALSTYLE_WEDGE == m_style )
                StrokeRect( box, WithAlpha( m_rimColour, alpha ), 1 );
            DrawString( m_fonts[ FONT_LABEL ], badge, box.left + 2, box.top, WithAlpha( m_labelColour, alpha ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawEmptySector( UInt32 sector, Float32 alpha, bool warm )
{GUCEF_TRACE;

    const CRect box = m_layout.GetWedgeRect();
    m_itemParameters.Clear();
    AppendParameter( m_itemParameters, "state", "empty" );
    AppendParameter( m_itemParameters, "accent", "none" );
    AppendParameter( m_itemParameters, "outline", m_layout.GetSectorOutline( sector ) );
    AppendParameter( m_itemParameters, "well", m_layout.GetSectorWell( sector ) );
    AppendParameter( m_itemParameters, "edge", m_layout.GetSectorEdge( sector ) );
    AppendParameter( m_itemParameters, "width", box.width );
    AppendParameter( m_itemParameters, "height", box.height );
    DrawPart( PART_WEDGE, box, m_itemParameters, WithAlpha( CColour( 255, 255, 255, 255 ), alpha ), warm );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawLabel( UInt32 index, const char* state, Float32 alpha, Int32 dx, Int32 dy )
{GUCEF_TRACE;

    const CMenuItem& item = m_interaction.GetModel().GetItem( index );
    const CRect text = Offset( m_layout.GetLabelRect( index ), dx, dy );
    const CRect plate( text.left - 4, text.top - 2, text.width + 8, text.height + 4 );
    m_itemParameters.Clear();
    AppendParameter( m_itemParameters, "state", state );
    AppendParameter( m_itemParameters, "accent", item.IsConsequential() ? "warn" : "none" );
    AppendParameter( m_itemParameters, "withReason", "off" );
    DrawPart( PART_LABEL, plate, m_itemParameters, WithAlpha( CColour( 255, 255, 255, 255 ), alpha ), false );

    const bool disabled = !item.IsEnabled();
    CColour colour = disabled ? m_hintColour : m_labelColour;
    if ( 0 == strcmp( state, "focus" ) || 0 == strcmp( state, "pressed" ) )
        colour = m_labelColour;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context || index >= (UInt32) CRadialLayout::MAX_ITEMS || m_labelFonts[ index ].IsNULLOrEmpty() )
    {
        DrawTextInRect( FONT_LABEL, item.GetLabel(), text, m_layout.GetLabelAlignment( index ), WithAlpha( colour, alpha ) );
        return;
    }

    // the lines of the fit of LayOut(), aligned as the layout says, centred in the height of the label
    const CString& font = m_labelFonts[ index ];
    const CString* lines[ 2 ] = { &m_labelLines[ 2 * index ], &m_labelLines[ 2 * index + 1 ] };
    const UInt32 lineCount = lines[ 1 ]->IsNULLOrEmpty() ? 1 : 2;
    const Int32 lineHeight = context->GetLineHeight( font );
    const Int32 alignment = m_layout.GetLabelAlignment( index );
    Int32 y = text.top + ( text.height - lineHeight * (Int32) lineCount ) / 2;
    for ( UInt32 l=0; l<lineCount; ++l )
    {
        Int32 width = 0;
        Int32 height = 0;
        context->MeasureText( font, *lines[ l ], 0, width, height );
        Int32 x = text.left;
        if ( 0 == alignment )
            x = text.left + ( text.width - width ) / 2;
        else
        if ( 1 == alignment )
            x = text.Right() - width;
        DrawString( font, *lines[ l ], x, y, WithAlpha( colour, alpha ) );
        y += lineHeight;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::GetLabelFit( UInt32 index, CString& font, CString& firstLine, CString& secondLine ) const
{GUCEF_TRACE;

    if ( index >= (UInt32) CRadialLayout::MAX_ITEMS )
    {
        font.Clear();
        firstLine.Clear();
        secondLine.Clear();
        return false;
    }
    font = m_labelFonts[ index ];
    firstLine = m_labelLines[ 2 * index ];
    secondLine = m_labelLines[ 2 * index + 1 ];
    return m_labelShortened[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CRadialMenu::GetHubLineCount( void ) const
{GUCEF_TRACE;

    return m_hubLineCount;
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialMenu::GetHubLine( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_hubLineCount ? m_hubLines[ index ] : CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CString&
CRadialMenu::GetHubLineFont( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_hubLineCount ? m_hubLineFonts[ index ] : CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CRadialMenu::GetFontStepCount( const CString& font ) const
{GUCEF_TRACE;

    // a font file has sizes; a bitmap font only the one it was made with
    CGUIContext* context = GetContext();
    CFontVariant variant;
    CFontVariant::Parse( font, variant );
    if ( GUCEF_NULL == context || !context->HasFontFile( variant.baseName ) )
        return 1;
    const UInt32 size = variant.size > 0 ? variant.size : CGUIContext::DefaultFontFileSize;
    const UInt32 smallest = (UInt32) ceil( (Float32) size * m_minimumTextScale - 0.01f );
    return smallest >= size || 0 == smallest ? 1 : size - smallest + 1;
}

/*-------------------------------------------------------------------------*/

CString
CRadialMenu::GetFontAtStep( const CString& font, UInt32 step, UInt32 stepCount ) const
{GUCEF_TRACE;

    // step 0 is the font itself, each further step is a pixel per em less
    if ( 0 == step || stepCount <= 1 )
        return font;
    CFontVariant variant;
    CFontVariant::Parse( font, variant );
    const UInt32 size = variant.size > 0 ? variant.size : CGUIContext::DefaultFontFileSize;
    const UInt32 last = step < stepCount ? step : stepCount - 1;
    return variant.FormatWithSize( size > last ? size - last : 1 );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::FitTwoLines( const CString& font, const CString& text, Int32 maxWidth, bool allowTwo, CString& first, CString& second, Int32& width )
{GUCEF_TRACE;

    first = text;
    second.Clear();
    width = 0;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return false;
    Int32 height = 0;
    context->MeasureText( font, text, 0, width, height );
    if ( width <= maxWidth )
        return true;
    if ( !allowTwo )
        return false;

    // the split at a space that gives the narrowest pair of lines
    const char* bytes = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    Int32 best = -1;
    Int32 bestWidth = 0;
    for ( UInt32 i=1; i+1<size; ++i )
    {
        if ( ' ' != bytes[ i ] )
            continue;
        Int32 headWidth = 0;
        Int32 tailWidth = 0;
        context->MeasureText( font, CString( bytes, i, true ), 0, headWidth, height );
        context->MeasureText( font, CString( bytes + i + 1, size - i - 1, true ), 0, tailWidth, height );
        const Int32 widest = headWidth > tailWidth ? headWidth : tailWidth;
        if ( best < 0 || widest < bestWidth )
        {
            best = (Int32) i;
            bestWidth = widest;
        }
    }
    if ( best < 0 || bestWidth > maxWidth )
        return false;
    first = CString( bytes, (UInt32) best, true );
    second = CString( bytes + best + 1, size - (UInt32) best - 1, true );
    width = bestWidth;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::ShortenTwoLines( const CString& font, const CString& text, Int32 maxWidth, CString& first, CString& second, Int32& width )
{GUCEF_TRACE;

    // the whole words that fit on the first line, the rest on the second with "..." where it is cut
    first.Clear();
    second.Clear();
    width = 0;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return;
    const char* bytes = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 split = 0;
    Int32 height = 0;
    for ( UInt32 i=1; i<size; ++i )
    {
        if ( ' ' != bytes[ i ] )
            continue;
        Int32 headWidth = 0;
        context->MeasureText( font, CString( bytes, i, true ), 0, headWidth, height );
        if ( headWidth > maxWidth )
            break;
        split = i;
    }
    bool cut = false;
    if ( 0 == split )
    {
        first = CWidgetPainter::FitText( *context, font, text, maxWidth, cut );
    }
    else
    {
        first = CString( bytes, split, true );
        second = CWidgetPainter::FitText( *context, font, CString( bytes + split + 1, size - split - 1, true ), maxWidth, cut );
    }
    Int32 firstWidth = 0;
    Int32 secondWidth = 0;
    context->MeasureText( font, first, 0, firstWidth, height );
    if ( !second.IsNULLOrEmpty() )
        context->MeasureText( font, second, 0, secondWidth, height );
    width = firstWidth > secondWidth ? firstWidth : secondWidth;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::FitLabel( UInt32 index, Float32 maxWidth )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context || index >= (UInt32) CRadialLayout::MAX_ITEMS )
        return;
    const CString& text = m_interaction.GetModel().GetItem( index ).GetLabel();
    CString& font = m_labelFonts[ index ];
    CString& first = m_labelLines[ 2 * index ];
    CString& second = m_labelLines[ 2 * index + 1 ];
    m_labelShortened[ index ] = false;
    font = m_fonts[ FONT_LABEL ];
    first.Clear();
    second.Clear();
    if ( text.IsNULLOrEmpty() )
    {
        m_layout.SetLabelSizes( index, 0.0f, (Float32) context->GetLineHeight( font ) );
        return;
    }

    // one line, else two lines of whole words; then each smaller size of the font the same way
    const Int32 limit = (Int32) maxWidth;
    const UInt32 steps = GetFontStepCount( m_fonts[ FONT_LABEL ] );
    Int32 width = 0;
    bool fits = false;
    for ( UInt32 s=0; s<steps && !fits; ++s )
    {
        font = GetFontAtStep( m_fonts[ FONT_LABEL ], s, steps );
        fits = FitTwoLines( font, text, limit, true, first, second, width );
    }
    // then wider than the label width, at the smallest size; only then shortened
    const Int32 grown = (Int32) ( maxWidth * LabelGrowFactor );
    if ( !fits )
        fits = FitTwoLines( font, text, grown, true, first, second, width );
    if ( !fits )
    {
        ShortenTwoLines( font, text, grown, first, second, width );
        m_labelShortened[ index ] = true;
    }
    const UInt32 lines = second.IsNULLOrEmpty() ? 1 : 2;
    m_layout.SetLabelSizes( index, (Float32) width, (Float32) ( context->GetLineHeight( font ) * (Int32) lines ) );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawTextInRect( EFont font, const CString& text, const CRect& rect, Int32 alignment, const CColour& colour )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context || text.IsNULLOrEmpty() )
        return;
    bool cut = false;
    const CString fitted = CWidgetPainter::FitText( *context, m_fonts[ font ], text, rect.width + 1, cut );
    Int32 width = 0;
    Int32 height = 0;
    context->MeasureText( m_fonts[ font ], fitted, 0, width, height );
    Int32 x = rect.left;
    if ( 0 == alignment )
        x = rect.left + ( rect.width - width ) / 2;
    else
    if ( 1 == alignment )
        x = rect.Right() - width;
    DrawString( m_fonts[ font ], fitted, x, rect.top + ( rect.height - height ) / 2, colour );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawHub( bool warm, Int32 focus )
{GUCEF_TRACE;

    const CRadialLayout::TPoint centre = m_layout.GetHubCentre();
    const Int32 radius = (Int32) ( m_layout.GetHubRadius() + 0.5f );
    const CRect rect( (Int32) centre.x - radius, (Int32) centre.y - radius, 2 * radius, 2 * radius );

    const CMenuModel& model = m_interaction.GetModel();
    const bool denied = focus >= 0 && !model.GetItem( (UInt32) focus ).IsEnabled();
    m_itemParameters.Clear();
    AppendParameter( m_itemParameters, "state", m_pressedHub ? "pressed" : ( denied ? "denied" : "normal" ) );
    if ( focus >= 0 && m_layout.IsItemPlaced( (UInt32) focus ) )
    {
        const Int32 sector = m_layout.GetItemSector( (UInt32) focus );
        if ( RADIALPLACEMENT_COMPASS8 == m_placement && sector >= 0 && sector < 8 )
            AppendParameter( m_itemParameters, "focus", DirectionParameters[ sector ] );
        else
            AppendParameter( m_itemParameters, "focus", (Int32) ( m_layout.GetItemAngle( (UInt32) focus ) * 180.0f / Pi + 0.5f ) );
    }
    else
    {
        AppendParameter( m_itemParameters, "focus", "none" );
    }
    AppendParameter( m_itemParameters, "form", FormName() );
    AppendParameter( m_itemParameters, "close", m_hubCloses && ( MENUSIZECLASS_TOUCH == m_sizeClass || MENUSIZECLASS_TOUCHPORTRAIT == m_sizeClass ) ? "on" : "off" );
    AppendParameter( m_itemParameters, "stick", "off" );
    if ( !DrawPart( PART_HUB, rect, m_itemParameters, CColour( 255, 255, 255, 255 ), warm ) && !warm )
    {
        StrokeRect( rect, m_rimColour, 1 );
        if ( focus >= 0 && m_layout.IsItemPlaced( (UInt32) focus ) )
        {
            const CRadialLayout::TPoint direction = CRadialLayout::DirectionOf( m_layout.GetItemAngle( (UInt32) focus ) );
            DrawLine( (Int32) centre.x, (Int32) centre.y, (Int32) ( centre.x + direction.x * (Float32) radius ), (Int32) ( centre.y + direction.y * (Float32) radius ),
                      denied ? m_hintColour : m_focusColour, 2 );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawHubTexts( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return;
    bool warning = false;
    GetHubHint( m_text, warning );
    const Int32 focus = m_interaction.GetFocus();
    if ( !m_hubFitValid || focus != m_hubFitFocus || warning != m_hubFitWarning || m_text != m_hubFitHint )
        FitHubTexts( m_text, warning, focus );

    // the lines of the fit from top to bottom, centred on the hub
    const CRadialLayout::TPoint centre = m_layout.GetHubCentre();
    Int32 total = 0;
    for ( UInt32 l=0; l<m_hubLineCount; ++l )
        total += context->GetLineHeight( m_hubLineFonts[ l ] );
    Int32 y = (Int32) centre.y - total / 2;
    for ( UInt32 l=0; l<m_hubLineCount; ++l )
    {
        Int32 width = 0;
        Int32 height = 0;
        context->MeasureText( m_hubLineFonts[ l ], m_hubLines[ l ], 0, width, height );
        const CColour& colour = HUBTONE_WARNING == m_hubLineTones[ l ] ? m_warningColour : ( HUBTONE_HINT == m_hubLineTones[ l ] ? m_hintColour : m_labelColour );
        DrawString( m_hubLineFonts[ l ], m_hubLines[ l ], (Int32) centre.x - width / 2, y, colour );
        y += context->GetLineHeight( m_hubLineFonts[ l ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::FitHubTexts( const CString& hint, bool warning, Int32 focus )
{GUCEF_TRACE;

    m_hubFitValid = true;
    m_hubFitFocus = focus;
    m_hubFitWarning = warning;
    m_hubFitHint = hint;
    m_hubLineCount = 0;

    const CMenuModel& model = m_interaction.GetModel();
    const CString& label = focus >= 0 && (UInt32) focus < model.GetItemCount() ? model.GetItem( (UInt32) focus ).GetLabel() : CString::Empty;
    const CString* texts[ 4 ] = { &model.GetSubject(), &model.GetSubjectDetail(), &label, &hint };
    const EFont fonts[ 4 ] = { FONT_HUB, FONT_LABEL, FONT_HUBLABEL, FONT_LABEL };
    const EHubTone tones[ 4 ] = { HUBTONE_LABEL, HUBTONE_HINT, HUBTONE_LABEL, warning ? HUBTONE_WARNING : HUBTONE_HINT };
    UInt32 steps = 1;
    for ( UInt32 f=0; f<(UInt32)FONT_COUNT; ++f )
    {
        const UInt32 fontSteps = GetFontStepCount( m_fonts[ f ] );
        steps = fontSteps > steps ? fontSteps : steps;
    }

    // each smaller size of the fonts; when even the smallest does not fit, the detail is left out, then the subject when the focus or a
    // hint has something to say; only then lines are shortened
    for ( UInt32 drop=0; drop<3; ++drop )
    {
        if ( 1 == drop )
        {
            if ( texts[ 1 ]->IsNULLOrEmpty() )
                continue;
            texts[ 1 ] = &CString::Empty;
        }
        else
        if ( 2 == drop )
        {
            if ( label.IsNULLOrEmpty() && hint.IsNULLOrEmpty() )
                break;
            texts[ 0 ] = &CString::Empty;
        }
        for ( UInt32 s=0; s<steps; ++s )
        {
            if ( PlaceHubTexts( texts, fonts, tones, 4, s, false ) )
                return;
        }
    }
    PlaceHubTexts( texts, fonts, tones, 4, steps - 1, true );
}

/*-------------------------------------------------------------------------*/

bool
CRadialMenu::PlaceHubTexts( const CString* const* texts, const EFont* fonts, const EHubTone* tones, UInt32 count, UInt32 step, bool shorten )
{GUCEF_TRACE;

    m_hubLineCount = 0;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return false;
    const Float32 radius = m_layout.GetHubRadius() * HubTextRadius;
    const Int32 maxWidth = (Int32) ( 2.0f * radius );

    // the lines of the texts at the size of the step, each text on one or two lines
    Int32 widths[ HUB_MAX_LINES ];
    Int32 heights[ HUB_MAX_LINES ];
    bool fits = true;
    for ( UInt32 t=0; t<count; ++t )
    {
        if ( texts[ t ]->IsNULLOrEmpty() || m_hubLineCount + 2 > (UInt32) HUB_MAX_LINES )
            continue;
        const CString& baseFont = m_fonts[ fonts[ t ] ];
        const CString font = GetFontAtStep( baseFont, step, GetFontStepCount( baseFont ) );
        CString& first = m_hubLines[ m_hubLineCount ];
        CString& second = m_hubLines[ m_hubLineCount + 1 ];
        Int32 width = 0;
        if ( !FitTwoLines( font, *texts[ t ], maxWidth, true, first, second, width ) )
        {
            if ( !shorten )
                return false;
            ShortenTwoLines( font, *texts[ t ], maxWidth, first, second, width );
        }
        const UInt32 lines = second.IsNULLOrEmpty() ? 1 : 2;
        for ( UInt32 l=0; l<lines; ++l )
        {
            Int32 height = 0;
            context->MeasureText( font, m_hubLines[ m_hubLineCount ], 0, widths[ m_hubLineCount ], height );
            heights[ m_hubLineCount ] = context->GetLineHeight( font );
            m_hubLineFonts[ m_hubLineCount ] = font;
            m_hubLineTones[ m_hubLineCount ] = tones[ t ];
            ++m_hubLineCount;
        }
    }

    // a shortened fit keeps the lines that fit in the height of the circle, from the top
    Int32 total = 0;
    for ( UInt32 l=0; l<m_hubLineCount; ++l )
        total += heights[ l ];
    while ( shorten && m_hubLineCount > 1 && (Float32) total > 1.8f * radius )
    {
        --m_hubLineCount;
        total -= heights[ m_hubLineCount ];
    }

    // each line inside the circle at its height: the width of the circle at the edge of the line further from the centre, less the
    // leading above and below the glyphs
    Float32 top = -0.5f * (Float32) total;
    for ( UInt32 l=0; l<m_hubLineCount; ++l )
    {
        const Float32 inset = 0.2f * (Float32) heights[ l ];
        const Float32 nearEdge = fabs( top + inset );
        const Float32 farEdge = fabs( top + (Float32) heights[ l ] - inset );
        const Float32 distance = nearEdge > farEdge ? nearEdge : farEdge;
        const Float32 chord = distance < radius ? 2.0f * MATH::Sqrt( radius * radius - distance * distance ) : 0.0f;
        if ( (Float32) widths[ l ] > chord )
        {
            fits = false;
            if ( !shorten )
                return false;
            bool cut = false;
            m_hubLines[ l ] = CWidgetPainter::FitText( *context, m_hubLineFonts[ l ], m_hubLines[ l ], (Int32) chord, cut );
        }
        top += (Float32) heights[ l ];
    }
    return fits;
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawHold( void )
{GUCEF_TRACE;

    const CRadialLayout::TPoint centre = m_layout.GetHubCentre();
    const Int32 radius = (Int32) ( m_layout.GetHubRadius() + 0.5f );
    const CRect rect( (Int32) centre.x - radius, (Int32) centre.y - radius, 2 * radius, 2 * radius );
    const UInt32 step = m_interaction.GetHoldProgressStep();
    const Float32 progress = (Float32) step / (Float32) CMenuHoldTracker::ProgressSteps;

    // the progress in 64 steps, so at most 64 meshes of the arc exist per size
    CString arc;
    MakeArcPath( (Float32) radius, (Float32) radius, (Float32) radius - 2.0f, progress, arc );
    m_itemParameters.Clear();
    AppendParameter( m_itemParameters, "arc", arc );
    AppendParameter( m_itemParameters, "progress", CORE::FloatToString( progress ) );
    AppendParameter( m_itemParameters, "radius", radius );
    if ( !DrawPart( PART_HOLD, rect, m_itemParameters, CColour( 255, 255, 255, 255 ), false ) )
    {
        const Int32 length = (Int32) ( (Float32) rect.width * progress );
        FillRect( CRect( rect.left, rect.Bottom() + 2, length, 3 ), m_warningColour );
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawTether( void )
{GUCEF_TRACE;

    const CRadialLayout::TPoint start = m_layout.GetTetherStart();
    const CRadialLayout::TPoint end = m_layout.GetSubjectPoint();
    const Int32 left = (Int32) ( start.x < end.x ? start.x : end.x );
    const Int32 top = (Int32) ( start.y < end.y ? start.y : end.y );
    const Int32 right = (Int32) ( start.x < end.x ? end.x : start.x ) + 1;
    const Int32 bottom = (Int32) ( start.y < end.y ? end.y : start.y ) + 1;
    const CRect rect( left, top, right - left, bottom - top );
    m_itemParameters.Clear();
    AppendParameter( m_itemParameters, "x1", (Int32) start.x - left );
    AppendParameter( m_itemParameters, "y1", (Int32) start.y - top );
    AppendParameter( m_itemParameters, "x2", (Int32) end.x - left );
    AppendParameter( m_itemParameters, "y2", (Int32) end.y - top );
    if ( !DrawPart( PART_TETHER, rect, m_itemParameters, CColour( 255, 255, 255, 255 ), false ) )
        DrawLine( (Int32) start.x, (Int32) start.y, (Int32) end.x, (Int32) end.y, m_rimColour, 1 );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawBase( void )
{GUCEF_TRACE;

    if ( m_showTether && m_layout.HasTether() )
        DrawTether();

    const CMenuModel& model = m_interaction.GetModel();
    if ( RADIALSTYLE_WEDGE == m_style )
    {
        Float32 slide = 0.0f;
        const Float32 alpha = ItemAlpha( 0, slide );
        for ( UInt32 s=0; s<m_layout.GetSectorCount(); ++s )
            if ( m_layout.GetSectorItem( s ) < 0 )
                DrawEmptySector( s, alpha, false );
    }
    for ( UInt32 i=0; i<model.GetItemCount() && i<(UInt32)CRadialLayout::MAX_ITEMS; ++i )
    {
        if ( !m_layout.IsItemPlaced( i ) )
            continue;
        Float32 slide = 0.0f;
        const Float32 alpha = ItemAlpha( i, slide );
        Int32 dx = 0;
        Int32 dy = 0;
        if ( slide > 0.0f && RADIALSTYLE_WEDGE != m_style )
        {
            // from 60 % of the ring radius to the place of the item
            const CRadialLayout::TPoint direction = CRadialLayout::DirectionOf( m_layout.GetItemAngle( i ) );
            const CRadialLayout::TPoint hub = m_layout.GetHubCentre();
            const CRect itemRect = m_layout.GetItemRect( i );
            const Float32 ix = (Float32) itemRect.left + 0.5f * (Float32) itemRect.width - hub.x;
            const Float32 iy = (Float32) itemRect.top + 0.5f * (Float32) itemRect.height - hub.y;
            const Float32 distance = -0.4f * slide * MATH::Sqrt( ix * ix + iy * iy );
            dx = (Int32) ( direction.x * distance );
            dy = (Int32) ( direction.y * distance );
        }
        const char* state = model.GetItem( i ).IsEnabled() ? "normal" : "disabled";
        DrawItem( i, state, alpha, dx, dy, false );
        DrawLabel( i, state, alpha, dx, dy );
    }
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::DrawOverlay( void )
{GUCEF_TRACE;

    const CMenuModel& model = m_interaction.GetModel();
    const Int32 focus = m_interaction.GetFocus();
    const Int32 pressed = m_interaction.GetPressed();
    DrawHub( false, focus );
    if ( m_interaction.IsHolding() )
        DrawHold();
    DrawHubTexts();

    if ( focus >= 0 && focus < (Int32) model.GetItemCount() && m_layout.IsItemPlaced( (UInt32) focus ) )
    {
        const CMenuItem& item = model.GetItem( (UInt32) focus );
        const char* state = pressed == focus ? "pressed" : ( item.IsEnabled() ? "focus" : "disabled" );
        Int32 dx = 0;
        if ( m_interaction.GetRefusedItem() == focus && m_nowMs - m_interaction.GetRefusedTimeMs() <= (UInt64) RefusalMs )
        {
            // the refusal: a horizontal shake of 4 logical pixels, or a flash with reduced motion
            const Float32 t = (Float32) ( m_nowMs - m_interaction.GetRefusedTimeMs() ) / (Float32) RefusalMs;
            if ( m_reducedMotion )
                state = "pressed";
            else
                dx = (Int32) ( 4.0f * MATH::Sin( MATH::CTRadian< Float32 >( t * 6.0f * Pi ) ) );
        }
        Float32 slide = 0.0f;
        const Float32 alpha = ItemAlpha( (UInt32) focus, slide );
        DrawItem( (UInt32) focus, state, alpha, dx, 0, false );
        DrawLabel( (UInt32) focus, state, alpha, dx, 0 );
    }
    if ( pressed >= 0 && pressed != focus && pressed < (Int32) model.GetItemCount() && m_layout.IsItemPlaced( (UInt32) pressed ) )
        DrawItem( (UInt32) pressed, "pressed", 1.0f, 0, 0, false );
}

/*-------------------------------------------------------------------------*/

void
CRadialMenu::Warm( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    const CMenuModel& model = m_interaction.GetModel();
    if ( GUCEF_NULL == context || 0 == model.GetItemCount() || m_interaction.IsOpen() )
        return;

    // the meshes of every state of the items, the empty sectors and the hub for every focus, laid out at the centre of the context
    ReadSettings();
    const CRect safeArea = GetSafeArea();
    m_subject = CRadialLayout::TPoint( (Float32) safeArea.left + 0.5f * (Float32) safeArea.width, (Float32) safeArea.top + 0.5f * (Float32) safeArea.height );
    m_hasSubject = true;
    m_sizeClass = m_metrics.ChooseSizeClass( m_requestedSizeClass, DeviceOfTrigger( MENUOPENTRIGGER_RELEASED ), safeArea );
    LayOut();
    static const char* const states[ 4 ] = { "normal", "focus", "pressed", "disabled" };
    for ( UInt32 i=0; i<model.GetItemCount() && i<(UInt32)CRadialLayout::MAX_ITEMS; ++i )
    {
        if ( !m_layout.IsItemPlaced( i ) )
            continue;
        for ( UInt32 s=0; s<4; ++s )
            DrawItem( i, states[ s ], 1.0f, 0, 0, true );
        DrawHub( true, (Int32) i );
    }
    DrawHub( true, -1 );
    if ( RADIALSTYLE_WEDGE == m_style )
        for ( UInt32 s=0; s<m_layout.GetSectorCount(); ++s )
            if ( m_layout.GetSectorItem( s ) < 0 )
                DrawEmptySector( s, 1.0f, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
