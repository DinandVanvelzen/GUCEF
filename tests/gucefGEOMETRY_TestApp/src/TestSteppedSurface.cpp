/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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
#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTJOBWORKERPOOL_H
#include "gucefCORE_CTJobWorkerPool.h"
#define GUCEF_CORE_CTJOBWORKERPOOL_H
#endif /* GUCEF_CORE_CTJOBWORKERPOOL_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H
#include "gucefGEOMETRY_CSteppedSurfaceMesher.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H
#include "gucefGEOMETRY_CSteppedSurfaceQuery.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H ? */

#include "TestConvexReference.h"
#include "TestGeometryAllocationCounter.h"
#include "TestSteppedSurface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::GEOMETRY;
using namespace QueryReference;
using ConvexReference::ScaledCount;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The memory of a surface as an owner could have it, with interleaved attributes. A structure because it is a memory layout that the view reads by offsets */
struct STestCell
{
    UInt8 type;
    UInt16 height[ 4 ];
    UInt8 flags;
    UInt8 liquid;
    UInt16 liquidHeight;
    UInt8 direction;
};

enum { VoidFlag = 4 };

/*-------------------------------------------------------------------------*/

/** A surface of test cells that starts at a cell other than 0, with cells of 2 units and heights in steps of 1/64 */
class CTestSurface
{
    public:

    CTestSurface( Int32 width, Int32 depth, Int32 firstX, Int32 firstZ )
        : m_cells( (size_t) ( width * depth ) )
        , m_width( width )
        , m_depth( depth )
        , m_firstX( firstX )
        , m_firstZ( firstZ )
    {
        for ( size_t n=0; n<m_cells.size(); ++n )
        {
            memset( &m_cells[ n ], 0, sizeof( STestCell ) );
            SetFlat( (Int32) n % width, (Int32) n / width, 40.0 );
        }
    }

    STestCell& At( Int32 x, Int32 z ) { return m_cells[ (size_t) ( z * m_width + x ) ]; }
    const STestCell& At( Int32 x, Int32 z ) const { return m_cells[ (size_t) ( z * m_width + x ) ]; }

    bool HasGround( Int32 x, Int32 z ) const
    {
        return x >= 0 && z >= 0 && x < m_width && z < m_depth && 0 == ( At( x, z ).flags & VoidFlag );
    }

    void SetFlat( Int32 x, Int32 z, Float64 height )
    {
        for ( UInt32 c=0; c<4; ++c )
            At( x, z ).height[ c ] = (UInt16) ( height * 64.0 );
    }

    void SetLiquid( Int32 x, Int32 z, UInt8 type, Float64 height )
    {
        At( x, z ).liquid = type;
        At( x, z ).liquidHeight = (UInt16) ( height * 64.0 );
    }

    CSteppedSurfaceView GetView( void ) const
    {
        CSteppedSurfaceView view;
        const UInt32 cell = (UInt32) sizeof( STestCell );
        const UInt32 row = cell * (UInt32) m_width;
        view.SetGrid( m_firstX, m_firstZ, (UInt32) m_width, (UInt32) m_depth, 2.0f, 1.0f / 64.0f );
        view.SetCornerHeights( m_cells[ 0 ].height, cell, row );
        view.SetSurfaceTypes( &m_cells[ 0 ].type, cell, row );
        view.SetFlags( &m_cells[ 0 ].flags, cell, row, VoidFlag );
        view.SetLiquids( &m_cells[ 0 ].liquid, cell, row, &m_cells[ 0 ].liquidHeight, cell, row );
        view.SetLiquidDirections( &m_cells[ 0 ].direction, cell, row );
        return view;
    }

    /** True when the drawn ground has to have an edge between two neighbours: 'alongX' for a cell and the one before it in z */
    bool IsCut( Int32 x, Int32 z, bool alongX ) const
    {
        const Int32 ox = alongX ? x : x - 1;
        const Int32 oz = alongX ? z - 1 : z;
        if ( HasGround( x, z ) != HasGround( ox, oz ) )
            return true;
        if ( !HasGround( x, z ) )
            return false;
        const STestCell& cell = At( x, z );
        const STestCell& other = At( ox, oz );
        return cell.height[ 0 ] != other.height[ alongX ? 2 : 1 ] || cell.height[ alongX ? 1 : 2 ] != other.height[ 3 ];
    }

    /** True for a cut and for the border between two different liquids, or a liquid and dry ground */
    bool IsLine( Int32 x, Int32 z, bool alongX ) const
    {
        const Int32 ox = alongX ? x : x - 1;
        const Int32 oz = alongX ? z - 1 : z;
        return IsCut( x, z, alongX ) || ( HasGround( x, z ) && At( x, z ).liquid != At( ox, oz ).liquid );
    }

    Int32 GetWidth( void ) const { return m_width; }
    Int32 GetDepth( void ) const { return m_depth; }
    Int32 GetFirstX( void ) const { return m_firstX; }
    Int32 GetFirstZ( void ) const { return m_firstZ; }

    private:

    GUCEF::vector< STestCell > m_cells;
    Int32 m_width;
    Int32 m_depth;
    Int32 m_firstX;
    Int32 m_firstZ;
};

/*-------------------------------------------------------------------------*/

/** A triangle side with its direction; equal sides of two triangles have the same key and opposite signs */
class CSide
{
    public:

    CSide( const Float32* a, const Float32* b, const Float32* normalA, const Float32* normalB, Int32 sign, UInt32 chunk, bool ground )
        : m_sign( sign )
        , m_chunk( chunk )
        , m_ground( ground )
    {
        memcpy( m_a, a, sizeof( m_a ) );
        memcpy( m_b, b, sizeof( m_b ) );
        memcpy( m_normalA, normalA, sizeof( m_normalA ) );
        memcpy( m_normalB, normalB, sizeof( m_normalB ) );
    }

    const Float32* GetA( void ) const { return m_a; }
    const Float32* GetB( void ) const { return m_b; }
    const Float32* GetNormalA( void ) const { return m_normalA; }
    const Float32* GetNormalB( void ) const { return m_normalB; }
    Int32 GetSign( void ) const { return m_sign; }
    void SetSign( Int32 value ) { m_sign = value; }
    UInt32 GetChunk( void ) const { return m_chunk; }
    bool IsGround( void ) const { return m_ground; }

    private:

    Float32 m_a[ 3 ];
    Float32 m_b[ 3 ];
    Float32 m_normalA[ 3 ];
    Float32 m_normalB[ 3 ];
    Int32 m_sign;
    UInt32 m_chunk;
    bool m_ground;
};

static int
ComparePoints( const Float32* a, const Float32* b )
{GUCEF_TRACE;

    for ( UInt32 n=0; n<3; ++n )
    {
        if ( a[ n ] != b[ n ] )
            return a[ n ] < b[ n ] ? -1 : 1;
    }
    return 0;
}

static bool
SideIsLess( const CSide& first, const CSide& second )
{GUCEF_TRACE;

    const int order = ComparePoints( first.GetA(), second.GetA() );
    return 0 != order ? order < 0 : ComparePoints( first.GetB(), second.GetB() ) < 0;
}

/*-------------------------------------------------------------------------*/

/** All chunks of a test surface with the checks on them */
class CTestMeshes
{
    public:

    CTestMeshes( const CTestSurface& surface, Int32 chunkCells )
        : m_surface( surface )
        , m_before( GUCEF_NULL )
        , m_meshes( (size_t) ( ( surface.GetWidth() / chunkCells ) * ( surface.GetDepth() / chunkCells ) ) )
        , m_chunkCells( chunkCells )
        , m_error()
    {
        for ( Int32 z=-2; z<=surface.GetDepth()+2; ++z )
        {
            for ( Int32 x=-2; x<=surface.GetWidth()+2; ++x )
            {
                m_cuts.push_back( surface.IsCut( x, z, false ) ? 1 : 0 );
                m_cuts.push_back( surface.IsCut( x, z, true ) ? 1 : 0 );
                // lines that meet at an angle in this corner
                const bool alongX = surface.IsLine( x, z, true ) || surface.IsLine( x - 1, z, true );
                const bool alongZ = surface.IsLine( x, z, false ) || surface.IsLine( x, z - 1, false );
                m_turns.push_back( alongX && alongZ ? 1 : 0 );
            }
        }
    }

    bool Build( CSteppedSurfaceMesher& mesher, const CTestSurface* before = GUCEF_NULL )
    {
        m_before = before;
        const CSteppedSurfaceView view = m_surface.GetView();
        const Int32 chunksX = m_surface.GetWidth() / m_chunkCells;
        for ( size_t n=0; n<m_meshes.size(); ++n )
        {
            const Int32 x = m_surface.GetFirstX() + ( (Int32) n % chunksX ) * m_chunkCells;
            const Int32 z = m_surface.GetFirstZ() + ( (Int32) n / chunksX ) * m_chunkCells;
            const bool done = GUCEF_NULL == before ? mesher.Build( view, x, z, (UInt32) m_chunkCells, m_meshes[ n ] )
                                                   : mesher.BuildTransition( before->GetView(), view, x, z, (UInt32) m_chunkCells, m_meshes[ n ] );
            if ( !done )
                return Fail( "mesh not made" );
        }
        return true;
    }

    const CSteppedSurfaceMesh& GetMesh( size_t index ) const { return m_meshes[ index ]; }
    size_t GetMeshCount( void ) const { return m_meshes.size(); }
    const CORE::CString& GetError( void ) const { return m_error; }

    bool Fail( const char* text )
    {
        m_error = text;
        return false;
    }

    /** No triangle of ground and liquid is turned over or without area, seen from above; wall triangles look outwards */
    bool CheckFolds( void )
    {
        for ( size_t m=0; m<m_meshes.size(); ++m )
        {
            for ( UInt32 kind=0; kind<=CSteppedSurfaceMesh::LevelCount; ++kind )
            {
                const bool liquid = CSteppedSurfaceMesh::LevelCount == kind;
                const CSteppedSurfaceMeshPart& part = liquid ? m_meshes[ m ].GetLiquids() : m_meshes[ m ].GetGround( kind );
                for ( UInt32 n=0; n<part.GetHiddenFirstIndex(); n+=3 )
                {
                    const CSteppedSurfaceMeshPart::SVertex& vertex = part.GetVertex( part.GetIndex( n ) );
                    if ( liquid && 0.0f == vertex.normal[ 1 ] )
                        continue;       // a fall
                    const Float32* a = vertex.position;
                    const Float32* b = part.GetVertex( part.GetIndex( n + 1 ) ).position;
                    const Float32* c = part.GetVertex( part.GetIndex( n + 2 ) ).position;
                    const Float64 area = ( (Float64) b[ 2 ] - a[ 2 ] ) * ( (Float64) c[ 0 ] - a[ 0 ] ) - ( (Float64) b[ 0 ] - a[ 0 ] ) * ( (Float64) c[ 2 ] - a[ 2 ] );
                    if ( !( area > 1.0e-3 ) )
                        return Fail( "folded triangle" );
                    if ( !( vertex.normal[ 1 ] > 0.0f ) )
                        return Fail( "ground normal" );
                }
            }
        }
        return true;
    }

    /**
     *  Every side of a triangle of ground and walls has its opposite in another triangle, over all chunks. Allowed are the
     *  lower ends of walls beside voids, columns that are divided in different ways on both sides, and the point between
     *  two vertices where the grounds of two cells cross.
     */
    bool CheckClosed( UInt32 level, bool old )
    {
        m_sides.clear();
        for ( size_t m=0; m<m_meshes.size(); ++m )
        {
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                const CSteppedSurfaceMeshPart& part = 0 == kind ? m_meshes[ m ].GetGround( level ) : m_meshes[ m ].GetWalls( level );
                for ( UInt32 n=0; n<part.GetHiddenFirstIndex(); n+=3 )
                {
                    for ( UInt32 k=0; k<3; ++k )
                        AddSide( part, part.GetIndex( n + k ), part.GetIndex( n + ( k + 1 ) % 3 ), m, 0 == kind, old );
                }
            }
        }
        // walls beside voids end 30 below the ground, without a floor
        Float32 highest = GetHighest( m_surface );
        if ( GUCEF_NULL != m_before )
            highest = std::max( highest, GetHighest( *m_before ) );
        return CheckSides( highest - 29.0f );
    }

    /** Heights of ground vertices against the cells, and of points within the triangles when 'inside' is set */
    bool CheckHeights( bool inside, Float64& largest )
    {
        for ( size_t m=0; m<m_meshes.size(); ++m )
        {
            for ( UInt32 level=0; level<( inside ? 2u : 3u ); ++level )
            {
                const CSteppedSurfaceMeshPart& part = m_meshes[ m ].GetGround( level );
                for ( UInt32 n=0; n<part.GetHiddenFirstIndex(); n+=3 )
                {
                    const Float32* p[ 3 ];
                    for ( UInt32 k=0; k<3; ++k )
                        p[ k ] = part.GetVertex( part.GetIndex( n + k ) ).position;
                    for ( UInt32 s=0; s<( inside ? 7u : 3u ); ++s )
                    {
                        static const Float64 weights[ 7 ][ 3 ] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 }, { 0.5, 0.5, 0 }, { 0, 0.5, 0.5 }, { 0.5, 0, 0.5 }, { 1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0 } };
                        Float64 at[ 3 ];
                        for ( UInt32 axis=0; axis<3; ++axis )
                            at[ axis ] = p[ 0 ][ axis ] * weights[ s ][ 0 ] + p[ 1 ][ axis ] * weights[ s ][ 1 ] + p[ 2 ][ axis ] * weights[ s ][ 2 ];
                        const Float64 x = at[ 0 ] + 2.0 * ( m_meshes[ m ].GetFirstCellX() - m_surface.GetFirstX() );
                        const Float64 z = at[ 2 ] + 2.0 * ( m_meshes[ m ].GetFirstCellZ() - m_surface.GetFirstZ() );
                        Float64 expected;
                        if ( !TryGetCellHeight( x, z, expected ) || GetEdgeDistance( x, z ) <= 1.0e-3 )
                            continue;
                        const Float64 difference = fabs( at[ 1 ] - expected );
                        if ( difference > largest )
                            largest = difference;
                    }
                }
            }
        }
        return largest <= 0.25 || Fail( "ground too far from the cells" );
    }

    /** Drawn edges near the edges of the cells and the reverse */
    bool CheckEdges( UInt32 level )
    {
        m_drawn.clear();
        for ( size_t n=0; n<m_sides.size(); ++n )
        {
            // after CheckClosed: the sides of ground triangles that have no ground on the other side
            const CSide& side = m_sides[ n ];
            if ( !side.IsGround() )
                continue;
            Int32 sum = 0;
            for ( size_t k=n; k>0 && !SideIsLess( m_sides[ k - 1 ], side ); --k )
                sum += m_sides[ k - 1 ].IsGround() ? m_sides[ k - 1 ].GetSign() : 0;
            for ( size_t k=n; k<m_sides.size() && !SideIsLess( side, m_sides[ k ] ); ++k )
                sum += m_sides[ k ].IsGround() ? m_sides[ k ].GetSign() : 0;
            if ( 0 != sum )
                m_drawn.push_back( side );
        }
        const Float64 originX = 2.0 * m_surface.GetFirstX();
        const Float64 originZ = 2.0 * m_surface.GetFirstZ();
        for ( size_t n=0; n<m_drawn.size(); ++n )
        {
            for ( UInt32 s=0; s<=4; ++s )
            {
                const Float64 t = 0.25 * s;
                if ( GetEdgeDistance( m_drawn[ n ].GetA()[ 0 ] * ( 1.0 - t ) + m_drawn[ n ].GetB()[ 0 ] * t - originX, m_drawn[ n ].GetA()[ 2 ] * ( 1.0 - t ) + m_drawn[ n ].GetB()[ 2 ] * t - originZ ) > 1.0e-3 )
                    return Fail( "drawn edge too far from the cells" );
            }
        }
        for ( Int32 z=0; z<=m_surface.GetDepth(); ++z )
        {
            for ( Int32 x=0; x<=m_surface.GetWidth(); ++x )
            {
                for ( UInt32 alongX=0; alongX<2; ++alongX )
                {
                    if ( !m_surface.IsCut( x, z, 0 != alongX ) )
                        continue;
                    // the middle of the edge, unless both sides are nearly equally high there
                    Float64 step = 1.0;
                    const Int32 ox = 0 != alongX ? x : x - 1;
                    const Int32 oz = 0 != alongX ? z - 1 : z;
                    if ( m_surface.HasGround( x, z ) && m_surface.HasGround( ox, oz ) )
                    {
                        const STestCell& cell = m_surface.At( x, z );
                        const STestCell& other = m_surface.At( ox, oz );
                        step = ( (Float64) cell.height[ 0 ] + cell.height[ 0 != alongX ? 1 : 2 ] - other.height[ 0 != alongX ? 2 : 1 ] - other.height[ 3 ] ) / 128.0;
                    }
                    if ( fabs( step ) < 0.6 )
                        continue;
                    const Float64 px = originX + 2.0 * x + ( 0 != alongX ? 1.0 : 0.0 );
                    const Float64 pz = originZ + 2.0 * z + ( 0 != alongX ? 0.0 : 1.0 );
                    Float64 nearest = 1.0e6;
                    for ( size_t n=0; n<m_drawn.size(); ++n )
                        nearest = std::min( nearest, GetSegmentDistance( px, pz, m_drawn[ n ].GetA()[ 0 ], m_drawn[ n ].GetA()[ 2 ], m_drawn[ n ].GetB()[ 0 ], m_drawn[ n ].GetB()[ 2 ] ) );
                    if ( nearest > 0.351 )
                        return Fail( 0 == level ? "cell edge that is not drawn" : "cell edge that is not drawn at a coarse level" );
                }
            }
        }
        return true;
    }

    /** Walls do not lean over ground that is less than 3 below them, and at most 1.5 over other ground */
    bool CheckOverhang( void )
    {
        for ( size_t m=0; m<m_meshes.size(); ++m )
        {
            for ( UInt32 level=0; level<CSteppedSurfaceMesh::LevelCount; ++level )
            {
                const CSteppedSurfaceMeshPart& part = m_meshes[ m ].GetWalls( level );
                for ( UInt32 n=0; n<part.GetHiddenFirstIndex(); ++n )
                {
                    const Float32* p = part.GetVertex( part.GetIndex( n ) ).position;
                    const Float64 x = p[ 0 ] + 2.0 * ( m_meshes[ m ].GetFirstCellX() - m_surface.GetFirstX() );
                    const Float64 z = p[ 2 ] + 2.0 * ( m_meshes[ m ].GetFirstCellZ() - m_surface.GetFirstZ() );
                    Float64 ground;
                    if ( !TryGetCellHeight( x, z, ground ) || p[ 1 ] <= ground + 0.25 )
                        continue;       // nothing below, or within the ground
                    const Float64 beyond = GetEdgeDistance( x, z );
                    if ( p[ 1 ] < ground + 3.0 && beyond > 1.0e-3 )
                        return Fail( "wall leans over low ground" );
                    if ( GetNearestEdge( x, z ) > 1.5 )
                        return Fail( "wall leans too far" );
                }
            }
        }
        return true;
    }

    bool CheckAll( Float64& largest )
    {
        if ( !CheckFolds() || !CheckHeights( false, largest ) || !CheckOverhang() )
            return false;
        for ( UInt32 level=0; level<CSteppedSurfaceMesh::LevelCount; ++level )
        {
            if ( !CheckClosed( level, false ) || !CheckEdges( level ) )
                return false;
        }
        return true;
    }

    /** The bilinear height of the cell at a place relative to the first cell */
    bool TryGetCellHeight( Float64 x, Float64 z, Float64& height ) const
    {
        const Int32 i = (Int32) floor( 0.5 * x );
        const Int32 j = (Int32) floor( 0.5 * z );
        if ( !m_surface.HasGround( i, j ) )
            return false;
        const Float64 u = 0.5 * x - i;
        const Float64 v = 0.5 * z - j;
        const UInt16* h = m_surface.At( i, j ).height;
        height = ( ( h[ 0 ] * ( 1.0 - u ) + h[ 1 ] * u ) * ( 1.0 - v ) + ( h[ 2 ] * ( 1.0 - u ) + h[ 3 ] * u ) * v ) / 64.0;
        return true;
    }

    static Float64 GetSegmentDistance( Float64 x, Float64 z, Float64 ax, Float64 az, Float64 bx, Float64 bz )
    {
        const Float64 dx = bx - ax;
        const Float64 dz = bz - az;
        const Float64 squared = dx * dx + dz * dz;
        Float64 t = squared > 0.0 ? ( ( x - ax ) * dx + ( z - az ) * dz ) / squared : 0.0;
        t = t < 0.0 ? 0.0 : ( t > 1.0 ? 1.0 : t );
        return sqrt( ( ax + dx * t - x ) * ( ax + dx * t - x ) + ( az + dz * t - z ) * ( az + dz * t - z ) );
    }

    private:

    void AddSide( const CSteppedSurfaceMeshPart& part, UInt32 from, UInt32 to, size_t chunk, bool ground, bool old )
    {
        const CSteppedSurfaceMeshPart::SVertex* vertices[ 2 ] = { &part.GetVertex( from ), &part.GetVertex( to ) };
        const UInt32 indices[ 2 ] = { from, to };
        Float32 points[ 2 ][ 3 ];
        for ( UInt32 n=0; n<2; ++n )
        {
            points[ n ][ 0 ] = vertices[ n ]->position[ 0 ] + 2.0f * (Float32) m_meshes[ chunk ].GetFirstCellX();
            points[ n ][ 1 ] = old ? part.GetOldHeight( indices[ n ] ) : vertices[ n ]->position[ 1 ];
            points[ n ][ 2 ] = vertices[ n ]->position[ 2 ] + 2.0f * (Float32) m_meshes[ chunk ].GetFirstCellZ();
        }
        const int order = ComparePoints( points[ 0 ], points[ 1 ] );
        if ( 0 == order )
            return;     // a wall that has no height yet
        const UInt32 first = order < 0 ? 0 : 1;
        m_sides.push_back( CSide( points[ first ], points[ 1 - first ], vertices[ first ]->normal, vertices[ 1 - first ]->normal, order < 0 ? 1 : -1, (UInt32) chunk, ground ) );
    }

    bool CheckSides( Float32 bottom )
    {
        std::sort( m_sides.begin(), m_sides.end(), SideIsLess );
        GUCEF::vector< CSide > open;
        for ( size_t n=0; n<m_sides.size(); )
        {
            size_t end = n;
            Int32 sum = 0;
            for ( ; end<m_sides.size() && !SideIsLess( m_sides[ n ], m_sides[ end ] ); ++end )
                sum += m_sides[ end ].GetSign();
            // the ground of two chunks that meets here has equal normals
            if ( 2 == end - n && m_sides[ n ].IsGround() && m_sides[ n + 1 ].IsGround() && m_sides[ n ].GetChunk() != m_sides[ n + 1 ].GetChunk() &&
                 ( 0 != ComparePoints( m_sides[ n ].GetNormalA(), m_sides[ n + 1 ].GetNormalA() ) || 0 != ComparePoints( m_sides[ n ].GetNormalB(), m_sides[ n + 1 ].GetNormalB() ) ) )
                return Fail( "normals of two chunks differ" );
            if ( 0 != sum )
            {
                CSide side = m_sides[ n ];
                side.SetSign( sum );
                open.push_back( side );
            }
            n = end;
        }

        // upright sides at one place: together they have to cancel at every height
        GUCEF::vector< CSide > other;
        for ( size_t n=0; n<open.size(); )
        {
            if ( open[ n ].GetA()[ 0 ] != open[ n ].GetB()[ 0 ] || open[ n ].GetA()[ 2 ] != open[ n ].GetB()[ 2 ] )
            {
                other.push_back( open[ n ] );
                open[ n ] = open.back();
                open.pop_back();
            }
            else
                ++n;
        }
        for ( size_t n=0; n<open.size(); ++n )
        {
            const Float32 heights[ 2 ] = { open[ n ].GetA()[ 1 ], open[ n ].GetB()[ 1 ] };
            for ( UInt32 k=0; k<2; ++k )
            {
                // just above and just below each end
                for ( UInt32 way=0; way<2; ++way )
                {
                    const Float32 y = heights[ k ] + ( 0 == way ? -2.0e-4f : 2.0e-4f );
                    Int32 sum = 0;
                    bool nearEnd = false;
                    for ( size_t m=0; m<open.size(); ++m )
                    {
                        if ( open[ m ].GetA()[ 0 ] != open[ n ].GetA()[ 0 ] || open[ m ].GetA()[ 2 ] != open[ n ].GetA()[ 2 ] )
                            continue;
                        nearEnd = nearEnd || fabs( open[ m ].GetA()[ 1 ] - y ) < 1.0e-4 || fabs( open[ m ].GetB()[ 1 ] - y ) < 1.0e-4;
                        if ( y > open[ m ].GetA()[ 1 ] && y < open[ m ].GetB()[ 1 ] )
                            sum += open[ m ].GetSign();
                    }
                    if ( 0 != sum && !nearEnd && y > bottom )
                        return Fail( "hole beside an upright side" );
                }
            }
        }

        GUCEF::vector< bool > used( other.size(), false );

        // a side that two others cover by way of a point on it
        for ( size_t n=0; n<other.size(); ++n )
        {
            for ( size_t k=0; k<other.size() && !used[ n ]; ++k )
            {
                if ( 0 != ComparePoints( other[ k ].GetA(), other[ n ].GetA() ) && 0 != ComparePoints( other[ k ].GetB(), other[ n ].GetA() ) )
                    continue;
                for ( size_t m=0; m<other.size() && !used[ n ]; ++m )
                {
                    if ( k == n || m == n || k == m || used[ k ] || used[ m ] )
                        continue;
                    // n runs from a to b, k from a to the point, m from the point to b, both the other way around
                    const Float32* point = 0 == ComparePoints( other[ k ].GetA(), other[ n ].GetA() ) ? other[ k ].GetB() : other[ k ].GetA();
                    const bool joins = ( 0 == ComparePoints( other[ m ].GetA(), point ) && 0 == ComparePoints( other[ m ].GetB(), other[ n ].GetB() ) ) ||
                                       ( 0 == ComparePoints( other[ m ].GetB(), point ) && 0 == ComparePoints( other[ m ].GetA(), other[ n ].GetB() ) );
                    if ( !joins )
                        continue;
                    const Int32 signK = 0 == ComparePoints( other[ k ].GetA(), other[ n ].GetA() ) ? other[ k ].GetSign() : -other[ k ].GetSign();
                    const Int32 signM = 0 == ComparePoints( other[ m ].GetA(), point ) ? other[ m ].GetSign() : -other[ m ].GetSign();
                    if ( signK != -other[ n ].GetSign() || signM != -other[ n ].GetSign() || !IsBetween( point, other[ n ].GetA(), other[ n ].GetB() ) )
                        continue;
                    used[ n ] = used[ k ] = used[ m ] = true;
                }
            }
        }
        for ( size_t n=0; n<used.size(); ++n )
        {
            if ( !used[ n ] && ( other[ n ].IsGround() || other[ n ].GetA()[ 1 ] > bottom || other[ n ].GetB()[ 1 ] > bottom ) )
                return Fail( "open side" );
        }
        return true;
    }

    static bool IsBetween( const Float32* p, const Float32* a, const Float32* b )
    {
        Float64 along = 0.0;
        Float64 squared = 0.0;
        for ( UInt32 n=0; n<3; ++n )
        {
            along += ( (Float64) p[ n ] - a[ n ] ) * ( (Float64) b[ n ] - a[ n ] );
            squared += ( (Float64) b[ n ] - a[ n ] ) * ( (Float64) b[ n ] - a[ n ] );
        }
        const Float64 t = along / squared;
        Float64 distance = 0.0;
        for ( UInt32 n=0; n<3; ++n )
        {
            const Float64 d = a[ n ] + t * ( (Float64) b[ n ] - a[ n ] ) - p[ n ];
            distance += d * d;
        }
        return t > -1.0e-3 && t < 1.001 && distance < 1.0e-6;
    }

    static Float32 GetHighest( const CTestSurface& surface )
    {
        UInt16 highest = 0;
        for ( Int32 z=0; z<surface.GetDepth(); ++z )
            for ( Int32 x=0; x<surface.GetWidth(); ++x )
                for ( UInt32 c=0; c<4; ++c )
                    highest = std::max( highest, surface.At( x, z ).height[ c ] );
        return (Float32) highest / 64.0f;
    }

    /** The corner in the cached lines, which reach two cells further than the surface; further out there are none */
    size_t GetCorner( Int32 x, Int32 z ) const
    {
        const Int32 width = m_surface.GetWidth() + 5;
        const bool known = x >= -2 && z >= -2 && x <= m_surface.GetWidth() + 2 && z <= m_surface.GetDepth() + 2;
        return known ? (size_t) ( ( z + 2 ) * width + x + 2 ) : 0;
    }

    Float64 GetNearestEdge( Float64 x, Float64 z ) const
    {
        return VisitEdges( x, z, false );
    }

    /**
     *  How far a point is outside of the strip along the cut edges of the cells, negative within it. The strip reaches 0.35
     *  to both sides, 0.5 in the half of an edge that ends in a turn, and 0.71 around the turn.
     */
    Float64 GetEdgeDistance( Float64 x, Float64 z ) const
    {
        return VisitEdges( x, z, true );
    }

    /** The distance to the nearest cut edge of the cells, less the limit there when 'useLimit' is set */
    Float64 VisitEdges( Float64 x, Float64 z, bool useLimit ) const
    {
        const Int32 i = (Int32) floor( 0.5 * x );
        const Int32 j = (Int32) floor( 0.5 * z );
        Float64 nearest = 1.0e6;
        for ( Int32 cz=j-1; cz<=j+2; ++cz )
        {
            for ( Int32 cx=i-1; cx<=i+2; ++cx )
            {
                for ( UInt32 alongX=0; alongX<2; ++alongX )
                {
                    if ( 0 == m_cuts[ 2 * GetCorner( cx, cz ) + alongX ] )
                        continue;
                    for ( Int32 half=0; half<2; ++half )
                    {
                        const Int32 cornerX = cx + ( 0 != alongX ? half : 0 );
                        const Int32 cornerZ = cz + ( 0 != alongX ? 0 : half );
                        const bool turn = useLimit && 0 != m_turns[ GetCorner( cornerX, cornerZ ) ];
                        const Float64 distance = GetSegmentDistance( x, z, 2.0 * cornerX, 2.0 * cornerZ, 2.0 * cx + ( 0 != alongX ? 1.0 : 0.0 ), 2.0 * cz + ( 0 != alongX ? 0.0 : 1.0 ) );
                        nearest = std::min( nearest, distance - ( useLimit ? ( turn ? 0.5 : 0.35 ) : 0.0 ) );
                        if ( turn )
                            nearest = std::min( nearest, sqrt( ( x - 2.0 * cornerX ) * ( x - 2.0 * cornerX ) + ( z - 2.0 * cornerZ ) * ( z - 2.0 * cornerZ ) ) - 0.71 );
                    }
                }
            }
        }
        return nearest;
    }

    const CTestSurface& m_surface;
    const CTestSurface* m_before;
    GUCEF::vector< CSteppedSurfaceMesh > m_meshes;
    GUCEF::vector< CSide > m_sides;
    GUCEF::vector< CSide > m_drawn;
    GUCEF::vector< UInt8 > m_cuts;      /**< per corner: the edge from it along z, the edge along x */
    GUCEF::vector< UInt8 > m_turns;
    Int32 m_chunkCells;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------*/

enum ESurfaceStyle
{
    STYLE_PLATEAUS = 0 ,    /**< flat cells at a few heights, ramps, voids and liquids */
    STYLE_CORNERS      ,    /**< every corner of every cell at random, many of them equal */
    STYLE_HILLS        ,    /**< gentle connected ground with a few plateaus */
    STYLE_COUNT
};

static void
FillAtRandom( CRandom& random, CTestSurface& surface, ESurfaceStyle style )
{GUCEF_TRACE;

    const Int32 width = surface.GetWidth();
    const Int32 depth = surface.GetDepth();
    const Float64 stepHeight = random.Uniform( 0.3, 9.0 );
    const Float64 waveX = random.Uniform( 0.1, 0.35 );
    const Float64 waveZ = random.Uniform( 0.1, 0.35 );
    for ( Int32 z=0; z<depth; ++z )
    {
        for ( Int32 x=0; x<width; ++x )
        {
            STestCell& cell = surface.At( x, z );
            cell.type = (UInt8) random.Index( 5 );
            if ( STYLE_CORNERS == style )
            {
                for ( UInt32 c=0; c<4; ++c )
                    cell.height[ c ] = (UInt16) ( 64 * 40 + 32 * random.Index( 5 ) );
                // some pairs of neighbours are made continuous
                if ( x > 0 && random.Chance( 0.5 ) )
                {
                    cell.height[ 0 ] = surface.At( x - 1, z ).height[ 1 ];
                    cell.height[ 2 ] = surface.At( x - 1, z ).height[ 3 ];
                }
                if ( z > 0 && random.Chance( 0.5 ) )
                {
                    cell.height[ 0 ] = surface.At( x, z - 1 ).height[ 2 ];
                    cell.height[ 1 ] = surface.At( x, z - 1 ).height[ 3 ];
                }
            }
            else
            {
                Int32 level = STYLE_HILLS == style ? 0 : random.Index( 4 );
                if ( random.Chance( 0.6 ) && x > 0 && STYLE_HILLS != style )
                    level = (Int32) floor( ( surface.At( x - 1, z ).height[ 0 ] / 64.0 - 40.0 ) / stepHeight + 0.5 );
                if ( STYLE_HILLS == style && ( ( x / 3 + z / 4 ) % 5 ) == 2 )
                    level = 1;
                for ( UInt32 c=0; c<4; ++c )
                {
                    Float64 height = 40.0 + level * stepHeight;
                    if ( STYLE_HILLS == style )
                        height += 1.2 * sin( waveX * ( x + (Int32) ( c & 1 ) ) * 2.0 ) + 1.2 * cos( waveZ * ( z + (Int32) ( c >> 1 ) ) * 2.0 );
                    cell.height[ c ] = (UInt16) floor( height * 64.0 );
                }
                if ( STYLE_PLATEAUS == style && random.Chance( 0.1 ) )
                {
                    // a ramp along x
                    cell.height[ 1 ] = (UInt16) ( cell.height[ 1 ] + (Int32) ( 64.0 * stepHeight ) );
                    cell.height[ 3 ] = cell.height[ 1 ];
                }
            }
            if ( random.Chance( STYLE_HILLS == style ? 0.02 : 0.08 ) )
                cell.flags = VoidFlag;
            else if ( random.Chance( 0.1 ) )
            {
                surface.SetLiquid( x, z, (UInt8) ( 1 + random.Index( 2 ) ), cell.height[ 0 ] / 64.0 + 0.5 );
                cell.direction = (UInt8) random.Index( 256 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

static bool
Report( CTestMeshes& meshes, bool result, const char* name, UInt64 seed )
{GUCEF_TRACE;

    if ( !result )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: " << name << " " << seed << ": " << meshes.GetError() );
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
RandomSurfaces( UInt32 count )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    Float64 largest = 0.0;
    for ( UInt32 n=0; n<count; ++n )
    {
        CRandom random( 77000 + n );
        CTestSurface surface( 8, 8, random.Index( 200 ) - 100, random.Index( 200 ) - 100 );
        FillAtRandom( random, surface, (ESurfaceStyle) ( n % STYLE_COUNT ) );
        CSteppedSurfaceSettings settings;
        settings.SetSeed( n );
        if ( 0 != ( n & 1 ) )
        {
            // everything at its limit
            settings.SetSmoothingLimit( 1.0f );
            settings.SetReliefHeight( 1.0f );
            settings.SetReliefWavelength( 3.0f );
            settings.SetEdgeNoise( 1.0f );
            settings.SetEdgeNoiseWavelength( 2.0f );
            settings.SetLipDrop( 1.0f );
            settings.SetScreeHeight( 1.0f );
            settings.SetWallInward( 1.0f );
            settings.SetWallOutward( 1.0f );
            settings.SetWallClearHeight( 0.0f );
        }
        mesher.SetSettings( settings );
        CTestMeshes meshes( surface, 4 );
        if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckAll( largest ), "random surface", n ) )
            return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: largest height difference of a vertex " << largest );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The default settings on ground that can be walked on: points within the triangles are close to the cells as well */
static bool
WalkableSurfaces( UInt32 count )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    Float64 largest = 0.0;
    for ( UInt32 n=0; n<count; ++n )
    {
        CRandom random( 88000 + n );
        CTestSurface surface( 8, 8, 0, 0 );
        FillAtRandom( random, surface, STYLE_HILLS );
        CSteppedSurfaceSettings settings;
        settings.SetSeed( n );
        mesher.SetSettings( settings );
        CTestMeshes meshes( surface, 8 );
        if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckHeights( true, largest ), "walkable surface", n ) )
            return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: largest height difference on walkable ground " << largest );
    return true;
}

/*-------------------------------------------------------------------------*/

/** All ways to fill 3 x 3 cells with two heights and a void, surrounded by flat ground */
static bool
CellPatterns( UInt32 step )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    Float64 largest = 0.0;
    for ( UInt32 pattern=0; pattern<19683; pattern+=step )
    {
        CTestSurface surface( 6, 6, 0, 0 );
        UInt32 rest = pattern;
        for ( Int32 n=0; n<9; ++n, rest/=3 )
        {
            const Int32 x = 1 + n % 3;
            const Int32 z = 1 + n / 3;
            if ( 2 == rest % 3 )
                surface.At( x, z ).flags = VoidFlag;
            else
                surface.SetFlat( x, z, 0 == rest % 3 ? 40.0 : 45.0 );
        }
        CTestMeshes meshes( surface, 3 );
        if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckAll( largest ), "cell pattern", pattern ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** All ways to give the corners of 2 x 2 cells one of two heights, which has every kind of wall that ends at zero height */
static bool
CornerPatterns( UInt32 step )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    Float64 largest = 0.0;
    for ( UInt32 pattern=0; pattern<65536; pattern+=step )
    {
        CTestSurface surface( 4, 4, 0, 0 );
        for ( UInt32 n=0; n<16; ++n )
            surface.At( 1 + (Int32) ( ( n / 4 ) & 1 ), 1 + (Int32) ( n / 8 ) ).height[ n & 3 ] = (UInt16) ( 64 * ( 0 != ( pattern & ( 1u << n ) ) ? 42 : 40 ) );
        CTestMeshes meshes( surface, 2 );
        if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckAll( largest ), "corner pattern", pattern ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Beside a ramp the wall closes to a triangle: no wall vertex stands where the ramp has arrived */
static bool
RampWall( void )
{GUCEF_TRACE;

    CTestSurface surface( 6, 6, 0, 0 );
    for ( Int32 z=0; z<6; ++z )
        for ( Int32 x=3; x<6; ++x )
            surface.SetFlat( x, z, 44.0 );
    STestCell& ramp = surface.At( 2, 3 );
    ramp.height[ 1 ] = ramp.height[ 3 ] = 44 * 64;
    CSteppedSurfaceMesher mesher;
    CTestMeshes meshes( surface, 6 );
    Float64 largest = 0.0;
    if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckAll( largest ), "ramp", 0 ) )
        return false;
    const CSteppedSurfaceCellRange& range = meshes.GetMesh( 0 ).GetCellRange( 2, 3 );
    const CSteppedSurfaceMeshPart& walls = meshes.GetMesh( 0 ).GetWalls( 0 );
    if ( 0 == range.GetWallIndexCount() )
        return false;
    for ( UInt32 n=0; n<range.GetWallIndexCount(); ++n )
    {
        const Float32* p = walls.GetVertex( walls.GetIndex( range.GetWallFirstIndex() + n ) ).position;
        const Float64 rampHeight = 40.0 + 2.0 * ( p[ 0 ] - 4.0 );
        if ( p[ 1 ] > rampHeight + 0.5 || p[ 1 ] < 39.7 )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
PartsAreEqual( const CSteppedSurfaceMeshPart& a, const CSteppedSurfaceMeshPart& b )
{GUCEF_TRACE;

    return a.GetVertexCount() == b.GetVertexCount() && a.GetIndexCount() == b.GetIndexCount() && a.GetHiddenFirstIndex() == b.GetHiddenFirstIndex() &&
           ( 0 == a.GetVertexCount() || 0 == memcmp( a.GetVertices(), b.GetVertices(), a.GetVertexCount() * sizeof( CSteppedSurfaceMeshPart::SVertex ) ) ) &&
           ( 0 == a.GetIndexCount() || 0 == memcmp( a.GetIndices(), b.GetIndices(), a.GetIndexCount() * sizeof( UInt32 ) ) );
}

static bool
MeshesAreEqual( const CSteppedSurfaceMesh& a, const CSteppedSurfaceMesh& b )
{GUCEF_TRACE;

    for ( UInt32 level=0; level<CSteppedSurfaceMesh::LevelCount; ++level )
    {
        if ( !PartsAreEqual( a.GetGround( level ), b.GetGround( level ) ) || !PartsAreEqual( a.GetWalls( level ), b.GetWalls( level ) ) )
            return false;
    }
    return PartsAreEqual( a.GetLiquids(), b.GetLiquids() ) && PartsAreEqual( a.GetDeckMesh(), b.GetDeckMesh() );
}

/*-------------------------------------------------------------------------*/

/** A copy of the chunk with its border and the far heights gives the same mesh as the whole surface */
static bool
BorderedCopy( void )
{GUCEF_TRACE;

    CRandom random( 4711 );
    CTestSurface surface( 24, 24, -8, 16 );
    FillAtRandom( random, surface, STYLE_PLATEAUS );
    GUCEF::vector< UInt16 > farHeights;
    for ( Int32 z=0; z<24; ++z )
        for ( Int32 x=0; x<24; ++x )
            farHeights.push_back( surface.At( x, z ).height[ 0 ] );
    const Int32 border = CSteppedSurfaceShape::BorderCells;
    CTestSurface copy( 8 + 2 * border, 8 + 2 * border, -border, 24 - border );
    for ( Int32 z=0; z<copy.GetDepth(); ++z )
        for ( Int32 x=0; x<copy.GetWidth(); ++x )
            copy.At( x, z ) = surface.At( x + 8 - border, z + 8 - border );
    CSteppedSurfaceView whole = surface.GetView();
    CSteppedSurfaceView part = copy.GetView();
    whole.SetFarHeights( &farHeights[ 0 ], 2, 48, -8, 16, 24, 24 );
    part.SetFarHeights( &farHeights[ 0 ], 2, 48, -8, 16, 24, 24 );
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh fromWhole;
    CSteppedSurfaceMesh fromPart;
    return mesher.Build( whole, 0, 24, 8, fromWhole ) && mesher.Build( part, 0, 24, 8, fromPart ) && fromWhole.GetGround( 0 ).GetVertexCount() > 1000 && MeshesAreEqual( fromWhole, fromPart );
}

/*-------------------------------------------------------------------------*/

static void
ChangeAtRandom( CRandom& random, CTestSurface& surface )
{GUCEF_TRACE;

    // a rectangle sinks, another rises, a third loses its ground
    for ( UInt32 n=0; n<3; ++n )
    {
        const Int32 firstX = random.Index( surface.GetWidth() - 2 );
        const Int32 firstZ = random.Index( surface.GetDepth() - 2 );
        const Float64 height = random.Uniform( 36.0, 50.0 );
        for ( Int32 z=firstZ; z<firstZ+2; ++z )
        {
            for ( Int32 x=firstX; x<firstX+2; ++x )
            {
                if ( n < 2 )
                {
                    surface.SetFlat( x, z, height );
                    surface.At( x, z ).flags = 0;
                }
                else
                    surface.At( x, z ).flags = VoidFlag;
            }
        }
    }
}

static bool
Transitions( UInt32 count )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    for ( UInt32 n=0; n<count; ++n )
    {
        CRandom random( 99000 + n );
        CTestSurface before( 8, 8, 0, 0 );
        FillAtRandom( random, before, (ESurfaceStyle) ( n % STYLE_COUNT ) );
        CTestSurface after( before );
        CTestMeshes same( after, 4 );
        if ( !same.Build( mesher, &before ) )
            return false;
        for ( size_t m=0; m<same.GetMeshCount(); ++m )
        {
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                const CSteppedSurfaceMeshPart& part = 0 == kind ? same.GetMesh( m ).GetGround( 0 ) : same.GetMesh( m ).GetWalls( 0 );
                for ( UInt32 v=0; v<part.GetVertexCount(); ++v )
                {
                    if ( part.GetOldHeights()[ v ] != part.GetVertex( v ).position[ 1 ] )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: transition " << n << " moves a vertex without a change" );
                        return false;
                    }
                }
            }
        }

        ChangeAtRandom( random, after );
        CTestMeshes meshes( after, 4 );
        bool result = meshes.Build( mesher, &before ) && meshes.CheckFolds();
        for ( UInt32 level=0; level<CSteppedSurfaceMesh::LevelCount && result; ++level )
            result = meshes.CheckClosed( level, false ) && meshes.CheckClosed( level, true );
        if ( !Report( meshes, result, "transition", n ) )
            return false;
    }

    // a plain case with known numbers: a block of 2 x 2 cells sinks by 5
    CTestSurface before( 8, 8, 0, 0 );
    CTestSurface after( 8, 8, 0, 0 );
    for ( Int32 z=3; z<5; ++z )
        for ( Int32 x=3; x<5; ++x )
            after.SetFlat( x, z, 35.0 );
    CSteppedSurfaceMesh mesh;
    if ( !mesher.BuildTransition( before.GetView(), after.GetView(), 0, 0, 8, mesh ) )
        return false;
    const CSteppedSurfaceMeshPart& ground = mesh.GetGround( 0 );
    bool sunk = false;
    for ( UInt32 v=0; v<ground.GetVertexCount(); ++v )
    {
        const Float32 difference = ground.GetOldHeights()[ v ] - ground.GetVertex( v ).position[ 1 ];
        if ( fabs( difference ) > 1.0e-4 && fabs( difference - 5.0 ) > 1.0e-3 )
            return false;
        sunk = sunk || difference > 1.0f;
    }
    return sunk;
}

/*-------------------------------------------------------------------------*/

static bool
Liquids( void )
{GUCEF_TRACE;

    // a stream along x that drops by 4 in the middle, and a pool of another liquid beside it
    CTestSurface surface( 8, 8, 0, 0 );
    for ( Int32 x=0; x<8; ++x )
    {
        const Float64 bed = x < 4 ? 38.0 : 34.0;
        surface.SetFlat( x, 3, bed );
        surface.SetLiquid( x, 3, 1, bed + 1.0 + 0.1 * ( x % 4 ) );
        surface.At( x, 3 ).direction = 64;
    }
    surface.SetFlat( 2, 6, 38.0 );
    surface.SetLiquid( 2, 6, 7, 39.0 );
    CSteppedSurfaceMesher mesher;
    CTestMeshes meshes( surface, 8 );
    Float64 largest = 0.0;
    if ( !Report( meshes, meshes.Build( mesher ) && meshes.CheckAll( largest ), "liquid", 0 ) )
        return false;
    const CSteppedSurfaceMesh& mesh = meshes.GetMesh( 0 );
    const GUCEF::vector< CSteppedSurfaceLiquidRange >& ranges = mesh.GetLiquidRanges();
    if ( 2 != ranges.size() || 1 != ranges[ 0 ].GetLiquidType() || 7 != ranges[ 1 ].GetLiquidType() || 24 != ranges[ 1 ].GetIndexCount() ||
         ranges[ 1 ].GetFirstIndex() != ranges[ 0 ].GetIndexCount() || ranges[ 1 ].GetFirstIndex() + ranges[ 1 ].GetIndexCount() != mesh.GetLiquids().GetIndexCount() )
        return false;
    // 8 cells of 8 triangles and one fall of 4
    if ( ( 8 * 8 + 4 ) * 3 != ranges[ 0 ].GetIndexCount() )
        return false;
    Float64 fallLow = 1.0e6;
    Float64 fallHigh = -1.0e6;
    for ( UInt32 n=0; n<ranges[ 0 ].GetIndexCount(); ++n )
    {
        const CSteppedSurfaceMeshPart::SVertex& vertex = mesh.GetLiquids().GetVertex( mesh.GetLiquids().GetIndex( n ) );
        if ( 64 != vertex.values[ 3 ] )
            return false;
        if ( vertex.normal[ 0 ] > 0.5f )
        {
            fallLow = std::min( fallLow, (Float64) vertex.position[ 1 ] );
            fallHigh = std::max( fallHigh, (Float64) vertex.position[ 1 ] );
        }
        else if ( vertex.values[ 2 ] < 20 || vertex.values[ 2 ] > 60 )
            return false;       // about 1 to 1.4 deep, in steps of 1/32
    }
    return fabs( fallHigh - 39.3 ) < 0.05 && fabs( fallLow - 35.0 ) < 0.05;
}

/*-------------------------------------------------------------------------*/

static bool
Decks( void )
{GUCEF_TRACE;

    // a gap of three cells with a deck across, whose ends meet the ground
    CTestSurface surface( 8, 8, 0, 0 );
    for ( Int32 z=0; z<8; ++z )
        for ( Int32 x=3; x<6; ++x )
            surface.SetFlat( x, z, 32.0 );
    CSteppedSurfaceView::SDeckCell decks[ 3 ];
    for ( Int32 n=0; n<3; ++n )
    {
        decks[ n ].cellX = 3 + n;
        decks[ n ].cellZ = 4;
        for ( UInt32 c=0; c<4; ++c )
            decks[ n ].cornerHeights[ c ] = 40 * 64;
    }
    CSteppedSurfaceView view = surface.GetView();
    view.SetDecks( decks, 3 );
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh mesh;
    if ( !mesher.Build( view, 0, 0, 8, mesh ) || 3 != mesh.GetDecks().size() )
        return false;
    // per cell a slab with top, bottom and two sides, and two beams of six faces
    if ( 3 * ( 4 + 12 ) * 6 != mesh.GetDeckMesh().GetIndexCount() )
        return false;
    CSteppedSurfaceQuery query;
    Float32 height = 0.0f;
    if ( !query.SetChunks( 0, 0, 1, 1, 8, 2.0f ) || !query.SetChunk( 0, 0, &mesh ) )
        return false;
    if ( !query.TryGetDeckHeight( 8.3f, 9.1f, height ) || 40.0f != height || query.TryGetDeckHeight( 8.3f, 7.9f, height ) )
        return false;
    if ( !query.TryGetGroundHeight( 8.3f, 9.1f, height ) || fabs( height - 32.0 ) > 0.25 )
        return false;
    SRayCastResult< Float32 > result;
    CSteppedSurfaceHit hit;
    const CTRay3D< Float32 > down( MATH::CTPoint3D< Float32 >( 8.3f, 60.0f, 9.1f ), MATH::CTDirectionVector3D< Float32 >( MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f ) ) );
    return query.RayCast( down, 100.0f, result, &hit ) && CSteppedSurfaceQuery::SURFACEKIND_DECK == hit.GetSurfaceKind() && 4 == hit.GetCellX() && 4 == hit.GetCellZ() && fabs( result.distance - 20.0 ) < 1.0e-3;
}

/*-------------------------------------------------------------------------*/

/** Queries over several chunks against all triangles of all chunks */
static bool
Queries( UInt32 surfaces, UInt32 rays )
{GUCEF_TRACE;

    CSteppedSurfaceMesher mesher;
    for ( UInt32 s=0; s<surfaces; ++s )
    {
        CRandom random( 66000 + s );
        CTestSurface surface( 20, 20, 5, -7 );
        FillAtRandom( random, surface, (ESurfaceStyle) ( s % STYLE_COUNT ) );
        CTestMeshes meshes( surface, 10 );
        if ( !meshes.Build( mesher ) )
            return false;
        CSteppedSurfaceQuery query;
        if ( !query.SetChunks( 5, -7, 2, 2, 10, 2.0f ) || query.SetChunk( 0, 1, &meshes.GetMesh( 0 ) ) || query.SetChunk( 2, 0, &meshes.GetMesh( 0 ) ) )
            return false;
        for ( UInt32 m=0; m<4; ++m )
            query.SetChunk( m & 1, m >> 1, &meshes.GetMesh( m ) );
        for ( UInt32 n=0; n<rays; ++n )
        {
            const Float64 x = 10.0 + random.Uniform( -2.0, 42.0 );
            const Float64 z = -14.0 + random.Uniform( -2.0, 42.0 );
            const bool upright = 0 == n % 2;
            MATH::CTVector3D< Float32 > direction( 0.0f, -1.0f, 0.0f );
            if ( !upright )
                direction = MATH::CTVector3D< Float32 >( (Float32) random.Uniform( -1.0, 1.0 ), (Float32) random.Uniform( -1.0, 0.2 ), (Float32) random.Uniform( -1.0, 1.0 ) );
            MATH::CTDirectionVector3D< Float32 > unit;
            if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( direction, unit ) )
                continue;
            const CTRay3D< Float32 > ray( MATH::CTPoint3D< Float32 >( (Float32) x, upright ? 100.0f : (Float32) random.Uniform( 42.0, 80.0 ), (Float32) z ), unit );
            bool expectedFound = false;
            SRayCastResult< Float32 > expected;
            for ( UInt32 m=0; m<4; ++m )
            {
                const CSteppedSurfaceMesh& mesh = meshes.GetMesh( m );
                const Float32 offsetX = 2.0f * (Float32) mesh.GetFirstCellX();
                const Float32 offsetZ = 2.0f * (Float32) mesh.GetFirstCellZ();
                const CTRay3D< Float32 > local( MATH::CTPoint3D< Float32 >( ray.origin.x - offsetX, ray.origin.y, ray.origin.z - offsetZ ), unit );
                for ( UInt32 kind=0; kind<2; ++kind )
                {
                    const CSteppedSurfaceMeshPart& part = 0 == kind ? mesh.GetGround( 0 ) : mesh.GetWalls( 0 );
                    for ( UInt32 t=0; t<part.GetHiddenFirstIndex(); t+=3 )
                    {
                        MATH::CTPoint3D< Float32 > p[ 3 ];
                        for ( UInt32 k=0; k<3; ++k )
                        {
                            const Float32* at = part.GetVertex( part.GetIndex( t + k ) ).position;
                            p[ k ] = MATH::CTPoint3D< Float32 >( at[ 0 ], at[ 1 ], at[ 2 ] );
                        }
                        SRayCastResult< Float32 > candidate;
                        if ( CTTriangle3D< Float32 >( p[ 0 ], p[ 1 ], p[ 2 ] ).RayCast( local, 200.0f, candidate ) && ( !expectedFound || candidate.distance < expected.distance ) )
                        {
                            expected = candidate;
                            expectedFound = true;
                        }
                    }
                }
            }
            SRayCastResult< Float32 > result;
            CSteppedSurfaceHit hit;
            const bool found = query.RayCast( ray, 200.0f, result, &hit );
            if ( found != expectedFound || ( found && fabs( result.distance - expected.distance ) > 1.0e-3 ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: ray " << n << " on surface " << s << " differs from the search over all triangles" );
                return false;
            }
            if ( found && !surface.HasGround( hit.GetCellX() - 5, hit.GetCellZ() + 7 ) )
                return false;
            if ( !upright )
                continue;
            Float32 height = 0.0f;
            CSteppedSurfaceHit ground;
            const bool hasHeight = query.TryGetGroundHeight( (Float32) x, (Float32) z, height, GUCEF_NULL, &ground );
            // from above a wall can hide the ground, and exactly on an edge either side is right
            if ( hasHeight && ( !found || result.point.y < height - 2.0e-3f ) )
                return false;
            if ( found && CSteppedSurfaceQuery::SURFACEKIND_GROUND == hit.GetSurfaceKind() && ( !hasHeight || ( fabs( height - result.point.y ) > 2.0e-3 && ground.GetCellX() == hit.GetCellX() && ground.GetCellZ() == hit.GetCellZ() ) ) )
                return false;
            if ( hasHeight && ground.GetSurfaceType() != surface.At( ground.GetCellX() - 5, ground.GetCellZ() + 7 ).type )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A mesh that is made again from another surface and set again gives its heights */
static bool
QueryAfterChange( void )
{GUCEF_TRACE;

    CTestSurface surface( 8, 8, 0, 0 );
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh mesh;
    CSteppedSurfaceQuery query;
    if ( !query.SetChunks( 0, 0, 1, 1, 8, 2.0f ) )
        return false;
    for ( UInt32 round=0; round<3; ++round )
    {
        // a part without ground makes the meshes different in size
        for ( Int32 z=0; z<8; ++z )
        {
            for ( Int32 x=0; x<8; ++x )
            {
                STestCell& cell = surface.At( x, z );
                cell.flags = (UInt8) ( x < (Int32) round ? VoidFlag : 0 );
                for ( UInt32 c=0; c<4; ++c )
                    cell.height[ c ] = (UInt16) ( 64 * ( 10 + 5 * round ) );
            }
        }
        if ( !mesher.Build( surface.GetView(), 0, 0, 8, mesh ) || !query.SetChunk( 0, 0, &mesh ) )
            return false;
        Float32 height = 0.0f;
        if ( !query.TryGetGroundHeight( 9.0f, 9.0f, height ) || fabs( height - ( 10.0 + 5.0 * round ) ) > 0.25 )
            return false;
        if ( query.TryGetGroundHeight( 0.9f, 9.0f, height ) != ( 0 == round ) )
            return false;
    }
    Float32 height = 0.0f;
    query.SetChunk( 0, 0, GUCEF_NULL );
    return !query.TryGetGroundHeight( 9.0f, 9.0f, height );
}

/*-------------------------------------------------------------------------*/

static bool
NoAllocations( void )
{GUCEF_TRACE;

    if ( !GeometryAllocationCounter::IsAvailable() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SteppedSurface: allocations cannot be counted in this build" );
        return true;
    }
    CRandom random( 31 );
    CTestSurface surface( 32, 32, 0, 0 );
    FillAtRandom( random, surface, STYLE_PLATEAUS );
    CTestSurface changed( surface );
    ChangeAtRandom( random, changed );
    const CSteppedSurfaceView view = surface.GetView();
    const CSteppedSurfaceView changedView = changed.GetView();
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh mesh;
    CSteppedSurfaceMesh transition;
    CSteppedSurfaceQuery query;
    query.SetChunks( 0, 0, 1, 1, 32, 2.0f );
    if ( !mesher.Build( view, 0, 0, 32, mesh ) || !mesher.BuildTransition( view, changedView, 0, 0, 32, transition ) || !query.SetChunk( 0, 0, &mesh ) )
        return false;
    GeometryAllocationCounter::StartCounting();
    bool result = mesher.Build( view, 0, 0, 32, mesh ) && mesher.BuildTransition( view, changedView, 0, 0, 32, transition );
    result = query.SetChunk( 0, 0, &mesh ) && result;
    Float32 height;
    query.TryGetGroundHeight( 20.0f, 20.0f, height );
    SRayCastResult< Float32 > hit;
    query.RayCast( CTRay3D< Float32 >( MATH::CTPoint3D< Float32 >( 20.0f, 90.0f, 20.0f ), MATH::CTDirectionVector3D< Float32 >( MATH::CTVector3D< Float32 >( 0.3f, -1.0f, 0.2f ) ) ), 200.0f, hit );
    const UInt32 allocations = GeometryAllocationCounter::StopCounting();
    return result && 0 == allocations;
}

/*-------------------------------------------------------------------------*/

/** The chunk that a job makes the mesh of */
class CMeshJob
{
    public:

    explicit CMeshJob( UInt32 index = 0 ) : m_index( index ) {}

    UInt32 GetIndex( void ) const { return m_index; }

    private:

    UInt32 m_index;
};

/** Every job has a mesher of its own; the results are compared with those of one mesher on one thread */
class CMeshJobHandler : public CORE::CTJobWorkerPool< CMeshJob >::IJobHandler
{
    public:

    CMeshJobHandler( const CSteppedSurfaceView& view, UInt32 count ) : done( 0 ), failed( 0 ), meshes( count ), m_view( view ) {}

    virtual void HandleJob( CMeshJob& job ) GUCEF_VIRTUAL_OVERRIDE
    {
        CSteppedSurfaceMesher mesher;
        if ( !mesher.Build( m_view, 8 * (Int32) ( job.GetIndex() % 4 ), 8 * (Int32) ( job.GetIndex() / 4 ), 8, meshes[ job.GetIndex() ] ) )
            failed.FetchAdd( 1 );
        done.FetchAdd( 1 );
    }

    MT::CTAtomic< UInt32 > done;
    MT::CTAtomic< UInt32 > failed;
    GUCEF::vector< CSteppedSurfaceMesh > meshes;

    private:

    const CSteppedSurfaceView m_view;
};

static bool
MeshesOnTasks( void )
{GUCEF_TRACE;

    CRandom random( 32 );
    CTestSurface surface( 32, 32, 0, 0 );
    FillAtRandom( random, surface, STYLE_PLATEAUS );
    const UInt32 count = 16;
    CMeshJobHandler handler( surface.GetView(), count );
    CORE::CTJobWorkerPool< CMeshJob > workers( &handler, count );
    if ( 3 != workers.Start( 3, "SteppedSurfaceTests" ) )
        return false;
    UInt32 submitted = 0;
    for ( UInt32 n=0; n<count; ++n )
    {
        CMeshJob job( n );
        submitted += workers.Submit( job ) ? 1 : 0;
    }
    for ( UInt32 waited=0; handler.done.Load() < submitted && waited < 20000; waited += 5 )
        MT::PrecisionDelay( 5 );
    workers.Stop();
    if ( submitted != count || handler.done.Load() != count || 0 != handler.failed.Load() )
        return false;
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh mesh;
    for ( UInt32 n=0; n<count; ++n )
    {
        if ( !mesher.Build( surface.GetView(), 8 * (Int32) ( n % 4 ), 8 * (Int32) ( n / 4 ), 8, mesh ) || !MeshesAreEqual( mesh, handler.meshes[ n ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
RefusedInput( void )
{GUCEF_TRACE;

    CTestSurface surface( 4, 4, 0, 0 );
    CSteppedSurfaceMesher mesher;
    CSteppedSurfaceMesh mesh;
    CSteppedSurfaceView view;
    if ( view.IsValid() || mesher.Build( view, 0, 0, 4, mesh ) || view.SetGrid( 0, 0, 0, 4, 2.0f, 1.0f ) || view.SetGrid( 0, 0, 4, 4, 0.0f, 1.0f ) )
        return false;
    if ( !view.SetGrid( 0, 0, 4, 4, 2.0f, 1.0f ) || view.IsValid() )
        return false;       // no heights yet
    view = surface.GetView();
    if ( mesher.Build( view, 0, 0, 0, mesh ) || mesher.Build( view, 0, 0, CSteppedSurfaceMesher::MaxCellCount + 1, mesh ) || 0 != mesh.GetCellCount() )
        return false;
    // a chunk without any ground
    if ( !mesher.Build( view, 100, 100, 4, mesh ) || 0 != mesh.GetGround( 0 ).GetIndexCount() || 0 != mesh.GetWalls( 0 ).GetIndexCount() )
        return false;
    CSteppedSurfaceSettings settings;
    settings.SetSmoothingLimit( 5.0f );
    settings.SetWallClearHeight( -1.0f );
    settings.SetStrata( 3, 9.0f );
    return 0.15f == settings.GetSmoothingLimit() && 3.0f == settings.GetWallClearHeight() && 1.0f == settings.GetStrata( 3 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSteppedSurfaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "SteppedSurface" );

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: random surfaces of four chunks are closed, without folds, equal at the borders and within the limits at all levels" )
    try
    {
        ASSERT_TRUE( RandomSurfaces( ScaledCount( 1000 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: all points of walkable ground are close to the cells" )
    try
    {
        ASSERT_TRUE( WalkableSurfaces( ScaledCount( 1000 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: patterns of cells at two heights and without ground" )
    try
    {
        ASSERT_TRUE( CellPatterns( std::max< UInt32 >( 1, 19683 / ScaledCount( 850 ) ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: patterns of corner heights, with walls that end at zero height" )
    try
    {
        ASSERT_TRUE( CornerPatterns( std::max< UInt32 >( 1, 65536 / ScaledCount( 1750 ) ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: the wall beside a ramp closes to a triangle" )
    try
    {
        ASSERT_TRUE( RampWall() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: a copy of a chunk with its border gives the same mesh as the whole surface" )
    try
    {
        ASSERT_TRUE( BorderedCopy() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: transitions are closed before and after, and leave unchanged ground alone" )
    try
    {
        ASSERT_TRUE( Transitions( ScaledCount( 200 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: liquids are divided by type, joined over small steps and fall over large ones" )
    try
    {
        ASSERT_TRUE( Liquids() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: a deck has beams on its free sides and can be stood on and hit" )
    try
    {
        ASSERT_TRUE( Decks() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: heights and ray casts equal a search over all triangles" )
    try
    {
        ASSERT_TRUE( Queries( 6, ScaledCount( 400 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: a mesh that is made again and set again gives its heights" )
    try
    {
        ASSERT_TRUE( QueryAfterChange() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: nothing is allocated once mesher, mesh and query are warm" )
    try
    {
        ASSERT_TRUE( NoAllocations() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: meshers on several tasks give the results of one" )
    try
    {
        ASSERT_TRUE( MeshesOnTasks() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SteppedSurface: input that cannot be used is refused, settings are limited" )
    try
    {
        ASSERT_TRUE( RefusedInput() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
