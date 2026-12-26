/*
 *  assetpluginBLEND: Cutting a triangulated submesh at a plane (the bisect of the mirror modifier)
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
#include <algorithm>

#include "assetpluginBLEND_CBlendMeshCutter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CBlendMeshEditor::TUInt32Vector TUInt32Vector;
typedef ASSETCONVERTER::CAssetSubMesh::TFloatVector TFloatVector;

/** Appends the vertex at 't' along the edge from 'a' to 'b' to every stream of the submesh; returns its number */
UInt32
AppendInterpolated( ASSETCONVERTER::CAssetSubMesh& sub, UInt32 a, UInt32 b, Float32 t )
{
    const UInt32 index = sub.GetVertexCount();
    const Float32 s = 1.0f - t;
    for ( UInt32 c=0; c<3; ++c )
        sub.m_positions.push_back( sub.m_positions[ (size_t) a * 3 + c ] * s + sub.m_positions[ (size_t) b * 3 + c ] * t );
    if ( sub.m_normals.size() == (size_t) index * 3 )
    {
        Float32 n[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            n[ c ] = sub.m_normals[ (size_t) a * 3 + c ] * s + sub.m_normals[ (size_t) b * 3 + c ] * t;
        const Float32 length = sqrtf( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        for ( UInt32 c=0; c<3; ++c )
            sub.m_normals.push_back( length > 0.0f ? n[ c ] / length : sub.m_normals[ (size_t) a * 3 + c ] );
    }
    if ( sub.m_tangents.size() == (size_t) index * 4 )
    {
        Float32 n[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            n[ c ] = sub.m_tangents[ (size_t) a * 4 + c ] * s + sub.m_tangents[ (size_t) b * 4 + c ] * t;
        const Float32 length = sqrtf( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        for ( UInt32 c=0; c<3; ++c )
            sub.m_tangents.push_back( length > 0.0f ? n[ c ] / length : sub.m_tangents[ (size_t) a * 4 + c ] );
        sub.m_tangents.push_back( sub.m_tangents[ (size_t) a * 4 + 3 ] );
    }
    for ( UInt32 u=0; u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
        if ( sub.m_uvSets[ u ].size() == (size_t) index * 2 )
            for ( UInt32 c=0; c<2; ++c )
                sub.m_uvSets[ u ].push_back( sub.m_uvSets[ u ][ (size_t) a * 2 + c ] * s + sub.m_uvSets[ u ][ (size_t) b * 2 + c ] * t );
    TFloatVector* const fours[ 2 ] = { &sub.m_colours, &sub.m_masks };
    for ( UInt32 k=0; k<2; ++k )
        if ( fours[ k ]->size() == (size_t) index * 4 )
            for ( UInt32 c=0; c<4; ++c )
                fours[ k ]->push_back( (*fours[ k ])[ (size_t) a * 4 + c ] * s + (*fours[ k ])[ (size_t) b * 4 + c ] * t );

    // the influences: the weights of the two ends by joint, the strongest ones that fit, normalised
    const UInt32 per = sub.m_influencesPerVertex;
    if ( sub.IsSkinned() && sub.m_joints.size() == (size_t) index * per )
    {
        GUCEF::vector< std::pair< Float32, UInt32 > > merged;
        for ( UInt32 end=0; end<2; ++end )
            for ( UInt32 i=0; i<per; ++i )
            {
                const UInt32 vertex = 0 == end ? a : b;
                const UInt32 joint = sub.m_joints[ (size_t) vertex * per + i ];
                const Float32 weight = sub.m_weights[ (size_t) vertex * per + i ] * ( 0 == end ? s : t );
                if ( !( weight > 0.0f ) )
                    continue;
                bool isFound = false;
                for ( size_t m=0; m<merged.size(); ++m )
                    if ( merged[ m ].second == joint ) { merged[ m ].first += weight; isFound = true; }
                if ( !isFound )
                    merged.push_back( std::make_pair( weight, joint ) );
            }
        std::sort( merged.begin(), merged.end(), std::greater< std::pair< Float32, UInt32 > >() );
        if ( merged.size() > per )
            merged.resize( per );
        Float32 sum = 0.0f;
        for ( size_t m=0; m<merged.size(); ++m )
            sum += merged[ m ].first;
        for ( UInt32 i=0; i<per; ++i )
        {
            sub.m_joints.push_back( i < merged.size() ? merged[ i ].second : 0 );
            sub.m_weights.push_back( i < merged.size() && sum > 0.0f ? merged[ i ].first / sum : 0.0f );
        }
    }
    for ( size_t m=0; m<sub.m_morphTargets.size(); ++m )
    {
        TFloatVector* const streams[ 3 ] = { &sub.m_morphTargets[ m ].positionDeltas, &sub.m_morphTargets[ m ].normalDeltas, &sub.m_morphTargets[ m ].tangentDeltas };
        for ( UInt32 k=0; k<3; ++k )
            if ( streams[ k ]->size() == (size_t) index * 3 )
                for ( UInt32 c=0; c<3; ++c )
                    streams[ k ]->push_back( (*streams[ k ])[ (size_t) a * 3 + c ] * s + (*streams[ k ])[ (size_t) b * 3 + c ] * t );
    }
    return index;
}

}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshCutter::KeepPositiveSide( ASSETCONVERTER::CAssetSubMesh& sub, TUInt32Vector& faces, TUInt32Vector* origins, const Float32* normal, Float32 offset, Float32 threshold )
{GUCEF_TRACE;

    const UInt32 vertexCount = sub.GetVertexCount();
    const bool hasOrigins = GUCEF_NULL != origins && origins->size() == vertexCount;
    GUCEF::vector< Float32 > distances( vertexCount );
    GUCEF::vector< Int32 > sides( vertexCount );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        distances[ v ] = normal[ 0 ] * sub.m_positions[ (size_t) v * 3 ] + normal[ 1 ] * sub.m_positions[ (size_t) v * 3 + 1 ] + normal[ 2 ] * sub.m_positions[ (size_t) v * 3 + 2 ] + offset;
        sides[ v ] = distances[ v ] > threshold ? 1 : ( distances[ v ] < -threshold ? -1 : 0 );
    }

    const TUInt32Vector indices = sub.m_indices;
    const TUInt32Vector oldFaces = faces;
    TUInt32Vector keptIndices, keptFaces;
    typedef GUCEF::map< UInt64, UInt32 > TEdgeMap;
    TEdgeMap cuts;
    UInt32 clipped = 0;
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        const UInt32 corner[ 3 ] = { indices[ t ], indices[ t + 1 ], indices[ t + 2 ] };
        bool hasNegative = false, hasPositive = false;
        for ( UInt32 k=0; k<3; ++k )
        {
            hasNegative = hasNegative || sides[ corner[ k ] ] < 0;
            hasPositive = hasPositive || sides[ corner[ k ] ] > 0;
        }
        if ( !hasNegative )
        {
            keptIndices.insert( keptIndices.end(), corner, corner + 3 );
            keptFaces.push_back( oldFaces[ t / 3 ] );
            continue;
        }
        if ( !hasPositive )
            continue;

        ++clipped;
        TUInt32Vector polygon;
        for ( UInt32 k=0; k<3; ++k )
        {
            const UInt32 a = corner[ k ], b = corner[ ( k + 1 ) % 3 ];
            if ( sides[ a ] >= 0 )
                polygon.push_back( a );
            if ( ( sides[ a ] > 0 && sides[ b ] < 0 ) || ( sides[ a ] < 0 && sides[ b ] > 0 ) )
            {
                const UInt32 low = a < b ? a : b, high = a < b ? b : a;
                const UInt64 key = ( (UInt64) low << 32 ) | high;
                TEdgeMap::const_iterator known = cuts.find( key );
                if ( known == cuts.end() )
                {
                    const Float32 t01 = distances[ low ] / ( distances[ low ] - distances[ high ] );
                    const UInt32 added = AppendInterpolated( sub, low, high, t01 );
                    if ( hasOrigins )
                        origins->push_back( (*origins)[ t01 < 0.5f ? low : high ] );
                    known = cuts.insert( std::make_pair( key, added ) ).first;
                }
                polygon.push_back( (*known).second );
            }
        }
        for ( size_t p=1; p+1<polygon.size(); ++p )
        {
            keptIndices.push_back( polygon[ 0 ] );
            keptIndices.push_back( polygon[ p ] );
            keptIndices.push_back( polygon[ p + 1 ] );
            keptFaces.push_back( oldFaces[ t / 3 ] );
        }
    }
    sub.m_indices = keptIndices;
    faces = keptFaces;
    CBlendMeshEditor::RemoveUnusedVertices( sub, hasOrigins ? origins : GUCEF_NULL );
    return clipped;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
