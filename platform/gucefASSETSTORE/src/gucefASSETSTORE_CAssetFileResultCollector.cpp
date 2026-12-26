/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#include <algorithm>

#ifndef GUCEF_CORE_CXXHASH64_H
#include "gucefCORE_CXxHash64.h"
#define GUCEF_CORE_CXXHASH64_H
#endif /* GUCEF_CORE_CXXHASH64_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#include "gucefASSETSTORE_CAssetFileFilter.h"
#define GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#endif /* GUCEF_ASSETSTORE_CASSETFILEFILTER_H ? */

#include "gucefASSETSTORE_CAssetFileResultCollector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetFileResultCollector::CSortKey::operator<( const CSortKey& other ) const
{GUCEF_TRACE;

    if ( rank != other.rank )
        return rank < other.rank;
    if ( text != other.text )
        return text < other.text;
    if ( path != other.path )
        return path < other.path;
    return packId < other.packId;
}

/*-------------------------------------------------------------------------*/

CAssetFileResultCollector::CAssetFileResultCollector( ESortOrder sortOrder, UInt64 keepCount, UInt64 maxCountedRows )
    : CIAssetFileVisitor()
    , m_sortOrder( sortOrder )
    , m_keepCount( keepCount )
    , m_maxCountedRows( maxCountedRows )
    , m_countIsLowerBound( false )
    , m_assetNumbers()
    , m_scores()
    , m_files()
    , m_kept()
    , m_counted()
    , m_key()
    , m_fileId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetFileResultCollector::~CAssetFileResultCollector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetFileResultCollector::AddAsset( const CORE::CString& assetId, Int64 score )
{GUCEF_TRACE;

    m_assetNumbers[ assetId ] = (UInt32) m_scores.size();
    m_scores.push_back( score );
}

/*-------------------------------------------------------------------------*/

void
CAssetFileResultCollector::OnAssetFile( const CAssetFileRow& file )
{GUCEF_TRACE;

    TAssetNumberMap::const_iterator asset = m_assetNumbers.find( file.assetId );
    if ( asset == m_assetNumbers.end() )
        return;
    const UInt32 number = (*asset).second;

    // the count: a hash of the file; the same file under other assets is taken out when the rows are compacted
    const UInt64 packHash = CORE::CXxHash64::Hash( file.packId.C_String(), file.packId.ByteSize() );
    if ( m_counted.size() >= m_maxCountedRows && !m_countIsLowerBound )
    {
        Compact();
        m_countIsLowerBound = m_counted.size() >= m_maxCountedRows - m_maxCountedRows/8;
    }
    if ( !m_countIsLowerBound )
        m_counted.push_back( std::pair< UInt64, UInt32 >( CORE::CXxHash64::Hash( file.path.C_String(), file.path.ByteSize(), packHash ), number ) );

    if ( 0 == m_keepCount )
        return;
    m_key.rank = 0;
    if ( SORT_RELEVANCE == m_sortOrder )
        m_key.rank = -m_scores[ number ];
    else
    if ( SORT_SIZE == m_sortOrder )
        m_key.rank = -file.sizeBytes;
    if ( SORT_PATH == m_sortOrder )
        m_key.text.Clear();
    else
        CAssetFileFilter::GetFileName( file.path, m_key.text );
    m_key.path = file.path;
    m_key.packId = file.packId;
    m_fileId = file.packId;
    m_fileId += '\n';
    m_fileId += file.path;

    TKeptMap::iterator kept = m_kept.find( m_fileId );
    if ( kept != m_kept.end() )
    {
        // the file is kept: under this asset when it comes before the one it has
        TFileMap::iterator existing = m_files.find( (*kept).second );
        if ( existing == m_files.end() )
            return;
        const bool earlier = m_key < (*existing).first;
        const bool same = !earlier && !( (*existing).first < m_key );
        if ( !earlier && !( same && number < (*existing).second.asset ) )
            return;
        m_files.erase( existing );
        m_kept.erase( kept );
    }
    else
    if ( m_files.size() >= m_keepCount )
    {
        TFileMap::iterator last = m_files.end();
        --last;
        if ( !( m_key < (*last).first ) )
            return;
        CORE::CString lastId = (*last).first.packId;
        lastId += '\n';
        lastId += (*last).first.path;
        m_kept.erase( lastId );
        m_files.erase( last );
    }

    CFile& entry = m_files[ m_key ];
    entry.asset = number;
    entry.sizeBytes = file.sizeBytes;
    entry.digest = file.digest;
    entry.role = file.role;
    m_kept[ m_fileId ] = m_key;
}

/*-------------------------------------------------------------------------*/

void
CAssetFileResultCollector::Compact( void )
{GUCEF_TRACE;

    std::sort( m_counted.begin(), m_counted.end() );
    size_t kept = 0;
    for ( size_t i=0; i<m_counted.size(); ++i )
        if ( 0 == kept || m_counted[ i ].first != m_counted[ kept-1 ].first )
            m_counted[ kept++ ] = m_counted[ i ];
    m_counted.resize( kept );
}

/*-------------------------------------------------------------------------*/

const CAssetFileResultCollector::TFileMap&
CAssetFileResultCollector::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

Int64
CAssetFileResultCollector::GetScore( UInt32 asset ) const
{GUCEF_TRACE;

    return asset < m_scores.size() ? m_scores[ asset ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CAssetFileResultCollector::CountFiles( TAssetNumberVector& assetOfEachFile, bool& isLowerBound )
{GUCEF_TRACE;

    Compact();
    assetOfEachFile.clear();
    assetOfEachFile.reserve( m_counted.size() );
    for ( size_t i=0; i<m_counted.size(); ++i )
        assetOfEachFile.push_back( m_counted[ i ].second );
    isLowerBound = m_countIsLowerBound;
    return (UInt64) m_counted.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
