/*
 *  gucefMATERIAL_TestApp: Builders and evaluation helpers of the tests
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#include "TestMaterialSampler.h"
#include "TestMaterialSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance )
{GUCEF_TRACE;

    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

TIds
Ids( Int32 a, Int32 b, Int32 c, Int32 d, Int32 e )
{GUCEF_TRACE;

    TIds ids;
    const Int32 all[ 5 ] = { a, b, c, d, e };
    for ( UInt32 i=0; i<5; ++i )
        if ( all[ i ] >= 0 )
            ids.push_back( all[ i ] );
    return ids;
}

/*-------------------------------------------------------------------------*/

Int32
Op( CMaterialGraph& graph, const char* op, const TIds& in, const CORE::CDataNode* attributes )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    CORE::CDataNode none;
    const UInt32 width = CMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    return 0 == width ? -1 : graph.AddNode( op, in, width, attributes );
}

/*-------------------------------------------------------------------------*/

Int32
Swz( CMaterialGraph& graph, Int32 node, const char* mask )
{GUCEF_TRACE;

    CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
    attributes.SetAttribute( "mask", mask );
    return Op( graph, "swizzle", Ids( node ), &attributes );
}

/*-------------------------------------------------------------------------*/

Int32 K1( CMaterialGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }
Int32 K2( CMaterialGraph& graph, Float32 a, Float32 b ) { const Float32 v[ 2 ] = { a, b }; return graph.AddConstant( v, 2 ); }
Int32 K3( CMaterialGraph& graph, Float32 a, Float32 b, Float32 c ) { const Float32 v[ 3 ] = { a, b, c }; return graph.AddConstant( v, 3 ); }

/*-------------------------------------------------------------------------*/

bool
EvaluateNode( CMaterialGraph& graph, Int32 node, Float32 out[ 4 ], UInt32& width, CORE::CString::StringSet* problems )
{GUCEF_TRACE;

    const char* output = 1 == graph.nodes[ node ].width ? "roughness" : ( 3 == graph.nodes[ node ].width ? "baseColor" : "emissive" );
    graph.outputs.clear();
    graph.outputs[ output ] = node;
    CORE::CString problem;
    if ( !graph.Validate( problem ) )
        return false;
    CTestSampler sampler;
    CMaterialGraphEvaluator evaluator( graph, sampler );
    CMaterialGraphEvaluator::SContext context;
    if ( !evaluator.Evaluate( output, context, out, width ) )
        return false;
    if ( GUCEF_NULL != problems )
        *problems = evaluator.GetProblems();
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
Scalar( CMaterialGraph& graph, Int32 node )
{GUCEF_TRACE;

    Float32 out[ 4 ] = { -999.0f, 0, 0, 0 };
    UInt32 width = 0;
    return EvaluateNode( graph, node, out, width ) && 1 == width ? out[ 0 ] : -999.0f;
}

/*-------------------------------------------------------------------------*/

CMaterialGraph
MakeSmallGraph( void )
{GUCEF_TRACE;

    CMaterialGraph graph;
    graph.name = "Small";
    graph.domain = "surface";
    const Float32 defaults[ 3 ] = { 0.1f, 0.2f, 0.3f };
    graph.AddParameter( "Tint", "float3", defaults, 3 );
    graph.AddTexture( "Known", "2d", true );
    const Int32 tint = graph.AddParameterNode( "Tint" );
    const Int32 uv = Op( graph, "texCoord", TIds() );
    const Int32 sample = Op( graph, "sample2d", Ids( graph.AddTextureNode( "Known" ), uv ) );
    const Int32 mixed = Op( graph, "mul", Ids( tint, Swz( graph, sample, "rgb" ) ) );
    graph.outputs[ "baseColor" ] = mixed;
    graph.outputs[ "roughness" ] = K1( graph, 0.25f );
    return graph;
}

/*-------------------------------------------------------------------------*/

const Float32*
UnrealAxes( void )
{GUCEF_TRACE;

    // x -> (0,0,-1), y -> (1,0,0), z -> (0,1,0)
    static const Float32 axes[ 9 ] = { 0.0f, 0.0f, -1.0f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f };
    return axes;
}

/*-------------------------------------------------------------------------*/
