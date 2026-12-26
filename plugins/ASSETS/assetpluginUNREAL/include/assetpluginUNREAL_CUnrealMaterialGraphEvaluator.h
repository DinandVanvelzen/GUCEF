/*
 *  assetpluginUNREAL: Evaluates the expression graph of an Unreal material at a texture coordinate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Evaluates an output of a material graph (EmissiveColor, Opacity, ...) at a texture coordinate of a particle, with the
 *  parameter values of the resolved instance chain, the textures through a sampler, and the per particle inputs as
 *  constants: the particle colour (white unless set), the dynamic parameters (their defaults unless set) and the time
 *  (0: pans and rotations stand still). What depends on the scene (depth fade, the camera, world positions) is replaced
 *  by the value of a sprite that faces the camera in open space, and named in GetApproximations().
 *
 *  A material that gives its outputs as a material attributes bundle (MaterialAttributes output) is evaluated per
 *  attribute by the output name of Evaluate(): Make, Set, Get, Break and BlendMaterialAttributes, the GUIDs of
 *  CUnrealMaterialAttributes, bundles through function inputs and outputs. Calls of material function instances take the
 *  parameter values of the instance (CUnrealMaterialGraph::overrides), the innermost instance first. A material layer stack
 *  (MaterialAttributeLayers) is walked as CUnrealMaterialLowering walks it: the layers and blends by position, the blend
 *  inputs bound by the words 'top' and 'bottom' of their names, the parameters, textures and switches of a layer or blend
 *  read under their association keys (name@L<i>, name@B<i>), the same refusals by name. A curve atlas row
 *  parameter is the colour of the atlas texture at (InputTime, the row of the curve of the instance).
 *
 *  An expression this evaluator does not know, a flipbook (its frame comes from the particle) and a texture the sampler
 *  cannot read make the evaluation fail; GetUnsupported() names them. Values are linear, up to four components.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialGraphEvaluator
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SValue
    {
        public:

        Float32 v[ 4 ];
        UInt32 count;
        CORE::CString texture;      /**< the object path of a texture object value */

        SValue( void );
        static SValue Scalar( Float32 value );
        static SValue Vector( const Float32* values, UInt32 count );
        Float32 Get( UInt32 component ) const;      /**< a scalar answers every component */
    };

    /** Reads textures: linear RGBA at a texture coordinate, wrapped; false when the texture cannot be read */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CITextureSampler
    {
        public:
        virtual ~CITextureSampler();
        virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) = 0;
    };

    CUnrealMaterialGraphEvaluator( const CUnrealResolvedMaterial& material, CITextureSampler& sampler );

    void SetParticleColour( const Float32 rgba[ 4 ] );

    /** The world normal of the evaluated surface, which VertexNormalWS and PixelNormalWS give; ( 0, 0, 1 ), up, by default */
    void SetSurfaceNormal( const Float32 normal[ 3 ] );

    /** The values of the dynamic parameters of a group (0..3), which Niagara sets per particle */
    void SetDynamicParameters( UInt32 group, const Float32 values[ 4 ] );

    /**
     *  Evaluates the graph as a flipbook of tilesX x tilesY frames, as a particle with that sub image size draws it: Evaluate()
     *  then takes coordinates over the whole sheet, the texture coordinate of the graph is the coordinate within the frame,
     *  and flipbook samples (TextureSampleParameterSubUV, ParticleSubUV) read the frame. 1 x 1 is no flipbook.
     */
    void SetSheet( UInt32 tilesX, UInt32 tilesY );

    /**
     *  Evaluates the graph for one layer of a landscape: LandscapeLayerBlend gives the input of that layer, the layer sample,
     *  weight and switch expressions see weight 1 for it and 0 for the others, LandscapeLayerCoords gives (u, v) divided by the
     *  mapping scale, LandscapeVisibilityMask is 1, and TextureCoordinate is the position in landscape quads (u, v of Evaluate()).
     *  An empty name switches the mode off.
     */
    void SetLandscapeLayer( const CORE::CString& layerName );

    /**
     *  Evaluates the graph at one vertex of a landscape with the weights of all its layers ('names' and 'weights' of the
     *  same length, weights 0..1): the layer sample of a layer is its weight (0 for a layer that is not listed), the layer
     *  weight is base + layer * weight, LandscapeLayerCoords and TextureCoordinate as SetLandscapeLayer() has them. The
     *  layer blend, the layer switch (which depends on the layers of the component) and the visibility mask are refused
     *  by name. Empty names switch the mode off; SetLandscapeLayer() takes precedence.
     */
    void SetLandscapeWeights( const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& weights );

    /**
     *  The value of an input of an expression of the material graph at (u, v), as Evaluate() gives the value of an output:
     *  'nodeExport' is the export index of the expression, 'input' the key of the input ("GrassTypes[0].Input"); false
     *  when the input is not connected or cannot be evaluated (see GetUnsupported())
     */
    bool EvaluateInput( Int32 nodeExport, const CORE::CString& input, Float32 u, Float32 v, SValue& value );

    /** Whether an evaluation sampled a flipbook: the picture is a sheet of frames */
    bool UsesSheet( void ) const;

    /** Whether the material output is connected or uses a constant */
    bool HasOutput( const CORE::CString& output ) const;

    /** The value of a material output at (u, v); false when the graph cannot be evaluated (see GetUnsupported()) */
    bool Evaluate( const CORE::CString& output, Float32 u, Float32 v, SValue& value );

    const CORE::CString::StringSet& GetUnsupported( void ) const;
    const CORE::CString::StringSet& GetApproximations( void ) const;

    /** The textures the graph sampled, by object path */
    const CORE::CString::StringSet& GetSampledTextures( void ) const;

    private:

    struct SFrame
    {
        const CUnrealMaterialGraph* graph;
        const CUnrealMaterialGraph::SNode* call;    /**< the function call this graph is the function of, NULL for the material */
        const SFrame* caller;
        Int32 kind;                                 /**< 0: the material or a function call, 1: a layer function of a stack, 2: a blend function of a stack */
        Int32 index;                                /**< kind 1: the index of the layer, kind 2: the index of the blend (that of the layer above it, minus 1) */
        UInt32 level;                               /**< the position of the layer or blend in the visible layers of the stack */
        const CUnrealResolvedMaterial::SLayerStack* stack;      /**< the stack of a layer or blend frame, the caller is the frame of the MaterialAttributeLayers expression */
        const void* stackNode;                      /**< the MaterialAttributeLayers expression of a layer or blend frame */
    };

    class SKey
    {
        public:

        const void* graph;
        const void* call;
        Int32 node;
        Int32 output;
        const void* stackNode;
        Int32 kind;
        Int32 index;
        bool operator<( const SKey& other ) const;
    };
    typedef GUCEF::map< SKey, SValue > TCache;

    /** The value of one attribute of a layer stack at a level, per stack expression of a call chain */
    class SStackKey
    {
        public:

        const void* stackNode;
        const void* call;
        UInt32 level;
        CORE::CString attribute;
        bool operator<( const SStackKey& other ) const;

        SStackKey( void )
            : stackNode( GUCEF_NULL )
            , call( GUCEF_NULL )
            , level( 0 )
            , attribute()
        {}
    };
    struct SStackResult
    {
        SValue value;
        bool isSet;             /**< a bundle of the stack sets the attribute (it is not the default) */
    };
    typedef GUCEF::map< SStackKey, SStackResult > TStackCache;
    typedef GUCEF::map< const void*, CUnrealResolvedMaterial::SLayerStack > TStackMap;

    bool Link( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, const CORE::CString& input, const SValue& fallback, SValue& out );
    bool LinkValue( const SFrame& frame, const CUnrealMaterialGraph::SLink& link, SValue& out );
    bool Node( const SFrame& frame, Int32 index, Int32 outputIndex, SValue& out );
    bool Expression( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, Int32 outputIndex, SValue& out );
    bool FunctionCall( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, Int32 outputIndex, SValue& out );
    bool EngineFunction( const SFrame& frame, const CUnrealMaterialGraph::SNode& call, const CORE::CString& function, const CORE::CString& output, SValue& out );
    bool FunctionInput( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, SValue& out );
    bool CallInput( const SFrame& frame, const CUnrealMaterialGraph::SNode& call, const CORE::CString& inputName, const SValue& fallback, SValue& out );
    /** the input of a call whose name holds part (lowercase): engine function inputs carry suffixes such as "(0-1)" */
    bool CallInputLike( const SFrame& frame, const CUnrealMaterialGraph::SNode& call, const CORE::CString& part, const SValue& fallback, SValue& out );
    bool Sample( const CORE::CString& texture, const SValue& uv, SValue& out );
    bool Fail( const CORE::CString& what );
    void Approximate( const CORE::CString& what );

    Float32 Property( const CUnrealMaterialGraph::SNode& node, const char* name, Float32 fallback ) const;
    bool BoolProperty( const CUnrealMaterialGraph::SNode& node, const char* name, bool fallback ) const;
    CORE::CString TextureOf( const SFrame& frame, const CUnrealMaterialGraph::SNode& node ) const;
    /** The value a function instance of the frame or of a calling frame gives a parameter; NULL when none does */
    const CUnrealMaterialGraph::TFloatVector* OverrideOf( const SFrame& frame, const CORE::CString& parameter ) const;
    /**
     *  The value of attribute 'attribute' (BaseColor, Roughness, ...) of the material attributes bundle 'link' carries:
     *  through Make/Set/Get/BlendMaterialAttributes, reroutes and function inputs and outputs; an attribute the bundle
     *  does not set has the default of CUnrealMaterialAttributes
     */
    bool AttributeOf( const SFrame& frame, const CUnrealMaterialGraph::SLink& link, const CORE::CString& attribute, SValue& out );
    bool AttributeDefault( const CORE::CString& attribute, SValue& out );

    /** The key of a parameter of the frame: its name, or that of the layer or blend (name@L<i>, name@B<i>) the frame is part of */
    CORE::CString ParameterKey( const SFrame& frame, const CORE::CString& name ) const;
    /** The attribute of a MaterialAttributeLayers expression: the layer functions and the blend functions of its stack, as the lowering walks them */
    bool LayerStackAttribute( const SFrame& frame, Int32 exportIndex, const CUnrealMaterialGraph::SNode& node, const CORE::CString& attribute, SValue& out );
    bool StackAttribute( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 level, const CORE::CString& attribute, SValue& out );
    bool LayerAttribute( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, const CUnrealResolvedMaterial::SLayerStack& stack, UInt32 layer, UInt32 level, const CORE::CString& attribute, SValue& out );
    /** The only output of a layer or blend function; false (and named) when it has none or several */
    bool OutputLinkOf( const CUnrealMaterialGraph& function, const CORE::CString& path, CUnrealMaterialGraph::SLink& link );
    bool StaticSwitchValue( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, SValue& out );
    /**
     *  The texture coordinate 'index' as the pixel stage reads it: the material input CustomizedUVs<index> evaluated with the mesh
     *  coordinates (u, v) as its texture coordinates when the material customises that coordinate (NumCustomizedUVs) and gives
     *  the input, else the mesh coordinates
     */
    bool TexCoord( UInt32 index, SValue& out );
    bool LandscapeExpression( const SFrame& frame, const CUnrealMaterialGraph::SNode& node, SValue& out, bool& handled );
    /** The MakeMaterialAttributes node the material output "MaterialAttributes" comes from, NULL when it is not one */
    const CUnrealMaterialGraph::SNode* AttributesNode( void ) const;

    const CUnrealResolvedMaterial& m_material;
    CITextureSampler& m_sampler;
    Float32 m_u;
    Float32 m_v;
    UInt32 m_tilesX;
    UInt32 m_tilesY;
    UInt32 m_column;
    UInt32 m_row;
    bool m_usesSheet;
    CORE::CString m_landscapeLayer;     /**< the layer of the landscape mode, empty: not in that mode */
    CORE::CString::StringVector m_landscapeWeightNames;    /**< the layers of the landscape weights mode, empty: not in that mode */
    GUCEF::vector< Float32 > m_landscapeWeights;
    Float32 m_particleColour[ 4 ];
    Float32 m_surfaceNormal[ 3 ];
    Float32 m_dynamic[ 4 ][ 4 ];
    TCache m_cache;
    TStackCache m_stackCache;
    TStackMap m_stacks;
    bool m_attributeSet;                    /**< set while a walk of a bundle meets an attribute that a bundle sets */
    UInt32 m_depth;
    CORE::CString::StringSet m_unsupported;
    CORE::CString::StringSet m_approximations;
    CORE::CString::StringSet m_sampled;
    SValue m_customized[ 8 ];               /**< the customised texture coordinates of the point being evaluated */
    bool m_customizedKnown[ 8 ];
    bool m_isVertexStage;                   /**< true while the customised texture coordinates are evaluated: the coordinates read are those of the mesh */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */
