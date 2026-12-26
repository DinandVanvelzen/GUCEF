/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <math.h>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#include "pluginglueOGRENEXT_COgreNextDynamicMeshData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

COgreNextDynamicMeshData::CPart::CPart( void )
    : vertices()
    , offsets()
    , levels()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMeshData::COgreNextDynamicMeshData( void )
    : m_parts()
    , m_partCount( 0 )
    , m_levelCount( 0 )
    , m_tag( 0 )
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

COgreNextDynamicMeshData::~COgreNextDynamicMeshData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::Clear( UInt32 partCount, UInt32 levelCount )
{GUCEF_TRACE;

    m_partCount = partCount;
    m_levelCount = levelCount > 0 ? levelCount : 1;
    m_tag = 0;
    if ( m_parts.size() < m_partCount )
        m_parts.resize( m_partCount );
    for ( size_t p=0; p<m_parts.size(); ++p )
    {
        CPart& part = m_parts[ p ];
        part.vertices.clear();
        part.offsets.clear();
        if ( part.levels.size() < m_levelCount )
            part.levels.resize( m_levelCount );
        for ( size_t l=0; l<part.levels.size(); ++l )
            part.levels[ l ].clear();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDynamicMeshData::GetPartCount( void ) const
{GUCEF_TRACE;

    return m_partCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDynamicMeshData::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::PackNormal( const Float32 normal[ 3 ], Int16 frame[ 4 ] )
{GUCEF_TRACE;

    // the shortest turn from the x axis to the normal
    const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
    Float32 q[ 4 ] = { 0.0f, 0.0f, 0.70710678f, 0.70710678f };      // the y axis for a normal without a length
    if ( length > 0.0f )
    {
        const Float32 x = normal[ 0 ] / length, y = normal[ 1 ] / length, z = normal[ 2 ] / length;
        const Float32 w = 1.0f + x;
        if ( w > 1.0e-6f )
        {
            const Float32 scale = 1.0f / sqrtf( w * w + y * y + z * z );
            q[ 0 ] = 0.0f;
            q[ 1 ] = -z * scale;
            q[ 2 ] = y * scale;
            q[ 3 ] = w * scale;
        }
        else
        {
            q[ 0 ] = 0.0f;
            q[ 1 ] = 1.0f;
            q[ 2 ] = 0.0f;
            q[ 3 ] = 0.0f;
        }
    }
    for ( UInt32 i=0; i<4; ++i )
        frame[ i ] = (Int16) floorf( q[ i ] * 32767.0f + 0.5f );
    // the sign of w is the handedness of the frame, and zero has none
    if ( frame[ 3 ] < 1 )
        frame[ 3 ] = 1;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDynamicMeshData::AddVertex( UInt32 part, const Float32 position[ 3 ], const Float32 normal[ 3 ], const UInt8 values[ 4 ] )
{GUCEF_TRACE;

    return AddVertices( part, position, normal, values, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDynamicMeshData::AddVertices( UInt32 part, const Float32* positions, const Float32* normals, const UInt8* values, UInt32 count )
{GUCEF_TRACE;

    if ( part >= m_partCount )
        return 0;
    TVertexVector& vertices = m_parts[ part ].vertices;
    const UInt32 first = (UInt32) vertices.size();
    vertices.resize( (size_t) first + count );
    for ( UInt32 i=0; i<count; ++i )
    {
        SVertex& vertex = vertices[ (size_t) first + i ];
        for ( UInt32 c=0; c<3; ++c )
            vertex.position[ c ] = positions[ (size_t) i * 3 + c ];
        PackNormal( normals + (size_t) i * 3, vertex.frame );
        for ( UInt32 c=0; c<4; ++c )
            vertex.values[ c ] = GUCEF_NULL != values ? values[ (size_t) i * 4 + c ] : 0;
    }
    if ( !m_parts[ part ].offsets.empty() )
        m_parts[ part ].offsets.resize( vertices.size() * 3, 0.0f );
    return first;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::SetOffsets( UInt32 part, UInt32 first, const Float32* offsets, UInt32 count )
{GUCEF_TRACE;

    if ( part >= m_partCount || (size_t) first + count > m_parts[ part ].vertices.size() )
        return;
    TFloatVector& all = m_parts[ part ].offsets;
    all.resize( m_parts[ part ].vertices.size() * 3, 0.0f );
    for ( size_t i=0; i<(size_t) count * 3; ++i )
        all[ (size_t) first * 3 + i ] = offsets[ i ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::AddTriangle( UInt32 part, UInt32 level, UInt32 a, UInt32 b, UInt32 c )
{GUCEF_TRACE;

    const UInt32 indices[ 3 ] = { a, b, c };
    AddIndices( part, level, indices, 3 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::AddIndices( UInt32 part, UInt32 level, const UInt32* indices, UInt32 count, UInt32 baseVertex )
{GUCEF_TRACE;

    if ( part >= m_partCount || level >= m_levelCount )
        return;
    TIndexVector& all = m_parts[ part ].levels[ level ];
    const size_t first = all.size();
    all.resize( first + count );
    for ( UInt32 i=0; i<count; ++i )
        all[ first + i ] = indices[ i ] + baseVertex;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::AddIndices( UInt32 part, UInt32 level, const UInt16* indices, UInt32 count, UInt32 baseVertex )
{GUCEF_TRACE;

    if ( part >= m_partCount || level >= m_levelCount )
        return;
    TIndexVector& all = m_parts[ part ].levels[ level ];
    const size_t first = all.size();
    all.resize( first + count );
    for ( UInt32 i=0; i<count; ++i )
        all[ first + i ] = (UInt32) indices[ i ] + baseVertex;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::SetTag( UInt64 tag )
{GUCEF_TRACE;

    m_tag = tag;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextDynamicMeshData::GetTag( void ) const
{GUCEF_TRACE;

    return m_tag;
}

/*-------------------------------------------------------------------------*/

const COgreNextDynamicMeshData::TVertexVector&
COgreNextDynamicMeshData::GetVertices( UInt32 part ) const
{GUCEF_TRACE;

    return m_parts[ part ].vertices;
}

/*-------------------------------------------------------------------------*/

const COgreNextDynamicMeshData::TFloatVector&
COgreNextDynamicMeshData::GetOffsets( UInt32 part ) const
{GUCEF_TRACE;

    return m_parts[ part ].offsets;
}

/*-------------------------------------------------------------------------*/

const COgreNextDynamicMeshData::TIndexVector&
COgreNextDynamicMeshData::GetIndices( UInt32 part, UInt32 level ) const
{GUCEF_TRACE;

    return m_parts[ part ].levels[ level ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMeshData::GetBounds( Float32 lowest[ 3 ], Float32 highest[ 3 ] ) const
{GUCEF_TRACE;

    bool isFound = false;
    for ( UInt32 c=0; c<3; ++c )
        lowest[ c ] = highest[ c ] = 0.0f;
    for ( UInt32 p=0; p<m_partCount; ++p )
    {
        const CPart& part = m_parts[ p ];
        const bool hasOffsets = !part.offsets.empty();
        for ( size_t v=0; v<part.vertices.size(); ++v )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 here = part.vertices[ v ].position[ c ];
                const Float32 there = hasOffsets ? here + part.offsets[ v * 3 + c ] : here;
                const Float32 low = here < there ? here : there;
                const Float32 high = here < there ? there : here;
                lowest[ c ] = isFound && lowest[ c ] < low ? lowest[ c ] : low;
                highest[ c ] = isFound && highest[ c ] > high ? highest[ c ] : high;
            }
            isFound = true;
        }
    }
    return isFound;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDynamicMeshData::IsValid( void ) const
{GUCEF_TRACE;

    for ( UInt32 p=0; p<m_partCount; ++p )
    {
        const size_t vertexCount = m_parts[ p ].vertices.size();
        for ( UInt32 l=0; l<m_levelCount; ++l )
        {
            const TIndexVector& indices = m_parts[ p ].levels[ l ];
            if ( 0 != indices.size() % 3 )
                return false;
            for ( size_t i=0; i<indices.size(); ++i )
                if ( indices[ i ] >= vertexCount )
                    return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDynamicMeshData::Swap( COgreNextDynamicMeshData& other )
{GUCEF_TRACE;

    m_parts.swap( other.m_parts );
    const UInt32 partCount = m_partCount;
    const UInt32 levelCount = m_levelCount;
    const UInt64 tag = m_tag;
    m_partCount = other.m_partCount;
    m_levelCount = other.m_levelCount;
    m_tag = other.m_tag;
    other.m_partCount = partCount;
    other.m_levelCount = levelCount;
    other.m_tag = tag;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
