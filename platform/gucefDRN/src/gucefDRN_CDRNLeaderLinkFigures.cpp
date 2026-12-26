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

#include "gucefDRN_CDRNLeaderLinkFigures.h"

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

CDRNLeaderLinkFigures::CDRNLeaderLinkFigures( void )
    : m_peerId( 0 )
    , m_channelType()
    , m_isDirect( false )
    , m_isIncoming( false )
    , m_isOtherReachable( false )
    , m_hasSample( false )
    , m_rttUs( 0 )
    , m_varianceUs( 0 )
    , m_lossPermille( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::operator==( const CDRNLeaderLinkFigures& other ) const
{GUCEF_TRACE;

    return m_peerId == other.m_peerId &&
           m_channelType == other.m_channelType &&
           m_isDirect == other.m_isDirect &&
           m_isIncoming == other.m_isIncoming &&
           m_isOtherReachable == other.m_isOtherReachable &&
           m_hasSample == other.m_hasSample &&
           m_rttUs == other.m_rttUs &&
           m_varianceUs == other.m_varianceUs &&
           m_lossPermille == other.m_lossPermille;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::operator!=( const CDRNLeaderLinkFigures& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderLinkFigures::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_peerId );
    writer.WriteString( m_channelType );
    writer.WriteBool( m_isDirect );
    writer.WriteBool( m_isIncoming );
    writer.WriteBool( m_isOtherReachable );
    writer.WriteBool( m_hasSample );
    writer.WriteVarUInt32( m_rttUs );
    writer.WriteVarUInt32( m_varianceUs );
    writer.WriteVarUInt32( m_lossPermille );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_channelType, 32 ) ||
         !reader.ReadBool( m_isDirect ) ||
         !reader.ReadBool( m_isIncoming ) ||
         !reader.ReadBool( m_isOtherReachable ) ||
         !reader.ReadBool( m_hasSample ) ||
         !reader.ReadVarUInt32( m_rttUs ) ||
         !reader.ReadVarUInt32( m_varianceUs ) ||
         !reader.ReadVarUInt32( m_lossPermille ) )
        return false;
    if ( m_lossPermille > 1000 )
        return false;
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
