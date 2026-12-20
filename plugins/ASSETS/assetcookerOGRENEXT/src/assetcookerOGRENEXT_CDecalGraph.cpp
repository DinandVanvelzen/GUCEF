/*
 *  assetcookerOGRENEXT: the picture that the material graph of a decal makes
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#include "gucefMATERIAL_CMaterialGraphStagePlan.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHSTAGEPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H
#include "assetcookerOGRENEXT_CDecalGraph.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATERIAL::CMaterialGraph            TGraph;
typedef MATERIAL::CMaterialGraphStagePlan   TPlan;

/** The distance of the camera in front of a decal, for the graphs that read it */
static const Float32 CameraDistance = 1.0f;

/** The roughness and metalness of a graph are read at this many points along a side */
static const UInt32 SurfacePoints = 32;

/*-------------------------------------------------------------------------*/

static void
Store( const MATH::TFloat32Vector3D& from, Float32 to[ 3 ] )
{GUCEF_TRACE;

    to[ 0 ] = from.x;
    to[ 1 ] = from.y;
    to[ 2 ] = from.z;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDecalGraph::CDecalGraph( TSampler& sampler )
    : m_sampler( sampler )
    , m_graph()
    , m_evaluator( GUCEF_NULL )
    , m_context()
    , m_origin( -0.5f, 0.5f, 0.0f )
    , m_along( 1.0f, 0.0f, 0.0f )
    , m_down( 0.0f, -1.0f, 0.0f )
    , m_dependsOnPlace( false )
    , m_fixedInputs()
{GUCEF_TRACE;

    m_uvScale[ 0 ] = m_uvScale[ 1 ] = 1.0f;
    m_uvOffset[ 0 ] = m_uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CDecalGraph::~CDecalGraph()
{GUCEF_TRACE;

    GUCEF_DELETE m_evaluator;
}

/*-------------------------------------------------------------------------*/

bool
CDecalGraph::Create( const TGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF_DELETE m_evaluator;
    m_evaluator = GUCEF_NULL;
    m_fixedInputs.clear();
    TPlan plan;
    if ( !plan.Build( graph, problem ) )
        return false;
    if ( !plan.GetCustomCodeProblem().IsNULLOrEmpty() )
    {
        problem = plan.GetCustomCodeProblem();
        return false;
    }
    CORE::CString::StringVector names;
    plan.GetStageOutputs( TGraph::STAGE_PIXEL, names );
    TPlan::TNodeIdVector nodes;
    UInt32 needs = 0;
    plan.GetNodes( names, nodes, needs );
    if ( 0 != ( needs & TPlan::NEED_SCENETEXTURES ) )
    {
        problem = "it reads the scene behind the surface";
        return false;
    }

    // need, name: a table set up with aggregate initialisation
    static const struct { UInt32 need; const char* name; } fixed[] =
    {
        { TPlan::NEED_TIME, "time" }, { TPlan::NEED_CAMERAPOSITION, "camera position" }, { TPlan::NEED_VIEWMATRIX, "view matrix" }, { TPlan::NEED_SCREENPOSITION, "screen position" },
        { TPlan::NEED_PIXELDEPTH, "pixel depth" }, { TPlan::NEED_VIEWSIZE, "view size" }, { TPlan::NEED_EXPOSURE, "exposure" }, { TPlan::NEED_SUN, "sun" }, { TPlan::NEED_LIGHTVECTOR, "light vector" },
        { TPlan::NEED_INSTANCE, "instance values" }, { TPlan::NEED_PARTICLE, "particle values" }, { TPlan::NEED_DERIVATIVES, "derivatives" }
    };
    for ( size_t f=0; f<sizeof( fixed ) / sizeof( fixed[ 0 ] ); ++f )
        if ( 0 != ( needs & fixed[ f ].need ) )
            m_fixedInputs.push_back( fixed[ f ].name );
    const UInt32 place = TPlan::NEED_WORLDPOSITION | TPlan::NEED_WORLDPOSITIONNOOFFSETS | TPlan::NEED_CAMERAPOSITION | TPlan::NEED_NORMAL | TPlan::NEED_TANGENT | TPlan::NEED_OBJECTMATRIX |
                         TPlan::NEED_OBJECTBOUNDS | TPlan::NEED_VIEWMATRIX | TPlan::NEED_DECALPOSITION;
    m_graph = graph;
    m_dependsOnPlace = 0 != ( needs & place ) || ( !graph.tangentSpaceNormal && 0 != ( GetAffects() & ASSETCONVERTER::CAssetDecal::AFFECTS_NORMAL ) );
    m_evaluator = GUCEF_NEW MATERIAL::CMaterialGraphEvaluator( m_graph, m_sampler );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::SetParameter( const CORE::CString& name, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_evaluator )
        m_evaluator->SetParameter( name, values, count );
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::SetCollectionValue( UInt32 entry, const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_evaluator )
        m_evaluator->SetCollectionValue( entry, values, count );
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::SetPlace( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    // the decal shines along -z of the node with the texture along x and -y
    const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( node );
    const MATH::TFloat32Vector3D position = world.TransformPoint( MATH::TFloat32Matrix4D::TPoint() ).ToPositionVector();
    const MATH::TFloat32Vector3D centre = world.TransformPoint( MATH::TFloat32Matrix4D::TPoint( decal.offset[ 0 ], decal.offset[ 1 ], -decal.offset[ 2 ] ) ).ToPositionVector();
    const MATH::TFloat32Vector3D axes[ 3 ] =
    {
        world.TransformVector( MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) ),
        world.TransformVector( MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ) ),
        world.TransformVector( MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f ) )
    };
    m_along = axes[ 0 ] * decal.size[ 0 ];
    m_down = axes[ 1 ] * -decal.size[ 1 ];
    m_origin = centre - m_along * 0.5f - m_down * 0.5f;
    for ( UInt32 c=0; c<2; ++c )
    {
        m_uvScale[ c ] = decal.uvScale[ c ];
        m_uvOffset[ c ] = decal.uvOffset[ c ];
    }

    const MATH::TFloat32Vector3D tangent = axes[ 0 ].Normalized(), bitangent = axes[ 1 ].Normalized(), normal = axes[ 2 ].Normalized();
    Store( position, m_context.objectPosition );
    Store( position, m_context.decalPosition );
    Store( centre, m_context.objectBoundsCenter );
    m_context.hasObjectBoundsCenter = true;
    Store( normal, m_context.objectOrientation );
    Store( normal, m_context.normal );
    Store( tangent, m_context.tangent );
    const MATH::TFloat32Vector3D camera = centre + normal * CameraDistance;
    Store( camera, m_context.cameraPosition );
    m_context.pixelDepth = CameraDistance;
    const Float32 extents[ 3 ] = { decal.size[ 0 ], decal.size[ 1 ], decal.size[ 2 ] };
    const MATH::TFloat32Vector3D views[ 3 ] = { tangent, bitangent, normal };
    Float32 radius = 0.0f;
    for ( UInt32 r=0; r<3; ++r )
    {
        m_context.objectBounds[ r ] = 0.0f;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 value = 0 == r ? axes[ c ].x : ( 1 == r ? axes[ c ].y : axes[ c ].z );
            m_context.objectToWorld[ r ][ c ] = value;
            m_context.objectBounds[ r ] += ( value < 0.0f ? -value : value ) * extents[ c ];
        }
        m_context.objectToWorld[ r ][ 3 ] = m_context.objectPosition[ r ];
        m_context.worldToView[ r ][ 0 ] = views[ r ].x;
        m_context.worldToView[ r ][ 1 ] = views[ r ].y;
        m_context.worldToView[ r ][ 2 ] = views[ r ].z;
        m_context.worldToView[ r ][ 3 ] = -( views[ r ].x * camera.x + views[ r ].y * camera.y + views[ r ].z * camera.z );
        radius += ( axes[ r ] * extents[ r ] ).GetSquaredLength();
    }
    m_context.objectRadius = sqrtf( radius ) * 0.5f;
}

/*-------------------------------------------------------------------------*/

bool
CDecalGraph::DependsOnPlace( void ) const
{GUCEF_TRACE;

    return m_dependsOnPlace;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CDecalGraph::GetFixedInputs( void ) const
{GUCEF_TRACE;

    return m_fixedInputs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalGraph::GetAffects( void ) const
{GUCEF_TRACE;

    typedef ASSETCONVERTER::CAssetDecal TDecal;
    // output, bit: a table set up with aggregate initialisation. Emission is all that an unlit surface has
    static const struct { const char* name; UInt32 affects; } outputs[] =
    {
        { "emissive", TDecal::AFFECTS_EMISSIVE }, { "baseColor", TDecal::AFFECTS_BASECOLOUR }, { "normal", TDecal::AFFECTS_NORMAL }, { "roughness", TDecal::AFFECTS_ROUGHNESS },
        { "metallic", TDecal::AFFECTS_METALLIC }, { "ambientOcclusion", TDecal::AFFECTS_OCCLUSION }
    };
    UInt32 affects = 0;
    for ( size_t i=0; i<( "unlit" == m_graph.shadingModel ? 1 : sizeof( outputs ) / sizeof( outputs[ 0 ] ) ); ++i )
        if ( m_graph.outputs.end() != m_graph.outputs.find( outputs[ i ].name ) )
            affects |= outputs[ i ].affects;
    return affects;
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::SetPoint( Float32 u, Float32 v )
{GUCEF_TRACE;

    const MATH::TFloat32Vector3D place = m_origin + m_along * u + m_down * v;
    Store( place, m_context.worldPosition );
    for ( UInt32 set=0; set<8; ++set )
    {
        m_context.uv[ set ][ 0 ] = m_uvOffset[ 0 ] + u * m_uvScale[ 0 ];
        m_context.uv[ set ][ 1 ] = m_uvOffset[ 1 ] + v * m_uvScale[ 1 ];
    }
    m_context.screenPosition[ 0 ] = u;
    m_context.screenPosition[ 1 ] = 1.0f - v;
}

/*-------------------------------------------------------------------------*/

bool
CDecalGraph::GetOutput( const char* name, UInt32 count, Float32* values )
{GUCEF_TRACE;

    Float32 out[ 4 ];
    UInt32 width = 0;
    if ( GUCEF_NULL == m_evaluator || !m_evaluator->Evaluate( name, m_context, out, width ) )
        return false;
    for ( UInt32 c=0; c<count; ++c )
    {
        const Float32 value = out[ c < width ? c : 0 ];
        // a picture cannot have a value that is no number
        values[ c ] = value - value == 0.0f ? value : 0.0f;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalGraph::GetOpacity( void )
{GUCEF_TRACE;

    Float32 opacity = 1.0f;
    if ( "masked" == m_graph.blend )
        return GetOutput( "opacityMask", 1, &opacity ) && opacity < m_graph.opacityMaskClip ? 0.0f : 1.0f;
    if ( m_graph.blend.IsNULLOrEmpty() || "opaque" == m_graph.blend || !GetOutput( "opacity", 1, &opacity ) )
        return 1.0f;
    return opacity < 0.0f ? 0.0f : ( opacity > 1.0f ? 1.0f : opacity );
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::GetColour( Float32 u, Float32 v, Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    SetPoint( u, v );
    if ( !GetOutput( "baseColor", 3, rgba ) )
        rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = 0.0f;
    rgba[ 3 ] = GetOpacity();
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::GetNormal( Float32 u, Float32 v, Float32 normal[ 3 ] )
{GUCEF_TRACE;

    SetPoint( u, v );
    Float32 value[ 3 ];
    if ( !GetOutput( "normal", 3, value ) )
    {
        normal[ 0 ] = normal[ 1 ] = 0.0f;
        normal[ 2 ] = 1.0f;
        return;
    }
    if ( !m_graph.tangentSpaceNormal )
    {
        // the rows of the view are the axes of the decal
        const Float32 world[ 3 ] = { value[ 0 ], value[ 1 ], value[ 2 ] };
        for ( UInt32 c=0; c<3; ++c )
            value[ c ] = m_context.worldToView[ c ][ 0 ] * world[ 0 ] + m_context.worldToView[ c ][ 1 ] * world[ 1 ] + m_context.worldToView[ c ][ 2 ] * world[ 2 ];
    }
    const Float32 length = sqrtf( value[ 0 ] * value[ 0 ] + value[ 1 ] * value[ 1 ] + value[ 2 ] * value[ 2 ] );
    for ( UInt32 c=0; c<3; ++c )
        normal[ c ] = length > 0.0f ? value[ c ] / length : ( 2 == c ? 1.0f : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::GetEmission( Float32 u, Float32 v, Float32 light[ 3 ] )
{GUCEF_TRACE;

    SetPoint( u, v );
    if ( !GetOutput( "emissive", 3, light ) )
        light[ 0 ] = light[ 1 ] = light[ 2 ] = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
        light[ c ] = light[ c ] > 0.0f ? light[ c ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CDecalGraph::GetSurface( Float32& roughness, Float32& metalness )
{GUCEF_TRACE;

    Float64 sums[ 2 ] = { 0.0, 0.0 }, weights = 0.0;
    for ( UInt32 y=0; y<SurfacePoints; ++y )
        for ( UInt32 x=0; x<SurfacePoints; ++x )
        {
            SetPoint( ( x + 0.5f ) / SurfacePoints, ( y + 0.5f ) / SurfacePoints );
            const Float32 weight = GetOpacity();
            Float32 values[ 2 ] = { 0.5f, 0.0f };
            GetOutput( "roughness", 1, &values[ 0 ] );
            GetOutput( "metallic", 1, &values[ 1 ] );
            for ( UInt32 k=0; k<2; ++k )
                sums[ k ] += ( values[ k ] < 0.0f ? 0.0f : ( values[ k ] > 1.0f ? 1.0f : values[ k ] ) ) * weight;
            weights += weight;
        }
    roughness = weights > 0.0 ? (Float32) ( sums[ 0 ] / weights ) : 1.0f;
    metalness = weights > 0.0 ? (Float32) ( sums[ 1 ] / weights ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CDecalGraph::GetProblems( void ) const
{GUCEF_TRACE;

    static const CORE::CString::StringSet none;
    return GUCEF_NULL != m_evaluator ? m_evaluator->GetProblems() : none;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
