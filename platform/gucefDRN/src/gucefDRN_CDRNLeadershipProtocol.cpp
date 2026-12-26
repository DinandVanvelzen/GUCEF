/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNLeadershipProtocol.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::IsLeadershipOpcode( UInt32 opcode )
{GUCEF_TRACE;

    return opcode >= DRN_SESSION_ROSTER && opcode <= DRN_SESSION_FIGURES;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::IsForwardable( UInt32 opcode )
{GUCEF_TRACE;

    return ( opcode >= DRN_SESSION_SUSPECT && opcode <= DRN_SESSION_TAKEOVER_ACK ) ||
           ( opcode >= DRN_SESSION_CONTACT && opcode <= DRN_SESSION_FIGURES );
}

/*-------------------------------------------------------------------------*/

const char*
CDRNLeadershipProtocol::CheckCodeToString( TDRNLeaderCheckCode code )
{GUCEF_TRACE;

    switch ( code )
    {
        case DRN_LEADERCHECK_AGREES:            return "agrees";
        case DRN_LEADERCHECK_WRONG_RESULT:      return "the result does not follow from the set";
        case DRN_LEADERCHECK_OWN_CHANGED:       return "the own ballot or number is changed";
        case DRN_LEADERCHECK_OTHER_CHANGED:     return "a ballot or number differs from the one received";
        case DRN_LEADERCHECK_BAD_COMMITMENT:    return "a number does not fit its commitment";
        case DRN_LEADERCHECK_LEFT_OUT:          return "a participant is left out";
        default:                                return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadCount( CDRNWireReader& reader, UInt32& count, UInt32 maxCount )
{GUCEF_TRACE;

    // an entry takes a byte at least
    return reader.ReadVarUInt32( count ) && count <= maxCount && count <= reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadBoundedString( CDRNWireReader& reader, CORE::CString& str, UInt32 maxLength )
{GUCEF_TRACE;

    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    CDRNWireReader ahead( reader );
    return ahead.ReadSizedBytes( data, size ) && size <= maxLength && reader.ReadString( str );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadBoundedBytes( CDRNWireReader& reader, CORE::CDynamicBuffer& bytes, UInt32 maxSize )
{GUCEF_TRACE;

    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    if ( !reader.ReadSizedBytes( data, size ) || size > maxSize )
        return false;
    bytes.SetDataSize( 0 );
    if ( size > 0 )
        bytes.CopyFrom( 0, size, data );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipProtocol::WriteNumbers( CDRNWireWriter& writer, const TDRNPeerIdVector& numbers )
{GUCEF_TRACE;

    writer.WriteVarUInt32( (UInt32) numbers.size() );
    for ( UInt32 i=0; i<numbers.size(); ++i )
        writer.WriteVarUInt32( numbers[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadNumbers( CDRNWireReader& reader, TDRNPeerIdVector& numbers, UInt32 maxCount )
{GUCEF_TRACE;

    numbers.clear();
    UInt32 count = 0;
    if ( !ReadCount( reader, count, maxCount ) )
        return false;
    numbers.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 number = 0;
        if ( !reader.ReadVarUInt32( number ) )
            return false;
        numbers.push_back( number );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipProtocol::WriteStrings( CDRNWireWriter& writer, const CORE::CString::StringVector& strings )
{GUCEF_TRACE;

    writer.WriteVarUInt32( (UInt32) strings.size() );
    for ( UInt32 i=0; i<strings.size(); ++i )
        writer.WriteString( strings[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadStrings( CDRNWireReader& reader, CORE::CString::StringVector& strings, UInt32 maxCount, UInt32 maxLength )
{GUCEF_TRACE;

    strings.clear();
    UInt32 count = 0;
    if ( !ReadCount( reader, count, maxCount ) )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CString str;
        if ( !ReadBoundedString( reader, str, maxLength ) )
            return false;
        strings.push_back( str );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipProtocol::WriteNamedNumbers( CDRNWireWriter& writer, const GUCEF::map< CORE::CString, UInt32 >& numbers )
{GUCEF_TRACE;

    writer.WriteVarUInt32( (UInt32) numbers.size() );
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i=numbers.begin(); i!=numbers.end(); ++i )
    {
        writer.WriteString( (*i).first );
        writer.WriteVarUInt32( (*i).second );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipProtocol::ReadNamedNumbers( CDRNWireReader& reader, GUCEF::map< CORE::CString, UInt32 >& numbers, UInt32 maxCount )
{GUCEF_TRACE;

    numbers.clear();
    UInt32 count = 0;
    if ( !ReadCount( reader, count, maxCount ) )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CString name;
        UInt32 number = 0;
        if ( !ReadBoundedString( reader, name, DRN_MAX_LEADERSHIP_NAME ) || !reader.ReadVarUInt32( number ) || numbers.find( name ) != numbers.end() )
            return false;
        numbers[ name ] = number;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
