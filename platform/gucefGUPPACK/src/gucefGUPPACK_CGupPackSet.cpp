/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUPPACK_CGupPackSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackSet::CGupPackSet( void )
    : m_packs()
    , m_base()
{GUCEF_TRACE;

    m_base.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

CGupPackSet::~CGupPackSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGupPackSet::Clear( void )
{GUCEF_TRACE;

    m_packs.clear();
    m_base.clear();
    m_base.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSet::Add( const TGupPackReaderPtr& reader, CORE::CString& error )
{GUCEF_TRACE;

    if ( reader.IsNULL() )
    {
        error = "There is no pack to add";
        return false;
    }
    const CGupPackIndex& index = reader->GetIndex();
    if ( index.GetEntryCount() > 0xFFFFFFFFu - m_base.back() )
    {
        error = "The packs of the set have more entries than a set can have";
        return false;
    }

    if ( !m_packs.empty() )
    {
        // a pack that is added to a set has to be the next one of the chain, nothing less
        const CGupPackIndex& previous = m_packs.back()->GetIndex();
        UInt8 previousDigest[ 32 ];
        UInt8 digest[ 32 ];
        if ( !index.GetRootDigest( digest ) || !previous.GetRootDigest( previousDigest ) )
        {
            error = "The packs of a set have to be signed, and the signatures verified";
            return false;
        }
        if ( !index.HasBase() )
        {
            error = "The pack does not bind a base and cannot be a patch of the pack before it";
            return false;
        }
        if ( 0 != memcmp( index.GetBasePackId(), previous.GetHeader().packId, 16 ) || 0 != memcmp( index.GetBaseRootDigest(), previousDigest, 32 ) )
        {
            error = "The pack was not made for the pack before it";
            return false;
        }
        if ( 0 != memcmp( index.GetHeader().titleId, previous.GetHeader().titleId, 16 ) || index.GetChannel() != previous.GetChannel() )
        {
            error = "The pack is of another title or channel than the pack before it";
            return false;
        }
        if ( index.GetHeader().generation <= previous.GetHeader().generation )
        {
            error = "The pack is not of a later generation than the pack before it";
            return false;
        }
        for ( size_t i = 0; i < m_packs.size(); ++i )
            if ( 0 == memcmp( m_packs[ i ]->GetIndex().GetHeader().packId, index.GetHeader().packId, 16 ) )
            {
                error = "A pack with the same pack id is in the set already";
                return false;
            }
    }

    m_packs.push_back( reader );
    m_base.push_back( m_base.back() + index.GetEntryCount() );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackSet::GetPackCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_packs.size();
}

/*-------------------------------------------------------------------------*/

const TGupPackReaderPtr&
CGupPackSet::GetReader( UInt32 pack ) const
{GUCEF_TRACE;

    return m_packs[ pack ];
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackSet::GetTotalEntryCount( void ) const
{GUCEF_TRACE;

    return m_base.back();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSet::Locate( UInt32 globalId, UInt32& pack, UInt32& entry ) const
{GUCEF_TRACE;

    if ( globalId >= m_base.back() )
        return false;
    // the last pack whose first id is not above the id
    size_t lo = 0, hi = m_packs.size();
    while ( hi - lo > 1 )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( m_base[ mid ] <= globalId )
            lo = mid;
        else
            hi = mid;
    }
    pack = (UInt32) lo;
    entry = globalId - m_base[ lo ];
    return true;
}

/*-------------------------------------------------------------------------*/

const CGupPackIndex&
CGupPackSet::GetIndexOf( UInt32 globalId ) const
{GUCEF_TRACE;

    UInt32 pack = 0, entry = 0;
    Locate( globalId, pack, entry );
    return m_packs[ pack ]->GetIndex();
}

/*-------------------------------------------------------------------------*/

const SGupPackEntry&
CGupPackSet::GetEntry( UInt32 globalId ) const
{GUCEF_TRACE;

    UInt32 pack = 0, entry = 0;
    Locate( globalId, pack, entry );
    return m_packs[ pack ]->GetIndex().GetEntry( entry );
}

/*-------------------------------------------------------------------------*/

TGupPackReaderPtr
CGupPackSet::GetReaderOf( UInt32 globalId, UInt32& localEntry ) const
{GUCEF_TRACE;

    UInt32 pack = 0;
    if ( !Locate( globalId, pack, localEntry ) )
        return TGupPackReaderPtr();
    return m_packs[ pack ];
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSet::Resolve( const CORE::CString& canonicalPath, UInt32& globalId ) const
{GUCEF_TRACE;

    for ( size_t p = m_packs.size(); p > 0; --p )
    {
        UInt32 entry = 0;
        if ( m_packs[ p - 1 ]->GetIndex().FindEntry( canonicalPath, entry ) )
        {
            globalId = m_base[ p - 1 ] + entry;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSet::ResolveFile( const CORE::CString& path, UInt32& globalId ) const
{GUCEF_TRACE;

    if ( m_packs.empty() )
        return false;
    CORE::CString canonical;
    if ( !CGupPackFormat::ToCanonicalPath( path, canonical ) )
        return false;
    if ( !Resolve( canonical, globalId ) )
        return false;
    // tombstones and directories are entries, but not files
    return 0 == ( GetEntry( globalId ).flags & ( CGupPackFormat::EntryFlagTombstone | CGupPackFormat::EntryFlagDirectory ) );
}

/*-------------------------------------------------------------------------*/

void
CGupPackSet::GetVisibleEntries( GUCEF::vector< UInt32 >& globalIds ) const
{GUCEF_TRACE;

    globalIds.clear();
    CORE::CString::StringSet seen;
    for ( size_t p = m_packs.size(); p > 0; --p )
    {
        const CGupPackIndex& index = m_packs[ p - 1 ]->GetIndex();
        for ( UInt32 i = 0; i < index.GetEntryCount(); ++i )
        {
            CORE::CString name;
            if ( !index.GetEntryName( index.GetEntry( i ), name ) )
                continue;
            // the latest pack that has a name decides, also when what it has is a tombstone
            if ( !seen.insert( name ).second )
                continue;
            globalIds.push_back( m_base[ p - 1 ] + i );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
