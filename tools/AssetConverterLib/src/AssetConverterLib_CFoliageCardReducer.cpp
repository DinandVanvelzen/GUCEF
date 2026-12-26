/*
 *  AssetConverterLib: reduces the loose cards of foliage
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

#include "meshoptimizer.h"

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#include "AssetConverterLib_CFoliageCardReducer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CFoliageCardReducer::MaxCardTriangles;
const UInt32 CFoliageCardReducer::MinCards;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

static const UInt32 Neighbours = 9;     /**< the cards that are looked at for a partner, with the card itself */

/** The part of its size that a card may lose when it is flattened */
static const Float64 FlatError = 0.05;

/** The volume that a closed part of an area of 1 has at least when it is a solid; a leaf with a back side has next to none */
static const Float64 SolidVolume = 0.005;

UInt32
FindRoot( TUInt32Vector& parents, UInt32 index )
{GUCEF_TRACE;

    while ( parents[ index ] != index )
    {
        parents[ index ] = parents[ parents[ index ] ];
        index = parents[ index ];
    }
    return index;
}

/*-------------------------------------------------------------------------*/

/** An edge between two places, the lower one first, and the triangle it is of */
class CEdge
{
    public:

    UInt32 a;
    UInt32 b;
    UInt32 part;

    CEdge( UInt32 from, UInt32 to, UInt32 ofPart ) : a( from < to ? from : to ), b( from < to ? to : from ), part( ofPart ) {}

    bool operator<( const CEdge& other ) const { return a != other.a ? a < other.a : b < other.b; }
    bool IsSame( const CEdge& other ) const { return a == other.a && b == other.b; }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CFoliageCardReducer::CPair::operator<( const CPair& other ) const
{GUCEF_TRACE;

    if ( cost != other.cost )
        return cost < other.cost;
    return first != other.first ? first < other.first : second < other.second;
}

/*-------------------------------------------------------------------------*/

CFoliageCardReducer::CFoliageCardReducer( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, const CMeshSimplifySettings& settings, bool isLeafMaterial )
    : m_cards()
    , m_otherIndices()
    , m_cardTriangles( 0 )
    , m_maxCardScale( settings.maxCardScale < 1.0f ? 1.0f : settings.maxCardScale )
    , m_isFoliage( false )
{GUCEF_TRACE;

    if ( CMeshSimplifySettings::FOLIAGE_OFF == settings.foliage || ( CMeshSimplifySettings::FOLIAGE_AUTO == settings.foliage && !isLeafMaterial ) )
        return;
    FindCards( subMesh, indices, places );
    if ( CMeshSimplifySettings::FOLIAGE_ON == settings.foliage )
        m_isFoliage = m_cards.size() > 1;
    else
        m_isFoliage = m_cards.size() >= MinCards && m_cardTriangles * 6 >= indices.size();
    if ( m_isFoliage )
    {
        FlattenCards( subMesh );
        return;
    }
    m_cards.clear();
    m_otherIndices.clear();
    m_cardTriangles = 0;
}

/*-------------------------------------------------------------------------*/

CFoliageCardReducer::~CFoliageCardReducer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool CFoliageCardReducer::IsFoliage( void ) const { return m_isFoliage; }
UInt32 CFoliageCardReducer::GetCardCount( void ) const { return (UInt32) m_cards.size(); }
UInt32 CFoliageCardReducer::GetTriangleCount( void ) const { return m_cardTriangles; }
const CFoliageCardReducer::TUInt32Vector& CFoliageCardReducer::GetOtherIndices( void ) const { return m_otherIndices; }

/*-------------------------------------------------------------------------*/

void
CFoliageCardReducer::FindCards( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places )
{GUCEF_TRACE;

    // the parts that share no place with another
    TUInt32Vector parents( places.size() );
    for ( size_t v=0; v<parents.size(); ++v )
        parents[ v ] = (UInt32) v;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        for ( UInt32 c=1; c<3; ++c )
        {
            const UInt32 a = FindRoot( parents, places[ indices[ i ] ] ), b = FindRoot( parents, places[ indices[ i+c ] ] );
            if ( a != b )
                parents[ a < b ? b : a ] = a < b ? a : b;
        }
    }
    TUInt32Vector counts( places.size(), 0 );
    for ( size_t i=0; i+2<indices.size(); i+=3 )
        ++counts[ FindRoot( parents, places[ indices[ i ] ] ) ];

    // a card has an edge that is of one triangle, or no volume: a leaf with a back side
    GUCEF::vector< CEdge > edges;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const UInt32 part = FindRoot( parents, places[ indices[ i ] ] );
        if ( counts[ part ] <= MaxCardTriangles )
            for ( UInt32 c=0; c<3; ++c )
                edges.push_back( CEdge( places[ indices[ i+c ] ], places[ indices[ i+( c+1 )%3 ] ], part ) );
    }
    std::sort( edges.begin(), edges.end() );
    TUInt32Vector cards( places.size(), GUCEF_UINT32MAX );
    for ( size_t e=0; e<edges.size(); )
    {
        size_t end = e + 1;
        while ( end < edges.size() && edges[ end ].IsSame( edges[ e ] ) )
            ++end;
        if ( 1 == end - e )
            cards[ edges[ e ].part ] = 0;
        e = end;
    }
    GUCEF::vector< Float64 > volumes( places.size(), 0.0 ), areas( places.size(), 0.0 );
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        // the part as a sum of tetrahedra with a corner at the place of its root
        const UInt32 part = FindRoot( parents, places[ indices[ i ] ] );
        Float64 corners[ 3 ][ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            for ( UInt32 a=0; a<3; ++a )
                corners[ c ][ a ] = (Float64) subMesh.positions[ indices[ i+c ] * 3 + a ] - subMesh.positions[ part * 3 + a ];
        Float64 u[ 3 ], v[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            u[ a ] = corners[ 1 ][ a ] - corners[ 0 ][ a ];
            v[ a ] = corners[ 2 ][ a ] - corners[ 0 ][ a ];
        }
        const Float64 n[ 3 ] = { u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ] };
        areas[ part ] += 0.5 * sqrt( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        volumes[ part ] += ( corners[ 0 ][ 0 ] * n[ 0 ] + corners[ 0 ][ 1 ] * n[ 1 ] + corners[ 0 ][ 2 ] * n[ 2 ] ) / 6.0;
    }
    for ( size_t part=0; part<places.size(); ++part )
        if ( counts[ part ] > 0 && counts[ part ] <= MaxCardTriangles && fabs( volumes[ part ] ) < SolidVolume * areas[ part ] * sqrt( areas[ part ] ) )
            cards[ part ] = 0;

    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const UInt32 part = FindRoot( parents, places[ indices[ i ] ] );
        if ( GUCEF_UINT32MAX == cards[ part ] )
        {
            m_otherIndices.insert( m_otherIndices.end(), indices.begin() + i, indices.begin() + i + 3 );
            continue;
        }
        // the cards are numbered in the order of their first triangle, from 1
        if ( 0 == cards[ part ] )
        {
            m_cards.push_back( CCard() );
            cards[ part ] = (UInt32) m_cards.size();
        }
        CCard& card = m_cards[ cards[ part ] - 1 ];
        card.indices.insert( card.indices.end(), indices.begin() + i, indices.begin() + i + 3 );
        ++m_cardTriangles;
    }
    for ( size_t c=0; c<m_cards.size(); ++c )
        MeasureCard( subMesh, m_cards[ c ] );
}

/*-------------------------------------------------------------------------*/

void
CFoliageCardReducer::MeasureCard( const CAssetSubMesh& subMesh, CCard& card ) const
{GUCEF_TRACE;

    card.area = 0.0;
    for ( UInt32 a=0; a<3; ++a )
        card.centre[ a ] = card.normal[ a ] = 0.0;
    for ( size_t i=0; i+2<card.indices.size(); i+=3 )
    {
        const Float32* p0 = &subMesh.positions[ card.indices[ i ] * 3 ];
        const Float32* p1 = &subMesh.positions[ card.indices[ i+1 ] * 3 ];
        const Float32* p2 = &subMesh.positions[ card.indices[ i+2 ] * 3 ];
        Float64 u[ 3 ], v[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            u[ a ] = (Float64) p1[ a ] - p0[ a ];
            v[ a ] = (Float64) p2[ a ] - p0[ a ];
        }
        const Float64 n[ 3 ] = { u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ] };
        const Float64 area = 0.5 * sqrt( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        // a card of two sides has triangles that face opposite ways: they are added up as one side
        const Float64 side = card.normal[ 0 ] * n[ 0 ] + card.normal[ 1 ] * n[ 1 ] + card.normal[ 2 ] * n[ 2 ] < 0.0 ? -1.0 : 1.0;
        for ( UInt32 a=0; a<3; ++a )
        {
            card.normal[ a ] += side * n[ a ];
            card.centre[ a ] += area * ( (Float64) p0[ a ] + p1[ a ] + p2[ a ] ) / 3.0;
        }
        card.area += area;
    }
    const Float64 length = sqrt( card.normal[ 0 ] * card.normal[ 0 ] + card.normal[ 1 ] * card.normal[ 1 ] + card.normal[ 2 ] * card.normal[ 2 ] );
    for ( UInt32 a=0; a<3; ++a )
    {
        card.normal[ a ] = length > 0.0 ? card.normal[ a ] / length : 0.0;
        card.centre[ a ] = card.area > 0.0 ? card.centre[ a ] / card.area : (Float64) subMesh.positions[ card.indices[ 0 ] * 3 + a ];
    }
}

/*-------------------------------------------------------------------------*/

void
CFoliageCardReducer::FlattenCards( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    for ( size_t c=0; c<m_cards.size(); ++c )
    {
        CCard& card = m_cards[ c ];
        card.flatIndices = card.indices;
        // the triangles of both sides add up to nothing for a leaf with a back side: it keeps two for each
        Float64 sum[ 3 ] = { 0.0, 0.0, 0.0 };
        for ( size_t i=0; i+2<card.indices.size(); i+=3 )
        {
            const Float32* p0 = &subMesh.positions[ card.indices[ i ] * 3 ];
            const Float32* p1 = &subMesh.positions[ card.indices[ i+1 ] * 3 ];
            const Float32* p2 = &subMesh.positions[ card.indices[ i+2 ] * 3 ];
            for ( UInt32 a=0; a<3; ++a )
            {
                const UInt32 b = ( a + 1 ) % 3, d = ( a + 2 ) % 3;
                sum[ a ] += 0.5 * ( ( (Float64) p1[ b ] - p0[ b ] ) * ( (Float64) p2[ d ] - p0[ d ] ) - ( (Float64) p1[ d ] - p0[ d ] ) * ( (Float64) p2[ b ] - p0[ b ] ) );
            }
        }
        const bool hasBack = sqrt( sum[ 0 ] * sum[ 0 ] + sum[ 1 ] * sum[ 1 ] + sum[ 2 ] * sum[ 2 ] ) < 0.1 * card.area;
        const size_t flatSize = hasBack ? 12 : 6;
        if ( card.indices.size() <= flatSize || card.area <= 0.0 )
            continue;
        TUInt32Vector reduced( card.indices.size() );
        const size_t count = meshopt_simplify( &reduced[ 0 ], &card.indices[ 0 ], card.indices.size(), &subMesh.positions[ 0 ], vertexCount, 3 * sizeof( Float32 ), flatSize,
                                               (float) ( FlatError * sqrt( card.area ) ), meshopt_SimplifySparse | meshopt_SimplifyErrorAbsolute, GUCEF_NULL );
        if ( count >= 3 && count < card.indices.size() )
            card.flatIndices.assign( reduced.begin(), reduced.begin() + count );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFoliageCardReducer::Reduce( UInt32 targetTriangles, Float64 maxDistance, CAssetSubMesh& target, TUInt32Vector& indices ) const
{GUCEF_TRACE;

    const size_t cardCount = m_cards.size();
    if ( 0 == cardCount )
        return 0;
    if ( targetTriangles >= m_cardTriangles && maxDistance <= 0.0 )
    {
        for ( size_t c=0; c<cardCount; ++c )
            indices.insert( indices.end(), m_cards[ c ].indices.begin(), m_cards[ c ].indices.end() );
        return (UInt32) cardCount;
    }

    // what each card that is left stands for
    GUCEF::vector< bool > isLeft( cardCount, true );
    GUCEF::vector< TPoint > centres( cardCount );
    GUCEF::vector< Float64 > areas( cardCount );
    UInt32 triangles = 0, left = (UInt32) cardCount;
    for ( size_t c=0; c<cardCount; ++c )
    {
        centres[ c ] = TPoint( m_cards[ c ].centre[ 0 ], m_cards[ c ].centre[ 1 ], m_cards[ c ].centre[ 2 ] );
        areas[ c ] = m_cards[ c ].area;
        triangles += (UInt32) ( m_cards[ c ].flatIndices.size() / 3 );
    }

    TTree tree;
    GUCEF::vector< TPoint > points;
    TUInt32Vector numbers;
    TPairVector pairs;
    while ( triangles > targetTriangles && left > 1 )
    {
        points.clear();
        numbers.clear();
        for ( size_t c=0; c<cardCount; ++c )
        {
            if ( isLeft[ c ] )
            {
                points.push_back( centres[ c ] );
                numbers.push_back( (UInt32) c );
            }
        }
        tree.Build( &points[ 0 ], (UInt32) points.size() );

        // the best partner of every card
        pairs.clear();
        for ( size_t p=0; p<points.size(); ++p )
        {
            const UInt32 card = numbers[ p ];
            UInt32 nearest[ Neighbours ];
            Float64 distances[ Neighbours ];
            const UInt32 found = tree.FindKNearest( points[ p ], Neighbours, nearest, distances );
            CPair best;
            best.cost = -1.0;
            best.first = card;
            best.second = card;
            for ( UInt32 n=0; n<found; ++n )
            {
                const UInt32 other = numbers[ nearest[ n ] ];
                if ( other == card || ( maxDistance > 0.0 && distances[ n ] > maxDistance * maxDistance ) )
                    continue;
                const Float64* a = m_cards[ card ].normal;
                const Float64* b = m_cards[ other ].normal;
                const Float64 facing = fabs( a[ 0 ] * b[ 0 ] + a[ 1 ] * b[ 1 ] + a[ 2 ] * b[ 2 ] );
                const Float64 smaller = areas[ card ] < areas[ other ] ? areas[ card ] : areas[ other ];
                const Float64 cost = smaller * ( distances[ n ] + smaller * ( 1.0 - ( facing < 1.0 ? facing : 1.0 ) ) );
                if ( best.cost < 0.0 || cost < best.cost || ( cost == best.cost && other < best.second ) )
                {
                    best.cost = cost;
                    best.second = other;
                }
            }
            if ( best.second != card )
                pairs.push_back( best );
        }
        if ( pairs.empty() )
            break;
        std::sort( pairs.begin(), pairs.end() );

        // the cheaper half of the pairs, each card once: what they cost is measured again after that
        GUCEF::vector< bool > isTaken( cardCount, false );
        const size_t half = ( pairs.size() + 1 ) / 2;
        for ( size_t p=0; p<half && triangles > targetTriangles && left > 1; ++p )
        {
            UInt32 stays = pairs[ p ].first, goes = pairs[ p ].second;
            if ( isTaken[ stays ] || isTaken[ goes ] )
                continue;
            isTaken[ stays ] = isTaken[ goes ] = true;
            if ( m_cards[ stays ].area < m_cards[ goes ].area || ( m_cards[ stays ].area == m_cards[ goes ].area && goes < stays ) )
                std::swap( stays, goes );
            const Float64 sum = areas[ stays ] + areas[ goes ];
            const Float64 part = sum > 0.0 ? areas[ goes ] / sum : 0.5;
            centres[ stays ] = TPoint( centres[ stays ].x + ( centres[ goes ].x - centres[ stays ].x ) * part,
                                       centres[ stays ].y + ( centres[ goes ].y - centres[ stays ].y ) * part,
                                       centres[ stays ].z + ( centres[ goes ].z - centres[ stays ].z ) * part );
            areas[ stays ] = sum;
            isLeft[ goes ] = false;
            --left;
            triangles -= (UInt32) ( m_cards[ goes ].flatIndices.size() / 3 );
        }
    }

    TUInt32Vector sources, moved( target.GetVertexCount(), GUCEF_UINT32MAX );
    GUCEF::vector< Float32 > places;
    GUCEF::vector< Float32 > scales;
    const UInt32 firstAdded = target.GetVertexCount();
    for ( size_t c=0; c<cardCount; ++c )
    {
        if ( !isLeft[ c ] )
            continue;
        const CCard& card = m_cards[ c ];
        if ( areas[ c ] <= card.area )
        {
            indices.insert( indices.end(), card.flatIndices.begin(), card.flatIndices.end() );
            continue;
        }
        Float64 scale = card.area > 0.0 ? sqrt( areas[ c ] / card.area ) : 1.0;
        if ( scale > m_maxCardScale )
            scale = m_maxCardScale;
        const Float64 centre[ 3 ] = { centres[ c ].x, centres[ c ].y, centres[ c ].z };
        for ( size_t i=0; i<card.flatIndices.size(); ++i )
        {
            const UInt32 vertex = card.flatIndices[ i ];
            if ( GUCEF_UINT32MAX == moved[ vertex ] )
            {
                moved[ vertex ] = firstAdded + (UInt32) sources.size();
                sources.push_back( vertex );
                scales.push_back( (Float32) scale );
                for ( UInt32 a=0; a<3; ++a )
                    places.push_back( (Float32) ( centre[ a ] + ( target.positions[ vertex * 3 + a ] - card.centre[ a ] ) * scale ) );
            }
            indices.push_back( moved[ vertex ] );
        }
    }
    if ( !sources.empty() )
    {
        CMeshPreparation::AppendVertexCopies( target, sources );
        std::copy( places.begin(), places.end(), target.positions.begin() + firstAdded * 3 );
        for ( size_t t=0; t<target.morphTargets.size(); ++t )
        {
            CAssetMorphTarget::TFloatVector& deltas = target.morphTargets[ t ].positionDeltas;
            for ( size_t v=0; v<sources.size() && !deltas.empty(); ++v )
                for ( UInt32 a=0; a<3; ++a )
                    deltas[ ( firstAdded + v ) * 3 + a ] *= scales[ v ];
        }
    }
    return left;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
