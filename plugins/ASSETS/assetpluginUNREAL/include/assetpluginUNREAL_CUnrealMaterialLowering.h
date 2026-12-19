/*
 *  assetpluginUNREAL: Lowers the expression graph of an Unreal material to the material graph IR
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRESOLVEDMATERIAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Lowers the expressions of a resolved material to the material graph IR (MATERIAL::CMaterialGraph): the walk starts at
 *  each material output (its pin, else the attribute of the MaterialAttributes bundle: Make, Set, Get, Break and
 *  BlendMaterialAttributes, reroutes and function inputs and outputs, as CUnrealMaterialGraphEvaluator::AttributeOf
 *  reads them) and emits one IR node per value.
 *
 *  Lower() gives every output the material uses with its blend mode and shading model (UE IsPropertyActive): baseColor,
 *  metallic, specular, roughness, emissive, opacity, opacityMask, normal, ambientOcclusion, subsurfaceColor (subsurface,
 *  twoSidedFoliage, cloth), customData0 (the ClearCoat pin, the cloth amount of cloth) and worldPositionOffset; an
 *  output that is not connected has the default of the material input. The graph carries the domain, shading model,
 *  blend mode, two sided, clip value and tangent space normal of the material. LowerWorldPositionOffset() gives only the
 *  offset (the vertex stage).
 *
 *  The graph keeps the numbers of the source: unitsPerMetre is 100 (centimetres) and sourceAxes are the axes of Unreal
 *  content (CUnrealStaticMeshConverter::GetCoordinateSystem()) in the axes of the engine, so the evaluator and the
 *  runtime convert the position inputs to centimetres in Unreal axes and the outputs back.
 *
 *  Resolved at lowering: static switches and static bools (the values of the instance chain), reroutes, the functions
 *  of the pack (inlined with the inputs of each call; an input that is not connected takes the preview of the function
 *  input), the parameter values of material function instances, the functions of the engine that
 *  CUnrealEngineFunctionLibrary builds, the constants of inputs that are not connected and the masks of links.
 *  Parameters become IR parameters with the default of the expression; the values of the instance chain are in
 *  GetParameterValues(). Collection parameters become entries of the collections with the default the collection gives.
 *  Texture samples of the vertex stage sample mip level 0 (no derivatives) or the level of a TMVM_MipLevel sample; the
 *  pixel stage samples with the mip mode of the expression. The textures have no default in the graph (the graph is
 *  shared by every instance of the master): GetTextures() gives the object path of each, the importer binds them. A sample
 *  with SamplerSource SSM_FromTextureAsset takes the address of the texture asset (AddressX/AddressY, on the texture of the
 *  scene); SSM_Wrap_WorldGroupSettings and SSM_Clamp_WorldGroupSettings sample the graph texture "<name>#wrap" or
 *  "<name>#clamp" whose "address" is wrap or clamp (bound to the same texture); the terrain weightmap samplers are refused.
 *
 *  Nothing is approximated: an expression, an engine function, an output or a setting that has no exact IR counterpart,
 *  or that the runtime pixel stage refuses (shading models clearCoat, hair, eye, thinTranslucent, singleLayerWater,
 *  subsurfaceProfile, preintegratedSkin, perPixel; pixel depth offset, refraction, anisotropy, tangent, customized UVs;
 *  dithered opacity mask; the scene inputs pixelNormalWS, pixelDepth, sceneDepth, sceneColor, sceneTexture,
 *  screenPosition; domains other than surface), is named in GetUnsupported() and the lowering fails: the material then
 *  has no graph.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialLowering
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::map< CORE::CString, TFloatVector > TValueMap;

    explicit CUnrealMaterialLowering( const CUnrealResolvedMaterial& material );

    /** Whether the material has a world position offset to lower (the pin or the attribute is connected) */
    bool HasWorldPositionOffset( void ) const;

    /**
     *  Lowers the world position offset into 'graph' (which is reset first). False when the material has no offset or
     *  the offset uses what GetUnsupported() names; 'graph' is then not valid.
     */
    bool LowerWorldPositionOffset( MATERIAL::CMaterialGraph& graph );

    /**
     *  Lowers every output the material uses and its settings into 'graph' (which is reset first). False when something
     *  is used that GetUnsupported() names; 'graph' is then not valid.
     */
    bool Lower( MATERIAL::CMaterialGraph& graph );

    /** What could not be lowered: "the expression X", "the engine function X", ... */
    const CORE::CString::StringSet& GetUnsupported( void ) const;

    /** The values the instance chain gives the parameters of the graph, by parameter name */
    const TValueMap& GetParameterValues( void ) const;

    /** The textures the graph samples: IR texture name to the object path of the texture */
    const CORE::CString::StringMap& GetTextures( void ) const;

    /** The axes of Unreal content in the axes of the engine: the nine floats of CMaterialGraph::sourceAxes */
    static void GetSourceAxes( Float32 axes[ 9 ] );

    private:

    class CFrame
    {
        public:
        const CUnrealMaterialGraph* graph;
        const CUnrealMaterialGraph::SNode* call;    /**< the call this frame is the function of, NULL for the material */
        Int32 caller;                               /**< the index of the frame of the call, -1 for the material */
        Int32 callNode;                             /**< the export index of the call in the frame of the caller */
    };
    typedef GUCEF::vector< CFrame > TFrameVector;
    typedef GUCEF::map< CORE::CString, Int32 > TNodeCache;

    CUnrealMaterialLowering( const CUnrealMaterialLowering& src );              /**< not implemented */
    CUnrealMaterialLowering& operator=( const CUnrealMaterialLowering& src );   /**< not implemented */

    bool Unsupported( const CORE::CString& what );
    /** The value of an operand of Op() that is not given; -1 is an operand whose lowering failed */
    static const Int32 NoOperand = -1000;

    Int32 Op( const char* op, Int32 a, Int32 b = NoOperand, Int32 c = NoOperand, Int32 d = NoOperand, const CORE::CDataNode* attributes = GUCEF_NULL );
    Int32 Constant( Float32 value );
    Int32 Constant( const Float32* values, UInt32 count );
    UInt32 WidthOf( Int32 node ) const;
    Int32 ApplyMask( Int32 node, const CUnrealMaterialGraph::SLink& link );
    Int32 LinkNode( Int32 frame, const CUnrealMaterialGraph::SLink& link );
    Int32 Input( Int32 frame, const CUnrealMaterialGraph::SNode& node, const char* input, Int32 fallback );
    Int32 InputOrConstant( Int32 frame, const CUnrealMaterialGraph::SNode& node, const char* input, const char* constant, Float32 value );
    bool IsConnected( const CUnrealMaterialGraph::SNode& node, const char* input ) const;
    Int32 Node( Int32 frame, Int32 exportIndex, Int32 outputIndex );
    Int32 Expression( Int32 frame, const CUnrealMaterialGraph::SNode& node, Int32 outputIndex );
    Int32 SceneInput( const CUnrealMaterialGraph::SNode& node, bool& handled );
    Int32 Parameter( Int32 frame, const CUnrealMaterialGraph::SNode& node );
    Int32 CollectionParameter( const CUnrealMaterialGraph::SNode& node );
    Int32 TextureSample( Int32 frame, const CUnrealMaterialGraph::SNode& node );
    /** The texture object of a texture expression; with an address (wrap or clamp) the graph texture "<name>#<address>" */
    Int32 TextureObject( Int32 frame, const CUnrealMaterialGraph::SNode& node, const char* address = GUCEF_NULL );
    /** The texture object a sample reads with its SamplerSource: the texture itself for SSM_FromTextureAsset, else the graph
     *  texture "<name>#wrap" / "<name>#clamp" (same texture, "address" of the shared sampler); -1 for a source that is refused */
    Int32 SamplerTexture( const CUnrealMaterialGraph::SNode& node, Int32 texture );
    /** The address of the SamplerSource of a sample: NULL for the sampler of the texture asset; false (named) for a refused source */
    bool SamplerAddress( const CUnrealMaterialGraph::SNode& node, const char*& address );
    /** The texture object of the graph texture "<name>#<address>" (defined with srgb and the address; bound to the texture of 'name') */
    Int32 AddressedTexture( const CORE::CString& name, const char* address, bool srgb );
    Int32 Transform( Int32 frame, const CUnrealMaterialGraph::SNode& node );
    Int32 FunctionCall( Int32 frame, Int32 exportIndex, const CUnrealMaterialGraph::SNode& node, Int32 outputIndex );
    Int32 FunctionInput( Int32 frame, const CUnrealMaterialGraph::SNode& node );
    /** The frame of the function of a call of the pack (made on first use) */
    Int32 FrameOfCall( Int32 frame, Int32 exportIndex, const CUnrealMaterialGraph::SNode& node, const CUnrealMaterialGraph& function );
    /** The name of the output of a function call that output 'outputIndex' is */
    static CORE::CString CallOutputName( const CUnrealMaterialGraph::SNode& node, Int32 outputIndex );
    bool StaticValue( Int32 frame, const CUnrealMaterialGraph::SNode& node, const char* input, bool& value );
    bool SwitchValue( const CUnrealMaterialGraph::SNode& node ) const;
    void Begin( MATERIAL::CMaterialGraph& graph );
    bool Finish( MATERIAL::CMaterialGraph& graph );
    /** The value a material function instance of the frame or of a calling frame gives a parameter; NULL when none does */
    const CUnrealMaterialGraph::TFloatVector* OverrideOf( Int32 frame, const CORE::CString& parameter ) const;
    /**
     *  The node of attribute 'attribute' of the material attributes bundle 'link' carries; an attribute the bundle does
     *  not set has the default of CUnrealMaterialAttributes. Sets m_attributeSet when a bundle sets it.
     */
    Int32 AttributeOf( Int32 frame, const CUnrealMaterialGraph::SLink& link, const CORE::CString& attribute );
    Int32 AttributeDefault( const CORE::CString& attribute );
    /** The node of a material input (BaseColor, ...): its pin, else the attribute of the bundle; -2 when neither gives it */
    Int32 MaterialInput( const CORE::CString& input );
    /** Lowers material input 'input' to IR output 'output' of 'width' components; a scalar is spread over the components */
    bool LowerOutput( const char* input, const char* output, UInt32 width, bool withDefault );
    bool LowerSettings( void );

    const CUnrealResolvedMaterial& m_material;
    MATERIAL::CMaterialGraph* m_graph;
    TFrameVector m_frames;
    TNodeCache m_cache;
    UInt32 m_depth;
    bool m_isPixelStage;                        /**< the stage the nodes are lowered for: texture samples and the cache differ */
    bool m_attributeSet;
    TValueMap m_parameterValues;
    CORE::CString::StringMap m_textures;
    CORE::CString::StringSet m_unsupported;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */
