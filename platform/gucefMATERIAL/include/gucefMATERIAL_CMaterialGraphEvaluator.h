/*
 *  gucefMATERIAL: the CPU evaluator of the material graph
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

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#include "gucefMATERIAL_CMaterialGraphCustomCode.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHCUSTOMCODE_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Evaluates the outputs of a CMaterialGraph on the CPU, for one point of a surface: tests that need no GPU, the
 *  bakes of textures for exporters and the bakers of particle and landscape materials. The semantics are those of the
 *  GLSL library of the runtime.
 *
 *  The context holds what the engine gives, in the axes of the engine and in metres; the evaluator multiplies the
 *  distance inputs (worldPosition, objectPosition, cameraPosition, objectBounds, objectRadius, pixelDepth, sceneDepth,
 *  and the translation of the matrices) by 'unitsPerMetre' of the graph and divides the outputs worldPositionOffset,
 *  positionOS and pixelDepthOffset by it, so a graph that works in centimetres gives metres. The 'sourceAxes' of the
 *  graph are applied as the compiler of the runtime applies them: the positions and directions of the context are
 *  converted to the axes of the source before the nodes run, and worldPositionOffset, positionOS and (when the graph
 *  does not use tangent space normals) normal are converted back to the axes of the engine. A scalar worldPositionOffset
 *  or positionOS is a vector of three equal values in the source and is returned as three floats, as the vertex stage
 *  of the runtime broadcasts it.
 *
 *  Arithmetic: pow takes max( x, 0 ); sqrt and rsqrt take max( x, 0 ); log and log2 take max( x, 1.17549435e-38 ); round is
 *  floor( x + 0.5 ); fmod is the C function; asin and acos clamp to -1 .. 1; normalize of a zero vector is zero;
 *  smoothstep with equal edges is step; the comparison of 'if' is |a - b| <= threshold for the equal branch; the texture
 *  mip attributes are not applied. 'ddx' and 'ddy' have no neighbouring pixel on the CPU and give 0, 'custom' with
 *  code that CMaterialGraphCustomCode cannot read gives zeros; both are recorded in GetProblems(), as is every texture the sampler could not give.
 *
 *  The reserved texture names of the sampler: "scene:depth" and "scene:colour" for sceneDepth and sceneColor with a uv
 *  operand and "scene:<id>" for sceneTexture. Without a sampler value, sceneDepth and sceneColor take the context.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CMaterialGraphEvaluator
{
    public:

    /** The inputs of the point; the defaults are an unrotated object at the origin facing +Z */
    class GUCEF_MATERIAL_PUBLIC_CPP SContext
    {
        public:

        Float32 uv[ 8 ][ 2 ];
        Float32 vertexColour[ 4 ];
        Float32 worldPosition[ 3 ];
        Float32 worldPositionNoOffsets[ 3 ];
        bool hasWorldPositionNoOffsets;     /**< without them the 'noOffsets' kind of worldPosition is the world position */
        Float32 objectPosition[ 3 ];        /**< the pivot: the origin of the object, the translation of the instance when instanced */
        Float32 objectBoundsCenter[ 3 ];
        bool hasObjectBoundsCenter;         /**< without it the 'boundsCenter' kind of objectPosition is the pivot */
        Float32 objectBounds[ 3 ];
        Float32 objectRadius;
        Float32 objectOrientation[ 3 ];
        Float32 normal[ 3 ];                /**< the vertex normal, world space */
        Float32 pixelNormal[ 3 ];           /**< the pixel normal; a vector of length 0 is the vertex normal */
        Float32 tangent[ 3 ];               /**< the vertex tangent, world space; the bitangent is cross( normal, tangent ) */
        Float32 cameraPosition[ 3 ];
        Float32 time;                       /**< seconds */
        Float32 gameTime;
        Float32 gameDelta;                  /**< seconds of game time of the last frame: the 'time' op with the kind delta */
        Float32 screenPosition[ 2 ];        /**< viewport 0 .. 1: the centre of the pixel, the origin at the lower left corner of the viewport */
        Float32 pixelPosition[ 2 ];         /**< the centre of the pixel in pixels (x + 0.5, y + 0.5 of the pixel at x, y), the origin at the lower left corner of the viewport */
        Float32 pixelDepth;
        Float32 sceneDepth;
        Float32 sceneColour[ 3 ];
        Float32 twoSidedSign;
        Float32 perInstanceRandom;
        Float32 perInstanceFade;
        Float32 viewSize[ 2 ];
        Float32 exposure;
        Float32 sunDirection[ 3 ];
        Float32 sunIlluminance[ 3 ];
        Float32 lightVector[ 3 ];
        Float32 decalPosition[ 3 ];
        Float32 particleColour[ 4 ];
        Float32 particleRandom;
        Float32 dynamicParameters[ 4 ][ 4 ];
        Float32 objectToWorld[ 3 ][ 4 ];    /**< rows of the matrix: the linear part and the translation (metres) */
        Float32 worldToView[ 3 ][ 4 ];

        SContext( void );
    };

    /** Gives texels of the textures of the graph */
    class GUCEF_MATERIAL_PUBLIC_CPP CITextureSampler
    {
        public:

        virtual ~CITextureSampler();

        /** The colour of the texture at 'uvw' ( 'dims' 2: uv; 3: a direction of a cube, or uv and the number of the slice of a 2dArray ); false when it cannot be sampled */
        virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) = 0;

        /** The size in texels ( width, height, depth ) of the texture; false when it is not known (the default) */
        virtual bool GetSize( const CORE::CString& texture, UInt32 size[ 3 ] );
    };

    /** The graph and the sampler have to outlive the evaluator */
    CMaterialGraphEvaluator( const CMaterialGraph& graph, CITextureSampler& sampler );

    ~CMaterialGraphEvaluator();

    /** Sets a parameter; a scalar for a vector parameter is broadcast. A parameter that is not in the graph is a problem */
    void SetParameter( const CORE::CString& parameterName, const Float32* values, UInt32 count );

    /** Sets the value of an entry of "collections"; the entries start at their "default" */
    void SetCollectionValue( UInt32 collection, const Float32* values, UInt32 count );

    /** Evaluates an output; 'out' gets the 'width' floats of the node of the output. False when the graph has no such output */
    bool Evaluate( const CORE::CString& output, const SContext& context, Float32 out[ 4 ], UInt32& width );

    const CORE::CString::StringSet& GetProblems( void ) const;

    private:

    CMaterialGraphEvaluator( const CMaterialGraphEvaluator& );
    CMaterialGraphEvaluator& operator=( const CMaterialGraphEvaluator& );

    class SValue
    {
        public:

        Float32 v[ 4 ];
        UInt32 w;

        SValue( void ) : w( 0 ) { v[ 0 ] = v[ 1 ] = v[ 2 ] = v[ 3 ] = 0.0f; }
    };

    class SCompiled
    {
        public:

        Int32 op;
        GUCEF::vector< Int32 > in;
        UInt32 width;
        Float32 f[ 8 ];
        Int32 i[ 4 ];
        CORE::CString text;
        Int32 mask[ 4 ];
        UInt32 maskCount;
        bool flag;

        SCompiled( void ) : op( 0 ), in(), width( 0 ), text(), maskCount( 0 ), flag( false )
        {
            for ( UInt32 n=0; n<8; ++n ) f[ n ] = 0.0f;
            for ( UInt32 n=0; n<4; ++n ) { i[ n ] = 0; mask[ n ] = 0; }
        }
    };

    typedef GUCEF::vector< Float32 > TFloatVector;

    void Compile( void );
    void EvaluateNode( UInt32 index );
    void EvaluatePom( const SCompiled& node, SValue& result );
    void EvaluateTransform( const SCompiled& node, SValue& result );
    void AddProblem( const CORE::CString& problem );
    void GetCameraVector( Float32 v[ 3 ] ) const;
    void GetPixelNormal( Float32 n[ 3 ] ) const;
    void GetTangentFrame( Float32 t[ 3 ], Float32 b[ 3 ], Float32 n[ 3 ] ) const;
    void ConvertContextToSource( const SContext& engine, SContext& source ) const;
    void ToSource( const Float32* engine, Float32* source ) const;
    void ToEngine( const Float32* source, Float32* engine ) const;

    CMaterialGraphCustomCode m_customCode;
    const CMaterialGraph& m_graph;              /**< the one of m_customCode */
    CITextureSampler& m_sampler;
    GUCEF::vector< SCompiled > m_nodes;
    GUCEF::vector< TFloatVector > m_parameterValues;
    GUCEF::map< CORE::CString, UInt32 > m_parameterIndex;
    GUCEF::vector< TFloatVector > m_collectionValues;
    GUCEF::map< CORE::CString, GUCEF::vector< Int32 > > m_orders;
    GUCEF::vector< SValue > m_values;
    CORE::CString::StringSet m_problems;
    const SContext* m_context;
    SContext m_sourceContext;
    bool m_identityAxes;
    Float32 m_axesDeterminant;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */
