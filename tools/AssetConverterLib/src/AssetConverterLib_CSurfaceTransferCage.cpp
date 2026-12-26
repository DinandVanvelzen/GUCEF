/*
 *  AssetConverterLib: from where the rays of a surface transfer start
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

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#include "AssetConverterLib_CSurfaceTransferShape.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

#include "AssetConverterLib_CSurfaceTransferCage.h"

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

typedef CSurfaceTransferCage::TVector3 TVector3;
typedef GUCEF::vector< UInt32 > TUInt32Vector;

/** The distances are this many times what was measured */
const Float32 Reserve = 1.5f;

/** The sides of a triangle are divided in this many parts for the points inside it */
const UInt32 PointsPerSide = 5;

/** The queries that a thread does at a time */
const UInt32 QueriesPerPiece = 2048;

/** An average of normals that is shorter than this has triangles of opposite sides in it */
const Float32 LeastAgreement = 0.25f;

const UInt32 SmoothingSteps = 3;

/** The closest triangle of a surface for the points of another one */
class CDistanceWork : public CIPieceProcessor
{
    public:

    /** Points of the triangles of 'from': a grid in each triangle, or its corners and its centre */
    CDistanceWork( const CSurfaceTransferShape& from, const CSurfaceTransferShape& to, bool isGrid, Float32 maxDistance )
        : CIPieceProcessor()
        , distances( from.GetTriangleCount(), 0.0f )
        , nearest( isGrid ? 0 : (size_t) from.GetTriangleCount() * 4, GUCEF_UINT32MAX )
        , nearestDistances( nearest.size(), 0.0f )
        , isBeyond( from.GetTriangleCount(), 0 )
        , m_from( from )
        , m_to( to )
        , m_isGrid( isGrid )
        , m_maxDistance( maxDistance )
    {GUCEF_TRACE;
    }

    virtual ~CDistanceWork() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    UInt32 GetPieceCount( void ) const
    {GUCEF_TRACE;

        return ( m_from.GetTriangleCount() + QueriesPerPiece - 1 ) / QueriesPerPiece;
    }

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 end = std::min( ( index + 1 ) * QueriesPerPiece, m_from.GetTriangleCount() );
        for ( UInt32 t=index * QueriesPerPiece; t<end; ++t )
        {
            if ( m_isGrid )
            {
                for ( UInt32 i=0; i<=PointsPerSide; ++i )
                    for ( UInt32 j=0; i+j<=PointsPerSide; ++j )
                        Measure( t, (Float32) i / (Float32) PointsPerSide, (Float32) j / (Float32) PointsPerSide, GUCEF_UINT32MAX );
            }
            else
            {
                Measure( t, 0.0f, 0.0f, 0 );
                Measure( t, 1.0f, 0.0f, 1 );
                Measure( t, 0.0f, 1.0f, 2 );
                Measure( t, 1.0f / 3.0f, 1.0f / 3.0f, 3 );
            }
        }
        return true;
    }

    CSurfaceTransferCage::TFloatVector distances;           /**< per triangle of 'from' the largest one */
    TUInt32Vector nearest;                                  /**< four per triangle of 'from' without a grid: the closest triangle of 'to', the largest number for none */
    CSurfaceTransferCage::TFloatVector nearestDistances;
    GUCEF::vector< UInt8 > isBeyond;                        /**< per triangle of 'from' whether a point has nothing within the largest distance */

    private:

    void Measure( UInt32 triangle, Float32 u, Float32 v, UInt32 slot )
    {GUCEF_TRACE;

        const TVector3 point = m_from.GetPoint( triangle, u, v );
        CSurfaceTransferShape::TBvh::TClosestPoint closest;
        if ( !m_to.GetBvh().GetClosestPoint( CSurfaceTransferShape::TMesh::TPoint( point.x, point.y, point.z ), m_maxDistance, closest ) )
        {
            isBeyond[ triangle ] = 1;
            return;
        }
        const Float32 distance = sqrtf( closest.squaredDistance );
        distances[ triangle ] = std::max( distances[ triangle ], distance );
        if ( GUCEF_UINT32MAX != slot )
        {
            nearest[ (size_t) triangle * 4 + slot ] = closest.triangle;
            nearestDistances[ (size_t) triangle * 4 + slot ] = distance;
        }
    }

    CDistanceWork( const CDistanceWork& src );              /**< not implemented */
    CDistanceWork& operator=( const CDistanceWork& src );   /**< not implemented */

    const CSurfaceTransferShape& m_from;
    const CSurfaceTransferShape& m_to;
    bool m_isGrid;
    Float32 m_maxDistance;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CSurfaceTransferCage::LeastDistance = 0.002f;

/*-------------------------------------------------------------------------*/

CSurfaceTransferCage::CSurfaceTransferCage( void )
    : m_directions()
    , m_distances()
    , m_largestDeviation( 0.0f )
    , m_partBeyond( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferCage::~CSurfaceTransferCage()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferCage::Build( const CSurfaceTransferShape& target, const CSurfaceTransferShape& source, const TBoolVector& isLeftOut, Float32 maxDistance, UInt32 threadCount )
{GUCEF_TRACE;

    const UInt32 triangleCount = target.GetTriangleCount();
    const size_t cornerCount = (size_t) triangleCount * 3;
    const Float32 most = std::max( maxDistance, LeastDistance ) * target.GetLargestSide();
    const Float32 least = LeastDistance * target.GetLargestSide();

    // what was measured, per triangle of the target
    CDistanceWork outwards( target, source, true, most );
    CDistanceWork back( source, target, false, most );
    if ( !CPieceWork( outwards, outwards.GetPieceCount() ).Run( threadCount ) || !CPieceWork( back, back.GetPieceCount() ).Run( threadCount ) )
        return false;
    TFloatVector measured( outwards.distances );
    for ( size_t i=0; i<back.nearest.size(); ++i )
        if ( GUCEF_UINT32MAX != back.nearest[ i ] && ( i / 4 >= isLeftOut.size() || !isLeftOut[ i / 4 ] ) )
            measured[ back.nearest[ i ] ] = std::max( measured[ back.nearest[ i ] ], back.nearestDistances[ i ] );
    Float64 surface = 0.0, beyond = 0.0;
    m_largestDeviation = 0.0f;
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        const Float64 area = target.GetMesh().GetTriangle( t ).GetArea();
        surface += area;
        if ( 0 != outwards.isBeyond[ t ] )
        {
            beyond += area;
            measured[ t ] = most;
        }
        m_largestDeviation = std::max( m_largestDeviation, measured[ t ] );
    }
    m_partBeyond = surface > 0.0 ? (Float32) ( beyond / surface ) : 0.0f;

    // the places, with the corners at each
    CMeshSimplifier::TFloatVector positions;
    positions.reserve( target.GetMesh().vertices.size() * 3 );
    for ( size_t v=0; v<target.GetMesh().vertices.size(); ++v )
    {
        positions.push_back( target.GetMesh().vertices[ v ].x );
        positions.push_back( target.GetMesh().vertices[ v ].y );
        positions.push_back( target.GetMesh().vertices[ v ].z );
    }
    CMeshSimplifier::TUInt32Vector places;
    CMeshSimplifier::FindPlaces( positions, places );
    TUInt32Vector placeOf( cornerCount ), firstAt( places.size() + 1, 0 ), cornersAt( cornerCount );
    for ( size_t c=0; c<cornerCount; ++c )
    {
        placeOf[ c ] = places[ target.GetMesh().indices[ c ] ];
        ++firstAt[ placeOf[ c ] + 1 ];
    }
    for ( size_t p=1; p<firstAt.size(); ++p )
        firstAt[ p ] += firstAt[ p-1 ];
    TUInt32Vector next( firstAt );
    for ( size_t c=0; c<cornerCount; ++c )
        cornersAt[ next[ placeOf[ c ] ]++ ] = (UInt32) c;

    // the directions
    TFloatVector angles( cornerCount, 0.0f );
    for ( UInt32 t=0; t<triangleCount; ++t )
        for ( UInt32 c=0; c<3; ++c )
            angles[ (size_t) t*3+c ] = CSurfaceTransferShape::TMesh::GetCornerAngle( target.GetMesh().GetTriangle( t ), c );
    m_directions.assign( cornerCount, TVector3( 0.0f, 1.0f, 0.0f ) );
    for ( size_t c=0; c<cornerCount; ++c )
    {
        const TVector3& own = target.GetFaceNormal( (UInt32) ( c / 3 ) );
        TVector3 all( 0.0f, 0.0f, 0.0f ), side( 0.0f, 0.0f, 0.0f );
        Float32 weight = 0.0f;
        for ( UInt32 i=firstAt[ placeOf[ c ] ]; i<firstAt[ placeOf[ c ] + 1 ]; ++i )
        {
            const TVector3 normal = target.GetFaceNormal( cornersAt[ i ] / 3 ) * angles[ cornersAt[ i ] ];
            all += normal;
            weight += angles[ cornersAt[ i ] ];
            if ( normal.Dot( own ) > 0.0f )
                side += normal;
        }
        TVector3 direction;
        if ( all.Dot( all ) > LeastAgreement * LeastAgreement * weight * weight && all.TryNormalize( direction, 1.0e-6f ) && direction.Dot( own ) > 0.1f )
            m_directions[ c ] = direction;
        else
        if ( side.TryNormalize( direction, 1.0e-6f ) )
            m_directions[ c ] = direction;
        else
        if ( own.Dot( own ) > 0.5f )
            m_directions[ c ] = own;
    }

    // the distances per place, smoothed along the edges
    TFloatVector lowest( places.size(), least );
    for ( size_t c=0; c<cornerCount; ++c )
        lowest[ placeOf[ c ] ] = std::max( lowest[ placeOf[ c ] ], std::min( Reserve * measured[ c / 3 ], most ) );
    TFloatVector smooth( lowest );
    for ( UInt32 step=0; step<SmoothingSteps; ++step )
    {
        TFloatVector sums( smooth ), counts( places.size(), 1.0f );
        for ( size_t c=0; c<cornerCount; ++c )
        {
            const UInt32 other = placeOf[ c - c % 3 + ( c % 3 + 1 ) % 3 ];
            sums[ placeOf[ c ] ] += smooth[ other ];
            sums[ other ] += smooth[ placeOf[ c ] ];
            counts[ placeOf[ c ] ] += 1.0f;
            counts[ other ] += 1.0f;
        }
        for ( size_t p=0; p<smooth.size(); ++p )
            smooth[ p ] = std::max( lowest[ p ], sums[ p ] / counts[ p ] );
    }
    m_distances.resize( cornerCount );
    for ( size_t c=0; c<cornerCount; ++c )
        m_distances[ c ] = smooth[ placeOf[ c ] ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferCage::Get( UInt32 triangle, Float32 u, Float32 v, TVector3& direction, Float32& distance ) const
{GUCEF_TRACE;

    const size_t first = (size_t) triangle * 3;
    const Float32 w = 1.0f - u - v;
    distance = m_distances[ first ] * w + m_distances[ first + 1 ] * u + m_distances[ first + 2 ] * v;
    const TVector3 blend = m_directions[ first ] * w + m_directions[ first + 1 ] * u + m_directions[ first + 2 ] * v;
    if ( !blend.TryNormalize( direction, 1.0e-6f ) )
        direction = m_directions[ first ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
