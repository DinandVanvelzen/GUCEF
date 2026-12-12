/*
 *  AssetConverterLib: the CPU evaluator of the material graph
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

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H
#define ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Evaluates the outputs of a CAssetMaterialGraph on the CPU, for one point of a surface: tests that need no GPU, the
 *  bakes of textures for exporters and the bakers of particle and landscape materials. The semantics are those of the
 *  GLSL library of the runtime.
 *
 *  The context holds what the engine gives in metres; the evaluator multiplies the distance inputs (worldPosition,
 *  objectPosition, cameraPosition, objectBounds, objectRadius, pixelDepth, sceneDepth, and the translation of the
 *  matrices) by 'unitsPerMetre' of the graph and divides the outputs worldPositionOffset, positionOS and
 *  pixelDepthOffset by it, so a graph that works in centimetres gives metres.
 *
 *  Arithmetic: pow takes max( x, 0 ); sqrt and rsqrt take max( x, 0 ); log and log2 take max( x, 1.17549435e-38 ); round is
 *  floor( x + 0.5 ); fmod is the C function; asin and acos clamp to -1 .. 1; normalize of a zero vector is zero;
 *  smoothstep with equal edges is step; the comparison of 'if' is |a - b| <= threshold for the equal branch; the texture
 *  mip attributes are not applied. 'ddx' and 'ddy' have no neighbouring pixel on the CPU and give 0, 'custom' gives
 *  zeros; both are recorded in GetProblems(), as is every texture the sampler could not give.
 *
 *  The reserved texture names of the sampler: "scene:depth" and "scene:colour" for sceneDepth and sceneColor with a uv
 *  operand and "scene:<id>" for sceneTexture. Without a sampler value, sceneDepth and sceneColor take the context.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMaterialGraphEvaluator
{
    public:

    /** The inputs of the point; the defaults are an unrotated object at the origin facing +Z */
    struct ASSETCONVERTERLIB_PUBLIC_CPP SContext
    {
        Float32 uv[ 8 ][ 2 ];
        Float32 vertexColour[ 4 ];
        Float32 worldPosition[ 3 ];
        Float32 worldPositionNoOffsets[ 3 ];
        bool hasWorldPositionNoOffsets;     /**< without them the 'noOffsets' kind of worldPosition is the world position */
        Float32 objectPosition[ 3 ];
        Float32 objectBounds[ 3 ];
        Float32 objectRadius;
        Float32 objectOrientation[ 3 ];
        Float32 normal[ 3 ];                /**< the vertex normal, world space */
        Float32 pixelNormal[ 3 ];           /**< the pixel normal; a vector of length 0 is the vertex normal */
        Float32 tangent[ 3 ];               /**< the vertex tangent, world space; the bitangent is cross( normal, tangent ) */
        Float32 cameraPosition[ 3 ];
        Float32 time;                       /**< seconds */
        Float32 gameTime;
        Float32 screenPosition[ 2 ];        /**< viewport 0 .. 1 */
        Float32 pixelPosition[ 2 ];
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
    class ASSETCONVERTERLIB_PUBLIC_CPP CITextureSampler
    {
        public:

        virtual ~CITextureSampler();

        /** The colour of the texture at 'uvw' ( 'dims' 2: uv; 3: a direction of a cube ); false when it cannot be sampled */
        virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) = 0;

        /** The size in texels ( width, height, depth ) of the texture; false when it is not known (the default) */
        virtual bool GetSize( const CORE::CString& texture, UInt32 size[ 3 ] );
    };

    /** The graph and the sampler have to outlive the evaluator */
    CMaterialGraphEvaluator( const CAssetMaterialGraph& graph, CITextureSampler& sampler );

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

    struct SValue
    {
        Float32 v[ 4 ];
        UInt32 w;
    };

    struct SCompiled
    {
        Int32 op;
        GUCEF::vector< Int32 > in;
        UInt32 width;
        Float32 f[ 8 ];
        Int32 i[ 4 ];
        CORE::CString text;
        Int32 mask[ 4 ];
        UInt32 maskCount;
        bool flag;
    };

    typedef GUCEF::vector< Float32 > TFloatVector;

    void Compile( void );
    void EvaluateNode( UInt32 index );
    void EvaluatePom( const SCompiled& node, SValue& result );
    void EvaluateTransform( const SCompiled& node, SValue& result );
    void AddProblem( const CORE::CString& problem );
    void GetCameraVector( Float32 v[ 3 ] ) const;
    void GetPixelNormal( Float32 n[ 3 ] ) const;

    const CAssetMaterialGraph& m_graph;
    CITextureSampler& m_sampler;
    GUCEF::vector< SCompiled > m_nodes;
    GUCEF::vector< TFloatVector > m_parameterValues;
    GUCEF::map< CORE::CString, UInt32 > m_parameterIndex;
    GUCEF::vector< TFloatVector > m_collectionValues;
    GUCEF::map< CORE::CString, GUCEF::vector< Int32 > > m_orders;
    GUCEF::vector< SValue > m_values;
    CORE::CString::StringSet m_problems;
    const SContext* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H ? */
