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

/** The distance that a card may move when it gets fewer triangles, as a part of its size */
static const Float64 LargestStepError = 0.15;

/** The part of its area that a card keeps at least when it gets fewer triangles */
static const Float64 LeastStepArea = 0.85;

/** The triangles of a step as a part of those of the step before it */
static const Float64 StepPart = 0.65;

/** What the whole of a texture coordinate counts next to the size of the card */
static const Float32 TextureWeight = 0.5f;

/** The volume that a closed part of an area of 1 has at least when it is a solid; a leaf with a back side has next to none */
static const Float64 SolidVolume = 0.005;

/** The same for a part that has to be a sheet: a bent one with one side has some, an open twig has more */
static const Float64 SheetVolume = 0.02;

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

/*-------------------------------------------------------------------------*/

/** A triangle of a card, from the corner with the lowest place on */
class CFacet
{
    public:

    UInt32 vertices[ 3 ];
    UInt32 places[ 3 ];
    UInt32 number;

    CFacet( const UInt32* corners, const TUInt32Vector& placeOf, UInt32 index )
        : number( index )
    {
        UInt32 first = 0;
        for ( UInt32 c=1; c<3; ++c )
            if ( placeOf[ corners[ c ] ] < placeOf[ corners[ first ] ] )
                first = c;
        for ( UInt32 c=0; c<3; ++c )
        {
            vertices[ c ] = corners[ ( first + c ) % 3 ];
            places[ c ] = placeOf[ vertices[ c ] ];
        }
    }

    int Compare( UInt32 a, UInt32 b, UInt32 c ) const
    {
        if ( places[ 0 ] != a )
            return places[ 0 ] < a ? -1 : 1;
        if ( places[ 1 ] != b )
            return places[ 1 ] < b ? -1 : 1;
        return places[ 2 ] != c ? ( places[ 2 ] < c ? -1 : 1 ) : 0;
    }

    bool operator<( const CFacet& other ) const
    {
        const int order = Compare( other.places[ 0 ], other.places[ 1 ], other.places[ 2 ] );
        return 0 != order ? order < 0 : number < other.number;
    }

    /** Whether an edge goes from a to b */
    bool HasEdge( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
            if ( places[ c ] == a && places[ ( c+1 ) % 3 ] == b )
                return true;
        return false;
    }
};
typedef GUCEF::vector< CFacet > TFacetVector;

/*-------------------------------------------------------------------------*/

bool
HasSameUv( const CAssetSubMesh& subMesh, UInt32 a, UInt32 b )
{GUCEF_TRACE;

    if ( subMesh.m_uvSets[ 0 ].empty() )
        return true;
    const CAssetSubMesh::TFloatVector& uvs = subMesh.m_uvSets[ 0 ];
    return fabsf( uvs[ a*2 ] - uvs[ b*2 ] ) <= 0.0001f && fabsf( uvs[ a*2+1 ] - uvs[ b*2+1 ] ) <= 0.0001f;
}

/*-------------------------------------------------------------------------*/

/** The first of the sorted facets that has these places, their number when none has */
size_t
FindFacet( const TFacetVector& facets, UInt32 a, UInt32 b, UInt32 c )
{GUCEF_TRACE;

    size_t low = 0, high = facets.size();
    while ( low < high )
    {
        const size_t middle = ( low + high ) / 2;
        if ( facets[ middle ].Compare( a, b, c ) < 0 )
            low = middle + 1;
        else
            high = middle;
    }
    return low < facets.size() && 0 == facets[ low ].Compare( a, b, c ) ? low : facets.size();
}

/*-------------------------------------------------------------------------*/

/** Takes the triangles out that lie on another one, face the same way and have the same part of the texture. The facets are sorted after that */
void
RemoveCopies( const CAssetSubMesh& subMesh, TFacetVector& facets )
{GUCEF_TRACE;

    std::sort( facets.begin(), facets.end() );
    size_t count = 0, group = 0;
    for ( size_t f=0; f<facets.size(); ++f )
    {
        const CFacet facet = facets[ f ];
        if ( count == group || 0 != facets[ group ].Compare( facet.places[ 0 ], facet.places[ 1 ], facet.places[ 2 ] ) )
            group = count;
        bool isCopy = false;
        for ( size_t k=group; k<count && !isCopy; ++k )
            isCopy = HasSameUv( subMesh, facets[ k ].vertices[ 0 ], facet.vertices[ 0 ] ) && HasSameUv( subMesh, facets[ k ].vertices[ 1 ], facet.vertices[ 1 ] ) &&
                     HasSameUv( subMesh, facets[ k ].vertices[ 2 ], facet.vertices[ 2 ] );
        if ( !isCopy )
            facets[ count++ ] = facet;
    }
    facets.erase( facets.begin() + count, facets.end() );
}

/*-------------------------------------------------------------------------*/

/**
 *  Splits a card with a front and a back that are the same but for the way they face.
 *  @param facets sorted
 *  @param front gets the numbers in 'facets' of the front
 *  @param back gets per triangle of the front that of the back
 *  @return false for a card that is no such thing
 */
bool
FindSides( const CAssetSubMesh& subMesh, const TFacetVector& facets, TUInt32Vector& front, TUInt32Vector& back )
{GUCEF_TRACE;

    front.clear();
    back.clear();
    TUInt32Vector twins( facets.size() );
    for ( size_t f=0; f<facets.size(); ++f )
    {
        const CFacet& facet = facets[ f ];
        const size_t twin = FindFacet( facets, facet.places[ 0 ], facet.places[ 2 ], facet.places[ 1 ] );
        if ( twin == facets.size() || twin == f || !HasSameUv( subMesh, facets[ twin ].vertices[ 0 ], facet.vertices[ 0 ] ) ||
             !HasSameUv( subMesh, facets[ twin ].vertices[ 1 ], facet.vertices[ 2 ] ) || !HasSameUv( subMesh, facets[ twin ].vertices[ 2 ], facet.vertices[ 1 ] ) )
            return false;
        // two layers of different textures have no pairs
        if ( f > 0 && 0 == facets[ f-1 ].Compare( facet.places[ 0 ], facet.places[ 1 ], facet.places[ 2 ] ) )
            return false;
        twins[ f ] = (UInt32) twin;
    }
    // the front goes on over the edges
    GUCEF::vector< bool > isKnown( facets.size(), false );
    for ( size_t seed=0; seed<facets.size(); ++seed )
    {
        if ( isKnown[ seed ] )
            continue;
        size_t next = front.size();
        front.push_back( (UInt32) seed );
        isKnown[ seed ] = isKnown[ twins[ seed ] ] = true;
        for ( ; next<front.size(); ++next )
        {
            const CFacet& facet = facets[ front[ next ] ];
            for ( UInt32 c=0; c<3; ++c )
            {
                const UInt32 a = facet.places[ c ], b = facet.places[ ( c+1 ) % 3 ];
                for ( size_t f=0; f<facets.size(); ++f )
                {
                    if ( !isKnown[ f ] && facets[ f ].HasEdge( b, a ) )
                    {
                        front.push_back( (UInt32) f );
                        isKnown[ f ] = isKnown[ twins[ f ] ] = true;
                    }
                }
            }
        }
    }
    for ( size_t f=0; f<front.size(); ++f )
        back.push_back( twins[ front[ f ] ] );
    return true;
}

/*-------------------------------------------------------------------------*/

Float64
GetSheetArea( const GUCEF::vector< Float32 >& positions, const TUInt32Vector& indices, size_t count )
{GUCEF_TRACE;

    Float64 area = 0.0;
    for ( size_t i=0; i+2<count; i+=3 )
    {
        Float64 u[ 3 ], v[ 3 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            u[ a ] = (Float64) positions[ indices[ i+1 ]*3+a ] - positions[ indices[ i ]*3+a ];
            v[ a ] = (Float64) positions[ indices[ i+2 ]*3+a ] - positions[ indices[ i ]*3+a ];
        }
        const Float64 x = u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], y = u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], z = u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ];
        area += 0.5 * sqrt( x * x + y * y + z * z );
    }
    return area;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CFoliageCardReducer::CStepChoice::operator<( const CStepChoice& other ) const
{GUCEF_TRACE;

    if ( cost != other.cost )
        return cost < other.cost;
    return card != other.card ? card < other.card : step < other.step;
}

/*-------------------------------------------------------------------------*/

CFoliageCardReducer::CFoliageCardReducer( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, const CMeshSimplifySettings& settings, EMaterial material )
    : m_cards()
    , m_choices()
    , m_otherIndices()
    , m_cardTriangles( 0 )
    , m_distinctTriangles( 0 )
    , m_isFoliage( false )
{GUCEF_TRACE;

    if ( CMeshSimplifySettings::FOLIAGE_OFF == settings.m_foliage || ( CMeshSimplifySettings::FOLIAGE_AUTO == settings.m_foliage && MATERIAL_SOLID == material ) )
        return;
    FindCards( subMesh, indices, places, CMeshSimplifySettings::FOLIAGE_AUTO == settings.m_foliage && MATERIAL_UNKNOWN == material );
    if ( CMeshSimplifySettings::FOLIAGE_ON == settings.m_foliage )
        m_isFoliage = m_cards.size() > 1;
    else
        m_isFoliage = m_cards.size() >= MinCards && m_cardTriangles * 6 >= indices.size();
    if ( m_isFoliage )
    {
        MakeSteps( subMesh, places, MATERIAL_BLENDED != material );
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
UInt32 CFoliageCardReducer::GetDistinctTriangleCount( void ) const { return m_distinctTriangles; }
UInt32 CFoliageCardReducer::GetTriangleCount( void ) const { return m_cardTriangles; }
const CFoliageCardReducer::TUInt32Vector& CFoliageCardReducer::GetOtherIndices( void ) const { return m_otherIndices; }
const CFoliageCardReducer::TUInt32Vector& CFoliageCardReducer::GetCardIndices( UInt32 card ) const { return m_cards[ card ].indices; }
const Float64* CFoliageCardReducer::GetCardCentre( UInt32 card ) const { return m_cards[ card ].centre; }
const Float64* CFoliageCardReducer::GetCardNormal( UInt32 card ) const { return m_cards[ card ].normal; }
Float64 CFoliageCardReducer::GetCardArea( UInt32 card ) const { return m_cards[ card ].area; }

/*-------------------------------------------------------------------------*/

void
CFoliageCardReducer::FindCards( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, const TUInt32Vector& places, bool onlySheets )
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
        if ( counts[ part ] <= MaxOpenTriangles && !onlySheets )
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
                corners[ c ][ a ] = (Float64) subMesh.m_positions[ indices[ i+c ] * 3 + a ] - subMesh.m_positions[ part * 3 + a ];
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
        if ( counts[ part ] > 0 && counts[ part ] <= MaxCardTriangles && fabs( volumes[ part ] ) < ( counts[ part ] > MaxOpenTriangles || onlySheets ? SheetVolume : SolidVolume ) * areas[ part ] * sqrt( areas[ part ] ) )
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
        const Float32* p0 = &subMesh.m_positions[ card.indices[ i ] * 3 ];
        const Float32* p1 = &subMesh.m_positions[ card.indices[ i+1 ] * 3 ];
        const Float32* p2 = &subMesh.m_positions[ card.indices[ i+2 ] * 3 ];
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
        card.centre[ a ] = card.area > 0.0 ? card.centre[ a ] / card.area : (Float64) subMesh.m_positions[ card.indices[ 0 ] * 3 + a ];
    }
}

/*-------------------------------------------------------------------------*/

void
CFoliageCardReducer::MakeSteps( const CAssetSubMesh& subMesh, const TUInt32Vector& places, bool hasCopies )
{GUCEF_TRACE;

    const bool hasUvs = !subMesh.m_uvSets[ 0 ].empty();
    TFacetVector facets;
    TUInt32Vector front, back, sources, backSources, sheet, reduced;
    GUCEF::vector< Float32 > positions, uvs;
    for ( size_t c=0; c<m_cards.size(); ++c )
    {
        CCard& card = m_cards[ c ];
        facets.clear();
        for ( size_t i=0; i+2<card.indices.size(); i+=3 )
            facets.push_back( CFacet( &card.indices[ i ], places, (UInt32) ( i / 3 ) ) );
        if ( hasCopies )
            RemoveCopies( subMesh, facets );
        else
            std::sort( facets.begin(), facets.end() );

        card.steps.resize( 1 );
        card.steps[ 0 ].error = 0.0;
        if ( facets.size() * 3 == card.indices.size() )
            card.steps[ 0 ].indices = card.indices;
        else
        {
            for ( size_t f=0; f<facets.size(); ++f )
                card.steps[ 0 ].indices.insert( card.steps[ 0 ].indices.end(), facets[ f ].vertices, facets[ f ].vertices + 3 );
            MeasureCard( subMesh, card );
        }
        m_distinctTriangles += (UInt32) facets.size();

        // one side is reduced and the other follows it
        const bool hasBack = FindSides( subMesh, facets, front, back );
        const size_t sheetTriangles = hasBack ? front.size() : facets.size();
        if ( sheetTriangles <= 2 || card.area <= 0.0 )
            continue;
        sources.clear();
        backSources.clear();
        sheet.clear();
        positions.clear();
        uvs.clear();
        Float32 low[ 2 ] = { 0.0f, 0.0f }, high[ 2 ] = { 0.0f, 0.0f };
        for ( size_t t=0; t<sheetTriangles; ++t )
        {
            const CFacet& facet = facets[ hasBack ? front[ t ] : t ];
            for ( UInt32 k=0; k<3; ++k )
            {
                // faces with normals of their own are one sheet: a corner is a place with its texture coordinate
                const UInt32 vertex = facet.vertices[ k ];
                size_t local = 0;
                while ( local < sources.size() && ( places[ sources[ local ] ] != facet.places[ k ] || !HasSameUv( subMesh, sources[ local ], vertex ) ) )
                    ++local;
                sheet.push_back( (UInt32) local );
                if ( local < sources.size() )
                    continue;
                sources.push_back( vertex );
                backSources.push_back( hasBack ? facets[ back[ t ] ].vertices[ ( 3-k ) % 3 ] : vertex );
                for ( UInt32 a=0; a<3; ++a )
                    positions.push_back( subMesh.m_positions[ vertex*3+a ] );
                for ( UInt32 a=0; a<2; ++a )
                {
                    const Float32 uv = hasUvs ? subMesh.m_uvSets[ 0 ][ vertex*2+a ] : 0.0f;
                    uvs.push_back( uv );
                    low[ a ] = 0 == local ? uv : std::min( low[ a ], uv );
                    high[ a ] = 0 == local ? uv : std::max( high[ a ], uv );
                }
            }
        }
        const Float32 range = std::max( high[ 0 ] - low[ 0 ], high[ 1 ] - low[ 1 ] );
        const float weight = range > 0.0f && range <= GUCEF_FLOAT32MAX ? TextureWeight / range : 0.0f;
        const float weights[ 2 ] = { weight, weight };
        const Float64 scale = meshopt_simplifyScale( &positions[ 0 ], sources.size(), 3 * sizeof( Float32 ) );
        const Float64 sheetArea = GetSheetArea( positions, sheet, sheet.size() );
        const Float64 largestError = LargestStepError * sqrt( sheetArea );
        const UInt32 sides = hasBack ? 2 : 1;

        reduced.resize( sheet.size() );
        size_t last = sheetTriangles;
        Float64 lastChange = 0.0, lastCost = 0.0;
        for ( size_t target=sheetTriangles; target>2; )
        {
            target = std::max( (size_t) 2, (size_t) ( (Float64) target * StepPart ) );
            float error = 0.0f;
            const size_t count = meshopt_simplifyWithAttributes( &reduced[ 0 ], &sheet[ 0 ], sheet.size(), &positions[ 0 ], sources.size(), 3 * sizeof( Float32 ), &uvs[ 0 ], 2 * sizeof( Float32 ),
                                                                 weights, 2, GUCEF_NULL, target * 3, GUCEF_FLOAT32MAX, 0, &error ) / 3;
            if ( 0 == count )
                break;
            if ( count >= last )
                continue;
            const Float64 distance = error * scale;
            const Float64 area = GetSheetArea( positions, reduced, count * 3 );
            if ( distance > largestError || area < LeastStepArea * sheetArea )
                break;
            CStepChoice choice;
            const Float64 change = distance * distance + fabs( sheetArea - area );
            choice.cost = std::max( lastCost, ( change - lastChange ) / (Float64) ( ( last - count ) * sides ) );
            choice.card = (UInt32) c;
            choice.step = (UInt32) card.steps.size();
            m_choices.push_back( choice );
            card.steps.push_back( CStep() );
            CStep& step = card.steps.back();
            step.error = distance;
            step.indices.reserve( count * 3 * sides );
            for ( size_t i=0; i<count*3; ++i )
                step.indices.push_back( sources[ reduced[ i ] ] );
            for ( size_t t=0; t<count && hasBack; ++t )
                for ( UInt32 k=0; k<3; ++k )
                    step.indices.push_back( backSources[ reduced[ t*3 + ( 3-k ) % 3 ] ] );
            last = count;
            lastChange = change;
            lastCost = choice.cost;
        }
    }
    std::sort( m_choices.begin(), m_choices.end() );
}

/*-------------------------------------------------------------------------*/

UInt32
CFoliageCardReducer::Reduce( UInt32 targetTriangles, Float64 maxDistance, TUInt32Vector& indices ) const
{GUCEF_TRACE;

    const bool isFull = targetTriangles >= m_cardTriangles && maxDistance <= 0.0;
    TUInt32Vector steps( m_cards.size(), 0 );
    UInt32 triangles = m_distinctTriangles;
    for ( size_t i=0; i<m_choices.size() && triangles > targetTriangles && !isFull; ++i )
    {
        const CStepChoice& choice = m_choices[ i ];
        const TStepVector& ofCard = m_cards[ choice.card ].steps;
        if ( choice.step != steps[ choice.card ] + 1 || ( maxDistance > 0.0 && ofCard[ choice.step ].error > maxDistance ) )
            continue;
        triangles -= (UInt32) ( ( ofCard[ choice.step - 1 ].indices.size() - ofCard[ choice.step ].indices.size() ) / 3 );
        steps[ choice.card ] = choice.step;
    }
    for ( size_t c=0; c<m_cards.size(); ++c )
    {
        const TUInt32Vector& cardIndices = isFull ? m_cards[ c ].indices : m_cards[ c ].steps[ steps[ c ] ].indices;
        indices.insert( indices.end(), cardIndices.begin(), cardIndices.end() );
    }
    return isFull ? m_cardTriangles : triangles;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
