/*
 *  pluginglueOGRE: The RTSS sub render state of the surface of a terrain page of a ".gupterrain" definition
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreComponents.h"
#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class Terrain; }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The surface of a terrain page (type "GupTerrainSurface", in the place of Ogre's "TerrainSurface"): it reads the terrain
 *  from the user any "Terrain" of the pass, like Ogre's state, and the page of a ".gupterrain" definition from
 *  CGupTerrainMaterialGenerator. Per layer the textures are sampled at rotate( localXZ + offset, rotation ) / (repeat,
 *  repeatZ) in the local space of the terrain grid, so they run on over the page borders; the weights of the sequential
 *  blend maps are blended by weight, by the height rule of Unreal ("height") or by the height transition of Unity
 *  ("heightTransition"), and the layers with the blend "alpha" are lerped over that blend in layer order with their blend
 *  value as opacity (GetLayerWeights() is the same on the CPU); the normals by their partial derivatives; the surface texture (R metallic, G roughness, B
 *  occlusion) gives the parameters of the RTSS Cook Torrance lighting (a layer without one: metallic 0, roughness 1 - the
 *  specular in the albedo alpha, occlusion 1). The hole picture of the page discards fragments (at a value of 0.5 and
 *  more, nearest per quad or linear per vertex). The shader library is "GupTerrainSurface.glsl" (data of pluginglueOGRE).
 *  The layer pictures are sampled from 2D texture arrays (CGupTerrainLayerArrays: one array each for the albedo, the
 *  normal and the surface pictures of all layers of the definition, or of the Ogre terrain without one), so the number of
 *  layers does not use texture units; where the render system has no texture arrays, or with "use_texture_arrays" false,
 *  every layer picture takes a texture unit of its own.
 *
 *  Parameters (setParameter): "for_composite_map" (draws into the composite map), "holes_only" (only the holes: the
 *  technique of the composite map at a distance and shadow casters), "shadow_caster" (with "holes_only": writes the colour
 *  of Ogre's shadow casters, the derived ambient light colour, which Ogre sets to the shadow colour while it draws the
 *  casters), "use_normal_mapping", "use_surface_textures", "use_pbr" (writes the Cook Torrance parameters; needs the Cook
 *  Torrance lighting in the same render state), "cloud_shadow" (the sun light times the cloud shadow map of
 *  CCloudShadowSubRenderState::GetSharedTexture(): the shadow factor of the first light becomes min( shadow mapping,
 *  light map ) x cloud shadow; ignored while there is no map), "use_texture_arrays" (default true), "virtual_texture" (the
 *  surface without lighting into the two render targets of a CRuntimeVirtualTexture clipmap: target 0 the albedo with
 *  alpha 1, target 1 the world normal x and z as 0.5 + 0.5 n, the roughness and the metallic; no lighting state in the
 *  render state).
 *  A layer of the definition with a "materialGraph" takes its surface from the pixel stage of that graph
 *  (CMaterialGraphCompiler::CompileTerrainLayer, graphs from the CMaterialGraphLibrary of COgreGlobal): base colour,
 *  metallic, roughness, occlusion, normal and layerHeight (without it the height of the normal picture of the layer). Its
 *  texture coordinates 0 are those of the layer pictures (repeat, offset, rotation of the layer), 1 the position in the
 *  local space of the grid (metres), 2 those of the page; the textures of the graph are loaded by their "default" resource
 *  into texture units of the pass. A graph that does not load or that the compiler refuses is logged with the reason and
 *  the layer is drawn with its pictures; so is a graph that reads the world or camera position in the composite map pass
 *  (that pass has no world position).
 *  With the Ogre terrain component only (OGRE_BUILD_COMPONENT_TERRAIN): elsewhere every pass fails.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGupTerrainSurface : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GupTerrainSurface" */
    static const Ogre::String& GetTypeName( void );

    CGupTerrainSurface( void );

    virtual ~CGupTerrainSurface();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the uniforms: the page placement, the layer parameters and the parameters, collection entries and time of the layer graphs */
    void UpdateParams( void );

    bool IsHolesOnly( void ) const;

    bool IsForCompositeMap( void ) const;

    /** Whether the state draws the surface into a runtime virtual texture (the parameter "virtual_texture") */
    bool IsVirtualTexture( void ) const;

    /** The number of layers the state draws; 0 before it is added to a pass */
    UInt32 GetLayerCount( void ) const;

    /** Whether the state discards the holes of a page picture */
    bool HasHoles( void ) const;

    /** Whether the state samples the layer pictures from texture arrays; false before it is added to a pass */
    bool IsUsingTextureArrays( void ) const;

    /** The number of layers whose surface the pass takes from their material graph; 0 before it is added to a pass */
    UInt32 GetGraphLayerCount( void ) const;

    /**
     *  The parameters of the layer 'layer' of a page as the shader takes them: uvParams = (1 / repeat x, 1 / repeat z,
     *  offset x, offset z), rotation = (cos, sin, height transition, blend mode: 0 weight, 1 height (Unreal), 2 height
     *  transition (Unity)). A layer without a repeat along z repeats as along x
     */
    static void GetLayerParameters( const CTerrainDefinition::SLayer& layer, Float32 uvParams[ 4 ], Float32 rotation[ 4 ] );

    /** The blend mode number of a blend name (0 weight, 1 height, 2 height transition, 3 alpha); 0 for an unknown name */
    static UInt32 GetBlendMode( const CORE::CString& blend );

    /**
     *  The share of every layer of a page in the blended surface, as the shader blends them: 'blend' holds the value of the
     *  blend map of every layer (index 0, the base, is not read), 'modes' the blend mode numbers, 'heights' the layer heights
     *  (the alpha of the normal picture, 0..1) and 'transitions' the height transitions. The layers that are not alpha layers
     *  take their weights from the sequential blend from the top layer down (layer l: blend[ l ] times what the layers above
     *  it left; the base: the rest), modified by their heights (mode 1: clamp( 2 w - 1 + h, 0.0001, 1 ) for w > 0; mode 2:
     *  ( max( 0, h w + t - m ) + 1e-6 ) w, m the largest h w of the mode 2 layers) and normalised; then each alpha layer l
     *  (after the base, in layer order) is lerped over them: every share so far times 1 - blend[ l ], its own blend[ l ].
     *  The albedo, the surface and the normal derivatives of the page are the sums of the layer values times these shares.
     */
    static void GetLayerWeights( UInt32 layerCount, const Float32* blend, const UInt32* modes, const Float32* heights,
                                 const Float32* transitions, Float32* weights );

    private:

    typedef GUCEF::vector< Ogre::RTShader::ParameterPtr > TParameterVector;

    /** Compiles the graphs of the layers that have one; their surface replaces what the pictures gave in the locals of the layers */
    bool CreateGraphLayers( Ogre::RTShader::Program& vsProgram                          ,
                            Ogre::RTShader::Program& psProgram                          ,
                            Ogre::RTShader::FunctionStageRef& stage                     ,
                            const Ogre::RTShader::ParameterPtr& globalNormal            ,
                            const Ogre::RTShader::ParameterPtr& uvPS                    ,
                            const Ogre::RTShader::ParameterPtr& localXZ                 ,
                            const TParameterVector& layerUVs                            ,
                            const TParameterVector& albedos                             ,
                            const TParameterVector& normals                             ,
                            const TParameterVector& orms                                );

    /** Loads the graph of a layer and its textures into texture units of 'pass'; false (logged) when the layer keeps its pictures */
    bool LoadLayerGraph( UInt32 layer, const CORE::CString& graphName, Ogre::Pass& pass );

    typedef GUCEF::vector< Ogre::RTShader::UniformParameterPtr > TUniformVector;
    typedef GUCEF::vector< UInt32 > TModeVector;

    const Ogre::Terrain* m_terrain;
    Ogre::SharedPtr< const CTerrainDefinition > m_definition;
    UInt32 m_page;
    bool m_forCompositeMap;
    bool m_holesOnly;
    bool m_shadowCaster;
    bool m_normalMapping;
    bool m_surfaceTextures;
    bool m_pbr;
    bool m_virtualTexture;                  /**< the parameter "virtual_texture" */
    bool m_cloudShadow;
    bool m_textureArrays;                   /**< the parameter "use_texture_arrays" */
    bool m_usingArrays;                     /**< the pass samples texture arrays */
    bool m_normalArray;                     /**< with m_usingArrays: the pass has the array of the normal pictures */
    Int32 m_cloudShadowUnit;                /**< the texture unit of the cloud shadow map, -1 without one */
    Ogre::RTShader::UniformParameterPtr m_cloudShadowConstants[ 2 ];   /**< CCloudShadowSubRenderState::SharedConstantCount */
    bool m_holes;
    bool m_lightMap;
    bool m_colourMap;
    UInt32 m_layerCount;
    UInt32 m_blendTextureCount;
    UInt32 m_firstUnit;                     /**< the texture unit of the first sampler the state added to the pass */
    GUCEF::vector< bool > m_layerSurface;   /**< per layer whether it has a surface texture */
    TModeVector m_layerModes;
    TModeVector m_layerSlices;              /**< per layer of the page its slice of the texture arrays */
    Ogre::RTShader::UniformParameterPtr m_pageUniform;
    Ogre::RTShader::UniformParameterPtr m_holeUniform;
    TUniformVector m_layerUV;
    TUniformVector m_layerMisc;
    TUniformVector m_layerSlice;
    GUCEF::vector< const MATERIAL::CMaterialGraph* > m_layerGraphs;                 /**< per layer of the page its graph, NULL: the pictures */
    GUCEF::vector< CMaterialGraphCompiler::TTextureUnitMap > m_layerGraphUnits;     /**< per layer the texture unit of every texture of its graph */
    GUCEF::vector< CMaterialGraphUniforms > m_layerGraphUniforms;
    UInt32 m_graphInputs;                   /**< the inputs that the graphs of the layers need: bits ( 1 << CMaterialGraphCompiler::EPixelInput ) */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H ? */
