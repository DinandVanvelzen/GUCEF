/*
 *  assetpluginBLEND: The polygonizer of Blender metaballs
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

#include "assetpluginBLEND_CBlendMetaballMesher.h"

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

static const char* SourceName = "blend";

// the most cubes that are polygonized, and the range of the lattice indices (20 bits per axis)
static const UInt32 MaxCubes = 3000000;
static const Int32 LatticeRange = 1 << 19;

typedef GUCEF::vector< UInt8 > TEdgeLoop;
typedef GUCEF::vector< TEdgeLoop > TLoopVector;

/** The cut loops of the 256 ways in which the corners of a cube can lie in or out of the surface */
class CCubeTable
{
    public:

    CCubeTable( void )
    {
        // the edges: the pairs of corners that differ in one axis; the corner c is at ( c & 1, ( c >> 1 ) & 1, ( c >> 2 ) & 1 )
        UInt32 edge = 0;
        for ( UInt32 c=0; c<8; ++c )
            for ( UInt32 axis=0; axis<3; ++axis )
                if ( 0 == ( ( c >> axis ) & 1 ) )
                {
                    m_cornerA[ edge ] = (UInt8) c;
                    m_cornerB[ edge ] = (UInt8) ( c | ( 1 << axis ) );
                    m_axis[ edge ] = (UInt8) axis;
                    ++edge;
                }
        // the two faces of every edge: the face of an axis and a side holds the corners with that bit
        for ( UInt32 e=0; e<12; ++e )
        {
            UInt32 found = 0;
            for ( UInt32 f=0; f<6; ++f )
                if ( OnFace( m_cornerA[ e ], f ) && OnFace( m_cornerB[ e ], f ) && found < 2 )
                    m_faces[ e ][ found++ ] = (UInt8) f;
        }
        for ( UInt32 index=0; index<256; ++index )
            Build( index );
    }

    const TLoopVector& Get( UInt32 index ) const { return m_loops[ index ]; }
    UInt32 GetCornerA( UInt32 e ) const { return m_cornerA[ e ]; }
    UInt32 GetCornerB( UInt32 e ) const { return m_cornerB[ e ]; }
    UInt32 GetAxis( UInt32 e ) const { return m_axis[ e ]; }

    private:

    static bool OnFace( UInt32 corner, UInt32 face ) { return ( ( corner >> ( face >> 1 ) ) & 1 ) == ( face & 1 ); }

    /** The edge of the face that is the partner of 'edge' on the face, given which corners are outside; -1 when the edge is not cut */
    Int32 Partner( UInt32 index, UInt32 face, UInt32 edge ) const
    {
        // the cut edges of the face
        UInt32 cut[ 4 ];
        UInt32 count = 0;
        for ( UInt32 e=0; e<12; ++e )
            if ( OnFace( m_cornerA[ e ], face ) && OnFace( m_cornerB[ e ], face ) && ( ( index >> m_cornerA[ e ] ) & 1 ) != ( ( index >> m_cornerB[ e ] ) & 1 ) )
                cut[ count++ ] = e;
        if ( 2 == count )
            return (Int32) ( cut[ 0 ] == edge ? cut[ 1 ] : cut[ 0 ] );
        if ( 4 != count )
            return -1;
        // two diagonal corners are inside: the edges that meet at an inside corner are paired, so that the corners that are inside stay apart
        for ( UInt32 i=0; i<4; ++i )
        {
            if ( cut[ i ] == edge )
                continue;
            const UInt32 shared = ( m_cornerA[ cut[ i ] ] == m_cornerA[ edge ] || m_cornerA[ cut[ i ] ] == m_cornerB[ edge ] ) ? m_cornerA[ cut[ i ] ] :
                                  ( ( m_cornerB[ cut[ i ] ] == m_cornerA[ edge ] || m_cornerB[ cut[ i ] ] == m_cornerB[ edge ] ) ? m_cornerB[ cut[ i ] ] : 8 );
            if ( shared < 8 && 0 == ( ( index >> shared ) & 1 ) )
                return (Int32) cut[ i ];
        }
        return -1;
    }

    void Build( UInt32 index )
    {
        bool done[ 12 ] = { false, false, false, false, false, false, false, false, false, false, false, false };
        for ( UInt32 start=0; start<12; ++start )
        {
            if ( done[ start ] || ( ( index >> m_cornerA[ start ] ) & 1 ) == ( ( index >> m_cornerB[ start ] ) & 1 ) )
                continue;
            TEdgeLoop loop;
            UInt32 current = start;
            UInt32 face = m_faces[ start ][ 0 ];
            for ( UInt32 guard=0; guard<13; ++guard )
            {
                loop.push_back( (UInt8) current );
                done[ current ] = true;
                const Int32 next = Partner( index, face, current );
                if ( next < 0 )
                    break;
                face = m_faces[ next ][ 0 ] == face ? m_faces[ next ][ 1 ] : m_faces[ next ][ 0 ];
                current = (UInt32) next;
                if ( current == start )
                    break;
            }
            if ( loop.size() >= 3 )
                m_loops[ index ].push_back( loop );
        }
    }

    UInt8 m_cornerA[ 12 ];
    UInt8 m_cornerB[ 12 ];
    UInt8 m_axis[ 12 ];
    UInt8 m_faces[ 12 ][ 2 ];
    TLoopVector m_loops[ 256 ];
};

typedef GUCEF::map< UInt64, Float32 > TCornerMap;
typedef GUCEF::map< UInt64, UInt32 > TVertexMap;
typedef GUCEF::set< UInt64 > TCubeSet;

UInt64
PackCorner( Int32 i, Int32 j, Int32 k )
{
    return ( (UInt64) (UInt32) ( i + LatticeRange ) << 40 ) | ( (UInt64) (UInt32) ( j + LatticeRange ) << 20 ) | (UInt64) (UInt32) ( k + LatticeRange );
}

/** The density field of the elements and the lattice that it is sampled on */
class CField
{
    public:

    CField( const CBlendMetaballMesher::TElementVector& elements, Float32 threshold, Float32 size ) : m_elements( elements ), m_threshold( threshold ), m_size( size ) {}

    /** The threshold minus the density: positive outside of the surface */
    Float32 Value( Float32 x, Float32 y, Float32 z ) const
    {
        Float32 density = 0.0f;
        for ( size_t e=0; e<m_elements.size(); ++e )
            density += m_elements[ e ].GetDensity( x, y, z );
        return m_threshold - density;
    }

    Float32 CornerValue( Int32 i, Int32 j, Int32 k )
    {
        const UInt64 key = PackCorner( i, j, k );
        TCornerMap::const_iterator known = m_corners.find( key );
        if ( known != m_corners.end() )
            return (*known).second;
        const Float32 value = Value( CornerCoordinate( i ), CornerCoordinate( j ), CornerCoordinate( k ) );
        m_corners[ key ] = value;
        return value;
    }

    Float32 CornerCoordinate( Int32 index ) const { return ( (Float32) index - 0.5f ) * m_size; }
    Float32 GetThreshold( void ) const { return m_threshold; }
    Float32 GetSize( void ) const { return m_size; }

    /** The unit gradient of the value (it points out of the surface) */
    void Gradient( Float32 x, Float32 y, Float32 z, Float32* gradient ) const
    {
        const Float32 h = m_size * 0.01f;
        gradient[ 0 ] = Value( x + h, y, z ) - Value( x - h, y, z );
        gradient[ 1 ] = Value( x, y + h, z ) - Value( x, y - h, z );
        gradient[ 2 ] = Value( x, y, z + h ) - Value( x, y, z - h );
        const Float32 length = sqrtf( gradient[ 0 ] * gradient[ 0 ] + gradient[ 1 ] * gradient[ 1 ] + gradient[ 2 ] * gradient[ 2 ] );
        if ( length > 0.0f )
            for ( UInt32 a=0; a<3; ++a )
                gradient[ a ] /= length;
    }

    private:

    const CBlendMetaballMesher::TElementVector& m_elements;
    Float32 m_threshold;
    Float32 m_size;
    TCornerMap m_corners;
};

/** The point between two lattice corners where the value is zero */
void
CrossingPoint( CField& field, Int32 i, Int32 j, Int32 k, UInt32 axis, Float32* point )
{
    Int32 index[ 3 ] = { i, j, k };
    Float32 from[ 3 ], to[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
    {
        from[ a ] = field.CornerCoordinate( index[ a ] );
        to[ a ] = field.CornerCoordinate( index[ a ] + ( a == axis ? 1 : 0 ) );
    }
    Float32 valueFrom = field.CornerValue( i, j, k );
    Float32 valueTo = field.CornerValue( i + ( 0 == axis ? 1 : 0 ), j + ( 1 == axis ? 1 : 0 ), k + ( 2 == axis ? 1 : 0 ) );
    // linear between the corners; a threshold of 0.2 or less is bisected on the field itself
    if ( field.GetThreshold() <= 0.2f )
    {
        for ( UInt32 step=0; step<12; ++step )
        {
            Float32 middle[ 3 ];
            for ( UInt32 a=0; a<3; ++a )
                middle[ a ] = 0.5f * ( from[ a ] + to[ a ] );
            const Float32 value = field.Value( middle[ 0 ], middle[ 1 ], middle[ 2 ] );
            if ( ( value > 0.0f ) == ( valueFrom > 0.0f ) )
            {
                for ( UInt32 a=0; a<3; ++a )
                    from[ a ] = middle[ a ];
                valueFrom = value;
            }
            else
            {
                for ( UInt32 a=0; a<3; ++a )
                    to[ a ] = middle[ a ];
                valueTo = value;
            }
        }
    }
    const Float32 span = valueFrom - valueTo;
    const Float32 t = span != 0.0f ? valueFrom / span : 0.5f;
    for ( UInt32 a=0; a<3; ++a )
        point[ a ] = from[ a ] + t * ( to[ a ] - from[ a ] );
}

/** Where the surface is met from the centre of the element along +X; false when the centre is not inside of the surface */
bool
FindFirstPoint( CField& field, const CBlendMetaElement& element, Float32* point )
{
    Float32 centre[ 3 ];
    element.GetCentre( centre );
    Float32 valueIn = field.Value( centre[ 0 ], centre[ 1 ], centre[ 2 ] );
    if ( valueIn > 0.0f )
        return false;
    const Float32 step = field.GetSize() * 0.5f;
    const Float32 reach = element.GetReach() + field.GetSize();
    Float32 x = centre[ 0 ];
    for ( Float32 travelled=step; travelled<=reach * 8.0f; travelled+=step )
    {
        const Float32 next = centre[ 0 ] + travelled;
        const Float32 valueOut = field.Value( next, centre[ 1 ], centre[ 2 ] );
        if ( valueOut > 0.0f )
        {
            // bisection between the last point inside and the first outside
            Float32 inside = x, outside = next;
            for ( UInt32 i=0; i<24; ++i )
            {
                const Float32 middle = 0.5f * ( inside + outside );
                if ( field.Value( middle, centre[ 1 ], centre[ 2 ] ) > 0.0f )
                    outside = middle;
                else
                    inside = middle;
            }
            point[ 0 ] = 0.5f * ( inside + outside ); point[ 1 ] = centre[ 1 ]; point[ 2 ] = centre[ 2 ];
            return true;
        }
        x = next;
        valueIn = valueOut;
    }
    return false;
}

}

/*-------------------------------------------------------------------------*/

CBlendMetaballMesher::CBlendMetaballMesher( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBlendMetaballMesher::GetFamilyName( const CORE::CString& objectName )
{GUCEF_TRACE;

    const Int32 dot = objectName.Length() > 0 ? objectName.HasChar( '.', objectName.Length() - 1, false ) : -1;
    if ( dot > 0 && (UInt32) dot + 1 < objectName.Length() )
    {
        bool isNumber = true;
        for ( UInt32 c=(UInt32) dot+1; c<objectName.Length(); ++c )
            if ( objectName[ c ] < '0' || objectName[ c ] > '9' )
                isNumber = false;
        if ( isNumber )
            return objectName.SubstrFromRange( 0, (UInt32) dot );
    }
    return objectName;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMetaballMesher::IsBasis( const CORE::CString& objectName )
{GUCEF_TRACE;

    const CORE::CString family = GetFamilyName( objectName );
    if ( family.Length() == objectName.Length() )
        return true;
    for ( UInt32 c=family.Length()+1; c<objectName.Length(); ++c )
        if ( '0' != objectName[ c ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMetaballMesher::ReadElements( const CBlendStructView& metaBall, const MATH::TFloat32Matrix4D& toBasis, const CORE::CString& name, TElementVector& elements ) const
{GUCEF_TRACE;

    CBlendStructView::TViewVector list;
    metaBall.GetList( "elems", list );
    UInt32 added = 0;
    for ( size_t e=0; e<list.size(); ++e )
    {
        CBlendMetaElement element;
        if ( !element.Read( list[ e ], toBasis ) )
        {
            m_report.AddWarning( SourceName, name, "an element of the metaball cannot be read (it is not a MetaElem, or its type or radius is not valid): it is left out" );
            continue;
        }
        if ( element.IsHidden() )
            continue;
        elements.push_back( element );
        ++added;
    }
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMetaballMesher::BuildMesh( const CBlendStructView& basisMetaBall, const TElementVector& elements, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh ) const
{GUCEF_TRACE;

    Float32 size = (Float32) basisMetaBall.GetFloat( "rendersize", 0.0 );
    if ( !( size > 1.0e-4f ) )
    {
        size = (Float32) basisMetaBall.GetFloat( "wiresize", 0.4 );
        m_report.AddApproximation( SourceName, name, "the metaball has no usable render size: the wire size is used for the lattice" );
    }
    if ( !( size > 1.0e-4f ) )
    {
        m_report.AddSkipped( SourceName, name, "the metaball has no usable lattice size: it is exported as an empty node" );
        return false;
    }
    const Float32 threshold = (Float32) basisMetaBall.GetFloat( "thresh", 0.6 );
    if ( elements.empty() )
        return false;

    const CCubeTable table;
    CField field( elements, threshold, size );
    ASSETCONVERTER::CAssetSubMesh sub;
    sub.m_materialIndex = 0;
    TVertexMap vertexOfEdge;
    TCubeSet seen;
    GUCEF::vector< Int32 > pending;
    UInt32 cubes = 0;
    bool isCut = false;

    for ( size_t e=0; e<elements.size() && !isCut; ++e )
    {
        Float32 start[ 3 ];
        if ( elements[ e ].IsNegative() || !FindFirstPoint( field, elements[ e ], start ) )
            continue;
        const Int32 si = (Int32) floorf( start[ 0 ] / size + 0.5f ), sj = (Int32) floorf( start[ 1 ] / size + 0.5f ), sk = (Int32) floorf( start[ 2 ] / size + 0.5f );
        if ( si <= -LatticeRange + 2 || si >= LatticeRange - 2 || sj <= -LatticeRange + 2 || sj >= LatticeRange - 2 || sk <= -LatticeRange + 2 || sk >= LatticeRange - 2 )
            continue;
        if ( !seen.insert( PackCorner( si, sj, sk ) ).second )
            continue;
        pending.push_back( si ); pending.push_back( sj ); pending.push_back( sk );

        while ( !pending.empty() )
        {
            const Int32 k = pending.back(); pending.pop_back();
            const Int32 j = pending.back(); pending.pop_back();
            const Int32 i = pending.back(); pending.pop_back();
            if ( ++cubes > MaxCubes )
            {
                isCut = true;
                pending.clear();
                break;
            }

            UInt32 index = 0;
            Float32 values[ 8 ];
            for ( UInt32 c=0; c<8; ++c )
            {
                values[ c ] = field.CornerValue( i + (Int32) ( c & 1 ), j + (Int32) ( ( c >> 1 ) & 1 ), k + (Int32) ( ( c >> 2 ) & 1 ) );
                if ( values[ c ] > 0.0f )
                    index |= 1u << c;
            }
            if ( 0 == index || 255 == index )
                continue;

            // the vertices on the crossed edges and the triangles of every loop
            const TLoopVector& loops = table.Get( index );
            for ( size_t l=0; l<loops.size(); ++l )
            {
                const TEdgeLoop& loop = loops[ l ];
                GUCEF::vector< UInt32 > ids;
                for ( size_t v=0; v<loop.size(); ++v )
                {
                    const UInt32 edge = loop[ v ];
                    const UInt32 cornerA = table.GetCornerA( edge );
                    const Int32 ci = i + (Int32) ( cornerA & 1 ), cj = j + (Int32) ( ( cornerA >> 1 ) & 1 ), ck = k + (Int32) ( ( cornerA >> 2 ) & 1 );
                    const UInt64 key = PackCorner( ci, cj, ck ) * 4 + table.GetAxis( edge );
                    TVertexMap::const_iterator found = vertexOfEdge.find( key );
                    if ( found == vertexOfEdge.end() )
                    {
                        Float32 point[ 3 ];
                        CrossingPoint( field, ci, cj, ck, table.GetAxis( edge ), point );
                        const UInt32 id = sub.GetVertexCount();
                        sub.m_positions.push_back( point[ 0 ] ); sub.m_positions.push_back( point[ 1 ] ); sub.m_positions.push_back( point[ 2 ] );
                        Float32 normal[ 3 ];
                        field.Gradient( point[ 0 ], point[ 1 ], point[ 2 ], normal );
                        sub.m_normals.push_back( normal[ 0 ] ); sub.m_normals.push_back( normal[ 1 ] ); sub.m_normals.push_back( normal[ 2 ] );
                        found = vertexOfEdge.insert( TVertexMap::value_type( key, id ) ).first;
                    }
                    ids.push_back( (*found).second );
                }

                // the winding that has the normal of the polygon on the side of the gradient
                Float32 newell[ 3 ] = { 0, 0, 0 }, middle[ 3 ] = { 0, 0, 0 };
                for ( size_t v=0; v<ids.size(); ++v )
                {
                    const Float32* a = &sub.m_positions[ (size_t) ids[ v ] * 3 ];
                    const Float32* b = &sub.m_positions[ (size_t) ids[ ( v + 1 ) % ids.size() ] * 3 ];
                    newell[ 0 ] += ( a[ 1 ] - b[ 1 ] ) * ( a[ 2 ] + b[ 2 ] );
                    newell[ 1 ] += ( a[ 2 ] - b[ 2 ] ) * ( a[ 0 ] + b[ 0 ] );
                    newell[ 2 ] += ( a[ 0 ] - b[ 0 ] ) * ( a[ 1 ] + b[ 1 ] );
                    for ( UInt32 a3=0; a3<3; ++a3 )
                        middle[ a3 ] += a[ a3 ] / (Float32) ids.size();
                }
                Float32 gradient[ 3 ];
                field.Gradient( middle[ 0 ], middle[ 1 ], middle[ 2 ], gradient );
                const bool isFlipped = newell[ 0 ] * gradient[ 0 ] + newell[ 1 ] * gradient[ 1 ] + newell[ 2 ] * gradient[ 2 ] < 0.0f;
                for ( size_t v=1; v+1<ids.size(); ++v )
                {
                    sub.m_indices.push_back( ids[ 0 ] );
                    sub.m_indices.push_back( isFlipped ? ids[ v + 1 ] : ids[ v ] );
                    sub.m_indices.push_back( isFlipped ? ids[ v ] : ids[ v + 1 ] );
                }
            }

            // the neighbours over the faces that the surface crosses
            static const Int32 neighbour[ 6 ][ 3 ] = { { -1, 0, 0 }, { 1, 0, 0 }, { 0, -1, 0 }, { 0, 1, 0 }, { 0, 0, -1 }, { 0, 0, 1 } };
            for ( UInt32 f=0; f<6; ++f )
            {
                const UInt32 axis = f >> 1, side = f & 1;
                bool hasInside = false, hasOutside = false;
                for ( UInt32 c=0; c<8; ++c )
                    if ( ( ( c >> axis ) & 1 ) == side )
                    {
                        if ( values[ c ] > 0.0f ) hasOutside = true; else hasInside = true;
                    }
                if ( !hasInside || !hasOutside )
                    continue;
                const Int32 ni = i + neighbour[ f ][ 0 ], nj = j + neighbour[ f ][ 1 ], nk = k + neighbour[ f ][ 2 ];
                if ( ni <= -LatticeRange + 2 || ni >= LatticeRange - 2 || nj <= -LatticeRange + 2 || nj >= LatticeRange - 2 || nk <= -LatticeRange + 2 || nk >= LatticeRange - 2 )
                    continue;
                if ( seen.insert( PackCorner( ni, nj, nk ) ).second )
                {
                    pending.push_back( ni ); pending.push_back( nj ); pending.push_back( nk );
                }
            }
        }
    }

    if ( isCut )
        m_report.AddWarning( SourceName, name, "the surface of the metaball has more than " + CORE::UInt32ToString( MaxCubes ) + " cubes: the part that was made is exported" );
    if ( sub.m_indices.empty() )
    {
        m_report.AddWarning( SourceName, name, "the metaball has no surface: no element reaches the threshold at its centre, or the elements are all negative" );
        return false;
    }
    mesh.subMeshes.push_back( sub );
    return true;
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
