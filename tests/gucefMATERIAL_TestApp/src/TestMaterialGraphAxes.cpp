/*
 *  gucefMATERIAL_TestApp: Tests of the source axes and units of a graph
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestMaterialSampler.h"
#include "TestMaterialSupport.h"
#include "TestMaterialGraphAxes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Evaluates one output of a graph on a context; false when the output is not there */
bool
EvaluateOutput( CMaterialGraph& graph, const char* output, Int32 node, const CMaterialGraphEvaluator::SContext& context, Float32 out[ 4 ], UInt32& width )
{
    graph.outputs.clear();
    graph.outputs[ output ] = node;
    CORE::CString problem;
    if ( !graph.Validate( problem ) )
        return false;
    CTestSampler sampler;
    CMaterialGraphEvaluator evaluator( graph, sampler );
    return evaluator.Evaluate( output, context, out, width );
}

bool
IsVector( const Float32* out, Float32 x, Float32 y, Float32 z )
{
    return Near( x, out[ 0 ], 1e-3f ) && Near( y, out[ 1 ], 1e-3f ) && Near( z, out[ 2 ], 1e-3f );
}

CMaterialGraph
MakeUnrealGraph( void )
{
    CMaterialGraph graph;
    graph.source = "unreal";
    graph.unitsPerMetre = 100.0f;
    graph.SetSourceAxes( UnrealAxes() );
    return graph;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMaterialGraphAxesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialGraphAxes" );

    GUCEF_TESTFW_TESTCASE( "MaterialGraphAxes: an offset written in Unreal centimetres, Z up, is metres in the engine axes" )
    try
    {
        // A = ( x -> engine -Z, y -> engine +X, z -> engine +Y ), 100 units per metre
        CMaterialGraph graph = MakeUnrealGraph();
        const CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // 50 cm along the source Z = half a metre up
        ASSERT_TRUE( EvaluateOutput( graph, "worldPositionOffset", K3( graph, 0.0f, 0.0f, 50.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 0.0f, 0.5f, 0.0f ) );
        // one metre along the source X = one metre forward, which is -Z in the engine
        ASSERT_TRUE( EvaluateOutput( graph, "worldPositionOffset", K3( graph, 100.0f, 0.0f, 0.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 0.0f, 0.0f, -1.0f ) );
        // one metre along the source Y = right = +X
        ASSERT_TRUE( EvaluateOutput( graph, "positionOS", K3( graph, 0.0f, 100.0f, 0.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 1.0f, 0.0f, 0.0f ) );
        // a scalar offset is the vector ( s, s, s ) of the source: ( 1, 1, -1 ) metres in the engine
        ASSERT_TRUE( EvaluateOutput( graph, "worldPositionOffset", K1( graph, 100.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 1.0f, 1.0f, -1.0f ) );

        // with the identity axes a scalar offset is the vector ( s, s, s ) divided by the units
        CMaterialGraph plain;
        plain.unitsPerMetre = 100.0f;
        ASSERT_TRUE( EvaluateOutput( plain, "worldPositionOffset", K1( plain, 100.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 1.0f, 1.0f, 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphAxes: the position inputs read as the numbers of the source" )
    try
    {
        CMaterialGraph graph = MakeUnrealGraph();
        CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the engine point ( 1, 2, 3 ) m is ( dot( x, p ), dot( y, p ), dot( z, p ) ) * 100 = ( -300, 100, 200 )
        context.worldPosition[ 0 ] = 1.0f; context.worldPosition[ 1 ] = 2.0f; context.worldPosition[ 2 ] = 3.0f;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "worldPosition", TIds() ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, -300.0f, 100.0f, 200.0f ) );

        // a camera 2 m in front of the origin ( engine -Z ) is at ( 200, 0, 0 ) in the source, and the vector to it points along the source X
        context.worldPosition[ 0 ] = context.worldPosition[ 1 ] = context.worldPosition[ 2 ] = 0.0f;
        context.cameraPosition[ 0 ] = 0.0f; context.cameraPosition[ 1 ] = 0.0f; context.cameraPosition[ 2 ] = -2.0f;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "cameraPosition", TIds() ), context, out, width ) );
        ASSERT_TRUE( IsVector( out, 200.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "cameraVector", TIds() ), context, out, width ) );
        ASSERT_TRUE( IsVector( out, 1.0f, 0.0f, 0.0f ) );
        CORE::CDataNode relative( "attributes", GUCEF_DATATYPE_OBJECT );
        relative.SetAttribute( "kind", "cameraRelative" );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "worldPosition", TIds(), &relative ), context, out, width ) );
        ASSERT_TRUE( IsVector( out, -200.0f, 0.0f, 0.0f ) );

        // the pivot and the centre of the bounds of the object
        CMaterialGraphEvaluator::SContext object;
        object.objectPosition[ 0 ] = 1.0f;
        object.objectBoundsCenter[ 1 ] = 2.0f;
        const Int32 pivot = Op( graph, "objectPosition", TIds() );
        CORE::CDataNode center( "attributes", GUCEF_DATATYPE_OBJECT );
        center.SetAttribute( "kind", "boundsCenter" );
        const Int32 boundsCenter = Op( graph, "objectPosition", TIds(), &center );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", pivot, object, out, width ) && IsVector( out, 0.0f, 100.0f, 0.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", boundsCenter, object, out, width ) && IsVector( out, 0.0f, 100.0f, 0.0f ) );   // no centre given: the pivot
        object.hasObjectBoundsCenter = true;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", boundsCenter, object, out, width ) && IsVector( out, 0.0f, 0.0f, 200.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", pivot, object, out, width ) && IsVector( out, 0.0f, 100.0f, 0.0f ) );

        // the position of a decal
        object.decalPosition[ 2 ] = 3.0f;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "decalPosition", TIds() ), object, out, width ) && IsVector( out, -300.0f, 0.0f, 0.0f ) );

        // the extents of the bounds use the absolute value of the axes: ( 1, 2, 3 ) m is ( 3, 1, 2 ) m in the source
        CMaterialGraphEvaluator::SContext bounds;
        bounds.objectBounds[ 0 ] = 1.0f; bounds.objectBounds[ 1 ] = 2.0f; bounds.objectBounds[ 2 ] = 3.0f;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "objectBounds", TIds() ), bounds, out, width ) );
        ASSERT_TRUE( IsVector( out, 300.0f, 100.0f, 200.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphAxes: the direction inputs read in the source axes and a world space normal output goes back" )
    try
    {
        CMaterialGraph graph = MakeUnrealGraph();
        CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the engine up vector is the source Z; the default tangent along the engine +X is the source Y
        context.normal[ 0 ] = 0.0f; context.normal[ 1 ] = 1.0f; context.normal[ 2 ] = 0.0f;
        context.sunDirection[ 0 ] = 0.0f; context.sunDirection[ 1 ] = 1.0f; context.sunDirection[ 2 ] = 0.0f;
        context.lightVector[ 0 ] = 0.0f; context.lightVector[ 1 ] = 0.0f; context.lightVector[ 2 ] = -1.0f;
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "vertexNormalWS", TIds() ), context, out, width ) && IsVector( out, 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "vertexTangentWS", TIds() ), context, out, width ) && IsVector( out, 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "pixelNormalWS", TIds() ), context, out, width ) && IsVector( out, 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "sunDirection", TIds() ), context, out, width ) && IsVector( out, 0.0f, 0.0f, 1.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "lightVector", TIds() ), context, out, width ) && IsVector( out, 1.0f, 0.0f, 0.0f ) );

        // a normal written in world space of the source goes back: the source Z is the engine up vector
        graph.tangentSpaceNormal = false;
        ASSERT_TRUE( EvaluateOutput( graph, "normal", K3( graph, 0.0f, 0.0f, 1.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 0.0f, 1.0f, 0.0f ) );
        // a tangent space normal is not a world vector and stays
        graph.tangentSpaceNormal = true;
        ASSERT_TRUE( EvaluateOutput( graph, "normal", K3( graph, 0.0f, 0.0f, 1.0f ), context, out, width ) && 3 == width );
        ASSERT_TRUE( IsVector( out, 0.0f, 0.0f, 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphAxes: transform works in the source space and the tangent frame keeps its handedness under the mirrored axes" )
    try
    {
        CMaterialGraph graph = MakeUnrealGraph();
        CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the object sits 1 m along the engine X, which is the source Y: ( 0, 100, 0 ) cm
        context.objectToWorld[ 0 ][ 3 ] = 1.0f;
        CORE::CDataNode toWorld( "attributes", GUCEF_DATATYPE_OBJECT );
        toWorld.SetAttribute( "from", "local" ); toWorld.SetAttribute( "to", "world" ); toWorld.SetAttribute( "kind", "position" );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "transform", Ids( K3( graph, 0.0f, 0.0f, 100.0f ) ), &toWorld ), context, out, width ) );
        ASSERT_TRUE( IsVector( out, 0.0f, 100.0f, 100.0f ) );
        CORE::CDataNode toLocal( "attributes", GUCEF_DATATYPE_OBJECT );
        toLocal.SetAttribute( "from", "world" ); toLocal.SetAttribute( "to", "local" ); toLocal.SetAttribute( "kind", "position" );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "transform", Ids( K3( graph, 0.0f, 100.0f, 100.0f ) ), &toLocal ), context, out, width ) );
        ASSERT_TRUE( IsVector( out, 0.0f, 0.0f, 100.0f ) );

        // tangent space ( 0, 1, 0 ) is the bitangent N x T: engine up x engine +X = engine -Z, which is the source +X.
        // The cross product of the source vectors points the other way, so the evaluator flips it for the mirrored axes
        CMaterialGraphEvaluator::SContext frame;
        frame.normal[ 0 ] = 0.0f; frame.normal[ 1 ] = 1.0f; frame.normal[ 2 ] = 0.0f;
        frame.tangent[ 0 ] = 1.0f; frame.tangent[ 1 ] = 0.0f; frame.tangent[ 2 ] = 0.0f;
        CORE::CDataNode fromTangent( "attributes", GUCEF_DATATYPE_OBJECT );
        fromTangent.SetAttribute( "from", "tangent" ); fromTangent.SetAttribute( "to", "world" ); fromTangent.SetAttribute( "kind", "vector" );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "transform", Ids( K3( graph, 0.0f, 1.0f, 0.0f ) ), &fromTangent ), frame, out, width ) );
        ASSERT_TRUE( IsVector( out, 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( EvaluateOutput( graph, "emissive", Op( graph, "transform", Ids( K3( graph, 1.0f, 0.0f, 0.0f ) ), &fromTangent ), frame, out, width ) );
        ASSERT_TRUE( IsVector( out, 0.0f, 1.0f, 0.0f ) );      // the tangent is the source Y

        // the same frame with the identity axes: the bitangent of the frame ( 0, 0, 1 ), ( 1, 0, 0 ) is ( 0, 1, 0 )
        CMaterialGraph plain;
        CMaterialGraphEvaluator::SContext flat;
        ASSERT_TRUE( EvaluateOutput( plain, "emissive", Op( plain, "transform", Ids( K3( plain, 0.0f, 1.0f, 0.0f ) ), &fromTangent ), flat, out, width ) );
        ASSERT_TRUE( IsVector( out, 0.0f, 1.0f, 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphAxes: a graph with the identity axes evaluates to the same values as before the axes existed" )
    try
    {
        // the small graph with default axes and the same graph with an explicit identity
        CMaterialGraph one = MakeSmallGraph();
        CMaterialGraph other = MakeSmallGraph();
        const Float32 identity[ 9 ] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        other.SetSourceAxes( identity );
        ASSERT_TRUE( one.HasIdentityAxes() && other.HasIdentityAxes() );
        CTestSampler sampler;
        CMaterialGraphEvaluator a( one, sampler ), b( other, sampler );
        CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.4f; context.uv[ 0 ][ 1 ] = 0.6f;
        Float32 valueA[ 4 ], valueB[ 4 ];
        UInt32 widthA = 0, widthB = 0;
        ASSERT_TRUE( a.Evaluate( "baseColor", context, valueA, widthA ) && b.Evaluate( "baseColor", context, valueB, widthB ) );
        ASSERT_TRUE( widthA == widthB && Near( 0.04f, valueA[ 0 ] ) && Near( valueA[ 0 ], valueB[ 0 ], 0.0f ) && Near( valueA[ 2 ], valueB[ 2 ], 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
