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
#include <algorithm>

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#include "gucefGUPPACK_CGupPackLayerBlockSource.h"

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

CGupPackLayerBlockSource::CGupPackLayerBlockSource( void )
    : IGupPackBlockSource()
    , m_base()
    , m_layers()
    , m_entries()
    , m_layerBlockCounts()
    , m_prepared( true )
    , m_error()
{GUCEF_TRACE;

    m_layerBlockCounts.push_back( 0 );
}

/*-------------------------------------------------------------------------*/

CGupPackLayerBlockSource::~CGupPackLayerBlockSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerBlockSource::SetBase( const TGupPackReaderPtr& base )
{GUCEF_TRACE;

    // the entries of an earlier base are dropped
    GUCEF::vector< SEntry > kept;
    for ( size_t i = 0; i < m_entries.size(); ++i )
        if ( m_entries[ i ].layer != 0 )
            kept.push_back( m_entries[ i ] );
    m_entries = kept;
    m_base = base;
    m_layerBlockCounts[ 0 ] = 0;
    if ( !m_base.IsNULL() )
    {
        const CGupPackIndex& index = m_base->GetIndex();
        m_layerBlockCounts[ 0 ] = index.GetBlockCount();
        m_entries.reserve( m_entries.size() + index.GetBlockCount() );
        for ( UInt32 i = 0; i < index.GetBlockCount(); ++i )
        {
            SEntry entry;
            memcpy( entry.id, index.GetBlock( i ).blockId, 32 );
            entry.layer = 0;
            entry.index = i;
            m_entries.push_back( entry );
        }
    }
    m_prepared = false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerBlockSource::AddLayer( const TGupPackDeltaReaderPtr& delta )
{GUCEF_TRACE;

    m_layers.push_back( delta );
    const UInt32 layer = (UInt32) m_layers.size();
    m_layerBlockCounts.push_back( delta->GetNewBlockCount() );
    m_entries.reserve( m_entries.size() + delta->GetNewBlockCount() );
    for ( UInt32 i = 0; i < delta->GetNewBlockCount(); ++i )
    {
        SEntry entry;
        memcpy( entry.id, delta->GetNewBlock( i ).blockId, 32 );
        entry.layer = layer;
        entry.index = i;
        m_entries.push_back( entry );
    }
    m_prepared = false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerBlockSource::EntryLess( const SEntry& a, const SEntry& b )
{GUCEF_TRACE;

    const int order = memcmp( a.id, b.id, 32 );
    if ( order != 0 )
        return order < 0;
    return a.layer < b.layer;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerBlockSource::Prepare( void )
{GUCEF_TRACE;

    if ( m_prepared )
        return;
    std::sort( m_entries.begin(), m_entries.end(), EntryLess );
    m_prepared = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerBlockSource::GetLayerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_layers.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackLayerBlockSource::GetBlockCountOfLayer( UInt32 layer ) const
{GUCEF_TRACE;

    return layer < m_layerBlockCounts.size() ? m_layerBlockCounts[ layer ] : 0;
}

/*-------------------------------------------------------------------------*/

const CGupPackLayerBlockSource::SEntry*
CGupPackLayerBlockSource::Find( const UInt8* blockId32 ) const
{GUCEF_TRACE;

    if ( !m_prepared )
        const_cast< CGupPackLayerBlockSource* >( this )->Prepare();
    size_t lo = 0, hi = m_entries.size();
    while ( lo < hi )
    {
        const size_t mid = lo + ( hi - lo ) / 2;
        if ( memcmp( m_entries[ mid ].id, blockId32, 32 ) < 0 )
            lo = mid + 1;
        else
            hi = mid;
    }
    if ( lo < m_entries.size() && 0 == memcmp( m_entries[ lo ].id, blockId32, 32 ) )
        return &m_entries[ lo ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerBlockSource::GetProvider( const UInt8* blockId32, UInt32& layer, UInt32& index ) const
{GUCEF_TRACE;

    const SEntry* entry = Find( blockId32 );
    if ( GUCEF_NULL == entry )
        return false;
    layer = entry->layer;
    index = entry->index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerBlockSource::HasBlock( const UInt8* blockId32 ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Find( blockId32 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerBlockSource::ReadStored( const UInt8* blockId32, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    const SEntry* entry = Find( blockId32 );
    if ( GUCEF_NULL == entry )
    {
        m_error = "No layer holds the block";
        return false;
    }
    bool ok = false;
    if ( entry->layer == 0 )
        ok = !m_base.IsNULL() && m_base->ReadStoredBlock( entry->index, stored );
    else
        ok = m_layers[ entry->layer - 1 ]->ReadNewBlock( entry->index, stored );
    if ( !ok )
        m_error = entry->layer == 0 ? "A block of the base pack cannot be read" : "A block that a delta pack carries cannot be read";
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackLayerBlockSource::ReadPlain( const UInt8* blockId32, CORE::CDynamicBuffer& plain )
{GUCEF_TRACE;

    const SEntry* entry = Find( blockId32 );
    if ( GUCEF_NULL == entry )
    {
        m_error = "No layer holds the block";
        return false;
    }
    if ( entry->layer == 0 )
    {
        CGupPackReader::TBufferPtr decoded = m_base.IsNULL() ? CGupPackReader::TBufferPtr() : m_base->GetBlock( entry->index );
        if ( decoded.IsNULL() )
        {
            m_error = "A block of the base pack cannot be read or decoded";
            return false;
        }
        plain.Clear( true );
        plain.Append( decoded->GetConstBufferPtr(), decoded->GetDataSize() );
        return true;
    }
    if ( !m_layers[ entry->layer - 1 ]->ReadNewBlockPlain( entry->index, plain ) )
    {
        m_error = "A block that a delta pack carries cannot be read or decoded";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackLayerBlockSource::ReleaseFiles( void )
{GUCEF_TRACE;

    m_base.Unlink();
    m_layers.clear();
    m_entries.clear();
    m_prepared = true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackLayerBlockSource::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
