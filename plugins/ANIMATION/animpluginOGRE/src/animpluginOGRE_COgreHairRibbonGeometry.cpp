/*
 *  animpluginOGRE: the ribbon vertices and indices of the strands of a hair group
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "animpluginOGRE_COgreHairRibbonGeometry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The unit vector of 'a' to 'b'; false when they coincide */
bool
Direction( const Float32* a, const Float32* b, Float32 direction[ 3 ] )
{GUCEF_TRACE;

    const Float32 x = b[ 0 ] - a[ 0 ];
    const Float32 y = b[ 1 ] - a[ 1 ];
    const Float32 z = b[ 2 ] - a[ 2 ];
    const Float32 length = sqrtf( x * x + y * y + z * z );
    if ( !( length > 0.0f ) )
        return false;
    direction[ 0 ] = x / length;
    direction[ 1 ] = y / length;
    direction[ 2 ] = z / length;
    return true;
}

}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairRibbonGeometry::GetVertexCount( const COgreHairAttacher::SGroupStrands& strands )
{GUCEF_TRACE;

    return (UInt32) ( strands.points.size() / 3 ) * 2;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreHairRibbonGeometry::GetIndexCount( const COgreHairAttacher::SGroupStrands& strands )
{GUCEF_TRACE;

    UInt32 segments = 0;
    for ( size_t k=0; k<strands.strandPointCount.size(); ++k )
        if ( strands.strandPointCount[ k ] > 1 )
            segments += strands.strandPointCount[ k ] - 1;
    return segments * 6;
}

/*-------------------------------------------------------------------------*/

void
COgreHairRibbonGeometry::BuildVertices( const COgreHairAttacher::SGroupStrands& strands, TFloat32Vector& vertices, Float32 minimum[ 3 ], Float32 maximum[ 3 ] )
{GUCEF_TRACE;

    vertices.resize( (size_t) GetVertexCount( strands ) * VertexFloats );
    const bool hasColours = strands.colours.size() == strands.points.size();
    const bool hasRootUVs = strands.rootUVs.size() == strands.strandFirstPoint.size() * 2;
    Float32 widest = 0.0f;
    for ( size_t k=0; k<strands.strandFirstPoint.size(); ++k )
    {
        const UInt32 first = strands.strandFirstPoint[ k ];
        const UInt32 count = strands.strandPointCount[ k ];
        if ( 0 == count )
            continue;
        Float32 strandDirection[ 3 ] = { 0.0f, 1.0f, 0.0f };
        Direction( &strands.points[ (size_t) first * 3 ], &strands.points[ (size_t) ( first + count - 1 ) * 3 ], strandDirection );
        for ( UInt32 i=0; i<count; ++i )
        {
            const UInt32 point = first + i;
            const Float32* p = &strands.points[ (size_t) point * 3 ];
            const Float32* before = i > 0 ? p - 3 : p;
            const Float32* after = i + 1 < count ? p + 3 : p;
            Float32 tangent[ 3 ];
            if ( !Direction( before, after, tangent ) )
                for ( UInt32 c=0; c<3; ++c )
                    tangent[ c ] = strandDirection[ c ];
            const Float32 halfWidth = strands.widths[ point ] * 0.5f;
            if ( halfWidth > widest )
                widest = halfWidth;
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( p[ c ] < minimum[ c ] ) minimum[ c ] = p[ c ];
                if ( p[ c ] > maximum[ c ] ) maximum[ c ] = p[ c ];
            }
            for ( UInt32 s=0; s<2; ++s )
            {
                Float32* v = &vertices[ ( (size_t) point * 2 + s ) * VertexFloats ];
                v[ PositionOffset ] = p[ 0 ]; v[ PositionOffset + 1 ] = p[ 1 ]; v[ PositionOffset + 2 ] = p[ 2 ];
                v[ TangentOffset ] = tangent[ 0 ]; v[ TangentOffset + 1 ] = tangent[ 1 ]; v[ TangentOffset + 2 ] = tangent[ 2 ];
                v[ AcrossAlongOffset ] = (Float32) s;
                v[ AcrossAlongOffset + 1 ] = count > 1 ? (Float32) i / (Float32) ( count - 1 ) : 0.0f;
                v[ RootUVOffset ] = hasRootUVs ? strands.rootUVs[ k * 2 ] : 0.0f;
                v[ RootUVOffset + 1 ] = hasRootUVs ? strands.rootUVs[ k * 2 + 1 ] : 0.0f;
                v[ StrandOffset ] = 0 == s ? -1.0f : 1.0f;
                v[ StrandOffset + 1 ] = halfWidth;
                v[ StrandOffset + 2 ] = 0.0f;
                v[ StrandOffset + 3 ] = 0.0f;
                v[ ColourOffset ] = hasColours ? strands.colours[ (size_t) point * 3 ] : 1.0f;
                v[ ColourOffset + 1 ] = hasColours ? strands.colours[ (size_t) point * 3 + 1 ] : 1.0f;
                v[ ColourOffset + 2 ] = hasColours ? strands.colours[ (size_t) point * 3 + 2 ] : 1.0f;
                v[ ColourOffset + 3 ] = 1.0f;
            }
        }
    }
    // the ribbon reaches the half width from the point in any direction
    for ( UInt32 c=0; c<3; ++c )
    {
        minimum[ c ] -= widest;
        maximum[ c ] += widest;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreHairRibbonGeometry::BuildIndices( const COgreHairAttacher::SGroupStrands& strands, TUInt32Vector& indices )
{GUCEF_TRACE;

    indices.clear();
    indices.reserve( GetIndexCount( strands ) );
    for ( size_t k=0; k<strands.strandFirstPoint.size(); ++k )
    {
        const UInt32 first = strands.strandFirstPoint[ k ] * 2;
        for ( UInt32 i=0; i+1<strands.strandPointCount[ k ]; ++i )
        {
            const UInt32 a = first + 2 * i;
            const UInt32 b = a + 1, c = a + 2, d = a + 3;
            indices.push_back( a ); indices.push_back( b ); indices.push_back( c );
            indices.push_back( b ); indices.push_back( d ); indices.push_back( c );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
