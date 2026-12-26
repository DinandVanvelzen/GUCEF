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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepDesyncInfo.h"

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

CDRNLockstepDesyncInfo::CDRNLockstepDesyncInfo( void )
    : m_turn( 0 )
    , m_memberIds()
    , m_hashes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepDesyncInfo::Clear( void )
{GUCEF_TRACE;

    m_turn = 0;
    m_memberIds.clear();
    m_hashes.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepDesyncInfo::Add( UInt32 memberId, UInt64 hash )
{GUCEF_TRACE;

    m_memberIds.push_back( memberId );
    m_hashes.push_back( hash );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepDesyncInfo::HasDifference( void ) const
{GUCEF_TRACE;

    for ( size_t i=1; i<m_hashes.size(); ++i )
        if ( m_hashes[ i ] != m_hashes[ 0 ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepDesyncInfo::GetDifferingMembers( TMemberIdVector& differing ) const
{GUCEF_TRACE;

    differing.clear();
    size_t best = 0;
    UInt32 bestCount = 0;
    for ( size_t i=0; i<m_hashes.size(); ++i )
    {
        UInt32 count = 0;
        for ( size_t n=0; n<m_hashes.size(); ++n )
            if ( m_hashes[ n ] == m_hashes[ i ] )
                ++count;
        if ( count > bestCount )
        {
            best = i;
            bestCount = count;
        }
    }
    for ( size_t i=0; i<m_hashes.size(); ++i )
        if ( m_hashes[ i ] != m_hashes[ best ] )
            differing.push_back( m_memberIds[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepDesyncInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_turn );
    writer.WriteVarUInt32( (UInt32) m_memberIds.size() );
    for ( size_t i=0; i<m_memberIds.size(); ++i )
    {
        writer.WriteVarUInt32( m_memberIds[ i ] );
        writer.WriteUInt64( m_hashes[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepDesyncInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    Clear();
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( m_turn ) || !reader.ReadVarUInt32( count ) || count > CDRNLockstepProtocol::MaxMembers )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 memberId = 0;
        UInt64 hash = 0;
        if ( !reader.ReadVarUInt32( memberId ) || !reader.ReadUInt64( hash ) )
            return false;
        Add( memberId, hash );
    }
    return 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
