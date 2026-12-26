/*
 *  AssetConverterLib: the vertices of a mesh that its outline goes through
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
#include <math.h>

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHVIEWSET_H
#include "AssetConverterLib_CMeshViewSet.h"
#define ASSETCONVERTERLIB_CMESHVIEWSET_H
#endif /* ASSETCONVERTERLIB_CMESHVIEWSET_H ? */

#include "AssetConverterLib_CSilhouetteFinder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CMeshViewSet::TVector3 TVector3;

/** The cosine of the angle between two triangles, 15 degrees, below which the edge is part of a smooth surface */
const Float32 FlatCosine = 0.9659f;

/** What an edge with one triangle counts for */
const Float32 BorderPart = 0.5f;

/** A side of a triangle between two places, the lower number first */
class CSide
{
    public:

    UInt32 a;
    UInt32 b;
    UInt32 triangle;
    UInt32 opposite;    /**< the place of the third corner */

    CSide( UInt32 from, UInt32 to, UInt32 theTriangle, UInt32 theOpposite )
        : a( std::min( from, to ) )
        , b( std::max( from, to ) )
        , triangle( theTriangle )
        , opposite( theOpposite )
    {GUCEF_TRACE;
    }

    bool operator<( const CSide& other ) const
    {GUCEF_TRACE;

        if ( a != other.a )
            return a < other.a;
        return b != other.b ? b < other.b : triangle < other.triangle;
    }
};

/** A place with what it counts for */
class CScore
{
    public:

    UInt32 place;
    Float32 score;

    CScore( UInt32 thePlace, Float32 theScore )
        : place( thePlace )
        , score( theScore )
    {GUCEF_TRACE;
    }

    /** The highest score first, of equal ones the lowest place */
    bool operator<( const CScore& other ) const
    {GUCEF_TRACE;

        return score != other.score ? score > other.score : place < other.place;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CSilhouetteFinder::LeastPart = 0.125f;
const Float32 CSilhouetteFinder::MostVertices = 0.25f;

/*-------------------------------------------------------------------------*/

UInt32
CSilhouetteFinder::Find( const CAssetScene& scene, UInt32 meshIndex, const CAssetMesh& shown, const CHiddenTriangleFinder::TTrianglesVector& hidden, Float32 lowestElevation, UInt32 mostPlaces, CMeshSimplifyGuide::TVertexFlagsVector& isImportant )
{GUCEF_TRACE;

    isImportant.resize( shown.subMeshes.size() );
    CMeshViewSet views;
    if ( !views.Build( scene, meshIndex, lowestElevation ) || views.GetDirections( 0 ).empty() )
        return 0;
    const CMeshViewSet::TVector3Vector& directions = views.GetDirections( 0 );

    // the vertices of all submeshes behind each other, in the rest pose when that has the same ones
    CMeshSimplifier::TFloatVector positions;
    CMeshSimplifier::TUInt32Vector starts;
    const CAssetMesh& pose = views.GetPose( 0 );
    for ( size_t s=0; s<shown.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = shown.subMeshes[ s ];
        const bool isPosed = subMesh.IsSkinned() && s < pose.subMeshes.size() && pose.subMeshes[ s ].m_positions.size() == subMesh.m_positions.size();
        const CMeshSimplifier::TFloatVector& from = isPosed ? pose.subMeshes[ s ].m_positions : subMesh.m_positions;
        starts.push_back( (UInt32) ( positions.size() / 3 ) );
        positions.insert( positions.end(), from.begin(), from.end() );
        isImportant[ s ].resize( subMesh.GetVertexCount(), 0 );
    }
    if ( positions.empty() )
        return 0;
    CMeshSimplifier::TUInt32Vector places;
    CMeshSimplifier::FindPlaces( positions, places );

    GUCEF::vector< CSide > sides;
    GUCEF::vector< TVector3 > normals;
    GUCEF::vector< bool > isHidden;
    Float32 low[ 3 ] = { positions[ 0 ], positions[ 1 ], positions[ 2 ] }, high[ 3 ] = { positions[ 0 ], positions[ 1 ], positions[ 2 ] };
    for ( size_t s=0; s<shown.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = shown.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
        {
            if ( subMesh.m_indices[ i ] >= vertexCount || subMesh.m_indices[ i+1 ] >= vertexCount || subMesh.m_indices[ i+2 ] >= vertexCount )
                continue;
            UInt32 corners[ 3 ];
            TVector3 points[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
            {
                corners[ c ] = places[ starts[ s ] + subMesh.m_indices[ i+c ] ];
                const Float32* const p = &positions[ (size_t) corners[ c ] * 3 ];
                points[ c ] = TVector3( p[ 0 ], p[ 1 ], p[ 2 ] );
                for ( UInt32 axis=0; axis<3; ++axis )
                {
                    low[ axis ] = std::min( low[ axis ], p[ axis ] );
                    high[ axis ] = std::max( high[ axis ], p[ axis ] );
                }
            }
            TVector3 normal = ( points[ 1 ] - points[ 0 ] ).Cross( points[ 2 ] - points[ 0 ] );
            if ( !normal.TryNormalize( normal, 1.0e-20f ) )
                continue;
            const UInt32 triangle = (UInt32) normals.size();
            normals.push_back( normal );
            isHidden.push_back( s < hidden.size() && i / 3 < hidden[ s ].size() && hidden[ s ][ i / 3 ] );
            for ( UInt32 c=0; c<3; ++c )
                sides.push_back( CSide( corners[ c ], corners[ ( c + 1 ) % 3 ], triangle, corners[ ( c + 2 ) % 3 ] ) );
        }
    }
    std::sort( sides.begin(), sides.end() );
    const Float32 largest = std::max( high[ 0 ] - low[ 0 ], std::max( high[ 1 ] - low[ 1 ], high[ 2 ] - low[ 2 ] ) );
    if ( !( largest > 0.0f ) )
        return 0;

    CMeshSimplifier::TFloatVector scores( places.size(), 0.0f );
    for ( size_t first=0, end=0; first<sides.size(); first=end )
    {
        const CSide& side = sides[ first ];
        bool isSeen = false;
        for ( end=first; end<sides.size() && sides[ end ].a == side.a && sides[ end ].b == side.b; ++end )
            isSeen = isSeen || !isHidden[ sides[ end ].triangle ];
        if ( !isSeen || side.a == side.b )
            continue;
        const Float32* const pa = &positions[ (size_t) side.a * 3 ];
        const Float32* const pb = &positions[ (size_t) side.b * 3 ];
        const TVector3 a( pa[ 0 ], pa[ 1 ], pa[ 2 ] ), b( pb[ 0 ], pb[ 1 ], pb[ 2 ] );
        Float32 part = BorderPart;
        if ( end - first == 2 )
        {
            const TVector3& n1 = normals[ side.triangle ];
            const TVector3& n2 = normals[ sides[ first + 1 ].triangle ];
            const Float32* const po = &positions[ (size_t) sides[ first + 1 ].opposite * 3 ];
            if ( n1.Dot( n2 ) > FlatCosine || n1.Dot( TVector3( po[ 0 ], po[ 1 ], po[ 2 ] ) - a ) >= 0.0f )
                continue;
            UInt32 count = 0;
            for ( size_t d=0; d<directions.size(); ++d )
                if ( ( n1.Dot( directions[ d ] ) > 0.0f ) != ( n2.Dot( directions[ d ] ) > 0.0f ) )
                    ++count;
            part = (Float32) count / (Float32) directions.size();
        }
        if ( part < LeastPart )
            continue;
        const Float32 score = part * sqrtf( ( b - a ).GetLength() / largest );
        scores[ side.a ] = std::max( scores[ side.a ], score );
        scores[ side.b ] = std::max( scores[ side.b ], score );
    }

    GUCEF::vector< CScore > order;
    UInt32 placeCount = 0;
    for ( UInt32 p=0; p<(UInt32) places.size(); ++p )
    {
        if ( places[ p ] != p )
            continue;
        ++placeCount;
        if ( scores[ p ] > 0.0f )
            order.push_back( CScore( p, scores[ p ] ) );
    }
    std::sort( order.begin(), order.end() );
    size_t limit = (size_t) std::max( 1.0f, MostVertices * (Float32) placeCount );
    if ( mostPlaces > 0 )
        limit = std::min( limit, (size_t) mostPlaces );
    limit = std::min( limit, order.size() );
    GUCEF::vector< bool > isMarked( places.size(), false );
    for ( size_t i=0; i<limit; ++i )
        isMarked[ order[ i ].place ] = true;
    for ( size_t s=0; s<shown.subMeshes.size(); ++s )
        for ( size_t v=0; v<isImportant[ s ].size(); ++v )
            if ( isMarked[ places[ starts[ s ] + v ] ] )
                isImportant[ s ][ v ] = 1;
    return (UInt32) limit;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
