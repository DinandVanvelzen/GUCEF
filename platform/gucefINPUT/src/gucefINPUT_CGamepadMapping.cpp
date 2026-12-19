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

#include <string.h>
#include <stdlib.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefINPUT_CGamepadMapping.h"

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

namespace {

/** A target name of the text format and the control it writes: a table set up with aggregate initialisation */
struct STargetName
{
    const char* name;
    int isAxis;
    UInt32 index;
};

const STargetName TargetNames[] =
{
    { "a", 0, GAMEPADBUTTON_FACE_SOUTH }, { "b", 0, GAMEPADBUTTON_FACE_EAST },
    { "x", 0, GAMEPADBUTTON_FACE_WEST }, { "y", 0, GAMEPADBUTTON_FACE_NORTH },
    { "back", 0, GAMEPADBUTTON_BACK }, { "guide", 0, GAMEPADBUTTON_GUIDE }, { "start", 0, GAMEPADBUTTON_START },
    { "leftstick", 0, GAMEPADBUTTON_STICK_LEFT }, { "rightstick", 0, GAMEPADBUTTON_STICK_RIGHT },
    { "leftshoulder", 0, GAMEPADBUTTON_SHOULDER_LEFT }, { "rightshoulder", 0, GAMEPADBUTTON_SHOULDER_RIGHT },
    { "dpup", 0, GAMEPADBUTTON_DPAD_UP }, { "dpdown", 0, GAMEPADBUTTON_DPAD_DOWN },
    { "dpleft", 0, GAMEPADBUTTON_DPAD_LEFT }, { "dpright", 0, GAMEPADBUTTON_DPAD_RIGHT },
    { "misc1", 0, GAMEPADBUTTON_MISC1 },
    { "paddle1", 0, GAMEPADBUTTON_PADDLE1 }, { "paddle2", 0, GAMEPADBUTTON_PADDLE2 },
    { "paddle3", 0, GAMEPADBUTTON_PADDLE3 }, { "paddle4", 0, GAMEPADBUTTON_PADDLE4 },
    { "leftx", 1, GAMEPADAXIS_LEFT_X }, { "lefty", 1, GAMEPADAXIS_LEFT_Y },
    { "rightx", 1, GAMEPADAXIS_RIGHT_X }, { "righty", 1, GAMEPADAXIS_RIGHT_Y },
    { "lefttrigger", 1, GAMEPADAXIS_TRIGGER_LEFT }, { "righttrigger", 1, GAMEPADAXIS_TRIGGER_RIGHT }
};

const UInt32 TargetNameCount = (UInt32)( sizeof( TargetNames ) / sizeof( TargetNames[ 0 ] ) );

/*-------------------------------------------------------------------------*/

bool
ReadUnsigned( const char*& p, const char* end, UInt32& value )
{GUCEF_TRACE;

    if ( p >= end || *p < '0' || *p > '9' )
        return false;
    value = 0;
    while ( p < end && *p >= '0' && *p <= '9' )
    {
        value = value * 10 + (UInt32)( *p - '0' );
        ++p;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsValidGuid( const CString& guid )
{GUCEF_TRACE;

    if ( guid == "xinput" )
        return true;
    if ( 32 != guid.Length() )
        return false;
    const char* p = guid.C_String();
    for ( UInt32 i=0; i<32; ++i )
    {
        const char c = p[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
Clamp( Float32 value, Float32 low, Float32 high )
{GUCEF_TRACE;

    return value < low ? low : ( value > high ? high : value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGamepadMapping::CGamepadMapping( void )
    : m_guid()
    , m_name()
    , m_platform()
    , m_elements()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString& CGamepadMapping::GetGuid( void ) const {GUCEF_TRACE; return m_guid; }
void CGamepadMapping::SetGuid( const CString& guid ) {GUCEF_TRACE; m_guid = guid.Lowercase(); }
const CString& CGamepadMapping::GetName( void ) const {GUCEF_TRACE; return m_name; }
void CGamepadMapping::SetName( const CString& name ) {GUCEF_TRACE; m_name = name; }
const CString& CGamepadMapping::GetPlatform( void ) const {GUCEF_TRACE; return m_platform; }
void CGamepadMapping::SetPlatform( const CString& platform ) {GUCEF_TRACE; m_platform = platform; }
const CGamepadMapping::TElementVector& CGamepadMapping::GetElements( void ) const {GUCEF_TRACE; return m_elements; }
void CGamepadMapping::AddElement( const CGamepadMappingElement& element ) {GUCEF_TRACE; m_elements.push_back( element ); }

/*-------------------------------------------------------------------------*/

bool
CGamepadMapping::Parse( const CString& line, CString* errorText )
{GUCEF_TRACE;

    m_guid.Clear();
    m_name.Clear();
    m_platform.Clear();
    m_elements.clear();

    CString::StringVector fields = line.Trim( true ).Trim( false ).ParseElements( ',', false );
    if ( fields.size() < 2 )
    {
        if ( GUCEF_NULL != errorText )
            *errorText = "a mapping needs a GUID and a name";
        return false;
    }

    m_guid = fields[ 0 ].Trim( true ).Trim( false ).Lowercase();
    if ( !IsValidGuid( m_guid ) )
    {
        if ( GUCEF_NULL != errorText )
            *errorText = "not a GUID: " + fields[ 0 ];
        m_guid.Clear();
        return false;
    }
    m_name = fields[ 1 ].Trim( true ).Trim( false );
    if ( m_name.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != errorText )
            *errorText = "a mapping needs a name";
        m_guid.Clear();
        return false;
    }

    for ( UInt32 f=2; f<(UInt32)fields.size(); ++f )
    {
        const CString field = fields[ f ].Trim( true ).Trim( false );
        if ( field.IsNULLOrEmpty() )
            continue;
        const Int32 colon = field.HasChar( ':' );
        if ( colon <= 0 )
        {
            if ( GUCEF_NULL != errorText )
                *errorText = "an element without a colon: " + field;
            m_guid.Clear();
            m_elements.clear();
            return false;
        }

        const char* text = field.C_String();
        const char* keyBegin = text;
        const char* keyEnd = text + colon;
        const char* value = text + colon + 1;
        const char* valueEnd = text + field.ByteSize() - 1;

        CString key;
        key.Set( keyBegin, (UInt32)( keyEnd - keyBegin ) );
        if ( key == "platform" )
        {
            m_platform.Set( value, (UInt32)( valueEnd - value ) );
            continue;
        }

        CGamepadMappingElement::ERange targetRange = CGamepadMappingElement::RANGE_FULL;
        if ( '+' == *keyBegin || '-' == *keyBegin )
        {
            targetRange = '+' == *keyBegin ? CGamepadMappingElement::RANGE_POSITIVE : CGamepadMappingElement::RANGE_NEGATIVE;
            ++keyBegin;
        }
        const UInt32 keyLength = (UInt32)( keyEnd - keyBegin );
        const STargetName* target = GUCEF_NULL;
        for ( UInt32 t=0; t<TargetNameCount; ++t )
        {
            if ( strlen( TargetNames[ t ].name ) == keyLength && 0 == strncmp( keyBegin, TargetNames[ t ].name, keyLength ) )
            {
                target = &TargetNames[ t ];
                break;
            }
        }
        if ( GUCEF_NULL == target )
            continue;   // a key of another tool (crc, hint, sdk version, touchpad): not used here
        if ( 0 == target->isAxis && CGamepadMappingElement::RANGE_FULL != targetRange )
        {
            if ( GUCEF_NULL != errorText )
                *errorText = "a half range on a button: " + field;
            m_guid.Clear();
            m_elements.clear();
            return false;
        }

        // the source
        const char* p = value;
        CGamepadMappingElement::ERange sourceRange = CGamepadMappingElement::RANGE_FULL;
        if ( p < valueEnd && ( '+' == *p || '-' == *p ) )
        {
            sourceRange = '+' == *p ? CGamepadMappingElement::RANGE_POSITIVE : CGamepadMappingElement::RANGE_NEGATIVE;
            ++p;
        }
        bool valid = false;
        CGamepadMappingElement element;
        if ( p < valueEnd )
        {
            const char kind = *p;
            ++p;
            UInt32 index = 0;
            if ( 'b' == kind && CGamepadMappingElement::RANGE_FULL == sourceRange && ReadUnsigned( p, valueEnd, index ) && p == valueEnd )
            {
                element.SetSource( CGamepadMappingElement::SOURCEKIND_BUTTON, index, sourceRange, false, 0 );
                valid = true;
            }
            else
            if ( 'a' == kind && ReadUnsigned( p, valueEnd, index ) )
            {
                bool inverted = false;
                if ( p < valueEnd && '~' == *p )
                {
                    inverted = true;
                    ++p;
                }
                if ( p == valueEnd )
                {
                    element.SetSource( CGamepadMappingElement::SOURCEKIND_AXIS, index, sourceRange, inverted, 0 );
                    valid = true;
                }
            }
            else
            if ( 'h' == kind && CGamepadMappingElement::RANGE_FULL == sourceRange && ReadUnsigned( p, valueEnd, index ) &&
                 p < valueEnd && '.' == *p )
            {
                ++p;
                UInt32 mask = 0;
                if ( ReadUnsigned( p, valueEnd, mask ) && p == valueEnd && mask > 0 && mask <= 15 )
                {
                    element.SetSource( CGamepadMappingElement::SOURCEKIND_HAT, index, sourceRange, false, mask );
                    valid = true;
                }
            }
        }
        if ( !valid )
        {
            if ( GUCEF_NULL != errorText )
                *errorText = "a source that cannot be read: " + field;
            m_guid.Clear();
            m_elements.clear();
            return false;
        }

        element.SetTarget( 0 != target->isAxis ? CGamepadMappingElement::TARGETKIND_AXIS : CGamepadMappingElement::TARGETKIND_BUTTON,
                           target->index, targetRange );
        m_elements.push_back( element );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CGamepadMapping::ToString( void ) const
{GUCEF_TRACE;

    CString line = m_guid + "," + m_name + ",";
    for ( UInt32 e=0; e<(UInt32)m_elements.size(); ++e )
    {
        const CGamepadMappingElement& element = m_elements[ e ];
        const bool isAxis = CGamepadMappingElement::TARGETKIND_AXIS == element.GetTargetKind();
        const char* name = "";
        for ( UInt32 t=0; t<TargetNameCount; ++t )
        {
            if ( ( 0 != TargetNames[ t ].isAxis ) == isAxis && TargetNames[ t ].index == element.GetTargetIndex() )
            {
                name = TargetNames[ t ].name;
                break;
            }
        }
        if ( CGamepadMappingElement::RANGE_POSITIVE == element.GetTargetRange() )
            line += "+";
        else
        if ( CGamepadMappingElement::RANGE_NEGATIVE == element.GetTargetRange() )
            line += "-";
        line += name;
        line += ":";
        if ( CGamepadMappingElement::RANGE_POSITIVE == element.GetSourceRange() )
            line += "+";
        else
        if ( CGamepadMappingElement::RANGE_NEGATIVE == element.GetSourceRange() )
            line += "-";
        switch ( element.GetSourceKind() )
        {
            case CGamepadMappingElement::SOURCEKIND_BUTTON:
                line += "b" + CORE::UInt32ToString( element.GetSourceIndex() );
                break;
            case CGamepadMappingElement::SOURCEKIND_AXIS:
                line += "a" + CORE::UInt32ToString( element.GetSourceIndex() );
                if ( element.IsSourceInverted() )
                    line += "~";
                break;
            case CGamepadMappingElement::SOURCEKIND_HAT:
                line += "h" + CORE::UInt32ToString( element.GetSourceIndex() ) + "." + CORE::UInt32ToString( element.GetHatMask() );
                break;
        }
        line += ",";
    }
    if ( !m_platform.IsNULLOrEmpty() )
        line += "platform:" + m_platform + ",";
    return line;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMapping::MapsButton( EGamepadButton button ) const
{GUCEF_TRACE;

    for ( UInt32 e=0; e<(UInt32)m_elements.size(); ++e )
        if ( CGamepadMappingElement::TARGETKIND_BUTTON == m_elements[ e ].GetTargetKind() && (UInt32) button == m_elements[ e ].GetTargetIndex() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGamepadMapping::MapsAxis( EGamepadAxis axis ) const
{GUCEF_TRACE;

    for ( UInt32 e=0; e<(UInt32)m_elements.size(); ++e )
        if ( CGamepadMappingElement::TARGETKIND_AXIS == m_elements[ e ].GetTargetKind() && (UInt32) axis == m_elements[ e ].GetTargetIndex() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGamepadMapping::Apply( const bool* rawButtons, UInt32 rawButtonCount,
                        const Float32* rawAxes, UInt32 rawAxisCount,
                        const UInt32* rawHats, UInt32 rawHatCount,
                        CGamepadState& state ) const
{GUCEF_TRACE;

    // half-axis targets add up (two buttons or two half axes make one axis), so they are collected first
    Float32 halfSums[ GAMEPADAXIS_COUNT ];
    bool hasHalf[ GAMEPADAXIS_COUNT ];
    for ( UInt32 a=0; a<(UInt32)GAMEPADAXIS_COUNT; ++a )
    {
        halfSums[ a ] = 0.0f;
        hasHalf[ a ] = false;
    }

    for ( UInt32 e=0; e<(UInt32)m_elements.size(); ++e )
    {
        const CGamepadMappingElement& element = m_elements[ e ];

        // the source as a value: buttons and hat bits 0 or 1, axes -1..1 or a half 0..1
        Float32 value = 0.0f;
        bool sourceIsHalf = true;
        switch ( element.GetSourceKind() )
        {
            case CGamepadMappingElement::SOURCEKIND_BUTTON:
            {
                if ( element.GetSourceIndex() < rawButtonCount && GUCEF_NULL != rawButtons )
                    value = rawButtons[ element.GetSourceIndex() ] ? 1.0f : 0.0f;
                break;
            }
            case CGamepadMappingElement::SOURCEKIND_HAT:
            {
                if ( element.GetSourceIndex() < rawHatCount && GUCEF_NULL != rawHats )
                    value = 0 != ( rawHats[ element.GetSourceIndex() ] & element.GetHatMask() ) ? 1.0f : 0.0f;
                break;
            }
            case CGamepadMappingElement::SOURCEKIND_AXIS:
            {
                Float32 raw = 0.0f;
                if ( element.GetSourceIndex() < rawAxisCount && GUCEF_NULL != rawAxes )
                    raw = Clamp( rawAxes[ element.GetSourceIndex() ], -1.0f, 1.0f );
                if ( element.IsSourceInverted() )
                    raw = -raw;
                if ( CGamepadMappingElement::RANGE_POSITIVE == element.GetSourceRange() )
                    value = raw > 0.0f ? raw : 0.0f;
                else
                if ( CGamepadMappingElement::RANGE_NEGATIVE == element.GetSourceRange() )
                    value = raw < 0.0f ? -raw : 0.0f;
                else
                {
                    value = raw;
                    sourceIsHalf = false;
                }
                break;
            }
        }

        if ( CGamepadMappingElement::TARGETKIND_BUTTON == element.GetTargetKind() )
        {
            if ( element.GetTargetIndex() >= (UInt32) GAMEPADBUTTON_COUNT )
                continue;
            // an axis as a button: past the middle of its range
            const bool pressed = sourceIsHalf ? value > 0.5f : value > 0.0f;
            state.SetButtonPressed( (EGamepadButton) element.GetTargetIndex(), pressed );
            continue;
        }

        if ( element.GetTargetIndex() >= (UInt32) GAMEPADAXIS_COUNT )
            continue;
        const EGamepadAxis axis = (EGamepadAxis) element.GetTargetIndex();
        const bool isTrigger = IsGamepadTriggerAxis( axis );

        if ( CGamepadMappingElement::RANGE_FULL == element.GetTargetRange() )
        {
            Float32 out = 0.0f;
            if ( isTrigger )
                out = sourceIsHalf ? value : ( value + 1.0f ) * 0.5f;
            else
                out = sourceIsHalf ? value * 2.0f - 1.0f : value;
            if ( CGamepadMappingElement::SOURCEKIND_AXIS != element.GetSourceKind() && !isTrigger )
                out = value;    // a button on a full stick axis pushes it to the positive end
            state.SetAxis( axis, out );
        }
        else
        {
            Float32 half = sourceIsHalf ? value : ( value + 1.0f ) * 0.5f;
            if ( CGamepadMappingElement::RANGE_NEGATIVE == element.GetTargetRange() )
                half = -half;
            halfSums[ axis ] += half;
            hasHalf[ axis ] = true;
        }
    }

    for ( UInt32 a=0; a<(UInt32)GAMEPADAXIS_COUNT; ++a )
    {
        if ( hasHalf[ a ] )
            state.SetAxis( (EGamepadAxis) a, Clamp( halfSums[ a ], -1.0f, 1.0f ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
