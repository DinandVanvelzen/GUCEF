/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H
#include "gucefGEOMETRY_CSteppedSurfaceMesher.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Limits of the sideways movement of an edge line, in half cells */
const Float32 MaxStraightMove = 0.35f;
const Float32 MaxTurnMovePerAxis = 0.47f;

/** Two points one half cell apart move by at most this much relative to each other. Below 1 / sqrt( 2 ) no triangle can fold */
const Float32 MaxMoveDifference = 0.67f;

/** Movements are multiples of this, in half cells, so that sums with lattice positions are exact in Float32 */
const Float32 MoveSteps = 2048.0f;

const UInt32 LineSmoothingPasses = 3;
const UInt32 MaxWallRows = 48;
const UInt32 NoVertex = 0xFFFFFFFF;

/** Margin for the difference between the cells and the drawn ground */
const Float32 GroundMargin = 0.3f;

/** Lower than every height */
const Float32 NoHeight = -1.0e6f;

/** How far edge distances reach, in half cells */
const UInt32 MaxEdgeDistance = 4;

/** The sides of a cell: -x, +x, -z, +z */
const Int32 SideX[ 4 ] = { -1, 1, 0, 0 };
const Int32 SideZ[ 4 ] = { 0, 0, -1, 1 };

/** Whether the walls and skirts of a side, seen from outside, run along the positive axis */
const bool SideIsForward[ 4 ] = { false, true, true, false };

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** To 1/1024, which a Float32 holds exactly for heights up to 8192 */
GUCEF_GEOMETRY_FORCE_INLINE Float32
QuantizeHeight( Float32 height )
{
    return floorf( height * 1024.0f + 0.5f ) / 1024.0f;
}

/*-------------------------------------------------------------------------*/

/** 0 below 0, 1 above 1, smooth between */
GUCEF_GEOMETRY_FORCE_INLINE Float32
SmoothStep( Float32 value )
{
    if ( value <= 0.0f )
        return 0.0f;
    if ( value >= 1.0f )
        return 1.0f;
    return value * value * ( 3.0f - 2.0f * value );
}

/*-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_FORCE_INLINE Float32
Smaller( Float32 a, Float32 b )
{
    return a < b ? a : b;
}

/*-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_FORCE_INLINE Float32
Larger( Float32 a, Float32 b )
{
    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

/** 0 to 1 as a byte */
GUCEF_GEOMETRY_FORCE_INLINE UInt8
ToByte( Float32 value )
{
    return (UInt8) ( MATH::Clamp< Float32 >( value, 0.0f, 1.0f ) * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

/** Rounds towards zero, so a limit that held before holds after it */
GUCEF_GEOMETRY_FORCE_INLINE Float32
Quantize( Float32 value )
{
    return (Float32) (Int32) ( value * MoveSteps ) / MoveSteps;
}

/*-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_FORCE_INLINE void
SetNormal( Float32* normal, Float32 x, Float32 y, Float32 z )
{
    const Float32 length = sqrtf( x * x + y * y + z * z );
    const Float32 scale = length > 0.0f ? 1.0f / length : 0.0f;
    normal[ 0 ] = x * scale;
    normal[ 1 ] = y * scale;
    normal[ 2 ] = z * scale;
}

/*-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_FORCE_INLINE void
SetPosition( CSteppedSurfaceMeshPart::SVertex& vertex, Float32 x, Float32 y, Float32 z )
{
    vertex.position[ 0 ] = x;
    vertex.position[ 1 ] = y;
    vertex.position[ 2 ] = z;
}

/*-------------------------------------------------------------------------*/

/** Two triangles between the lower points a, b and the upper points of the same two places */
GUCEF_GEOMETRY_FORCE_INLINE void
AddUprightQuad( CSteppedSurfaceMeshPart& part, UInt32 lowA, UInt32 highA, UInt32 lowB, UInt32 highB, bool forward )
{
    if ( forward )
    {
        part.AddTriangle( lowA, highA, highB );
        part.AddTriangle( lowA, highB, lowB );
    }
    else
    {
        part.AddTriangle( lowA, highB, highA );
        part.AddTriangle( lowA, lowB, highB );
    }
}

/*-------------------------------------------------------------------------*/

/** The node of a cell at 'step' along a side */
GUCEF_GEOMETRY_FORCE_INLINE void
GetSideNode( UInt32 side, UInt32 step, UInt32& a, UInt32& b )
{
    if ( side < 2 )
    {
        a = 0 == side ? 0 : 4;
        b = step;
    }
    else
    {
        a = step;
        b = 2 == side ? 0 : 4;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteppedSurfaceMesher::CSteppedSurfaceMesher( void )
    : m_settings()
    , m_shape()
    , m_oldShape()
    , m_distance()
    , m_edgeNoiseX( 0 )
    , m_edgeNoiseZ( 0 )
    , m_detailNoise( 0 )
    , m_lineMarks()
    , m_moveX()
    , m_moveZ()
    , m_lineNormalX()
    , m_lineNormalZ()
    , m_linePoints()
    , m_newMoves()
    , m_fineMoveX()
    , m_fineMoveZ()
    , m_occlusion()
    , m_variation()
    , m_nodes()
    , m_vertexOfNode()
    , m_feet()
    , m_borderColumns()
    , m_firstEdgeXNode( 0 )
    , m_firstEdgeZNode( 0 )
    , m_firstInnerNode( 0 )
    , m_firstCellX( 0 )
    , m_firstCellZ( 0 )
    , m_cells( 0 )
    , m_halfWidth( 0 )
    , m_fineWidth( 0 )
    , m_cellSize( 1.0f )
    , m_half( 0.5f )
    , m_transition( false )
{GUCEF_TRACE;

    SetSettings( m_settings );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::SetSettings( const CSteppedSurfaceSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    m_edgeNoiseX.Seed( settings.GetSeed() + 1 );
    m_edgeNoiseZ.Seed( settings.GetSeed() + 2 );
    m_detailNoise.Seed( settings.GetSeed() + 3 );
}

/*-------------------------------------------------------------------------*/

const CSteppedSurfaceSettings&
CSteppedSurfaceMesher::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceMesher::Build( const CSteppedSurfaceView& view, Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    if ( !view.IsValid() || 0 == cellCount || cellCount > MaxCellCount )
        return false;
    m_transition = false;
    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_cells = (Int32) cellCount;
    m_shape.Load( view, firstCellX, firstCellZ, cellCount );
    m_shape.Prepare( m_settings );
    Generate( view, out );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceMesher::BuildTransition( const CSteppedSurfaceView& before, const CSteppedSurfaceView& after, Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    if ( !before.IsValid() || !after.IsValid() || 0 == cellCount || cellCount > MaxCellCount || before.GetCellSize() != after.GetCellSize() )
        return false;
    m_transition = true;
    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_cells = (Int32) cellCount;
    m_shape.Load( after, firstCellX, firstCellZ, cellCount );
    m_oldShape.Load( before, firstCellX, firstCellZ, cellCount );
    CSteppedSurfaceShape::FillVoids( m_shape, m_oldShape, m_settings.GetVoidDepth() );
    m_shape.Prepare( m_settings );
    m_oldShape.Prepare( m_settings );
    Generate( after, out );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::Generate( const CSteppedSurfaceView& view, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    m_cellSize = view.GetCellSize();
    m_half = 0.5f * m_cellSize;
    m_halfWidth = 2 * ( (UInt32) m_cells + 2 * CSteppedSurfaceShape::BorderCells ) + 1;
    m_fineWidth = (UInt32) ( m_cells * CSteppedSurfaceShape::FineSteps + 1 );
    out.Clear( m_firstCellX, m_firstCellZ, (UInt32) m_cells, m_cellSize );

    FindLines();
    SmoothLines();
    PlacePoints();
    ComputeOcclusion( view );
    ComputeNodes();
    for ( UInt32 level=0; level<CSteppedSurfaceMesh::LevelCount; ++level )
    {
        EmitGround( level, out );
        EmitWalls( level, out );
    }
    UpdateCellBoxes( out );
    EmitLiquids( out );
    EmitDecks( view, out );
}

/*-------------------------------------------------------------------------*/

size_t
CSteppedSurfaceMesher::GetNodeIndex( Int32 i, Int32 j, UInt32 a, UInt32 b ) const
{GUCEF_TRACE;

    const bool onLineX = 0 == a || 4 == a;
    const bool onLineZ = 0 == b || 4 == b;
    if ( onLineX && onLineZ )
        return CornerIndex( i + ( 4 == a ? 1 : 0 ), j + ( 4 == b ? 1 : 0 ) ) + ( 0 == a ? 1 : 0 ) + ( 0 == b ? 2 : 0 );
    if ( onLineX )
        return m_firstEdgeXNode + ( (size_t) ( j * ( m_cells + 1 ) + i + ( 4 == a ? 1 : 0 ) ) * 3 + ( b - 1 ) ) * 2 + ( 0 == a ? 1 : 0 );
    if ( onLineZ )
        return m_firstEdgeZNode + ( (size_t) ( ( j + ( 4 == b ? 1 : 0 ) ) * m_cells + i ) * 3 + ( a - 1 ) ) * 2 + ( 0 == b ? 1 : 0 );
    return m_firstInnerNode + (size_t) ( j * m_cells + i ) * 9 + ( b - 1 ) * 3 + ( a - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceMesher::IsLine( Int32 i, Int32 j, Int32 otherI, Int32 otherJ, bool connected ) const
{GUCEF_TRACE;

    const CSteppedSurfaceCell& cell = m_shape.GetCell( i, j );
    const CSteppedSurfaceCell& other = m_shape.GetCell( otherI, otherJ );
    if ( !cell.HasGround() && !other.HasGround() )
        return false;
    return !connected || cell.GetLiquidType() != other.GetLiquidType();
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::FindLines( void )
{GUCEF_TRACE;

    const size_t count = (size_t) m_halfWidth * m_halfWidth;
    m_lineMarks.assign( count, 0 );
    m_moveX.assign( count, 0.0f );
    m_moveZ.assign( count, 0.0f );
    m_lineNormalX.assign( count, 0.0f );
    m_lineNormalZ.assign( count, 0.0f );
    m_linePoints.clear();

    // the outermost lines are left out: the cells behind them are not known
    const Int32 first = -CSteppedSurfaceShape::BorderCells;
    const Int32 last = m_cells + CSteppedSurfaceShape::BorderCells;
    for ( Int32 j=first; j<last; ++j )
    {
        for ( Int32 i=first; i<last; ++i )
        {
            if ( i > first && IsLine( i, j, i - 1, j, m_shape.IsConnectedX( i, j ) ) )
            {
                m_lineMarks[ HalfIndex( 2 * i, 2 * j ) ] = 1;
                m_lineMarks[ HalfIndex( 2 * i, 2 * j + 1 ) ] = 1;
                m_lineMarks[ HalfIndex( 2 * i, 2 * j + 2 ) ] = 1;
            }
            if ( j > first && IsLine( i, j, i, j - 1, m_shape.IsConnectedZ( i, j ) ) )
            {
                m_lineMarks[ HalfIndex( 2 * i, 2 * j ) ] = 1;
                m_lineMarks[ HalfIndex( 2 * i + 1, 2 * j ) ] = 1;
                m_lineMarks[ HalfIndex( 2 * i + 2, 2 * j ) ] = 1;
            }
        }
    }

    // a point can move when the line passes through it: a free end and a point where more lines meet stay
    for ( Int32 z=2*first+1; z<2*last; ++z )
    {
        for ( Int32 x=2*first+1; x<2*last; ++x )
        {
            const size_t n = HalfIndex( x, z );
            if ( 0 == m_lineMarks[ n ] )
                continue;
            CLinePoint point;
            UInt32 neighbours = 0;
            for ( UInt32 side=0; side<4; ++side )
            {
                // the middle of an edge has its two corners as neighbours, a corner the middles of the edges on the line
                const size_t other = HalfIndex( x + SideX[ side ], z + SideZ[ side ] );
                if ( 0 == m_lineMarks[ other ] )
                    continue;
                if ( 0 != ( x & 1 ) && side >= 2 )
                    continue;
                if ( 0 != ( z & 1 ) && side < 2 )
                    continue;
                if ( neighbours < 2 )
                {
                    point.SetNeighbour( neighbours, (UInt32) other );
                    point.SetOffsetX( neighbours, (Float32) SideX[ side ] );
                    point.SetOffsetZ( neighbours, (Float32) SideZ[ side ] );
                }
                ++neighbours;
            }
            if ( 2 != neighbours )
                continue;
            point.SetX( x );
            point.SetZ( z );
            point.SetIndex( (UInt32) n );
            point.SetIsMiddle( 0 != ( ( x | z ) & 1 ) );
            point.SetIsTurn( point.GetOffsetX( 0 ) + point.GetOffsetX( 1 ) != 0.0f || point.GetOffsetZ( 0 ) + point.GetOffsetZ( 1 ) != 0.0f );
            m_linePoints.push_back( point );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::SmoothLines( void )
{GUCEF_TRACE;

    const size_t count = m_linePoints.size();
    m_newMoves.resize( 2 * count );
    for ( UInt32 pass=0; pass<LineSmoothingPasses; ++pass )
    {
        for ( size_t n=0; n<count; ++n )
        {
            const CLinePoint& p = m_linePoints[ n ];
            m_newMoves[ 2 * n ] = 0.25f * ( m_moveX[ p.GetNeighbour( 0 ) ] + p.GetOffsetX( 0 ) ) + 0.5f * m_moveX[ p.GetIndex() ] + 0.25f * ( m_moveX[ p.GetNeighbour( 1 ) ] + p.GetOffsetX( 1 ) );
            m_newMoves[ 2 * n + 1 ] = 0.25f * ( m_moveZ[ p.GetNeighbour( 0 ) ] + p.GetOffsetZ( 0 ) ) + 0.5f * m_moveZ[ p.GetIndex() ] + 0.25f * ( m_moveZ[ p.GetNeighbour( 1 ) ] + p.GetOffsetZ( 1 ) );
        }
        for ( size_t n=0; n<count; ++n )
        {
            m_moveX[ m_linePoints[ n ].GetIndex() ] = m_newMoves[ 2 * n ];
            m_moveZ[ m_linePoints[ n ].GetIndex() ] = m_newMoves[ 2 * n + 1 ];
        }
    }

    // noise across the line: a vector field projected on the normal, which does not depend on the direction of the line
    const Float32 frequency = m_half / m_settings.GetEdgeNoiseWavelength();
    const Float32 amplitude = m_settings.GetEdgeNoise();
    for ( size_t n=0; n<count; ++n )
    {
        const CLinePoint& p = m_linePoints[ n ];
        const Float32 alongX = ( p.GetOffsetX( 1 ) + m_moveX[ p.GetNeighbour( 1 ) ] ) - ( p.GetOffsetX( 0 ) + m_moveX[ p.GetNeighbour( 0 ) ] );
        const Float32 alongZ = ( p.GetOffsetZ( 1 ) + m_moveZ[ p.GetNeighbour( 1 ) ] ) - ( p.GetOffsetZ( 0 ) + m_moveZ[ p.GetNeighbour( 0 ) ] );
        const Float32 squared = alongX * alongX + alongZ * alongZ;
        Float32 x = m_moveX[ p.GetIndex() ];
        Float32 z = m_moveZ[ p.GetIndex() ];
        if ( squared > 0.0f && amplitude > 0.0f )
        {
            const Float32 noiseX = (Float32) ( 2 * m_firstCellX + p.GetX() ) * frequency;
            const Float32 noiseZ = (Float32) ( 2 * m_firstCellZ + p.GetZ() ) * frequency;
            const Float32 across = amplitude * ( alongZ * m_edgeNoiseX.Noise2D( noiseX, noiseZ ) - alongX * m_edgeNoiseZ.Noise2D( noiseX, noiseZ ) ) / squared;
            x += alongZ * across;
            z -= alongX * across;
        }
        if ( p.IsTurn() )
        {
            x = MATH::Clamp< Float32 >( x, -MaxTurnMovePerAxis, MaxTurnMovePerAxis );
            z = MATH::Clamp< Float32 >( z, -MaxTurnMovePerAxis, MaxTurnMovePerAxis );
        }
        else
        {
            const Float32 length = sqrtf( x * x + z * z );
            if ( length > MaxStraightMove )
            {
                x *= MaxStraightMove / length;
                z *= MaxStraightMove / length;
            }
        }
        m_newMoves[ 2 * n ] = x;
        m_newMoves[ 2 * n + 1 ] = z;
    }
    for ( size_t n=0; n<count; ++n )
    {
        m_moveX[ m_linePoints[ n ].GetIndex() ] = m_newMoves[ 2 * n ];
        m_moveZ[ m_linePoints[ n ].GetIndex() ] = m_newMoves[ 2 * n + 1 ];
    }

    // the middle of an edge gives way until its movement differs little enough from both corners. Without movement it always
    // does, because the movement of a corner alone is below the limit
    for ( size_t n=0; n<count; ++n )
    {
        const CLinePoint& p = m_linePoints[ n ];
        Float32& x = m_moveX[ p.GetIndex() ];
        Float32& z = m_moveZ[ p.GetIndex() ];
        if ( p.IsMiddle() )
        {
            const Float32 a = x * x + z * z;
            Float32 scale = 1.0f;
            for ( UInt32 k=0; k<2 && a > 0.0f; ++k )
            {
                const Float32 cornerX = m_moveX[ p.GetNeighbour( k ) ];
                const Float32 cornerZ = m_moveZ[ p.GetNeighbour( k ) ];
                const Float32 b = x * cornerX + z * cornerZ;
                const Float32 c = cornerX * cornerX + cornerZ * cornerZ - MaxMoveDifference * MaxMoveDifference;
                scale = Smaller( scale, ( b + sqrtf( Larger( b * b - a * c, 0.0f ) ) ) / a );
            }
            x *= scale;
            z *= scale;
        }
        x = Quantize( x );
        z = Quantize( z );
    }

    for ( size_t n=0; n<count; ++n )
    {
        const CLinePoint& p = m_linePoints[ n ];
        const Float32 alongX = ( p.GetOffsetX( 1 ) + m_moveX[ p.GetNeighbour( 1 ) ] ) - ( p.GetOffsetX( 0 ) + m_moveX[ p.GetNeighbour( 0 ) ] );
        const Float32 alongZ = ( p.GetOffsetZ( 1 ) + m_moveZ[ p.GetNeighbour( 1 ) ] ) - ( p.GetOffsetZ( 0 ) + m_moveZ[ p.GetNeighbour( 0 ) ] );
        const Float32 length = sqrtf( alongX * alongX + alongZ * alongZ );
        if ( length > 0.01f )
        {
            m_lineNormalX[ p.GetIndex() ] = alongZ / length;
            m_lineNormalZ[ p.GetIndex() ] = -alongX / length;
        }
    }

    m_distance.Compute( &m_lineMarks[ 0 ], m_halfWidth, m_halfWidth, m_halfWidth, MaxEdgeDistance );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::PlacePoints( void )
{GUCEF_TRACE;

    // the movement is bilinear between half lattice points: it is 0 in the centre of a cell and on the middle of an edge that
    // is not on a line, so it fades out within half a cell
    m_fineMoveX.resize( (size_t) m_fineWidth * m_fineWidth );
    m_fineMoveZ.resize( (size_t) m_fineWidth * m_fineWidth );
    for ( Int32 z=0; z<(Int32) m_fineWidth; ++z )
    {
        for ( Int32 x=0; x<(Int32) m_fineWidth; ++x )
        {
            const size_t n = HalfIndex( x >> 1, z >> 1 );
            const size_t right = n + ( x & 1 );
            const size_t down = 0 != ( z & 1 ) ? m_halfWidth : 0;
            const size_t fine = FineIndex( x, z );
            // the mean of the four in half cells is a eighth of their sum in cells
            m_fineMoveX[ fine ] = ( ( m_moveX[ n ] + m_moveX[ right ] ) + ( m_moveX[ n + down ] + m_moveX[ right + down ] ) ) * 0.125f;
            m_fineMoveZ[ fine ] = ( ( m_moveZ[ n ] + m_moveZ[ right ] ) + ( m_moveZ[ n + down ] + m_moveZ[ right + down ] ) ) * 0.125f;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::ComputeOcclusion( const CSteppedSurfaceView& view )
{GUCEF_TRACE;

    enum { Directions = 12, Distances = 9 };
    static const Float32 directionX[ Directions ] = { 0.965926f, 0.707107f, 0.258819f, -0.258819f, -0.707107f, -0.965926f, -0.965926f, -0.707107f, -0.258819f, 0.258819f, 0.707107f, 0.965926f };
    static const Float32 directionZ[ Directions ] = { 0.258819f, 0.707107f, 0.965926f, 0.965926f, 0.707107f, 0.258819f, -0.258819f, -0.707107f, -0.965926f, -0.965926f, -0.707107f, -0.258819f };
    static const Float32 distances[ Distances ] = { 0.6f, 1.3f, 2.2f, 3.2f, 4.5f, 6.0f, 8.0f, 10.0f, 12.0f };

    const bool useFar = view.HasFarHeights();
    const Float32 radius = (Float32) m_settings.GetOcclusionRadius();
    const Int32 border = CSteppedSurfaceShape::BorderCells;
    const Float32 variationFrequency = m_cellSize * 0.05f;
    m_occlusion.resize( CornerIndex( 0, m_cells + 1 ) );
    m_variation.resize( (size_t) ( m_cells + 1 ) * ( m_cells + 1 ) );
    for ( Int32 j=0; j<=m_cells; ++j )
    {
        for ( Int32 i=0; i<=m_cells; ++i )
        {
            m_variation[ (size_t) j * ( m_cells + 1 ) + i ] =
                0.5f + 0.5f * m_detailNoise.Noise2D( (Float32) ( m_firstCellX + i ) * variationFrequency, (Float32) ( m_firstCellZ + j ) * variationFrequency );

            // the heights around are the same for all sides of the point
            Float32 sample[ Directions ][ Distances ];
            for ( UInt32 d=0; d<Directions; ++d )
            {
                for ( UInt32 s=0; s<Distances; ++s )
                {
                    sample[ d ][ s ] = NoHeight;
                    if ( distances[ s ] > radius )
                        break;
                    const Int32 offsetX = (Int32) floorf( directionX[ d ] * distances[ s ] );
                    const Int32 offsetZ = (Int32) floorf( directionZ[ d ] * distances[ s ] );
                    if ( useFar )
                    {
                        view.TryGetFarHeight( m_firstCellX + i + offsetX, m_firstCellZ + j + offsetZ, sample[ d ][ s ] );
                    }
                    else if ( offsetX >= -border && offsetX < border && offsetZ >= -border && offsetZ < border )
                    {
                        const CSteppedSurfaceCell& cell = m_shape.GetCell( i + offsetX, j + offsetZ );
                        if ( cell.HasGround() )
                            sample[ d ][ s ] = 0.25f * ( ( cell.GetHeight( 0 ) + cell.GetHeight( 1 ) ) + ( cell.GetHeight( 2 ) + cell.GetHeight( 3 ) ) );
                    }
                }
            }

            const UInt8* groups = m_shape.GetGroups( i, j );
            Float32* occlusion = &m_occlusion[ CornerIndex( i, j ) ];
            for ( UInt32 q=0; q<4; ++q )
            {
                occlusion[ q ] = 1.0f;
                if ( CSteppedSurfaceShape::NoGroup == groups[ q ] )
                    continue;
                if ( groups[ q ] != q )
                {
                    occlusion[ q ] = occlusion[ groups[ q ] ];
                    continue;
                }
                const Float32 height = m_shape.GetCell( i - 1 + (Int32) ( q & 1 ), j - 1 + (Int32) ( q >> 1 ) ).GetHeight( 3 - q );
                Float32 hidden = 0.0f;
                for ( UInt32 d=0; d<Directions; ++d )
                {
                    Float32 steepest = 0.0f;
                    for ( UInt32 s=0; s<Distances && distances[ s ] <= radius; ++s )
                        steepest = Larger( steepest, ( sample[ d ][ s ] - height ) / ( distances[ s ] * m_cellSize ) );
                    hidden += steepest / sqrtf( 1.0f + steepest * steepest );
                }
                occlusion[ q ] = 1.0f - hidden / (Float32) Directions;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::SampleNode( const CSteppedSurfaceCellIndex* cells, UInt32 cellCount, Int32 fineX, Int32 fineZ, CSteppedSurfaceSample& sample, Float32& change ) const
{GUCEF_TRACE;

    const size_t fine = FineIndex( fineX, fineZ );
    m_shape.Sample( cells, cellCount, fineX, fineZ, m_fineMoveX[ fine ], m_fineMoveZ[ fine ], false, sample );
    change = 0.0f;
    if ( m_transition )
    {
        // the same cell for both, so that the difference is exactly 0 where nothing changes
        CSteppedSurfaceSample now;
        CSteppedSurfaceSample old;
        m_shape.Sample( cells, cellCount, fineX, fineZ, m_fineMoveX[ fine ], m_fineMoveZ[ fine ], true, now );
        m_oldShape.Sample( cells, cellCount, fineX, fineZ, m_fineMoveX[ fine ], m_fineMoveZ[ fine ], true, old );
        change = old.GetHeight() - now.GetHeight();
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::FinishNode( const CSteppedSurfaceSample& own, Float32 change, bool hasStep, Float32 step, bool dry, Float32 outX, Float32 outZ, Int32 fineX, Int32 fineZ, CNode& node ) const
{GUCEF_TRACE;

    Float32 height = own.GetHeight();
    Float32 tilt = 0.0f;
    if ( hasStep && step != 0.0f )
    {
        const Float32 frequency = 0.25f * m_cellSize * 0.4f;
        const Float32 noise = m_detailNoise.Noise2D( (Float32) ( 4 * m_firstCellX + fineX ) * frequency, (Float32) ( 4 * m_firstCellZ + fineZ ) * frequency );
        if ( step > 0.0f )
        {
            height -= Smaller( m_settings.GetLipDrop(), 0.3f * step ) * ( 0.6f + 0.4f * noise );
            tilt = 0.4f * Smaller( step, 1.0f );
        }
        else if ( dry )
        {
            height += Smaller( m_settings.GetScreeHeight(), -0.1f * step ) * ( 0.5f + 0.5f * noise );
        }
        const Float32 limit = m_settings.GetSmoothingLimit() + m_settings.GetReliefHeight();
        height = MATH::Clamp< Float32 >( height, Smaller( own.GetBase() - limit, own.GetHeight() ), Larger( own.GetBase() + limit, own.GetHeight() ) );
    }
    // in steps, so that two grounds are either equal at a point or apart by more than the rounding of a position
    node.SetHeight( QuantizeHeight( height ) );
    node.SetOldHeight( 0.0f == change ? node.GetHeight() : QuantizeHeight( height + change ) );
    Float32 normal[ 3 ];
    SetNormal( normal, tilt * outX - own.GetSlopeX(), 1.0f, tilt * outZ - own.GetSlopeZ() );
    node.SetNormal( normal );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::GetLineNormal( Int32 fineX, Int32 fineZ, Float32 towardsX, Float32 towardsZ, Float32& x, Float32& z, Float32& amplitude ) const
{GUCEF_TRACE;

    // a fine point between two half lattice points gets the mean of both; one of them is the middle of an edge
    const size_t first = HalfIndex( fineX >> 1, fineZ >> 1 );
    const size_t second = HalfIndex( ( fineX + 1 ) >> 1, ( fineZ + 1 ) >> 1 );
    const Float32 firstX = m_lineNormalX[ first ];
    const Float32 firstZ = m_lineNormalZ[ first ];
    Float32 secondX = m_lineNormalX[ second ];
    Float32 secondZ = m_lineNormalZ[ second ];
    if ( firstX * secondX + firstZ * secondZ < 0.0f )
    {
        secondX = -secondX;
        secondZ = -secondZ;
    }
    x = firstX + secondX;
    z = firstZ + secondZ;
    amplitude = ( firstX != 0.0f || firstZ != 0.0f ? 0.5f : 0.0f ) + ( secondX != 0.0f || secondZ != 0.0f ? 0.5f : 0.0f );
    const Float32 length = sqrtf( x * x + z * z );
    if ( length < 0.01f )
    {
        const Float32 towardsLength = sqrtf( towardsX * towardsX + towardsZ * towardsZ );
        x = towardsLength > 0.0f ? towardsX / towardsLength : 0.0f;
        z = towardsLength > 0.0f ? towardsZ / towardsLength : 0.0f;
        amplitude = 0.0f;
        return;
    }
    const Float32 scale = ( x * towardsX + z * towardsZ < 0.0f ? -1.0f : 1.0f ) / length;
    x *= scale;
    z *= scale;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::ComputeCornerNodes( Int32 i, Int32 j )
{GUCEF_TRACE;

    const UInt8* groups = m_shape.GetGroups( i, j );
    CSteppedSurfaceSample samples[ 4 ];
    Float32 changes[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    UInt32 leaders[ 4 ];
    UInt32 groupCount = 0;
    bool hasVoid = false;
    for ( UInt32 q=0; q<4; ++q )
    {
        if ( CSteppedSurfaceShape::NoGroup == groups[ q ] )
        {
            hasVoid = true;
            continue;
        }
        if ( groups[ q ] != q )
            continue;
        CSteppedSurfaceCellIndex cells[ 4 ];
        UInt32 cellCount = 0;
        for ( UInt32 other=q; other<4; ++other )
        {
            if ( groups[ other ] != q )
                continue;
            cells[ cellCount ].Set( i - 1 + (Int32) ( other & 1 ), j - 1 + (Int32) ( other >> 1 ) );
            ++cellCount;
        }
        SampleNode( cells, cellCount, 4 * i, 4 * j, samples[ q ], changes[ q ] );
        leaders[ groupCount++ ] = q;
    }

    CNode* nodes = &m_nodes[ CornerIndex( i, j ) ];
    const bool twoSides = 2 == groupCount + ( hasVoid ? 1 : 0 );
    for ( UInt32 n=0; n<groupCount; ++n )
    {
        const UInt32 q = leaders[ n ];
        Float32 step = 0.0f;
        Float32 outX = 0.0f;
        Float32 outZ = 0.0f;
        bool dry = true;
        if ( twoSides )
        {
            step = hasVoid ? m_settings.GetVoidDepth() : samples[ q ].GetHeight() - samples[ leaders[ 1 - n ] ].GetHeight();
            Float32 towardsX = 0.0f;
            Float32 towardsZ = 0.0f;
            for ( UInt32 other=0; other<4; ++other )
            {
                const Float32 sign = groups[ other ] == q ? -1.0f : 1.0f;
                towardsX += 0 != ( other & 1 ) ? sign : -sign;
                towardsZ += 0 != ( other >> 1 ) ? sign : -sign;
                if ( groups[ other ] == q && 0 != m_shape.GetCell( i - 1 + (Int32) ( other & 1 ), j - 1 + (Int32) ( other >> 1 ) ).GetLiquidType() )
                    dry = false;
            }
            Float32 amplitude;
            GetLineNormal( 4 * i, 4 * j, towardsX, towardsZ, outX, outZ, amplitude );
        }
        FinishNode( samples[ q ], changes[ q ], twoSides, step, dry, outX, outZ, 4 * i, 4 * j, nodes[ q ] );
        for ( UInt32 other=q+1; other<4; ++other )
        {
            if ( groups[ other ] == q )
                nodes[ other ] = nodes[ q ];
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::ComputeEdgeNodes( const CSteppedSurfaceCellIndex& first, const CSteppedSurfaceCellIndex& second, bool alongX, CNode* nodes )
{GUCEF_TRACE;

    const CSteppedSurfaceCell& firstCell = m_shape.GetCell( first.GetI(), first.GetJ() );
    const CSteppedSurfaceCell& secondCell = m_shape.GetCell( second.GetI(), second.GetJ() );
    const bool hasFirst = firstCell.HasGround();
    const bool hasSecond = secondCell.HasGround();
    if ( !hasFirst && !hasSecond )
        return;
    const bool connected = alongX ? m_shape.IsConnectedZ( second.GetI(), second.GetJ() ) : m_shape.IsConnectedX( second.GetI(), second.GetJ() );
    for ( Int32 t=1; t<4; ++t )
    {
        const Int32 fineX = 4 * second.GetI() + ( alongX ? t : 0 );
        const Int32 fineZ = 4 * second.GetJ() + ( alongX ? 0 : t );
        CNode* pair = nodes + 2 * ( t - 1 );
        CSteppedSurfaceSample samples[ 2 ];
        Float32 changes[ 2 ];
        if ( connected )
        {
            const CSteppedSurfaceCellIndex both[ 2 ] = { first, second };
            SampleNode( both, 2, fineX, fineZ, samples[ 0 ], changes[ 0 ] );
            FinishNode( samples[ 0 ], changes[ 0 ], false, 0.0f, false, 0.0f, 0.0f, fineX, fineZ, pair[ 0 ] );
            pair[ 1 ] = pair[ 0 ];
            continue;
        }
        if ( hasFirst )
            SampleNode( &first, 1, fineX, fineZ, samples[ 0 ], changes[ 0 ] );
        if ( hasSecond )
            SampleNode( &second, 1, fineX, fineZ, samples[ 1 ], changes[ 1 ] );
        Float32 step = m_settings.GetVoidDepth();
        if ( hasFirst && hasSecond )
            step = samples[ 0 ].GetHeight() - samples[ 1 ].GetHeight();
        Float32 outX;
        Float32 outZ;
        Float32 amplitude;
        GetLineNormal( fineX, fineZ, alongX ? 0.0f : 1.0f, alongX ? 1.0f : 0.0f, outX, outZ, amplitude );
        if ( hasFirst )
            FinishNode( samples[ 0 ], changes[ 0 ], true, step, 0 == firstCell.GetLiquidType(), outX, outZ, fineX, fineZ, pair[ 0 ] );
        if ( hasSecond )
            FinishNode( samples[ 1 ], changes[ 1 ], true, hasFirst ? -step : step, 0 == secondCell.GetLiquidType(), -outX, -outZ, fineX, fineZ, pair[ 1 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::ComputeNodes( void )
{GUCEF_TRACE;

    m_firstEdgeXNode = CornerIndex( 0, m_cells + 1 );
    m_firstEdgeZNode = m_firstEdgeXNode + (size_t) m_cells * ( m_cells + 1 ) * 6;
    m_firstInnerNode = m_firstEdgeZNode + (size_t) m_cells * ( m_cells + 1 ) * 6;
    m_nodes.resize( m_firstInnerNode + (size_t) m_cells * m_cells * 9 );

    CSteppedSurfaceCellIndex first;
    CSteppedSurfaceCellIndex second;
    for ( Int32 j=0; j<=m_cells; ++j )
    {
        for ( Int32 i=0; i<=m_cells; ++i )
        {
            ComputeCornerNodes( i, j );
            second.Set( i, j );
            if ( j < m_cells )
            {
                first.Set( i - 1, j );
                ComputeEdgeNodes( first, second, false, &m_nodes[ GetNodeIndex( i - 1, j, 4, 1 ) ] );
            }
            if ( i < m_cells )
            {
                first.Set( i, j - 1 );
                ComputeEdgeNodes( first, second, true, &m_nodes[ GetNodeIndex( i, j - 1, 1, 4 ) ] );
            }
            if ( i < m_cells && j < m_cells && m_shape.GetCell( i, j ).HasGround() )
            {
                CNode* inner = &m_nodes[ GetNodeIndex( i, j, 1, 1 ) ];
                for ( Int32 n=0; n<9; ++n )
                {
                    CSteppedSurfaceSample sample;
                    Float32 change;
                    const Int32 fineX = 4 * i + 1 + n % 3;
                    const Int32 fineZ = 4 * j + 1 + n / 3;
                    SampleNode( &second, 1, fineX, fineZ, sample, change );
                    FinishNode( sample, change, false, 0.0f, false, 0.0f, 0.0f, fineX, fineZ, inner[ n ] );
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::SetVertexValues( Int32 i, Int32 j, UInt32 a, UInt32 b, UInt8* values ) const
{GUCEF_TRACE;

    const Float32 u = 0.25f * (Float32) a;
    const Float32 v = 0.25f * (Float32) b;
    const Float32 occlusion = MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( m_occlusion[ CornerIndex( i, j ) + 3 ], m_occlusion[ CornerIndex( i + 1, j ) + 2 ], u ),
                                   MATH::Lerp< Float32 >( m_occlusion[ CornerIndex( i, j + 1 ) + 1 ], m_occlusion[ CornerIndex( i + 1, j + 1 ) ], u ), v );
    const size_t corner = (size_t) j * ( m_cells + 1 ) + i;
    const Float32 variation = MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( m_variation[ corner ], m_variation[ corner + 1 ], u ),
                                   MATH::Lerp< Float32 >( m_variation[ corner + m_cells + 1 ], m_variation[ corner + m_cells + 2 ], u ), v );
    const UInt32 halfX = (UInt32) ( 2 * ( i + CSteppedSurfaceShape::BorderCells ) ) + ( a >> 1 );
    const UInt32 halfZ = (UInt32) ( 2 * ( j + CSteppedSurfaceShape::BorderCells ) ) + ( b >> 1 );
    const Float32 distance = 0.25f * ( ( m_distance.GetDistance( halfX, halfZ ) + m_distance.GetDistance( halfX + ( a & 1 ), halfZ ) ) +
                                       ( m_distance.GetDistance( halfX, halfZ + ( b & 1 ) ) + m_distance.GetDistance( halfX + ( a & 1 ), halfZ + ( b & 1 ) ) ) );
    values[ 0 ] = ToByte( occlusion );
    values[ 1 ] = ToByte( distance / (Float32) MaxEdgeDistance );
    values[ 2 ] = 0;
    values[ 3 ] = ToByte( variation );
}

/*-------------------------------------------------------------------------*/

UInt32
CSteppedSurfaceMesher::GetGroundVertex( CSteppedSurfaceMeshPart& part, Int32 i, Int32 j, UInt32 a, UInt32 b )
{GUCEF_TRACE;

    // sides that are connected share one vertex, which is kept at the first of them
    size_t place = GetNodeIndex( i, j, a, b );
    const bool onLineX = 0 == a || 4 == a;
    const bool onLineZ = 0 == b || 4 == b;
    if ( onLineX && onLineZ )
    {
        const size_t corner = place & ~(size_t) 3;
        place = corner + m_shape.GetGroups( i + ( 4 == a ? 1 : 0 ), j + ( 4 == b ? 1 : 0 ) )[ place & 3 ];
    }
    else if ( 0 == a && m_shape.IsConnectedX( i, j ) )
        place -= 1;
    else if ( 0 == b && m_shape.IsConnectedZ( i, j ) )
        place -= 1;

    UInt32& known = m_vertexOfNode[ place ];
    if ( NoVertex != known )
        return known;

    const CNode& node = m_nodes[ place ];
    const Int32 fineX = 4 * i + (Int32) a;
    const Int32 fineZ = 4 * j + (Int32) b;
    const size_t fine = FineIndex( fineX, fineZ );
    CSteppedSurfaceMeshPart::SVertex vertex;
    SetPosition( vertex, ( 0.25f * (Float32) fineX + m_fineMoveX[ fine ] ) * m_cellSize, node.GetHeight(), ( 0.25f * (Float32) fineZ + m_fineMoveZ[ fine ] ) * m_cellSize );
    for ( UInt32 n=0; n<3; ++n )
        vertex.normal[ n ] = node.GetNormal()[ n ];
    SetVertexValues( i, j, a, b, vertex.values );
    known = m_transition ? part.AddVertex( vertex, node.GetOldHeight() ) : part.AddVertex( vertex );
    return known;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitQuad( CSteppedSurfaceMeshPart& part, UInt32 v00, UInt32 v10, UInt32 v01, UInt32 v11 ) const
{GUCEF_TRACE;

    // the diagonal with the smaller difference in height
    const Float32 main = part.GetVertex( v00 ).position[ 1 ] - part.GetVertex( v11 ).position[ 1 ];
    const Float32 other = part.GetVertex( v10 ).position[ 1 ] - part.GetVertex( v01 ).position[ 1 ];
    if ( main * main <= other * other )
    {
        part.AddTriangle( v00, v01, v11 );
        part.AddTriangle( v00, v11, v10 );
    }
    else
    {
        part.AddTriangle( v00, v01, v10 );
        part.AddTriangle( v10, v01, v11 );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitGroundCell( UInt32 level, Int32 i, Int32 j, CSteppedSurfaceMeshPart& part )
{GUCEF_TRACE;

    if ( level < 2 )
    {
        const UInt32 step = (UInt32) 1 << level;
        for ( UInt32 b=0; b<4; b+=step )
        {
            for ( UInt32 a=0; a<4; a+=step )
            {
                const UInt32 v00 = GetGroundVertex( part, i, j, a, b );
                const UInt32 v10 = GetGroundVertex( part, i, j, a + step, b );
                const UInt32 v01 = GetGroundVertex( part, i, j, a, b + step );
                const UInt32 v11 = GetGroundVertex( part, i, j, a + step, b + step );
                EmitQuad( part, v00, v10, v01, v11 );
            }
        }
        return;
    }

    const bool open[ 4 ] = { !m_shape.IsConnectedX( i, j ), !m_shape.IsConnectedX( i + 1, j ), !m_shape.IsConnectedZ( i, j ), !m_shape.IsConnectedZ( i, j + 1 ) };
    if ( !open[ 0 ] && !open[ 1 ] && !open[ 2 ] && !open[ 3 ] )
    {
        const UInt32 v00 = GetGroundVertex( part, i, j, 0, 0 );
        const UInt32 v10 = GetGroundVertex( part, i, j, 4, 0 );
        const UInt32 v01 = GetGroundVertex( part, i, j, 0, 4 );
        const UInt32 v11 = GetGroundVertex( part, i, j, 4, 4 );
        EmitQuad( part, v00, v10, v01, v11 );
        return;
    }

    // a cell with an edge line keeps the points of the line, so that the line is the same at every level
    static const UInt8 ringA[ 8 ] = { 0, 0, 0, 2, 4, 4, 4, 2 };
    static const UInt8 ringB[ 8 ] = { 0, 2, 4, 4, 4, 2, 0, 0 };
    static const UInt8 ringSide[ 8 ] = { 0, 0, 0, 3, 0, 1, 0, 2 };
    const UInt32 centre = GetGroundVertex( part, i, j, 2, 2 );
    const UInt32 start = GetGroundVertex( part, i, j, 0, 0 );
    UInt32 previous = start;
    for ( UInt32 n=1; n<8; ++n )
    {
        if ( 0 != ( n & 1 ) && !open[ ringSide[ n ] ] )
            continue;
        const UInt32 next = GetGroundVertex( part, i, j, ringA[ n ], ringB[ n ] );
        part.AddTriangle( centre, previous, next );
        previous = next;
    }
    part.AddTriangle( centre, previous, start );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitGround( UInt32 level, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    CSteppedSurfaceMeshPart& part = out.EditGround( level );
    m_vertexOfNode.assign( m_nodes.size(), (UInt32) NoVertex );
    for ( Int32 j=0; j<m_cells; ++j )
    {
        for ( Int32 i=0; i<m_cells; ++i )
        {
            const UInt32 firstIndex = part.GetIndexCount();
            if ( m_shape.GetCell( i, j ).HasGround() )
                EmitGroundCell( level, i, j, part );
            if ( 0 == level )
            {
                CSteppedSurfaceCellRange& range = out.EditCellRange( (UInt32) i, (UInt32) j );
                range.SetGroundFirstIndex( firstIndex );
                range.SetGroundIndexCount( part.GetIndexCount() - firstIndex );
                range.SetSurfaceType( m_shape.GetCell( i, j ).GetSurfaceType() );
            }
        }
    }
    part.BeginHidden();
    EmitGroundSkirts( level, part );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitGroundSkirts( UInt32 level, CSteppedSurfaceMeshPart& part )
{GUCEF_TRACE;

    const Float32 depth = m_settings.GetSkirtDepth();
    if ( !( depth > 0.0f ) )
        return;
    const UInt32 step = (UInt32) 1 << level;
    for ( UInt32 side=0; side<4; ++side )
    {
        for ( Int32 n=0; n<m_cells; ++n )
        {
            const Int32 i = side < 2 ? ( 0 == side ? 0 : m_cells - 1 ) : n;
            const Int32 j = side < 2 ? n : ( 2 == side ? 0 : m_cells - 1 );
            const bool connected = side < 2 ? m_shape.IsConnectedX( i + ( 1 == side ? 1 : 0 ), j ) : m_shape.IsConnectedZ( i, j + ( 3 == side ? 1 : 0 ) );
            if ( !connected )
                continue;
            UInt32 previousHigh = 0;
            UInt32 previousLow = 0;
            for ( UInt32 t=0; t<=4; t+=step )
            {
                UInt32 a;
                UInt32 b;
                GetSideNode( side, t, a, b );
                const UInt32 high = GetGroundVertex( part, i, j, a, b );
                CSteppedSurfaceMeshPart::SVertex vertex = part.GetVertex( high );
                vertex.position[ 1 ] -= depth;
                const UInt32 low = m_transition ? part.AddVertex( vertex, part.GetOldHeight( high ) - depth ) : part.AddVertex( vertex );
                if ( t > 0 )
                    AddUprightQuad( part, previousLow, previousHigh, low, high, SideIsForward[ side ] );
                previousHigh = high;
                previousLow = low;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitWalls( UInt32 level, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    CSteppedSurfaceMeshPart& part = out.EditWalls( level );
    m_feet.clear();
    m_borderColumns.clear();
    for ( Int32 j=0; j<m_cells; ++j )
    {
        for ( Int32 i=0; i<m_cells; ++i )
        {
            const UInt32 firstIndex = part.GetIndexCount();
            const CSteppedSurfaceCell& cell = m_shape.GetCell( i, j );
            for ( UInt32 side=0; side<4 && cell.HasGround(); ++side )
            {
                const bool connected = side < 2 ? m_shape.IsConnectedX( i + ( 1 == side ? 1 : 0 ), j ) : m_shape.IsConnectedZ( i, j + ( 3 == side ? 1 : 0 ) );
                if ( connected )
                    continue;
                const CSteppedSurfaceCell& other = m_shape.GetCell( i + SideX[ side ], j + SideZ[ side ] );
                if ( other.HasGround() )
                {
                    // the higher cell owns the wall; of two that are equally high the one with the lower index
                    const Float32 own = ( cell.GetHeight( 0 ) + cell.GetHeight( 1 ) ) + ( cell.GetHeight( 2 ) + cell.GetHeight( 3 ) );
                    const Float32 others = ( other.GetHeight( 0 ) + other.GetHeight( 1 ) ) + ( other.GetHeight( 2 ) + other.GetHeight( 3 ) );
                    if ( own < others || ( own == others && 0 == ( side & 1 ) ) )
                        continue;
                }
                EmitEdgeWall( level, i, j, side, part );
            }
            if ( 0 == level )
            {
                CSteppedSurfaceCellRange& range = out.EditCellRange( (UInt32) i, (UInt32) j );
                range.SetWallFirstIndex( firstIndex );
                range.SetWallIndexCount( part.GetIndexCount() - firstIndex );
            }
        }
    }
    part.BeginHidden();
    EmitHiddenWalls( part );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::MakeColumn( Int32 i, Int32 j, UInt32 side, UInt32 step, CColumn& column ) const
{GUCEF_TRACE;

    UInt32 a[ 2 ];
    UInt32 b[ 2 ];
    GetSideNode( side, step, a[ 0 ], b[ 0 ] );
    GetSideNode( side ^ 1, step, a[ 1 ], b[ 1 ] );
    const Int32 cellI[ 2 ] = { i, i + SideX[ side ] };
    const Int32 cellJ[ 2 ] = { j, j + SideZ[ side ] };
    const Int32 fineX = 4 * i + (Int32) a[ 0 ];
    const Int32 fineZ = 4 * j + (Int32) b[ 0 ];
    const size_t fine = FineIndex( fineX, fineZ );
    column.SetX( ( 0.25f * (Float32) fineX + m_fineMoveX[ fine ] ) * m_cellSize );
    column.SetZ( ( 0.25f * (Float32) fineZ + m_fineMoveZ[ fine ] ) * m_cellSize );
    Float32 outX = 0.0f;
    Float32 outZ = 0.0f;
    Float32 amplitude = 0.0f;
    GetLineNormal( fineX, fineZ, (Float32) SideX[ side ], (Float32) SideZ[ side ], outX, outZ, amplitude );
    column.SetOutX( outX );
    column.SetOutZ( outZ );
    column.SetAmplitude( amplitude );
    column.SetIsVoid( !m_shape.GetCell( cellI[ 1 ], cellJ[ 1 ] ).HasGround() );
    column.SetFirstVertex( 0 );
    column.SetRows( 0 );
    column.SetEmittedSide( 2 );

    const bool isCorner = 0 == step || 4 == step;
    const Int32 cornerI = i + ( 4 == a[ 0 ] ? 1 : 0 );
    const Int32 cornerJ = j + ( 4 == b[ 0 ] ? 1 : 0 );
    const UInt8* groups = m_shape.GetGroups( isCorner ? cornerI : i, isCorner ? cornerJ : j );
    for ( UInt32 n=0; n<2; ++n )
    {
        if ( 1 == n && column.IsVoid() )
        {
            column.SetHeight( 1, column.GetHeight( 0 ) - m_settings.GetVoidDepth() );
            column.SetOldHeight( 1, column.GetOldHeight( 0 ) - m_settings.GetVoidDepth() );
            column.SetOcclusion( 1, 0.0f );
            column.SetLowest( 1, NoHeight );
            column.SetHighest( 1, NoHeight );
            column.SetLiquid( 1, NoHeight );
            break;
        }
        const size_t place = GetNodeIndex( cellI[ n ], cellJ[ n ], a[ n ], b[ n ] );
        const CNode& node = m_nodes[ place ];
        column.SetHeight( n, node.GetHeight() );
        column.SetOldHeight( n, node.GetOldHeight() );

        // the cells that lie on this side of the column
        CSteppedSurfaceCellIndex cells[ 4 ];
        UInt32 cellCount = 0;
        if ( isCorner )
        {
            const UInt8 group = groups[ place & 3 ];
            for ( UInt32 q=0; q<4; ++q )
            {
                if ( groups[ q ] != group )
                    continue;
                cells[ cellCount ].Set( cornerI - 1 + (Int32) ( q & 1 ), cornerJ - 1 + (Int32) ( q >> 1 ) );
                ++cellCount;
            }
            column.SetOcclusion( n, m_occlusion[ place ] );
        }
        else
        {
            cells[ 0 ].Set( cellI[ n ], cellJ[ n ] );
            cellCount = 1;
            const size_t from = GetNodeIndex( cellI[ n ], cellJ[ n ], side < 2 ? a[ n ] : 0, side < 2 ? 0 : b[ n ] );
            const size_t to = GetNodeIndex( cellI[ n ], cellJ[ n ], side < 2 ? a[ n ] : 4, side < 2 ? 4 : b[ n ] );
            column.SetOcclusion( n, MATH::Lerp< Float32 >( m_occlusion[ from ], m_occlusion[ to ], 0.25f * (Float32) step ) );
        }
        column.SetLowest( n, -NoHeight );
        column.SetHighest( n, NoHeight );
        column.SetLiquid( n, NoHeight );
        for ( UInt32 c=0; c<cellCount; ++c )
        {
            const CSteppedSurfaceCell& cell = m_shape.GetCell( cells[ c ].GetI(), cells[ c ].GetJ() );
            for ( UInt32 k=0; k<4; ++k )
            {
                column.SetLowest( n, Smaller( column.GetLowest( n ), cell.GetHeight( k ) ) );
                column.SetHighest( n, Larger( column.GetHighest( n ), cell.GetHeight( k ) ) );
            }
            if ( 0 != cell.GetLiquidType() )
                column.SetLiquid( n, Larger( column.GetLiquid( n ), cell.GetLiquidHeight() ) );
        }
    }

    const size_t corner = (size_t) j * ( m_cells + 1 ) + i;
    const Float32 u = 0.25f * (Float32) a[ 0 ];
    const Float32 v = 0.25f * (Float32) b[ 0 ];
    column.SetVariation( MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( m_variation[ corner ], m_variation[ corner + 1 ], u ),
                            MATH::Lerp< Float32 >( m_variation[ corner + m_cells + 1 ], m_variation[ corner + m_cells + 2 ], u ), v ) );
}

/*-------------------------------------------------------------------------*/

Float32
CSteppedSurfaceMesher::GetWallShape( Float32 worldX, Float32 worldZ, Float32 y, Float32 low, Float32 high, Float32 recedeBelow, Float32 recedeAbove, Float32 leanAbove ) const
{GUCEF_TRACE;

    const Float32 inward = SmoothStep( ( recedeBelow - y ) / 0.7f ) * SmoothStep( ( y - recedeAbove ) / 0.5f );
    const Float32 outward = SmoothStep( ( high - y ) / 0.5f ) * SmoothStep( ( y - low ) / 0.5f ) * SmoothStep( y - leanAbove );
    if ( inward <= 0.0f && outward <= 0.0f )
        return 0.0f;
    const Float32 count = (Float32) CSteppedSurfaceSettings::StrataCount;
    Float32 place = y / m_settings.GetStrataPeriod();
    place = ( place - floorf( place ) ) * count;
    const UInt32 entry = (UInt32) place;
    const Float32 strata = MATH::Lerp< Float32 >( m_settings.GetStrata( entry ), m_settings.GetStrata( entry + 1 ), SmoothStep( place - (Float32) entry ) );
    const Float32 frequency = 1.0f / m_settings.GetWallNoiseWavelength();
    const Float32 noise = m_detailNoise.Noise3D( worldX * frequency, y * frequency, worldZ * frequency );
    const Float32 shape = MATH::Clamp< Float32 >( 0.6f * strata + 0.6f * noise, -1.0f, 1.0f );
    // low walls are plain slabs
    const Float32 scale = MATH::Clamp< Float32 >( high - low - 1.0f, 0.0f, 1.0f ) * m_half;
    return shape > 0.0f ? shape * outward * scale * m_settings.GetWallOutward() : shape * inward * scale * m_settings.GetWallInward();
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitColumn( UInt32 level, UInt32 highSide, CColumn& column, CSteppedSurfaceMeshPart& part ) const
{GUCEF_TRACE;

    const UInt32 lowSide = 1 - highSide;
    const Float32 high = column.GetHeight( highSide );
    const Float32 low = column.GetHeight( lowSide );
    const Float32 span = high - low;
    column.SetEmittedSide( highSide );
    column.SetFirstVertex( part.GetVertexCount() );
    column.SetRows( 0 );
    if ( span > 0.0f )
    {
        const Float32 rows = ceilf( span / ( m_settings.GetWallRowHeight() * (Float32) ( 1 << level ) ) );
        column.SetRows( rows < (Float32) MaxWallRows ? (UInt32) rows : MaxWallRows );
        if ( column.GetRows() < 2 && span > 0.1f )
            column.SetRows( 2 );
    }
    else if ( m_transition && column.GetOldHeight( 0 ) != column.GetOldHeight( 1 ) )
        column.SetRows( 1 );

    const Float32 sign = 0 == highSide ? 1.0f : -1.0f;
    const Float32 outX = column.GetOutX() * sign;
    const Float32 outZ = column.GetOutZ() * sign;
    const Float32 worldX = (Float32) m_firstCellX * m_cellSize + column.GetX();
    const Float32 worldZ = (Float32) m_firstCellZ * m_cellSize + column.GetZ();
    const Float32 recedeBelow = Smaller( high, column.GetLowest( highSide ) - GroundMargin );
    const Float32 recedeAbove = Larger( low, column.GetLiquid( lowSide ) + 0.1f );
    const Float32 leanAbove = Larger( low, column.GetHighest( lowSide ) + GroundMargin + m_settings.GetWallClearHeight() );
    for ( UInt32 row=0; row<=column.GetRows(); ++row )
    {
        const Float32 share = column.GetRows() > 0 ? (Float32) row / (Float32) column.GetRows() : 1.0f;
        // both ends are the exact heights of the two grounds
        const Float32 y = 0 == row ? low : ( row == column.GetRows() ? high : MATH::Lerp< Float32 >( low, high, share ) );
        Float32 move = 0.0f;
        Float32 slopeAlong = 0.0f;
        Float32 slopeUp = 0.0f;
        if ( column.GetAmplitude() > 0.0f && column.GetRows() > 1 )
        {
            const Float32 delta = 0.2f;
            const Float32 shape = GetWallShape( worldX, worldZ, y, low, high, recedeBelow, recedeAbove, leanAbove );
            slopeUp = ( GetWallShape( worldX, worldZ, y + delta, low, high, recedeBelow, recedeAbove, leanAbove ) - shape ) * column.GetAmplitude() / delta;
            slopeAlong = ( GetWallShape( worldX - outZ * delta, worldZ + outX * delta, y, low, high, recedeBelow, recedeAbove, leanAbove ) - shape ) * column.GetAmplitude() / delta;
            if ( row > 0 && row < column.GetRows() )
                move = shape * column.GetAmplitude();
        }
        CSteppedSurfaceMeshPart::SVertex vertex;
        SetPosition( vertex, column.GetX() + Quantize( outX * move ), y, column.GetZ() + Quantize( outZ * move ) );
        SetNormal( vertex.normal, outX + outZ * slopeAlong, -slopeUp, outZ - outX * slopeAlong );
        const Float32 recess = move < 0.0f ? -move / m_half : 0.0f;
        vertex.values[ 0 ] = ToByte( MATH::Lerp< Float32 >( column.GetOcclusion( lowSide ), column.GetOcclusion( highSide ), share ) * ( 1.0f - 0.5f * recess ) );
        vertex.values[ 1 ] = 0;
        vertex.values[ 2 ] = ToByte( share );
        vertex.values[ 3 ] = ToByte( column.GetVariation() );
        if ( m_transition )
        {
            const Float32 oldLow = column.GetOldHeight( lowSide );
            const Float32 oldHigh = column.GetOldHeight( highSide );
            part.AddVertex( vertex, 0 == row && column.GetRows() > 0 ? oldLow : ( row == column.GetRows() ? oldHigh : MATH::Lerp< Float32 >( oldLow, oldHigh, share ) ) );
        }
        else
            part.AddVertex( vertex );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitStrip( const CColumn& from, const CColumn& to, bool forward, CSteppedSurfaceMeshPart& part ) const
{GUCEF_TRACE;

    UInt32 f = 0;
    UInt32 t = 0;
    while ( f < from.GetRows() || t < to.GetRows() )
    {
        // the side whose next row is lower goes first
        const bool advanceFrom = t >= to.GetRows() || ( f < from.GetRows() && ( f + 1 ) * to.GetRows() <= ( t + 1 ) * from.GetRows() );
        const UInt32 a = from.GetFirstVertex() + f;
        const UInt32 c = to.GetFirstVertex() + t;
        const UInt32 b = advanceFrom ? a + 1 : c + 1;
        if ( forward )
            part.AddTriangle( a, b, c );
        else
            part.AddTriangle( a, c, b );
        if ( advanceFrom )
            ++f;
        else
            ++t;
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitEdgeWall( UInt32 level, Int32 i, Int32 j, UInt32 side, CSteppedSurfaceMeshPart& part )
{GUCEF_TRACE;

    CColumn columns[ 9 ];
    UInt32 columnCount = 0;
    const UInt32 stepSize = 0 == level ? 1 : 2;
    for ( UInt32 step=0; step<=4; step+=stepSize )
    {
        CColumn& column = columns[ columnCount ];
        MakeColumn( i, j, side, step, column );
        if ( columnCount > 0 )
        {
            // where the two grounds cross between two columns there is one more, without height
            const CColumn previous = columns[ columnCount - 1 ];
            const Float32 before = previous.GetHeight( 0 ) - previous.GetHeight( 1 );
            const Float32 after = column.GetHeight( 0 ) - column.GetHeight( 1 );
            if ( ( before > 0.0f && after < 0.0f ) || ( before < 0.0f && after > 0.0f ) )
            {
                const Float32 place = before / ( before - after );
                columns[ columnCount + 1 ] = column;
                const Float32 change[ 2 ] = { column.GetOldHeight( 0 ) - column.GetHeight( 0 ), column.GetOldHeight( 1 ) - column.GetHeight( 1 ) };
                column.SetX( MATH::Lerp< Float32 >( previous.GetX(), column.GetX(), place ) );
                column.SetZ( MATH::Lerp< Float32 >( previous.GetZ(), column.GetZ(), place ) );
                column.SetAmplitude( 0.0f );
                column.SetHeight( 0, MATH::Lerp< Float32 >( previous.GetHeight( 0 ), column.GetHeight( 0 ), place ) );
                column.SetHeight( 1, column.GetHeight( 0 ) );
                for ( UInt32 n=0; n<2; ++n )
                {
                    // from the changes, so that ground without a change keeps its height
                    column.SetOldHeight( n, column.GetHeight( n ) + MATH::Lerp< Float32 >( previous.GetOldHeight( n ) - previous.GetHeight( n ), change[ n ], place ) );
                    column.SetOcclusion( n, MATH::Lerp< Float32 >( previous.GetOcclusion( n ), column.GetOcclusion( n ), place ) );
                }
                ++columnCount;
            }
        }
        ++columnCount;
    }

    for ( UInt32 n=0; n+1<columnCount; ++n )
    {
        CColumn& from = columns[ n ];
        CColumn& to = columns[ n + 1 ];
        Float32 difference = ( from.GetHeight( 0 ) - from.GetHeight( 1 ) ) + ( to.GetHeight( 0 ) - to.GetHeight( 1 ) );
        if ( 0.0f == difference && m_transition )
        {
            const Float32 oldFrom = from.GetOldHeight( 0 ) - from.GetOldHeight( 1 );
            const Float32 oldTo = to.GetOldHeight( 0 ) - to.GetOldHeight( 1 );
            difference = 0.0f != oldFrom ? oldFrom : oldTo;
        }
        if ( 0.0f == difference )
            continue;
        const UInt32 highSide = difference > 0.0f ? 0 : 1;
        if ( from.GetEmittedSide() != highSide )
            EmitColumn( level, highSide, from, part );
        EmitColumn( level, highSide, to, part );
        const bool forward = SideIsForward[ side ] == ( 0 == highSide );
        EmitStrip( from, to, forward, part );
        if ( !from.IsVoid() )
        {
            CFoot foot;
            foot.SetVertex( 0, forward ? from.GetFirstVertex() : to.GetFirstVertex() );
            foot.SetVertex( 1, forward ? to.GetFirstVertex() : from.GetFirstVertex() );
            m_feet.push_back( foot );
        }

        // the end of the wall on the border of the chunk
        const Int32 along = side < 2 ? j : i;
        for ( UInt32 end=0; end<2; ++end )
        {
            const CColumn& column = 0 == end ? from : to;
            const bool onBorder = 0 == end ? 0 == n && 0 == along : n + 2 == columnCount && m_cells - 1 == along;
            if ( !onBorder || 0 == column.GetRows() )
                continue;
            CBorderColumn border;
            border.SetFirstVertex( column.GetFirstVertex() );
            border.SetRows( column.GetRows() );
            border.SetInX( 0 == highSide ? -column.GetOutX() : column.GetOutX() );
            border.SetInZ( 0 == highSide ? -column.GetOutZ() : column.GetOutZ() );
            m_borderColumns.push_back( border );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitHiddenWalls( CSteppedSurfaceMeshPart& part ) const
{GUCEF_TRACE;

    const Float32 depth = m_settings.GetFootDepth();
    for ( size_t n=0; n<m_feet.size() && depth > 0.0f; ++n )
    {
        UInt32 low[ 2 ];
        for ( UInt32 k=0; k<2; ++k )
        {
            const UInt32 high = m_feet[ n ].GetVertex( k );
            CSteppedSurfaceMeshPart::SVertex vertex = part.GetVertex( high );
            vertex.position[ 1 ] -= depth;
            low[ k ] = m_transition ? part.AddVertex( vertex, part.GetOldHeight( high ) - depth ) : part.AddVertex( vertex );
        }
        AddUprightQuad( part, low[ 0 ], m_feet[ n ].GetVertex( 0 ), low[ 1 ], m_feet[ n ].GetVertex( 1 ), true );
    }

    // a flap that runs into the wall, seen from both sides
    const Float32 width = 0.3f * m_half;
    for ( size_t n=0; n<m_borderColumns.size() && m_settings.GetSkirtDepth() > 0.0f; ++n )
    {
        const CBorderColumn& border = m_borderColumns[ n ];
        const UInt32 first = part.GetVertexCount();
        for ( UInt32 row=0; row<=border.GetRows(); ++row )
        {
            CSteppedSurfaceMeshPart::SVertex vertex = part.GetVertex( border.GetFirstVertex() + row );
            vertex.position[ 0 ] += border.GetInX() * width;
            vertex.position[ 2 ] += border.GetInZ() * width;
            if ( m_transition )
                part.AddVertex( vertex, part.GetOldHeight( border.GetFirstVertex() + row ) );
            else
                part.AddVertex( vertex );
        }
        for ( UInt32 row=0; row<border.GetRows(); ++row )
        {
            AddUprightQuad( part, border.GetFirstVertex() + row, border.GetFirstVertex() + row + 1, first + row, first + row + 1, true );
            AddUprightQuad( part, border.GetFirstVertex() + row, border.GetFirstVertex() + row + 1, first + row, first + row + 1, false );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::UpdateCellBoxes( CSteppedSurfaceMesh& out ) const
{GUCEF_TRACE;

    for ( UInt32 j=0; j<(UInt32) m_cells; ++j )
    {
        for ( UInt32 i=0; i<(UInt32) m_cells; ++i )
        {
            CSteppedSurfaceCellRange& range = out.EditCellRange( i, j );
            bool isFirst = true;
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                const CSteppedSurfaceMeshPart& part = 0 == kind ? out.GetGround( 0 ) : out.GetWalls( 0 );
                const UInt32 firstIndex = 0 == kind ? range.GetGroundFirstIndex() : range.GetWallFirstIndex();
                const UInt32 indexCount = 0 == kind ? range.GetGroundIndexCount() : range.GetWallIndexCount();
                for ( UInt32 n=0; n<indexCount; ++n )
                {
                    range.AddToBox( part.GetVertex( part.GetIndex( firstIndex + n ) ).position, isFirst );
                    isFirst = false;
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceMesher::IsLiquidJoined( Int32 i, Int32 j, Int32 otherI, Int32 otherJ ) const
{GUCEF_TRACE;

    const CSteppedSurfaceCell& cell = m_shape.GetCell( i, j );
    const CSteppedSurfaceCell& other = m_shape.GetCell( otherI, otherJ );
    const Float32 difference = cell.GetLiquidHeight() - other.GetLiquidHeight();
    const Float32 step = m_settings.GetLiquidStep();
    return 0 != cell.GetLiquidType() && cell.GetLiquidType() == other.GetLiquidType() && difference <= step && -difference <= step;
}

/*-------------------------------------------------------------------------*/

Float32
CSteppedSurfaceMesher::GetLiquidHeight( Int32 i, Int32 j, UInt32 a, UInt32 b ) const
{GUCEF_TRACE;

    const Float32 own = m_shape.GetCell( i, j ).GetLiquidHeight();
    if ( 2 == a && 2 == b )
        return own;
    if ( 2 == a || 2 == b )
    {
        const Int32 otherI = i + ( 0 == a ? -1 : ( 4 == a ? 1 : 0 ) );
        const Int32 otherJ = j + ( 0 == b ? -1 : ( 4 == b ? 1 : 0 ) );
        return IsLiquidJoined( i, j, otherI, otherJ ) ? 0.5f * ( own + m_shape.GetCell( otherI, otherJ ).GetLiquidHeight() ) : own;
    }

    // the mean of the cells that are joined to this one around the corner
    const Int32 firstI = i - ( 0 == a ? 1 : 0 );
    const Int32 firstJ = j - ( 0 == b ? 1 : 0 );
    const UInt32 start = (UInt32) ( i - firstI ) + 2 * (UInt32) ( j - firstJ );
    UInt32 reached = (UInt32) 1 << start;
    for ( UInt32 pass=0; pass<3; ++pass )
    {
        for ( UInt32 q=0; q<4; ++q )
        {
            if ( 0 == ( reached & ( (UInt32) 1 << q ) ) )
                continue;
            for ( UInt32 bit=1; bit<3; ++bit )
            {
                const UInt32 other = q ^ bit;
                if ( IsLiquidJoined( firstI + (Int32) ( q & 1 ), firstJ + (Int32) ( q >> 1 ), firstI + (Int32) ( other & 1 ), firstJ + (Int32) ( other >> 1 ) ) )
                    reached |= (UInt32) 1 << other;
            }
        }
    }
    Float32 sum = 0.0f;
    Float32 count = 0.0f;
    for ( UInt32 q=0; q<4; ++q )
    {
        if ( 0 != ( reached & ( (UInt32) 1 << q ) ) )
        {
            sum += m_shape.GetCell( firstI + (Int32) ( q & 1 ), firstJ + (Int32) ( q >> 1 ) ).GetLiquidHeight();
            count += 1.0f;
        }
    }
    return sum / count;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitLiquidCell( Int32 i, Int32 j, CSteppedSurfaceMeshPart& part ) const
{GUCEF_TRACE;

    const CSteppedSurfaceCell& cell = m_shape.GetCell( i, j );
    UInt32 vertices[ 9 ];
    for ( UInt32 n=0; n<9; ++n )
    {
        const UInt32 a = 2 * ( n % 3 );
        const UInt32 b = 2 * ( n / 3 );
        const Int32 fineX = 4 * i + (Int32) a;
        const Int32 fineZ = 4 * j + (Int32) b;
        const size_t fine = FineIndex( fineX, fineZ );
        const Float32 height = GetLiquidHeight( i, j, a, b );
        CSteppedSurfaceMeshPart::SVertex vertex;
        SetPosition( vertex, ( 0.25f * (Float32) fineX + m_fineMoveX[ fine ] ) * m_cellSize, height, ( 0.25f * (Float32) fineZ + m_fineMoveZ[ fine ] ) * m_cellSize );
        SetNormal( vertex.normal, 0.0f, 1.0f, 0.0f );
        SetVertexValues( i, j, a, b, vertex.values );
        vertex.values[ 2 ] = ToByte( ( height - m_nodes[ GetNodeIndex( i, j, a, b ) ].GetHeight() ) * 32.0f / 255.0f );
        vertex.values[ 3 ] = cell.GetLiquidDirection();
        vertices[ n ] = part.AddVertex( vertex );
    }
    for ( UInt32 n=0; n<4; ++n )
    {
        const UInt32 v = ( n & 1 ) + 3 * ( n >> 1 );
        EmitQuad( part, vertices[ v ], vertices[ v + 1 ], vertices[ v + 3 ], vertices[ v + 4 ] );
    }

    // falls to lower cells of the same liquid
    for ( UInt32 side=0; side<4; ++side )
    {
        const Int32 otherI = i + SideX[ side ];
        const Int32 otherJ = j + SideZ[ side ];
        const CSteppedSurfaceCell& other = m_shape.GetCell( otherI, otherJ );
        if ( other.GetLiquidType() != cell.GetLiquidType() || !( other.GetLiquidHeight() < cell.GetLiquidHeight() ) || IsLiquidJoined( i, j, otherI, otherJ ) )
            continue;
        UInt32 previousHigh = 0;
        UInt32 previousLow = 0;
        for ( UInt32 step=0; step<=4; step+=2 )
        {
            UInt32 a;
            UInt32 b;
            GetSideNode( side, step, a, b );
            CSteppedSurfaceMeshPart::SVertex vertex = part.GetVertex( vertices[ a / 2 + 3 * ( b / 2 ) ] );
            SetNormal( vertex.normal, (Float32) SideX[ side ], 0.0f, (Float32) SideZ[ side ] );
            const UInt32 high = part.AddVertex( vertex );
            GetSideNode( side ^ 1, step, a, b );
            vertex.position[ 1 ] = GetLiquidHeight( otherI, otherJ, a, b );
            const UInt32 low = part.AddVertex( vertex );
            if ( step > 0 )
                AddUprightQuad( part, previousLow, previousHigh, low, high, SideIsForward[ side ] );
            previousHigh = high;
            previousLow = low;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitLiquids( CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    CSteppedSurfaceMeshPart& part = out.EditLiquids();
    // one range per type, in ascending order
    UInt32 type = 0;
    for ( ;; )
    {
        UInt32 next = 256;
        for ( Int32 j=0; j<m_cells; ++j )
        {
            for ( Int32 i=0; i<m_cells; ++i )
            {
                const UInt32 candidate = m_shape.GetCell( i, j ).GetLiquidType();
                if ( candidate > type && candidate < next )
                    next = candidate;
            }
        }
        if ( 256 == next )
            break;
        type = next;
        CSteppedSurfaceLiquidRange range;
        range.SetLiquidType( (UInt8) type );
        range.SetFirstIndex( part.GetIndexCount() );
        for ( Int32 j=0; j<m_cells; ++j )
        {
            for ( Int32 i=0; i<m_cells; ++i )
            {
                if ( m_shape.GetCell( i, j ).GetLiquidType() == type )
                    EmitLiquidCell( i, j, part );
            }
        }
        range.SetIndexCount( part.GetIndexCount() - range.GetFirstIndex() );
        out.AddLiquidRange( range );
    }
    part.BeginHidden();
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitDeckBox( const Float32* corners, UInt32 sides, UInt8 mark, CSteppedSurfaceMeshPart& part ) const
{GUCEF_TRACE;

    // corners: four below and four above, each in the order ( x0, z0 ), ( x0, z1 ), ( x1, z1 ), ( x1, z0 )
    static const UInt8 faces[ 6 ][ 4 ] = { { 4, 5, 6, 7 }, { 0, 3, 2, 1 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 }, { 3, 0, 4, 7 }, { 1, 2, 6, 5 } };
    for ( UInt32 f=0; f<6; ++f )
    {
        // the first two faces are the top and the bottom, the others the sides in the order of the sides of a cell
        if ( f >= 2 && 0 == ( sides & ( (UInt32) 1 << ( f - 2 ) ) ) )
            continue;
        const Float32* p[ 4 ];
        for ( UInt32 n=0; n<4; ++n )
            p[ n ] = corners + 3 * faces[ f ][ n ];
        Float32 d[ 2 ][ 3 ];
        for ( UInt32 axis=0; axis<3; ++axis )
        {
            d[ 0 ][ axis ] = p[ 2 ][ axis ] - p[ 0 ][ axis ];
            d[ 1 ][ axis ] = p[ 3 ][ axis ] - p[ 1 ][ axis ];
        }
        CSteppedSurfaceMeshPart::SVertex vertex;
        SetNormal( vertex.normal, d[ 0 ][ 1 ] * d[ 1 ][ 2 ] - d[ 0 ][ 2 ] * d[ 1 ][ 1 ], d[ 0 ][ 2 ] * d[ 1 ][ 0 ] - d[ 0 ][ 0 ] * d[ 1 ][ 2 ], d[ 0 ][ 0 ] * d[ 1 ][ 1 ] - d[ 0 ][ 1 ] * d[ 1 ][ 0 ] );
        vertex.values[ 0 ] = 255;
        vertex.values[ 1 ] = 0;
        vertex.values[ 2 ] = mark;
        vertex.values[ 3 ] = 0;
        UInt32 first = part.GetVertexCount();
        for ( UInt32 n=0; n<4; ++n )
        {
            SetPosition( vertex, p[ n ][ 0 ], p[ n ][ 1 ], p[ n ][ 2 ] );
            if ( m_transition )
                part.AddVertex( vertex, vertex.position[ 1 ] );
            else
                part.AddVertex( vertex );
        }
        part.AddTriangle( first, first + 1, first + 2 );
        part.AddTriangle( first, first + 2, first + 3 );
    }
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesher::EmitDecks( const CSteppedSurfaceView& view, CSteppedSurfaceMesh& out )
{GUCEF_TRACE;

    // the two corners of a cell on each side, and those of the neighbour at the same places
    static const UInt8 ownCorner[ 4 ][ 2 ] = { { 0, 2 }, { 1, 3 }, { 0, 1 }, { 2, 3 } };
    static const UInt8 otherCorner[ 4 ][ 2 ] = { { 1, 3 }, { 0, 2 }, { 2, 3 }, { 0, 1 } };
    // corner heights in the order of the boxes
    static const UInt8 boxCorner[ 4 ] = { 0, 2, 3, 1 };
    static const UInt8 boxX[ 4 ] = { 0, 0, 1, 1 };
    static const UInt8 boxZ[ 4 ] = { 0, 1, 1, 0 };

    CSteppedSurfaceMeshPart& part = out.EditDeckMesh();
    const Float32 thickness = m_settings.GetDeckThickness();
    const Float32 beamWidth = 0.5f * m_settings.GetDeckBeamWidth();
    const Float32 beamHeight = m_settings.GetDeckBeamHeight();
    for ( UInt32 n=0; n<view.GetDeckCount(); ++n )
    {
        const CSteppedSurfaceView::SDeckCell& deck = view.GetDeck( n );
        const Int32 i = deck.cellX - m_firstCellX;
        const Int32 j = deck.cellZ - m_firstCellZ;
        if ( i < 0 || j < 0 || i >= m_cells || j >= m_cells )
            continue;
        CSteppedSurfaceDeck entry;
        entry.SetI( (UInt32) i );
        entry.SetJ( (UInt32) j );
        for ( UInt32 c=0; c<4; ++c )
            entry.SetHeight( c, (Float32) deck.cornerHeights[ c ] * view.GetHeightStep() );
        out.AddDeck( entry );

        // a side is open where the deck goes on or meets ground of the same height
        UInt32 closedSides = 0;
        for ( UInt32 side=0; side<4; ++side )
        {
            bool open = false;
            for ( UInt32 m=0; m<view.GetDeckCount() && !open; ++m )
            {
                const CSteppedSurfaceView::SDeckCell& other = view.GetDeck( m );
                open = other.cellX == deck.cellX + SideX[ side ] && other.cellZ == deck.cellZ + SideZ[ side ] &&
                       other.cornerHeights[ otherCorner[ side ][ 0 ] ] == deck.cornerHeights[ ownCorner[ side ][ 0 ] ] &&
                       other.cornerHeights[ otherCorner[ side ][ 1 ] ] == deck.cornerHeights[ ownCorner[ side ][ 1 ] ];
            }
            const CSteppedSurfaceCell& ground = m_shape.GetCell( i + SideX[ side ], j + SideZ[ side ] );
            if ( !open && ground.HasGround() )
            {
                const Float32 first = ground.GetHeight( otherCorner[ side ][ 0 ] ) - entry.GetHeight( ownCorner[ side ][ 0 ] );
                const Float32 second = ground.GetHeight( otherCorner[ side ][ 1 ] ) - entry.GetHeight( ownCorner[ side ][ 1 ] );
                open = first * first <= 0.0625f && second * second <= 0.0625f;
            }
            if ( !open )
                closedSides |= (UInt32) 1 << side;
        }

        Float32 corners[ 24 ];
        for ( UInt32 c=0; c<4; ++c )
        {
            for ( UInt32 up=0; up<2; ++up )
            {
                Float32* p = corners + 3 * ( c + 4 * up );
                p[ 0 ] = (Float32) ( i + boxX[ c ] ) * m_cellSize;
                p[ 1 ] = entry.GetHeight( boxCorner[ c ] ) - ( 0 == up ? thickness : 0.0f );
                p[ 2 ] = (Float32) ( j + boxZ[ c ] ) * m_cellSize;
            }
        }
        EmitDeckBox( corners, closedSides, 0, part );
        for ( UInt32 side=0; side<4 && beamWidth > 0.0f && beamHeight > 0.0f; ++side )
        {
            if ( 0 == ( closedSides & ( (UInt32) 1 << side ) ) )
                continue;
            for ( UInt32 c=0; c<4; ++c )
            {
                Float32 u = (Float32) boxX[ c ];
                Float32 v = (Float32) boxZ[ c ];
                if ( 0 == side ) u *= beamWidth;
                if ( 1 == side ) u = 1.0f - ( 1.0f - u ) * beamWidth;
                if ( 2 == side ) v *= beamWidth;
                if ( 3 == side ) v = 1.0f - ( 1.0f - v ) * beamWidth;
                const Float32 height = MATH::Lerp< Float32 >( MATH::Lerp< Float32 >( entry.GetHeight( 0 ), entry.GetHeight( 1 ), u ), MATH::Lerp< Float32 >( entry.GetHeight( 2 ), entry.GetHeight( 3 ), u ), v );
                for ( UInt32 up=0; up<2; ++up )
                {
                    Float32* p = corners + 3 * ( c + 4 * up );
                    p[ 0 ] = ( (Float32) i + u ) * m_cellSize;
                    p[ 1 ] = 0 == up ? height : height + beamHeight;
                    p[ 2 ] = ( (Float32) j + v ) * m_cellSize;
                }
            }
            EmitDeckBox( corners, 15, 255, part );
        }
    }
    part.BeginHidden();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
