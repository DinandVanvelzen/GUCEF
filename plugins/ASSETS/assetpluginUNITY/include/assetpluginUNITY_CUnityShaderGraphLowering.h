/*
 *  assetpluginUNITY: lowers a Unity Shader Graph to the material graph IR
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHLOWERING_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHLOWERING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H
#include "assetpluginUNITY_CUnityRenderPipeline.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERPIPELINE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H
#include "assetpluginUNITY_CUnityShaderGraph.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Lowers the node graph of a Shader Graph (with its sub graphs inlined, the keywords of a material resolved and the
 *  properties turned into graph parameters and textures) to a MATERIAL::CMaterialGraph of source "unity": metres,
 *  the axes of Unity as sourceAxes, the V of the UV channels converted to the UV origin of Unity inside the graph
 *  (the engine has it at the top) and back at every texture sample.
 *
 *  The master stack decides the state of the graph: the target (Universal, HD, BuiltIn or Fullscreen render pipeline target and its
 *  Lit, Unlit, Decal or Fullscreen sub target) gives domain, shading model, blend, double sidedness, alpha clip and
 *  the space of the normal; the blocks give the outputs: BaseColor, Metallic, Smoothness (roughness is 1 - smoothness),
 *  Occlusion, Emission, Alpha (opacity, or with an alpha clip opacityMask = Alpha - AlphaClipThreshold with
 *  opacityMaskClip 0), NormalTS / NormalOS / NormalWS, and the vertex block Position (positionOS, the object space
 *  position of the vertex).
 *
 *  Exact or refused: a node whose result the IR does not reproduce exactly, and a block or setting that changes the
 *  surface and is not reproduced (the specular workflow, clear coat, anisotropy, depth offset, a render face of
 *  Back, an alpha clip on a transparent surface of another blend than alpha, ...), makes Lower() return false and GetUnsupported() names it. The
 *  blocks that only carry a feature of HDRP the runtime has no counterpart of (subsurface mask, diffusion profile,
 *  thickness, bent normal, specular occlusion, the vertex normal and tangent) are not lowered and GetDropped() names
 *  them: the graph without them is still the surface of the rest of the stack.
 *
 *  The object space normal (the Normal Vector node and the NormalOS block) is the normal through the inverse transpose of the
 *  object matrix, built from 'transform' of the three axes. The Triplanar node of the type Default is three 'sample2d' with the
 *  blend weights of the node. A Sampler State node is a variant of the texture "<texture>#<wrap>_<filter>[_aniso<N>]" with the
 *  "address", "filter" and, for x2 to x16, "anisotropy" of the IR texture (GetTextureOrigins() names the texture it is a variant of). An alpha clip on a transparent
 *  surface with the blend mode alpha is an opacity of alpha * step( threshold, alpha ).
 *
 *  A Sampler State input of a node or sub graph is a sampler value: the wrap, filter and anisotropy packed as in the texture variants.
 *  The Screen Position node of the modes Default, Center, Tiled and Pixel is the pixel position of the IR 'screenPosition'; the modes Raw and
 *  Clip are not lowered (they need the clip space position of the pixel stage). The Dither node is the 'dither' op on the pixel position.
 *  Delta Time is the time kind "delta"; Smooth Delta is not lowered since unity_DeltaTime.z is the smoothing of the engine that is not public.
 *  The HDRP double sided modes are 'twoSided' plus the compensation of the normal outputs by the face sign.
 *
 *  The IR has no input for what the runtime graph state lacks (scene colour and depth, the camera, fog, probes ...): nodes that need
 *  them are named in GetUnsupported().
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityShaderGraphLowering
{
    public:

    typedef GUCEF::map< CORE::CString, GUCEF::vector< Float32 > > TValueMap;

    /** What the lowering takes from the project and the material that uses the graph */
    class CIContext
    {
        public:

        virtual ~CIContext();

        /** The sub graph with the asset GUID; NULL when the package does not have it or it cannot be read */
        virtual const CUnityShaderGraph* GetSubGraph( const CORE::CString& guid ) = 0;

        /** Whether the keyword (its reference name, or for an enum keyword "<REFERENCE>_<ENTRY>") is on the material */
        virtual bool IsKeywordEnabled( const CORE::CString& referenceName ) = 0;

        /** The value of the material for a property: 1 float, or 2 to 4 for vectors and colours (a colour gives its linear values); false when the material has none */
        virtual bool GetNumbers( const CORE::CString& referenceName, bool isColour, GUCEF::vector< Float32 >& values ) = 0;

        /**
         *  Whether the material (or the default texture of the graph, 'defaultGuid') gives a texture for the property;
         *  'srgb' tells how the texture is read
         */
        virtual bool HasTexture( const CORE::CString& referenceName, const CORE::CString& defaultGuid, bool& srgb ) = 0;

        /**
         *  The render pipeline of the project. A graph with several targets (Universal, HD, BuiltIn) runs with the target of
         *  this pipeline; without it (KIND_UNKNOWN, the default) the targets have to agree
         */
        virtual CUnityRenderPipeline::EKind GetRenderPipeline( void );
    };

    CUnityShaderGraphLowering( const CUnityShaderGraph& graph, CIContext& context );
    ~CUnityShaderGraphLowering();

    /** Lowers the graph; false when GetUnsupported() is not empty. The graph is not valid then */
    bool Lower( MATERIAL::CMaterialGraph& graph );

    /** What the lowering refused, by name */
    const CORE::CString::StringSet& GetUnsupported( void ) const;

    /** What the lowering left out without changing the rest of the surface, by name */
    const CORE::CString::StringSet& GetDropped( void ) const;

    /** The values of the parameters of the graph for the material, by reference name (the defaults of the graph where the material has none) */
    const TValueMap& GetParameterValues( void ) const;

    /** The textures of the graph by reference name, with the asset GUID of the default texture of the property (empty when it has none) */
    const CORE::CString::StringMap& GetTextures( void ) const;

    /** The textures of the graph that a Sampler State node made out of a texture: the name of the graph texture and the reference name of the texture it is a variant of */
    const CORE::CString::StringMap& GetTextureOrigins( void ) const;

    /** The axes of Unity in the axes of the engine (nine floats, see MATERIAL::CMaterialGraph::sourceAxes) */
    static void GetSourceAxes( Float32 axes[ 9 ] );

    private:

    struct SVal
    {
        Int32 id;
        UInt32 width;
        SVal( void ) : id( -1 ), width( 0 ) {}
        SVal( Int32 nodeId, UInt32 nodeWidth ) : id( nodeId ), width( nodeWidth ) {}
        bool Ok( void ) const { return id >= 0; }
    };

    struct SIn
    {
        SVal value;
        bool connected;
        bool dynamic;
        const CORE::CDataNode* slot;
        SIn( void ) : connected( false ), dynamic( false ), slot( GUCEF_NULL ) {}
    };

    struct SEdgeEnd
    {
        CORE::CString node;
        Int32 slot;
    };
    typedef GUCEF::map< CORE::CString, SEdgeEnd > TEdgeMap;
    typedef GUCEF::map< CORE::CString, SVal > TValueCache;

    struct SFrame
    {
        const CUnityShaderGraph* graph;
        TEdgeMap edges;                         /**< "<node id>|<input slot id>" to the output it is connected to */
        TValueCache cache;                      /**< "<node id>|<output name>" */
        TValueCache inputs;                     /**< sub graph: the property object id to the value of the input of the node that calls it */
        CORE::CString::StringSet active;        /**< the cache keys being lowered: a cycle is refused */
        SFrame( void ) : graph( GUCEF_NULL ) {}
    };

    struct STarget
    {
        bool known;
        bool hdrp;
        bool fullscreen;
        CORE::CString targetType;               /**< the class name of the target: "UniversalTarget", "HDTarget", "BuiltInTarget", ... */
        CORE::CString subTarget;                /**< "Lit", "Unlit", "Decal", "Fullscreen" or the type name of another */
        bool transparent;
        CORE::CString alphaMode;                /**< "alpha", "premultiply", "additive", "multiply" */
        bool alphaClip;
        bool twoSided;
        Int32 doubleSidedMode;                  /**< HDRP DoubleSidedMode: 0 disabled, 1 enabled, 2 flipped normals, 3 mirrored normals */
        Int32 normalSpace;                      /**< 0 tangent, 1 object, 2 world */
        Int32 materialType;                     /**< HDRP Lit: 0 standard, 1 subsurface scattering, 2 anisotropy, 3 iridescence, 4 specular colour, 5 translucent */
        bool affectsNormal;                     /**< a decal changes the normal of the surface under it */
        bool affectsMaos;                       /**< a decal changes the metallic, occlusion or smoothness of the surface under it */
        UInt32 decalAffects;                    /**< the surface properties a decal changes, the bits of MATERIAL::CMaterialGraph::EDecalAffects: m_AffectsAlbedo, m_AffectsNormal, m_AffectsSmoothness, m_AffectsMetal, m_AffectsAO, m_AffectsEmission */
        STarget( void );
    };

    struct SRead
    {
        STarget target;
        bool specular;
        CORE::CString::StringVector problems;           /**< what the target refuses, applied when the target is the one that runs */
        SRead( void ) : specular( false ) {}
    };

    bool Unsupported( const CORE::CString& what );
    void Drop( const CORE::CString& what );

    SVal Node( const char* op, const SVal* in, UInt32 count, UInt32 width, const CORE::CDataNode* attributes = GUCEF_NULL );
    SVal Const( Float32 value );
    SVal ConstN( const Float32* values, UInt32 count );
    SVal Op1( const char* op, const SVal& a );
    SVal Op2( const char* op, const SVal& a, const SVal& b );
    SVal Op3( const char* op, const SVal& a, const SVal& b, const SVal& c );
    SVal Swz( const SVal& a, const char* mask );
    SVal Append( const SVal* parts, UInt32 count );
    SVal Fit( const SVal& value, UInt32 width );
    SVal Component( const SVal& value, UInt32 index );
    SVal UnityUv( const SVal& engineUv );
    SVal EngineUv( const SVal& unityUv );
    SVal SpaceValue( SFrame& frame, const CORE::CString& what, Int32 space );
    SVal TransformNormal( const SVal& normal, bool objectToWorld );
    SVal If3( const SVal& a, const SVal& b, const SVal& greater, const SVal& equal, const SVal& less );
    SVal SafeNormalize( const SVal& vector );
    SVal ChangeFrame( const SVal& value, const char* from, const char* to, bool position );
    SVal NormalImage( const SVal& normal, bool objectToWorld );
    static SVal SamplerValue( Int32 wrap, Int32 filter, Int32 anisotropyIndex );
    static bool DecodeSampler( const SVal& value, Int32& wrap, Int32& filter, Int32& anisotropyIndex );
    bool IsNormalFlippedOnBackFace( void ) const;
    SVal FaceSign( void );
    SVal CompensateDoubleSidedNormal( const SVal& normal, bool tangentSpace );
    bool GetTangentFrame( SVal& tangent, SVal& bitangent, SVal& normal );
    bool ConvertSpace( const SVal& in, Int32 from, Int32 to, Int32 type, bool normalize, Int32 version, SVal& out );
    bool LowerHue( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, SVal& out );
    bool LowerTransform( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, SVal& out );
    bool BindSampler( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, SVal& texture );

    bool BuildEdges( SFrame& frame ) const;
    const CORE::CDataNode* FindSlot( SFrame& frame, const CORE::CDataNode& node, const CORE::CString& name, bool input ) const;
    const CORE::CDataNode* FindSlotById( SFrame& frame, const CORE::CDataNode& node, Int32 slotId ) const;
    bool OutputOf( SFrame& frame, const CORE::CString& nodeId, Int32 slotId, SVal& out );
    bool LowerNode( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& output, SVal& out );
    bool GetInput( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const char* name, SIn& in );
    bool GetFixed( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const char* name, UInt32 width, SVal& out );
    bool MakeDynamic( SIn* inputs, UInt32 count, UInt32& width );
    SVal SlotDefault( SFrame& frame, const CORE::CDataNode& slot, UInt32 width );
    bool ReadSlotValue( const CORE::CDataNode& slot, Float32 values[ 4 ] ) const;
    static UInt32 SlotWidth( const CORE::CString& slotType, bool& dynamic, bool& known );

    bool LowerProperty( SFrame& frame, const CORE::CDataNode& property, const CORE::CString& propertyId, SVal& out );
    bool LowerKeyword( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, SVal& out );
    bool LowerSubGraph( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& output, SVal& out );
    bool LowerSimple( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled );
    bool LowerSceneInput( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled );
    bool LowerColour( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled );
    bool LowerTexture( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, const CORE::CString& output, SVal& out, bool& handled );
    bool LowerUv( SFrame& frame, const CORE::CString& nodeId, const CORE::CDataNode& node, const CORE::CString& type, SVal& out, bool& handled );

    bool ReadOneTarget( const CORE::CDataNode& target, STarget& result, bool& specularWorkflow, CORE::CString::StringVector& problems );
    void ReadTarget( void );
    bool LowerMasterStack( MATERIAL::CMaterialGraph& graph );
    bool LowerBlock( SFrame& frame, const CORE::CString& blockId, const CORE::CDataNode& block, bool needsDefault, SVal& out, bool& connected );

    CUnityShaderGraphLowering( const CUnityShaderGraphLowering& src );              /**< not implemented */
    CUnityShaderGraphLowering& operator=( const CUnityShaderGraphLowering& src );   /**< not implemented */

    const CUnityShaderGraph& m_source;
    CIContext& m_context;
    MATERIAL::CMaterialGraph* m_graph;
    GUCEF::vector< SFrame* > m_frames;
    STarget m_target;
    CORE::CString::StringSet m_unsupported;
    CORE::CString::StringSet m_dropped;
    TValueMap m_values;
    CORE::CString::StringMap m_textures;
    GUCEF::map< CORE::CString, SVal > m_parameters;
    GUCEF::map< CORE::CString, SVal > m_textureNodes;
    CORE::CString::StringMap m_textureOrigins;
    GUCEF::map< CORE::CString, SFrame* > m_calls;      /**< the frame of a sub graph call, by the frame of the caller and the node */
    bool m_isVertexStage;                              /**< the block being lowered is a vertex block */
    SVal m_faceSign;                                   /**< the twoSidedSign node, made on first use */
    UInt32 m_depth;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHLOWERING_H ? */
