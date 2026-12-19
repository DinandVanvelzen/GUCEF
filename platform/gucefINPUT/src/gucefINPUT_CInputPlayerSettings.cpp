/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_CSTICKDIRECTIONFILTER_H
#include "gucefINPUT_CStickDirectionFilter.h"
#define GUCEF_INPUT_CSTICKDIRECTIONFILTER_H
#endif /* GUCEF_INPUT_CSTICKDIRECTIONFILTER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputPlayerSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CInputPlayerSettings::DefaultHoldSeconds = 0.6f;
const Float32 CInputPlayerSettings::MinimumHoldSeconds = 0.3f;
const Float32 CInputPlayerSettings::MaximumHoldSeconds = 1.5f;
const UInt32 CInputPlayerSettings::DefaultPressTwiceWindowInMilliseconds = 1500;
const UInt32 CInputPlayerSettings::DefaultTapInMilliseconds = 250;
const UInt32 CInputPlayerSettings::DefaultDoublePressInMilliseconds = 300;
const Float32 CInputPlayerSettings::DefaultHapticsStrength = 0.7f;
const Float32 CInputPlayerSettings::AnalogNoiseFloor = 0.02f;

namespace {

/** The attribute names of the settings element; every other attribute is a custom value */
const char* const KnownAttributes[] =
{
    "holdSeconds", "pressTwiceInsteadOfHold", "pressTwiceWindowMs", "tapMs", "doublePressMs", "swapAcceptCancel",
    "haptics", "hapticsStrength", "deviceHaptics", "glyphStyle",
    "leftStickInnerDeadZone", "leftStickOuterDeadZone", "rightStickInnerDeadZone", "rightStickOuterDeadZone",
    "triggerInnerDeadZone", "triggerOuterDeadZone", "triggerPressThreshold", "triggerReleaseThreshold",
    "directionRepeatDelayMs", "directionRepeatIntervalMs", "pointerSpeed", "pointerMagnetism"
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputPlayerSettings::CInputPlayerSettings( void )
    : m_holdSeconds( DefaultHoldSeconds )
    , m_pressTwiceInsteadOfHold( false )
    , m_pressTwiceWindow( DefaultPressTwiceWindowInMilliseconds )
    , m_tap( DefaultTapInMilliseconds )
    , m_doublePress( DefaultDoublePressInMilliseconds )
    , m_swapAcceptCancel( false )
    , m_hapticsEnabled( true )
    , m_hapticsStrength( DefaultHapticsStrength )
    , m_deviceHapticsEnabled( true )
    , m_glyphStyle( "auto" )
    , m_triggers()
    , m_repeatDelay( CStickDirectionFilter::DefaultRepeatDelayInMilliseconds )
    , m_repeatInterval( CStickDirectionFilter::DefaultRepeatIntervalInMilliseconds )
    , m_pointerSpeed( 0.9f )
    , m_pointerMagnetism( 0.6f )
    , m_customValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInputPlayerSettings::Reset( void )
{GUCEF_TRACE;

    *this = CInputPlayerSettings();
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerSettings::SetHoldSeconds( Float32 seconds )
{GUCEF_TRACE;

    if ( seconds < MinimumHoldSeconds )
        seconds = MinimumHoldSeconds;
    if ( seconds > MaximumHoldSeconds )
        seconds = MaximumHoldSeconds;
    m_holdSeconds = seconds;
}

/*-------------------------------------------------------------------------*/

Float32 CInputPlayerSettings::GetHoldSeconds( void ) const {GUCEF_TRACE; return m_holdSeconds; }
void CInputPlayerSettings::SetPressTwiceInsteadOfHold( bool pressTwice ) {GUCEF_TRACE; m_pressTwiceInsteadOfHold = pressTwice; }
bool CInputPlayerSettings::GetPressTwiceInsteadOfHold( void ) const {GUCEF_TRACE; return m_pressTwiceInsteadOfHold; }
void CInputPlayerSettings::SetPressTwiceWindowInMilliseconds( UInt32 window ) {GUCEF_TRACE; m_pressTwiceWindow = window; }
UInt32 CInputPlayerSettings::GetPressTwiceWindowInMilliseconds( void ) const {GUCEF_TRACE; return m_pressTwiceWindow; }
void CInputPlayerSettings::SetTapInMilliseconds( UInt32 tap ) {GUCEF_TRACE; m_tap = tap; }
UInt32 CInputPlayerSettings::GetTapInMilliseconds( void ) const {GUCEF_TRACE; return m_tap; }
void CInputPlayerSettings::SetDoublePressInMilliseconds( UInt32 doublePress ) {GUCEF_TRACE; m_doublePress = doublePress; }
UInt32 CInputPlayerSettings::GetDoublePressInMilliseconds( void ) const {GUCEF_TRACE; return m_doublePress; }
void CInputPlayerSettings::SetSwapAcceptCancel( bool swap ) {GUCEF_TRACE; m_swapAcceptCancel = swap; }
bool CInputPlayerSettings::GetSwapAcceptCancel( void ) const {GUCEF_TRACE; return m_swapAcceptCancel; }
void CInputPlayerSettings::SetHapticsEnabled( bool enabled ) {GUCEF_TRACE; m_hapticsEnabled = enabled; }
bool CInputPlayerSettings::GetHapticsEnabled( void ) const {GUCEF_TRACE; return m_hapticsEnabled; }
void CInputPlayerSettings::SetHapticsStrength( Float32 strength ) {GUCEF_TRACE; m_hapticsStrength = strength < 0.0f ? 0.0f : ( strength > 1.0f ? 1.0f : strength ); }
Float32 CInputPlayerSettings::GetHapticsStrength( void ) const {GUCEF_TRACE; return m_hapticsStrength; }
void CInputPlayerSettings::SetDeviceHapticsEnabled( bool enabled ) {GUCEF_TRACE; m_deviceHapticsEnabled = enabled; }
bool CInputPlayerSettings::GetDeviceHapticsEnabled( void ) const {GUCEF_TRACE; return m_deviceHapticsEnabled; }
void CInputPlayerSettings::SetGlyphStyle( const CString& glyphStyle ) {GUCEF_TRACE; m_glyphStyle = glyphStyle; }
const CString& CInputPlayerSettings::GetGlyphStyle( void ) const {GUCEF_TRACE; return m_glyphStyle; }
CStickResponse& CInputPlayerSettings::GetStickResponse( UInt32 stick ) {GUCEF_TRACE; return m_sticks[ stick > 0 ? 1 : 0 ]; }
const CStickResponse& CInputPlayerSettings::GetStickResponse( UInt32 stick ) const {GUCEF_TRACE; return m_sticks[ stick > 0 ? 1 : 0 ]; }
CTriggerResponse& CInputPlayerSettings::GetTriggerResponse( void ) {GUCEF_TRACE; return m_triggers; }
const CTriggerResponse& CInputPlayerSettings::GetTriggerResponse( void ) const {GUCEF_TRACE; return m_triggers; }
UInt32 CInputPlayerSettings::GetDirectionRepeatDelayInMilliseconds( void ) const {GUCEF_TRACE; return m_repeatDelay; }
UInt32 CInputPlayerSettings::GetDirectionRepeatIntervalInMilliseconds( void ) const {GUCEF_TRACE; return m_repeatInterval; }
void CInputPlayerSettings::SetPointerSpeed( Float32 speed ) {GUCEF_TRACE; m_pointerSpeed = speed; }
Float32 CInputPlayerSettings::GetPointerSpeed( void ) const {GUCEF_TRACE; return m_pointerSpeed; }
void CInputPlayerSettings::SetPointerMagnetism( Float32 magnetism ) {GUCEF_TRACE; m_pointerMagnetism = magnetism; }
Float32 CInputPlayerSettings::GetPointerMagnetism( void ) const {GUCEF_TRACE; return m_pointerMagnetism; }

/*-------------------------------------------------------------------------*/

void
CInputPlayerSettings::SetDirectionRepeat( UInt32 delayInMilliseconds, UInt32 intervalInMilliseconds )
{GUCEF_TRACE;

    m_repeatDelay = delayInMilliseconds;
    m_repeatInterval = intervalInMilliseconds > 0 ? intervalInMilliseconds : 1;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerSettings::SetCustomValue( const CString& name, const CString& value )
{GUCEF_TRACE;

    m_customValues[ name ] = value;
}

/*-------------------------------------------------------------------------*/

CString
CInputPlayerSettings::GetCustomValue( const CString& name, const CString& defaultValue ) const
{GUCEF_TRACE;

    TCustomValueMap::const_iterator i = m_customValues.find( name );
    return i != m_customValues.end() ? (*i).second : defaultValue;
}

/*-------------------------------------------------------------------------*/

void
CInputPlayerSettings::SaveConfig( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    CInputConfigSupport::WriteFloat( node, "holdSeconds", m_holdSeconds, DefaultHoldSeconds );
    CInputConfigSupport::WriteBool( node, "pressTwiceInsteadOfHold", m_pressTwiceInsteadOfHold, false );
    CInputConfigSupport::WriteUInt32( node, "pressTwiceWindowMs", m_pressTwiceWindow, DefaultPressTwiceWindowInMilliseconds );
    CInputConfigSupport::WriteUInt32( node, "tapMs", m_tap, DefaultTapInMilliseconds );
    CInputConfigSupport::WriteUInt32( node, "doublePressMs", m_doublePress, DefaultDoublePressInMilliseconds );
    CInputConfigSupport::WriteBool( node, "swapAcceptCancel", m_swapAcceptCancel, false );
    CInputConfigSupport::WriteBool( node, "haptics", m_hapticsEnabled, true );
    CInputConfigSupport::WriteFloat( node, "hapticsStrength", m_hapticsStrength, DefaultHapticsStrength );
    CInputConfigSupport::WriteBool( node, "deviceHaptics", m_deviceHapticsEnabled, true );
    if ( m_glyphStyle != "auto" )
        CInputConfigSupport::WriteString( node, "glyphStyle", m_glyphStyle );
    CInputConfigSupport::WriteFloat( node, "leftStickInnerDeadZone", m_sticks[ 0 ].GetInnerDeadZone(), CStickResponse::DefaultInnerDeadZone );
    CInputConfigSupport::WriteFloat( node, "leftStickOuterDeadZone", m_sticks[ 0 ].GetOuterDeadZone(), CStickResponse::DefaultOuterDeadZone );
    CInputConfigSupport::WriteFloat( node, "rightStickInnerDeadZone", m_sticks[ 1 ].GetInnerDeadZone(), CStickResponse::DefaultInnerDeadZone );
    CInputConfigSupport::WriteFloat( node, "rightStickOuterDeadZone", m_sticks[ 1 ].GetOuterDeadZone(), CStickResponse::DefaultOuterDeadZone );
    CInputConfigSupport::WriteFloat( node, "triggerInnerDeadZone", m_triggers.GetInnerDeadZone(), CTriggerResponse::DefaultInnerDeadZone );
    CInputConfigSupport::WriteFloat( node, "triggerOuterDeadZone", m_triggers.GetOuterDeadZone(), CTriggerResponse::DefaultOuterDeadZone );
    CInputConfigSupport::WriteFloat( node, "triggerPressThreshold", m_triggers.GetPressThreshold(), CTriggerResponse::DefaultPressThreshold );
    CInputConfigSupport::WriteFloat( node, "triggerReleaseThreshold", m_triggers.GetReleaseThreshold(), CTriggerResponse::DefaultReleaseThreshold );
    CInputConfigSupport::WriteUInt32( node, "directionRepeatDelayMs", m_repeatDelay, CStickDirectionFilter::DefaultRepeatDelayInMilliseconds );
    CInputConfigSupport::WriteUInt32( node, "directionRepeatIntervalMs", m_repeatInterval, CStickDirectionFilter::DefaultRepeatIntervalInMilliseconds );
    CInputConfigSupport::WriteFloat( node, "pointerSpeed", m_pointerSpeed, 0.9f );
    CInputConfigSupport::WriteFloat( node, "pointerMagnetism", m_pointerMagnetism, 0.6f );
    for ( TCustomValueMap::const_iterator i = m_customValues.begin(); i != m_customValues.end(); ++i )
        node.SetAttribute( (*i).first, (*i).second );
}

/*-------------------------------------------------------------------------*/

bool
CInputPlayerSettings::LoadConfig( const CORE::CDataNode& node )
{GUCEF_TRACE;

    Reset();

    const CORE::CVariant none;
    const CORE::CVariant& hold = node.GetAttributeValue( "holdSeconds", none );
    if ( !hold.IsNULLOrEmpty() )
        SetHoldSeconds( hold.AsFloat32( DefaultHoldSeconds ) );
    m_pressTwiceInsteadOfHold = node.GetAttributeValue( "pressTwiceInsteadOfHold", none ).AsBool( false );
    m_pressTwiceWindow = node.GetAttributeValue( "pressTwiceWindowMs", none ).AsUInt32( DefaultPressTwiceWindowInMilliseconds );
    m_tap = node.GetAttributeValue( "tapMs", none ).AsUInt32( DefaultTapInMilliseconds );
    m_doublePress = node.GetAttributeValue( "doublePressMs", none ).AsUInt32( DefaultDoublePressInMilliseconds );
    m_swapAcceptCancel = node.GetAttributeValue( "swapAcceptCancel", none ).AsBool( false );
    m_hapticsEnabled = node.GetAttributeValue( "haptics", none ).AsBool( true );
    SetHapticsStrength( node.GetAttributeValue( "hapticsStrength", none ).AsFloat32( DefaultHapticsStrength ) );
    m_deviceHapticsEnabled = node.GetAttributeValue( "deviceHaptics", none ).AsBool( true );
    m_glyphStyle = node.GetAttributeValue( "glyphStyle", none ).AsString( "auto" );
    if ( m_glyphStyle.IsNULLOrEmpty() )
        m_glyphStyle = "auto";

    m_sticks[ 0 ].SetInnerDeadZone( node.GetAttributeValue( "leftStickInnerDeadZone", none ).AsFloat32( CStickResponse::DefaultInnerDeadZone ) );
    m_sticks[ 0 ].SetOuterDeadZone( node.GetAttributeValue( "leftStickOuterDeadZone", none ).AsFloat32( CStickResponse::DefaultOuterDeadZone ) );
    m_sticks[ 1 ].SetInnerDeadZone( node.GetAttributeValue( "rightStickInnerDeadZone", none ).AsFloat32( CStickResponse::DefaultInnerDeadZone ) );
    m_sticks[ 1 ].SetOuterDeadZone( node.GetAttributeValue( "rightStickOuterDeadZone", none ).AsFloat32( CStickResponse::DefaultOuterDeadZone ) );
    m_triggers.SetDeadZones( node.GetAttributeValue( "triggerInnerDeadZone", none ).AsFloat32( CTriggerResponse::DefaultInnerDeadZone ),
                             node.GetAttributeValue( "triggerOuterDeadZone", none ).AsFloat32( CTriggerResponse::DefaultOuterDeadZone ) );
    m_triggers.SetButtonThresholds( node.GetAttributeValue( "triggerPressThreshold", none ).AsFloat32( CTriggerResponse::DefaultPressThreshold ),
                                    node.GetAttributeValue( "triggerReleaseThreshold", none ).AsFloat32( CTriggerResponse::DefaultReleaseThreshold ) );
    SetDirectionRepeat( node.GetAttributeValue( "directionRepeatDelayMs", none ).AsUInt32( CStickDirectionFilter::DefaultRepeatDelayInMilliseconds ),
                        node.GetAttributeValue( "directionRepeatIntervalMs", none ).AsUInt32( CStickDirectionFilter::DefaultRepeatIntervalInMilliseconds ) );
    m_pointerSpeed = node.GetAttributeValue( "pointerSpeed", none ).AsFloat32( 0.9f );
    m_pointerMagnetism = node.GetAttributeValue( "pointerMagnetism", none ).AsFloat32( 0.6f );

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin(); a != node.AttributeEnd(); ++a )
    {
        bool known = false;
        for ( UInt32 k=0; k<(UInt32)( sizeof( KnownAttributes ) / sizeof( KnownAttributes[ 0 ] ) ); ++k )
        {
            if ( (*a).first == KnownAttributes[ k ] )
            {
                known = true;
                break;
            }
        }
        if ( !known )
            m_customValues[ (*a).first ] = (*a).second.AsString();
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
