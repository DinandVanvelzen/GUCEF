/*
 *  inputdriverEVDEV: GUCEF input driver for gamepads and joysticks through the event devices of Linux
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

#include "inputdriverEVDEV_CEvdevDeviceFilter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace EVDEV {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A 16 bit number written in hexadecimal, with or without "0x"; false when it is none */
bool
ParseHex16( const CString& text, UInt32& value )
{GUCEF_TRACE;

    const char* digits = text.C_String();
    UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( length >= 2 && '0' == digits[ 0 ] && ( 'x' == digits[ 1 ] || 'X' == digits[ 1 ] ) )
    {
        digits += 2;
        length -= 2;
    }
    if ( 0 == length || length > 4 )
        return false;
    value = 0;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = digits[ i ];
        UInt32 digit = 0;
        if ( c >= '0' && c <= '9' )
            digit = (UInt32) ( c - '0' );
        else
        if ( c >= 'a' && c <= 'f' )
            digit = (UInt32) ( c - 'a' + 10 );
        else
        if ( c >= 'A' && c <= 'F' )
            digit = (UInt32) ( c - 'A' + 10 );
        else
            return false;
        value = value * 16 + digit;
    }
    return true;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CEvdevDeviceFilter::IgnoreVariableName = "SDL_GAMECONTROLLER_IGNORE_DEVICES";
const char* CEvdevDeviceFilter::IgnoreExceptVariableName = "SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEvdevDeviceFilter::CEvdevDeviceFilter( void )
    : m_ignored()
    , m_onlyThese()
    , m_enabled( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceFilter::LoadFromEnvironment( CIEvdevSystem& system )
{GUCEF_TRACE;

    SetLists( system.GetEnvironmentVariable( IgnoreVariableName ), system.GetEnvironmentVariable( IgnoreExceptVariableName ) );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceFilter::SetLists( const CString& ignoreList, const CString& ignoreExceptList )
{GUCEF_TRACE;

    m_ignored.clear();
    m_onlyThese.clear();
    ParseList( ignoreList, m_ignored );
    ParseList( ignoreExceptList, m_onlyThese );
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceFilter::SetEnabled( const bool enabled )
{GUCEF_TRACE;

    m_enabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceFilter::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_enabled;
}

/*-------------------------------------------------------------------------*/

bool
CEvdevDeviceFilter::IsIgnored( const UInt16 vendorId, const UInt16 productId ) const
{GUCEF_TRACE;

    if ( !m_enabled )
        return false;
    const UInt32 key = MakeKey( vendorId, productId );
    if ( !m_onlyThese.empty() )
        return m_onlyThese.find( key ) == m_onlyThese.end();
    return m_ignored.find( key ) != m_ignored.end();
}

/*-------------------------------------------------------------------------*/

UInt32
CEvdevDeviceFilter::MakeKey( const UInt16 vendorId, const UInt16 productId )
{GUCEF_TRACE;

    return ( (UInt32) vendorId << 16 ) | (UInt32) productId;
}

/*-------------------------------------------------------------------------*/

void
CEvdevDeviceFilter::ParseList( const CString& text, TDeviceKeySet& keys )
{GUCEF_TRACE;

    const CString::StringVector entries = text.ParseElements( ',', false );
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const CString entry = entries[ i ].Trim( true ).Trim( false );
        const Int32 slash = entry.HasChar( '/' );
        if ( slash <= 0 )
            continue;
        const CString vendorText = entry.SubstrToIndex( (UInt32) slash, true );
        const CString productText = entry.SubstrToIndex( (UInt32) slash + 1, false );
        UInt32 vendorId = 0;
        UInt32 productId = 0;
        if ( !ParseHex16( vendorText, vendorId ) || !ParseHex16( productText, productId ) )
            continue;
        keys.insert( MakeKey( (UInt16) vendorId, (UInt16) productId ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EVDEV */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
