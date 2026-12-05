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

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#include "gucefGUPPACK_CGupPackEntryDigest.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefGUPPACK_CGupPackPackRootSource.h"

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

CGupPackPackRootSource::CGupPackPackRootSource( const TGupPackReaderPtr& reader, const CORE::CString& description )
    : IGupPackRootSource()
    , m_reader( reader )
    , m_description( description )
    , m_error()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackPackRootSource::~CGupPackPackRootSource()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::Enumerate( TEntryVector& entries )
{GUCEF_TRACE;

    if ( m_reader.IsNULL() )
    {
        m_error = "There is no pack";
        return false;
    }
    const CGupPackIndex& index = m_reader->GetIndex();
    for ( UInt32 i = 0; i < index.GetEntryCount(); ++i )
    {
        const SGupPackEntry& entry = index.GetEntry( i );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagTombstone ) )
            continue;

        CORE::CString name;
        if ( !index.GetEntryName( entry, name ) )
        {
            m_error = "The pack does not give the names of its entries: it cannot be compared";
            return false;
        }
        CGupPackRootEntry root;
        root.SetPath( name );
        if ( 0 != ( entry.flags & CGupPackFormat::EntryFlagDirectory ) )
            root.SetDirectory( true );
        else
            root.SetSize( entry.size );
        UInt64 modified = 0;
        if ( index.GetEntryModificationTimeMs( entry, modified ) )
            root.SetModificationTimeMs( modified );
        entries.push_back( root );
    }
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::FindFile( const CORE::CString& path, UInt32& entryIndex )
{GUCEF_TRACE;

    if ( m_reader.IsNULL() || !m_reader->GetIndex().FindEntry( path, entryIndex ) )
    {
        m_error = "The pack has no entry " + path;
        return false;
    }
    const UInt32 flags = m_reader->GetIndex().GetEntry( entryIndex ).flags;
    if ( 0 != ( flags & ( CGupPackFormat::EntryFlagTombstone | CGupPackFormat::EntryFlagDirectory ) ) )
    {
        m_error = "The entry is not a file: " + path;
        return false;
    }
    return true;
}


/*-------------------------------------------------------------------------*/


CORE::IOAccessPtr
CGupPackPackRootSource::OpenFile( const CORE::CString& path )
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindFile( path, entryIndex ) )
        return CORE::IOAccessPtr();
    return CORE::IOAccessPtr( GUCEF_NEW CGupPackEntryIOAccess( m_reader, entryIndex ) );
}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::GetContentDigest( const CORE::CString& path, UInt8* digest32 )
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindFile( path, entryIndex ) )
        return false;

    // an open content digest of the entry says it without reading the entry
    const CGupPackIndex& index = m_reader->GetIndex();
    const UInt8* value = GUCEF_NULL;
    UInt32 valueSize = 0;
    if ( index.GetEntryExtension( index.GetEntry( entryIndex ), CGupPackFormat::ExtContentDigest, value, valueSize ) &&
         valueSize == 35 && CGupPackFormat::ReadU16( value ) == 1 && value[ 2 ] == 0 )
    {
        memcpy( digest32, value + 3, 32 );
        return true;
    }
    if ( !CGupPackEntryDigest::Sha256( m_reader, entryIndex, digest32 ) )
    {
        m_error = "The entry cannot be read: " + path;
        return false;
    }
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::AllowsParallelReads( void ) const
{GUCEF_TRACE;

    return true;
}


/*-------------------------------------------------------------------------*/


TGupPackReaderPtr
CGupPackPackRootSource::GetPackReader( void )
{GUCEF_TRACE;

    return m_reader;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, UInt32& offsetInFirstBlock )
{GUCEF_TRACE;

    UInt32 entryIndex = 0;
    if ( !FindFile( path, entryIndex ) )
        return false;
    const CGupPackIndex& index = m_reader->GetIndex();
    const SGupPackEntry& entry = index.GetEntry( entryIndex );
    offsetInFirstBlock = entry.offsetInFirstBlock;
    blocks.clear();
    blocks.reserve( entry.blockCount );
    for ( UInt32 b = 0; b < entry.blockCount; ++b )
    {
        const SGupPackBlock& block = index.GetBlock( entry.firstBlock + b );
        SGupPackRootBlock row;
        row.blockIndex = entry.firstBlock + b;
        memcpy( row.blockId, block.blockId, 32 );
        row.storedSize = block.storedSize;
        row.plainSize = block.plainSize;
        row.codecIdx = block.codecIdx;
        row.cipherIdx = block.cipherIdx;
        row.keyIdx = block.keyIdx;
        row.dictIdx = block.dictIdx;
        row.flags = block.flags;
        blocks.push_back( row );
    }
    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackPackRootSource::ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    if ( m_reader.IsNULL() || !m_reader->ReadStoredBlock( blockIndex, stored ) )
    {
        m_error = "A block of the pack cannot be read: " + CORE::UInt32ToString( blockIndex );
        return false;
    }
    return true;
}


/*-------------------------------------------------------------------------*/


CORE::CString
CGupPackPackRootSource::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}


/*-------------------------------------------------------------------------*/


const CORE::CString&
CGupPackPackRootSource::GetErrorMessage( void ) const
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
