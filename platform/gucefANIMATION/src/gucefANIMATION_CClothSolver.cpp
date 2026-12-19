/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CClothSolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The compliance of a constraint with stiffness 0, in the units of XPBD for unit masses */
const Float32 CClothSolver::MaxCompliance = 1.0e-5f;

typedef CClothSolver::TVector TVector;
typedef CClothSolver::TQuaternion TQuaternion;

static const Float32 Epsilon = 1.0e-9f;
static const UInt32 NoBone = 0xFFFFFFFFu;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The product of the components */
TVector
Scaled( const TVector& a, const TVector& b ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return TVector( a.x * b.x, a.y * b.y, a.z * b.z );
}

/*-------------------------------------------------------------------------*/

Float32
Clamp01( Float32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

TVector
Blend( const TVector& a, const TVector& b, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return a + ( b - a ) * t;
}

/*-------------------------------------------------------------------------*/

TVector
VertexOf( const CClothDefinition::TFloat32Vector& values, UInt32 index )
{
    return TVector( values[ index * 3 ], values[ index * 3 + 1 ], values[ index * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

UInt64
EdgeKey( UInt32 a, UInt32 b )
{
    return a < b ? ( static_cast< UInt64 >( a ) << 32 ) | b : ( static_cast< UInt64 >( b ) << 32 ) | a;
}

/*-------------------------------------------------------------------------*/

/** An edge of a triangle with the vertex opposite it, or a pattern edge with its length and share */
struct SEdgeRecord
{
    UInt64 key;
    UInt32 opposite;
    Float32 length;
    Float32 share;
};

bool
RecordLess( const SEdgeRecord& a, const SEdgeRecord& b )
{
    return a.key != b.key ? a.key < b.key : a.opposite < b.opposite;
}

/*-------------------------------------------------------------------------*/

bool
CellLess( UInt64 cellA, UInt32 vertexA, UInt64 cellB, UInt32 vertexB )
{
    return cellA != cellB ? cellA < cellB : vertexA < vertexB;
}

/*-------------------------------------------------------------------------*/

UInt64
CellKey( Int32 x, Int32 y, Int32 z )
{
    const UInt64 ux = static_cast< UInt64 >( static_cast< Int64 >( x ) + 1048576 ) & 0x1FFFFF;
    const UInt64 uy = static_cast< UInt64 >( static_cast< Int64 >( y ) + 1048576 ) & 0x1FFFFF;
    const UInt64 uz = static_cast< UInt64 >( static_cast< Int64 >( z ) + 1048576 ) & 0x1FFFFF;
    return ( ux << 42 ) | ( uy << 21 ) | uz;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClothSolver::CClothSolver( void )
    : m_definition( GUCEF_NULL )
    , m_colliders()
    , m_positions()
    , m_previous()
    , m_velocities()
    , m_targetsBefore()
    , m_targets()
    , m_targetNormals()
    , m_normals()
    , m_triangleNormals()
    , m_restLocal()
    , m_bones()
    , m_weights()
    , m_edges()
    , m_bends()
    , m_kinematic()
    , m_inverseMass()
    , m_maxDistance()
    , m_animDrive()
    , m_gravityScale()
    , m_drag()
    , m_lift()
    , m_backstopDistance()
    , m_backstopRadius()
    , m_tetherCompliance()
    , m_tetherScale()
    , m_edgeLambda()
    , m_bendLambda()
    , m_cellRecords()
    , m_contact()
    , m_contactNormals()
    , m_world()
    , m_wind( 0.0f, 0.0f, 0.0f )
    , m_influences( 0 )
    , m_lastSubsteps( 0 )
    , m_stillSteps( 0 )
    , m_hasMaxDistance( false )
    , m_isAsleep( false )
    , m_isReset( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CClothSolver::HasParameter( const char* name ) const
{GUCEF_TRACE;
    return GUCEF_NULL != m_definition && CClothDefinition::InvalidIndex != m_definition->FindParameter( name );
}

/*-------------------------------------------------------------------------*/

Float32
CClothSolver::GetValue( const char* name, Float32 fallback, UInt32 vertex ) const
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_definition )
        return fallback;
    const UInt32 index = m_definition->FindParameter( name );
    if ( CClothDefinition::InvalidIndex == index )
        return fallback;
    const CClothDefinition::SParameter& parameter = m_definition->GetContent().parameters[ index ];
    if ( parameter.weightMap.IsNULLOrEmpty() )
        return parameter.low;
    const UInt32 map = m_definition->FindWeightMap( parameter.weightMap );
    if ( CClothDefinition::InvalidIndex == map )
        return parameter.low;
    return parameter.low + ( parameter.high - parameter.low ) * m_definition->GetContent().weightMaps[ map ].values[ vertex ];
}

/*-------------------------------------------------------------------------*/

Float32
CClothSolver::GetGlobal( const char* name, Float32 fallback ) const
{GUCEF_TRACE;
    const UInt32 index = GUCEF_NULL == m_definition ? CClothDefinition::InvalidIndex : m_definition->FindParameter( name );
    return CClothDefinition::InvalidIndex == index ? fallback : m_definition->GetContent().parameters[ index ].low;
}

/*-------------------------------------------------------------------------*/

bool
CClothSolver::Bind( const CClothDefinition& definition, const CSkeletonDefinition& skeleton, CORE::CString& problem )
{GUCEF_TRACE;
    m_definition = GUCEF_NULL;
    m_isReset = false;
    if ( !definition.IsValid( problem ) )
        return false;
    if ( !m_colliders.Bind( definition, skeleton, problem ) )
        return false;

    const CClothDefinition::SContent& c = definition.GetContent();
    const UInt32 vertices = definition.GetSimVertexCount();
    m_influences = c.influences;

    // the skinning: per influence the bone and the rest position in the frame of the bone
    CModelSpacePose bind;
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
    {
        problem = "the bind pose of the skeleton cannot be evaluated";
        return false;
    }
    m_bones.assign( c.simBones.size(), NoBone );
    m_weights.assign( c.simWeights.size(), 0.0f );
    m_restLocal.assign( c.simBones.size(), TVector( 0.0f, 0.0f, 0.0f ) );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        Float32 sum = 0.0f;
        for ( UInt32 i=0; i<m_influences; ++i )
            sum += c.simWeights[ v * m_influences + i ];
        for ( UInt32 i=0; i<m_influences; ++i )
        {
            const UInt32 slot = v * m_influences + i;
            const Int32 bone = skeleton.FindBone( c.boneNames[ c.simBones[ slot ] ] );
            if ( bone < 0 )
            {
                if ( c.simWeights[ slot ] > 0.0f )
                {
                    problem = "the bone \"" + c.boneNames[ c.simBones[ slot ] ] + "\" of the skinning is not in the skeleton";
                    return false;
                }
                continue;
            }
            m_bones[ slot ] = static_cast< UInt32 >( bone );
            m_weights[ slot ] = sum > 0.0f ? c.simWeights[ slot ] / sum : 0.0f;
            const TVector scale = bind.GetScale( static_cast< UInt32 >( bone ) );
            const TVector local = bind.GetRotation( static_cast< UInt32 >( bone ) ).Conjugate().Rotate( VertexOf( c.simPositions, v ) - bind.GetTranslation( static_cast< UInt32 >( bone ) ) );
            m_restLocal[ slot ] = TVector( scale.x != 0.0f ? local.x / scale.x : local.x, scale.y != 0.0f ? local.y / scale.y : local.y, scale.z != 0.0f ? local.z / scale.z : local.z );
        }
    }

    // per vertex parameters
    m_definition = &definition;
    m_hasMaxDistance = HasParameter( "maxDistance" );
    m_kinematic.assign( vertices, 0.0f );
    m_inverseMass.assign( vertices, 1.0f );
    m_maxDistance.assign( vertices, -1.0f );
    m_animDrive.assign( vertices, 0.0f );
    m_gravityScale.assign( vertices, 1.0f );
    m_drag.assign( vertices, 0.0f );
    m_lift.assign( vertices, 0.0f );
    m_backstopDistance.assign( vertices, 0.0f );
    m_backstopRadius.assign( vertices, 0.0f );
    m_tetherCompliance.assign( vertices, 0.0f );
    m_tetherScale.assign( vertices, 1.0f );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        if ( m_hasMaxDistance )
            m_maxDistance[ v ] = GetValue( "maxDistance", -1.0f, v );
        m_animDrive[ v ] = Clamp01( GetValue( "animDrive", 0.0f, v ) );
        if ( ( m_hasMaxDistance && m_maxDistance[ v ] <= 0.0f ) || m_animDrive[ v ] >= 1.0f )
        {
            m_kinematic[ v ] = 1.0f;
            m_inverseMass[ v ] = 0.0f;
        }
        m_gravityScale[ v ] = GetValue( "gravityScale", 1.0f, v );
        m_drag[ v ] = GetValue( "drag", 0.0f, v );
        m_lift[ v ] = GetValue( "lift", 0.0f, v );
        m_backstopDistance[ v ] = GetValue( "backstopDistance", 0.0f, v );
        m_backstopRadius[ v ] = GetValue( "backstopRadius", 0.0f, v );
        m_tetherCompliance[ v ] = ( 1.0f - Clamp01( GetValue( "tetherStiffness", 1.0f, v ) ) ) * MaxCompliance;
        m_tetherScale[ v ] = GetValue( "tetherScale", 1.0f, v );
    }

    BuildConstraints();

    m_positions.assign( vertices, TVector() );
    for ( UInt32 v=0; v<vertices; ++v )
        m_positions[ v ] = VertexOf( c.simPositions, v );
    m_previous = m_positions;
    m_velocities.assign( vertices, TVector( 0.0f, 0.0f, 0.0f ) );
    m_targets = m_positions;
    m_targetsBefore = m_positions;
    m_targetNormals.assign( vertices, TVector( 0.0f, 1.0f, 0.0f ) );
    m_normals.assign( vertices, TVector( 0.0f, 1.0f, 0.0f ) );
    m_triangleNormals.assign( c.simTriangles.size() / 3, TVector( 0.0f, 1.0f, 0.0f ) );
    m_contact.assign( vertices, 0 );
    m_contactNormals.assign( vertices, TVector( 0.0f, 1.0f, 0.0f ) );
    ComputeNormals( m_positions, m_normals, m_triangleNormals );
    m_targetNormals = m_normals;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::BuildConstraints( void )
{GUCEF_TRACE;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    const size_t triangles = c.simTriangles.size() / 3;

    // the edges with their opposite vertices, sorted by edge
    GUCEF::vector< SEdgeRecord > records;
    records.reserve( triangles * 3 );
    for ( size_t t=0; t<triangles; ++t )
    {
        const UInt32 v[ 3 ] = { c.simTriangles[ t * 3 ], c.simTriangles[ t * 3 + 1 ], c.simTriangles[ t * 3 + 2 ] };
        for ( UInt32 e=0; e<3; ++e )
        {
            SEdgeRecord record;
            record.key = EdgeKey( v[ e ], v[ ( e + 1 ) % 3 ] );
            record.opposite = v[ ( e + 2 ) % 3 ];
            record.length = 0.0f;
            record.share = 0.0f;
            records.push_back( record );
        }
    }
    std::sort( records.begin(), records.end(), RecordLess );

    // the pattern edges: the length in the flat pattern and how much the edge runs along the weft
    GUCEF::vector< SEdgeRecord > pattern;
    for ( size_t t=0; t<c.simPatternTriangles.size() / 3; ++t )
    {
        for ( UInt32 e=0; e<3; ++e )
        {
            const UInt32 pa = c.simPatternTriangles[ t * 3 + e ];
            const UInt32 pb = c.simPatternTriangles[ t * 3 + ( e + 1 ) % 3 ];
            const Float32 dx = c.simPatternPositions[ pb * 2 ] - c.simPatternPositions[ pa * 2 ];
            const Float32 dy = c.simPatternPositions[ pb * 2 + 1 ] - c.simPatternPositions[ pa * 2 + 1 ];
            SEdgeRecord record;
            record.key = EdgeKey( c.simPatternToSim[ pa ], c.simPatternToSim[ pb ] );
            record.opposite = 0;
            record.length = sqrtf( dx * dx + dy * dy );
            record.share = record.length > Epsilon ? ( dy * dy ) / ( record.length * record.length ) : 0.0f;
            pattern.push_back( record );
        }
    }
    std::sort( pattern.begin(), pattern.end(), RecordLess );

    m_edges.clear();
    m_bends.clear();
    size_t i = 0;
    while ( i < records.size() )
    {
        size_t j = i + 1;
        while ( j < records.size() && records[ j ].key == records[ i ].key )
            ++j;
        const UInt32 a = static_cast< UInt32 >( records[ i ].key >> 32 );
        const UInt32 b = static_cast< UInt32 >( records[ i ].key & 0xFFFFFFFFu );
        SEdge edge;
        edge.a = a;
        edge.b = b;
        edge.restLength = ( VertexOf( c.simPositions, a ) - VertexOf( c.simPositions, b ) ).GetLength();
        edge.weftShare = 0.0f;
        SEdgeRecord probe;
        probe.key = records[ i ].key;
        probe.opposite = 0;
        GUCEF::vector< SEdgeRecord >::const_iterator found = std::lower_bound( pattern.begin(), pattern.end(), probe, RecordLess );
        if ( found != pattern.end() && found->key == probe.key )
        {
            edge.restLength = found->length;
            edge.weftShare = found->share;
        }
        const Float32 warp = 0.5f * ( GetValue( "edgeStiffness", 1.0f, a ) + GetValue( "edgeStiffness", 1.0f, b ) );
        const Float32 weft = 0.5f * ( GetValue( "edgeStiffnessWeft", GetValue( "edgeStiffness", 1.0f, a ), a ) + GetValue( "edgeStiffnessWeft", GetValue( "edgeStiffness", 1.0f, b ), b ) );
        edge.compliance = ( 1.0f - Clamp01( warp + ( weft - warp ) * edge.weftShare ) ) * MaxCompliance;
        m_edges.push_back( edge );

        if ( j - i == 2 && records[ i ].opposite != records[ i + 1 ].opposite )
        {
            SBend bend;
            bend.a = records[ i ].opposite;
            bend.b = records[ i + 1 ].opposite;
            bend.restLength = ( VertexOf( c.simPositions, bend.a ) - VertexOf( c.simPositions, bend.b ) ).GetLength();
            const Float32 stiffness = 0.5f * ( GetValue( "bendingStiffness", 0.5f, bend.a ) + GetValue( "bendingStiffness", 0.5f, bend.b ) );
            bend.compliance = ( 1.0f - Clamp01( stiffness ) ) * MaxCompliance;
            m_bends.push_back( bend );
        }
        i = j;
    }
    m_edgeLambda.assign( m_edges.size(), 0.0f );
    m_bendLambda.assign( m_bends.size(), 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::ComputeTargets( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world, TVectorVector& targets ) const
{GUCEF_TRACE;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    const UInt32 vertices = static_cast< UInt32 >( targets.size() );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        TVector model( 0.0f, 0.0f, 0.0f );
        if ( 0 == m_influences )
            model = VertexOf( c.simPositions, v );
        for ( UInt32 i=0; i<m_influences; ++i )
        {
            const UInt32 slot = v * m_influences + i;
            if ( NoBone == m_bones[ slot ] || m_bones[ slot ] >= pose.GetBoneCount() || !( m_weights[ slot ] > 0.0f ) )
                continue;
            const UInt32 bone = m_bones[ slot ];
            model += ( pose.GetTranslation( bone ) + pose.GetRotation( bone ).Rotate( Scaled( pose.GetScale( bone ), m_restLocal[ slot ] ) ) ) * m_weights[ slot ];
        }
        targets[ v ] = world.position + world.rotation.Rotate( Scaled( world.scale, model ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::ComputeNormals( const TVectorVector& positions, TVectorVector& normals, TVectorVector& triangleNormals ) const
{GUCEF_TRACE;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    for ( size_t v=0; v<normals.size(); ++v )
        normals[ v ] = TVector( 0.0f, 0.0f, 0.0f );
    for ( size_t t=0; t<triangleNormals.size(); ++t )
    {
        const UInt32 a = c.simTriangles[ t * 3 ];
        const UInt32 b = c.simTriangles[ t * 3 + 1 ];
        const UInt32 d = c.simTriangles[ t * 3 + 2 ];
        const TVector area = ( positions[ b ] - positions[ a ] ).Cross( positions[ d ] - positions[ a ] );
        const Float32 length = area.GetLength();
        triangleNormals[ t ] = length > Epsilon ? area * ( 1.0f / length ) : TVector( 0.0f, 1.0f, 0.0f );
        normals[ a ] += area;
        normals[ b ] += area;
        normals[ d ] += area;
    }
    for ( size_t v=0; v<normals.size(); ++v )
    {
        const Float32 length = normals[ v ].GetLength();
        normals[ v ] = length > Epsilon ? normals[ v ] * ( 1.0f / length ) : TVector( 0.0f, 1.0f, 0.0f );
    }
}

/*-------------------------------------------------------------------------*/

TVector
CClothSolver::ToModel( const TVector& world ) const
{GUCEF_TRACE;
    const TVector local = m_world.rotation.Conjugate().Rotate( world - m_world.position );
    return TVector( m_world.scale.x != 0.0f ? local.x / m_world.scale.x : local.x,
                    m_world.scale.y != 0.0f ? local.y / m_world.scale.y : local.y,
                    m_world.scale.z != 0.0f ? local.z / m_world.scale.z : local.z );
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::Reset( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world )
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_definition )
        return;
    m_world = world;
    ComputeTargets( pose, world, m_targets );
    m_targetsBefore = m_targets;
    m_positions = m_targets;
    m_previous = m_targets;
    for ( size_t v=0; v<m_velocities.size(); ++v )
        m_velocities[ v ] = TVector( 0.0f, 0.0f, 0.0f );
    ComputeNormals( m_positions, m_normals, m_triangleNormals );
    m_targetNormals = m_normals;
    m_colliders.Update( pose, world );
    m_isAsleep = false;
    m_stillSteps = 0;
    m_isReset = true;
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::CarryWithWorld( const MATH::TFloat32Transform3D& world )
{GUCEF_TRACE;
    const Float32 linear = GetGlobal( "linearVelocityScale", 1.0f );
    const Float32 angular = GetGlobal( "angularVelocityScale", 1.0f );
    if ( linear >= 1.0f && angular >= 1.0f )
        return;
    // the motion of the world transform D( q ) = Rd ( q - pivot ) + pivot + td, taken as far as the scales say
    const TQuaternion delta = ( world.rotation * m_world.rotation.Conjugate() ).Normalized();
    const TQuaternion part = CProceduralSetup::Scale( delta, 1.0f - Clamp01( angular ) );
    const TVector pivot = m_world.position;
    const TVector shift = ( world.position - m_world.position ) * ( 1.0f - Clamp01( linear ) );
    for ( size_t v=0; v<m_positions.size(); ++v )
    {
        m_positions[ v ] = part.Rotate( m_positions[ v ] - pivot ) + pivot + shift;
        m_previous[ v ] = part.Rotate( m_previous[ v ] - pivot ) + pivot + shift;
        m_velocities[ v ] = part.Rotate( m_velocities[ v ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::SetWind( const TVector& wind )
{GUCEF_TRACE;
    m_wind = wind;
}

/*-------------------------------------------------------------------------*/

CClothColliderSet&
CClothSolver::GetColliders( void )
{GUCEF_TRACE;
    return m_colliders;
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::SelfCollide( Float32 thickness, Float32 stiffness )
{GUCEF_TRACE;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    const UInt32 vertices = static_cast< UInt32 >( m_positions.size() );
    const Float32 inverseCell = 1.0f / thickness;
    m_cellRecords.resize( vertices );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        const TVector& p = m_positions[ v ];
        m_cellRecords[ v ].cell = CellKey( static_cast< Int32 >( floorf( p.x * inverseCell ) ), static_cast< Int32 >( floorf( p.y * inverseCell ) ), static_cast< Int32 >( floorf( p.z * inverseCell ) ) );
        m_cellRecords[ v ].vertex = v;
    }
    struct SOrder
    {
        static bool Less( const SCellRecord& a, const SCellRecord& b ) { return CellLess( a.cell, a.vertex, b.cell, b.vertex ); }
    };
    std::sort( m_cellRecords.begin(), m_cellRecords.end(), SOrder::Less );

    for ( UInt32 v=0; v<vertices; ++v )
    {
        const TVector p = m_positions[ v ];
        const Int32 cx = static_cast< Int32 >( floorf( p.x * inverseCell ) );
        const Int32 cy = static_cast< Int32 >( floorf( p.y * inverseCell ) );
        const Int32 cz = static_cast< Int32 >( floorf( p.z * inverseCell ) );
        for ( Int32 dx=-1; dx<=1; ++dx )
            for ( Int32 dy=-1; dy<=1; ++dy )
                for ( Int32 dz=-1; dz<=1; ++dz )
                {
                    const UInt64 cell = CellKey( cx + dx, cy + dy, cz + dz );
                    // the first record of the cell
                    size_t low = 0;
                    size_t high = m_cellRecords.size();
                    while ( low < high )
                    {
                        const size_t mid = ( low + high ) / 2;
                        if ( m_cellRecords[ mid ].cell < cell )
                            low = mid + 1;
                        else
                            high = mid;
                    }
                    for ( size_t r=low; r<m_cellRecords.size() && m_cellRecords[ r ].cell == cell; ++r )
                    {
                        const UInt32 u = m_cellRecords[ r ].vertex;
                        if ( u <= v )
                            continue;
                        const Float32 w1 = m_inverseMass[ v ];
                        const Float32 w2 = m_inverseMass[ u ];
                        if ( w1 + w2 <= 0.0f )
                            continue;
                        const TVector offset = m_positions[ v ] - m_positions[ u ];
                        const Float32 distance = offset.GetLength();
                        if ( distance >= thickness || distance < Epsilon )
                            continue;
                        // vertices that are this close in the rest state are neighbours, not a collision
                        if ( ( VertexOf( c.simPositions, v ) - VertexOf( c.simPositions, u ) ).GetLength() < thickness )
                            continue;
                        const TVector push = offset * ( ( thickness - distance ) * stiffness / ( distance * ( w1 + w2 ) ) );
                        m_positions[ v ] += push * w1;
                        m_positions[ u ] -= push * w2;
                    }
                }
    }
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::Substep( Float32 dt, Float32 blend )
{GUCEF_TRACE;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    const UInt32 vertices = static_cast< UInt32 >( m_positions.size() );
    const Float32 gravity = GetGlobal( "gravity", 9.80665f );
    const Float32 damping = GetGlobal( "damping", 0.01f );
    const Float32 friction = Clamp01( GetGlobal( "friction", 0.2f ) );
    const Float32 thickness = GetGlobal( "collisionThickness", 0.0f );
    const Float32 selfThickness = GetGlobal( "selfCollisionThickness", 0.0f );
    const Float32 selfStiffness = Clamp01( GetGlobal( "selfCollisionStiffness", 1.0f ) );
    Float32 iterationsValue = GetGlobal( "solverIterations", 4.0f );
    iterationsValue = iterationsValue < 1.0f ? 1.0f : iterationsValue;
    const UInt32 iterations = static_cast< UInt32 >( iterationsValue );
    const Float32 inverseDt2 = 1.0f / ( dt * dt );
    const bool hasColliders = m_colliders.GetColliderCount() > 0;

    // prediction
    TVector normal( 0.0f, 1.0f, 0.0f );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        m_previous[ v ] = m_positions[ v ];
        m_contact[ v ] = 0;
        const TVector target = Blend( m_targetsBefore[ v ], m_targets[ v ], blend );
        if ( m_kinematic[ v ] > 0.0f )
        {
            m_positions[ v ] = target;
            m_velocities[ v ] = TVector( 0.0f, 0.0f, 0.0f );
            continue;
        }
        const TVector relative = m_velocities[ v ] - m_wind;
        const Float32 along = m_normals[ v ].Dot( relative );
        TVector acceleration( 0.0f, -gravity * m_gravityScale[ v ], 0.0f );
        acceleration += m_normals[ v ] * ( -m_drag[ v ] * along );
        acceleration += ( relative - m_normals[ v ] * along ) * ( m_lift[ v ] * along );
        m_velocities[ v ] += acceleration * dt;
        const Float32 keep = 1.0f - damping * dt;
        m_velocities[ v ] *= keep > 0.0f ? keep : 0.0f;
        m_positions[ v ] += m_velocities[ v ] * dt;
        if ( m_animDrive[ v ] > 0.0f )
            m_positions[ v ] += ( target - m_positions[ v ] ) * m_animDrive[ v ];
    }
    m_edgeLambda.assign( m_edgeLambda.size(), 0.0f );
    m_bendLambda.assign( m_bendLambda.size(), 0.0f );

    for ( UInt32 iteration=0; iteration<iterations; ++iteration )
    {
        for ( size_t e=0; e<m_edges.size(); ++e )
        {
            const SEdge& edge = m_edges[ e ];
            const Float32 w1 = m_inverseMass[ edge.a ];
            const Float32 w2 = m_inverseMass[ edge.b ];
            const TVector d = m_positions[ edge.a ] - m_positions[ edge.b ];
            const Float32 length = d.GetLength();
            if ( w1 + w2 <= 0.0f || length < Epsilon )
                continue;
            const Float32 alpha = edge.compliance * inverseDt2;
            const Float32 lambda = ( -( length - edge.restLength ) - alpha * m_edgeLambda[ e ] ) / ( w1 + w2 + alpha );
            m_edgeLambda[ e ] += lambda;
            const TVector direction = d * ( 1.0f / length );
            m_positions[ edge.a ] += direction * ( w1 * lambda );
            m_positions[ edge.b ] -= direction * ( w2 * lambda );
        }
        for ( size_t b=0; b<m_bends.size(); ++b )
        {
            const SBend& bend = m_bends[ b ];
            const Float32 w1 = m_inverseMass[ bend.a ];
            const Float32 w2 = m_inverseMass[ bend.b ];
            const TVector d = m_positions[ bend.a ] - m_positions[ bend.b ];
            const Float32 length = d.GetLength();
            if ( w1 + w2 <= 0.0f || length < Epsilon )
                continue;
            const Float32 alpha = bend.compliance * inverseDt2;
            const Float32 lambda = ( -( length - bend.restLength ) - alpha * m_bendLambda[ b ] ) / ( w1 + w2 + alpha );
            m_bendLambda[ b ] += lambda;
            const TVector direction = d * ( 1.0f / length );
            m_positions[ bend.a ] += direction * ( w1 * lambda );
            m_positions[ bend.b ] -= direction * ( w2 * lambda );
        }
        if ( !c.tetherStarts.empty() )
        {
            for ( UInt32 v=0; v<vertices; ++v )
            {
                for ( UInt32 t=c.tetherStarts[ v ]; t<c.tetherStarts[ v + 1 ]; ++t )
                {
                    const UInt32 anchor = c.tetherAnchors[ t ];
                    const Float32 w1 = m_inverseMass[ v ];
                    const Float32 w2 = m_inverseMass[ anchor ];
                    const TVector d = m_positions[ v ] - m_positions[ anchor ];
                    const Float32 length = d.GetLength();
                    const Float32 limit = c.tetherLengths[ t ] * m_tetherScale[ v ];
                    if ( w1 + w2 <= 0.0f || length <= limit || length < Epsilon )
                        continue;
                    const Float32 alpha = m_tetherCompliance[ v ] * inverseDt2;
                    const Float32 correction = ( length - limit ) / ( w1 + w2 + alpha );
                    const TVector direction = d * ( 1.0f / length );
                    m_positions[ v ] -= direction * ( w1 * correction );
                    m_positions[ anchor ] += direction * ( w2 * correction );
                }
            }
        }
        for ( UInt32 v=0; v<vertices; ++v )
        {
            if ( m_kinematic[ v ] > 0.0f )
                continue;
            const TVector target = Blend( m_targetsBefore[ v ], m_targets[ v ], blend );
            if ( m_maxDistance[ v ] > 0.0f )
            {
                const TVector d = m_positions[ v ] - target;
                const Float32 length = d.GetLength();
                if ( length > m_maxDistance[ v ] )
                    m_positions[ v ] = target + d * ( m_maxDistance[ v ] / length );
            }
            if ( m_backstopRadius[ v ] > 0.0f )
            {
                const TVector center = target - m_targetNormals[ v ] * ( m_backstopDistance[ v ] + m_backstopRadius[ v ] );
                const TVector d = m_positions[ v ] - center;
                const Float32 length = d.GetLength();
                if ( length < m_backstopRadius[ v ] )
                    m_positions[ v ] = center + ( length > Epsilon ? d * ( m_backstopRadius[ v ] / length ) : m_targetNormals[ v ] * m_backstopRadius[ v ] );
            }
            if ( hasColliders && m_colliders.PushOut( m_positions[ v ], thickness, normal ) )
            {
                m_contact[ v ] = 1;
                m_contactNormals[ v ] = normal;
            }
        }
    }

    if ( selfThickness > 0.0f && vertices > 1 )
        SelfCollide( selfThickness, selfStiffness );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        if ( m_kinematic[ v ] > 0.0f )
            continue;
        if ( hasColliders && m_colliders.PushOut( m_positions[ v ], thickness, normal ) )
        {
            m_contact[ v ] = 1;
            m_contactNormals[ v ] = normal;
        }
        if ( m_contact[ v ] )
        {
            // friction: the sliding along the surface is reduced, the part along the normal is kept
            const TVector moved = m_positions[ v ] - m_previous[ v ];
            const TVector along = m_contactNormals[ v ] * moved.Dot( m_contactNormals[ v ] );
            m_positions[ v ] = m_previous[ v ] + along + ( moved - along ) * ( 1.0f - friction );
        }
        m_velocities[ v ] = ( m_positions[ v ] - m_previous[ v ] ) * ( 1.0f / dt );
    }
}

/*-------------------------------------------------------------------------*/

void
CClothSolver::Step( Float32 dt, const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world )
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_definition || !( dt > 0.0f ) )
        return;
    if ( !m_isReset )
        Reset( pose, world );

    m_targetsBefore = m_targets;
    ComputeTargets( pose, world, m_targets );
    ComputeNormals( m_targets, m_targetNormals, m_triangleNormals );

    const Float32 sleepThreshold = GetGlobal( "sleepThreshold", 0.0f );
    Float32 moved = 0.0f;
    for ( size_t v=0; v<m_targets.size(); ++v )
    {
        const Float32 length = ( m_targets[ v ] - m_targetsBefore[ v ] ).GetLength();
        moved = length > moved ? length : moved;
    }
    if ( m_isAsleep )
    {
        if ( moved <= sleepThreshold * dt )
        {
            m_world = world;
            return;
        }
        m_isAsleep = false;
        m_stillSteps = 0;
    }

    CarryWithWorld( world );
    m_world = world;
    m_colliders.Update( pose, world );

    Float32 frequency = GetGlobal( "solverFrequency", 60.0f );
    frequency = frequency < 1.0f ? 1.0f : frequency;
    const UInt32 substeps = static_cast< UInt32 >( ceilf( dt * frequency ) );
    m_lastSubsteps = substeps < 1 ? 1 : substeps;
    const Float32 substep = dt / static_cast< Float32 >( m_lastSubsteps );
    for ( UInt32 s=0; s<m_lastSubsteps; ++s )
    {
        // the vertex normals of the free state serve drag, lift and the backstop of the substep
        Substep( substep, static_cast< Float32 >( s + 1 ) / static_cast< Float32 >( m_lastSubsteps ) );
    }
    ComputeNormals( m_positions, m_normals, m_triangleNormals );

    if ( sleepThreshold > 0.0f )
    {
        Float32 fastest = 0.0f;
        for ( size_t v=0; v<m_velocities.size(); ++v )
        {
            const Float32 speed = m_velocities[ v ].GetLength();
            fastest = speed > fastest ? speed : fastest;
        }
        m_stillSteps = ( fastest < sleepThreshold && moved <= sleepThreshold * dt ) ? m_stillSteps + 1 : 0;
        m_isAsleep = m_stillSteps >= 2;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CClothSolver::GetSimVertexCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_positions.size() );
}

/*-------------------------------------------------------------------------*/

const CClothSolver::TVectorVector&
CClothSolver::GetSimPositions( void ) const
{GUCEF_TRACE;
    return m_positions;
}

/*-------------------------------------------------------------------------*/

const CClothSolver::TVectorVector&
CClothSolver::GetSimNormals( void ) const
{GUCEF_TRACE;
    return m_normals;
}

/*-------------------------------------------------------------------------*/

const CClothSolver::TVectorVector&
CClothSolver::GetTargets( void ) const
{GUCEF_TRACE;
    return m_targets;
}

/*-------------------------------------------------------------------------*/

bool
CClothSolver::IsAsleep( void ) const
{GUCEF_TRACE;
    return m_isAsleep;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothSolver::GetLastSubstepCount( void ) const
{GUCEF_TRACE;
    return m_lastSubsteps;
}

/*-------------------------------------------------------------------------*/

bool
CClothSolver::ResolveRender( const TFloatVector& skinnedPositions, TFloatVector& outPositions, TFloatVector& outNormals ) const
{GUCEF_TRACE;
    return ResolveRender( skinnedPositions, TFloatVector(), outPositions, outNormals );
}

/*-------------------------------------------------------------------------*/

bool
CClothSolver::ResolveRender( const TFloatVector& skinnedPositions, const TFloatVector& skinnedNormals, TFloatVector& outPositions, TFloatVector& outNormals ) const
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_definition )
        return false;
    const CClothDefinition::SContent& c = m_definition->GetContent();
    const UInt32 count = m_definition->GetRenderVertexCount();
    if ( skinnedPositions.size() < static_cast< size_t >( count ) * 3 )
        return false;
    const bool hasNormals = skinnedNormals.size() >= static_cast< size_t >( count ) * 3;
    outPositions.assign( static_cast< size_t >( count ) * 3, 0.0f );
    outNormals.assign( static_cast< size_t >( count ) * 3, 0.0f );
    const TVector up( 0.0f, 1.0f, 0.0f );

    for ( UInt32 r=0; r<count; ++r )
    {
        const TVector skinned( skinnedPositions[ r * 3 ], skinnedPositions[ r * 3 + 1 ], skinnedPositions[ r * 3 + 2 ] );
        const TVector skinnedNormal = hasNormals ? TVector( skinnedNormals[ r * 3 ], skinnedNormals[ r * 3 + 1 ], skinnedNormals[ r * 3 + 2 ] ) : up;
        TVector position( 0.0f, 0.0f, 0.0f );
        TVector normal( 0.0f, 0.0f, 0.0f );
        if ( !c.isProxyMapping )
        {
            const UInt32 sim = c.renderToSim[ r ];
            if ( CClothDefinition::RenderKinematic == sim )
            {
                position = skinned;
                normal = skinnedNormal;
            }
            else
            {
                position = ToModel( m_positions[ sim ] );
                normal = m_world.rotation.Conjugate().Rotate( m_normals[ sim ] );
            }
        }
        else
        {
            Float32 total = 0.0f;
            for ( UInt32 e=0; e<c.proxyInfluences; ++e )
            {
                const UInt32 slot = r * c.proxyInfluences + e;
                const UInt32 triangle = c.proxyTriangles[ slot ];
                const Float32* data = &c.proxyData[ slot * CClothDefinition::ProxyDataStride ];
                const UInt32 a = c.simTriangles[ triangle * 3 ];
                const UInt32 b = c.simTriangles[ triangle * 3 + 1 ];
                const UInt32 d = c.simTriangles[ triangle * 3 + 2 ];
                const TVector onTriangle = m_positions[ a ] * data[ 0 ] + m_positions[ b ] * data[ 1 ] + m_positions[ d ] * data[ 2 ];
                TVector interpolated = m_normals[ a ] * data[ 0 ] + m_normals[ b ] * data[ 1 ] + m_normals[ d ] * data[ 2 ];
                const Float32 length = interpolated.GetLength();
                interpolated = length > Epsilon ? interpolated * ( 1.0f / length ) : m_triangleNormals[ triangle ];
                position += ToModel( onTriangle + interpolated * data[ 3 ] ) * data[ 4 ];
                normal += m_world.rotation.Conjugate().Rotate( interpolated ) * data[ 4 ];
                total += data[ 4 ];
            }
            if ( total < 1.0f )
            {
                position += skinned * ( 1.0f - total );
                normal += skinnedNormal * ( 1.0f - total );
            }
        }
        const Float32 length = normal.GetLength();
        normal = length > Epsilon ? normal * ( 1.0f / length ) : up;
        outPositions[ r * 3 ] = position.x;
        outPositions[ r * 3 + 1 ] = position.y;
        outPositions[ r * 3 + 2 ] = position.z;
        outNormals[ r * 3 ] = normal.x;
        outNormals[ r * 3 + 1 ] = normal.y;
        outNormals[ r * 3 + 2 ] = normal.z;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
