/*
 *  pluginglueOGRE: the baked lighting sub render state of the run time shader system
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"
#include "OgreTexture.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The sub render state "GucefBakedLighting" of the run time shader system: the baked light of a pass (CBakedLightingBuilder
 *  makes the passes and sets the values per renderable). Shader libraries GucefBakedLighting.glsl and, for the metal roughness
 *  lighting, GucefBakedLightingPbr.glsl.
 *
 *  - Diffuse: the lightmap decoded per pixel (Unreal high and low quality, linear, linear with a dominant direction
 *    map) at the lightmap coordinate uv x scale + bias of texture coordinate set 'uv', or the light probe of the renderable
 *    (the irradiance polynomial of CSkyAmbientSubRenderState in 7 custom parameters). Added as diffuse colour x irradiance
 *    (x ambient occlusion for the metal roughness lighting) to the lit colour. With a sky occlusion map (Unreal stationary
 *    sky light) the sky irradiance of the scene look along its bent normal times its visibility is added to the lightmap.
 *    The diffuse light is scaled by the indirect diffuse colour x intensity of the scene look (the shared constant
 *    CSkyAmbientSubRenderState::IndirectScaleConstant).
 *  - Mixed (stationary) lights: up to 4 lights from custom parameters, each times the channel of the baked shadow map it
 *    names (a distance field or a shadow mask): through Ogre's evaluateLight for the metal roughness lighting, as the
 *    diffuse (Lambert) term of the fixed function lighting otherwise.
 *  - Reflection, metal roughness lighting only: 1 or 2 prefiltered cubes, box projected (Unity), sphere projected (Unreal)
 *    or not, each with a weight per renderable, scaled by the reflection intensity of the scene look and, for Unreal, by
 *    the mixing with the lightmap luminance; the sum of the weights is the local parameter GetReflectionWeightName() that
 *    CSkyReflectionSubRenderState takes off its sky reflection.
 *  - Specular light of a lightmap with a direction (Unreal, linear with a direction map), metal roughness lighting only: that of a
 *    directional light with the light and the dominant direction of the texel, the wider the less of the light comes from one side.
 *  - The ambient occlusion mask of a lightmap, metal roughness lighting only: it lowers the reflections and the specular light of
 *    the dominant direction.
 *  CSkyAmbientSubRenderState does not add the sky to a pass whose state gives diffuse light (HasDiffuse()).
 *
 *  The values per renderable are Ogre custom parameters (Renderable::setCustomParameter) at GetCustomParameterIndex( slot ).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CBakedLightingSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    enum ELightmap
    {
        LIGHTMAP_NONE = 0           ,
        LIGHTMAP_UNREAL_HQ          ,
        LIGHTMAP_UNREAL_LQ          ,
        LIGHTMAP_LINEAR             ,
        LIGHTMAP_LINEAR_DIRECTIONAL
    };

    enum EShadow
    {
        SHADOW_NONE = 0             ,
        SHADOW_DISTANCE_FIELD       ,   /**< Unreal: saturate( ( d - 0.5 ) x invPenumbra + 0.5 ) per channel */
        SHADOW_SHADOWMASK               /**< Unity: the texel is the visibility per channel */
    };

    /** The prefiltered level convention of a reflection cube; the values are those of MATERIAL::CBakedLightingDefinition::EMipConvention */
    enum EMips
    {
        MIPS_UNREAL = 0             ,
        MIPS_UNITY                  ,
        MIPS_FILAMENT
    };

    /** The custom parameter slots; each is a 4 component value */
    enum ESlot
    {
        SLOT_LIGHTMAP_SCALE_BIAS = 0,   /**< xy scale, zw bias of the lightmap coordinate */
        SLOT_COEFFICIENT_SCALE0     ,   /**< Unreal: the decode of the first coefficient texel */
        SLOT_COEFFICIENT_ADD0       ,
        SLOT_COEFFICIENT_SCALE1     ,   /**< Unreal: the decode of the second coefficient texel */
        SLOT_COEFFICIENT_ADD1       ,
        SLOT_SOURCE_BASIS           ,   /**< 3 slots: the rows of the scene to source axes rotation for the decode of directions; w: the scale of the direction map, the factor of the specular light of the dominant direction, 0 */
        SLOT_SHADOW_SCALE_BIAS = SLOT_SOURCE_BASIS + 3,
        SLOT_INV_PENUMBRA           ,   /**< per shadow map channel */
        SLOT_PROBE                  ,   /**< 7 slots: the irradiance polynomial (CSkyAmbientSubRenderState::GetIrradiancePolynomial) */
        SLOT_REFLECTION = SLOT_PROBE + 7, /**< 4 slots per cube: ( capture position, weight ), ( box minimum or sphere centre, projection 0 none / 1 box / 2 sphere ), ( box maximum or ( sphere radius, 0, 0 ), intensity ), ( average brightness, 0, 0, 0 ) */
        SLOT_LIGHT = SLOT_REFLECTION + 8, /**< 5 slots per mixed light: ( world position or direction to the light, 1 or 0 ), ( colour, shadow channel or -1 ), attenuation ( range, constant, linear, quadratic ), ( spot direction, 0 ), spot ( cos inner / 2, cos outer / 2, falloff, 1 or 0 ) */
        SLOT_COUNT = SLOT_LIGHT + 20
    };

    static const UInt32 MaxLights = 4;
    static const UInt32 MaxReflections = 2;

    /** The first custom parameter index of the state */
    static const UInt32 CustomParameterBase = 400;

    /** The type name of the state and of its factory: "GucefBakedLighting" */
    static const Ogre::String& GetTypeName( void );

    /** The name of the local fragment program parameter with the sum of the reflection weights */
    static const Ogre::String& GetReflectionWeightName( void );

    static size_t GetCustomParameterIndex( UInt32 slot );

    CBakedLightingSubRenderState( void );

    virtual ~CBakedLightingSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Names and values: lightmap none|unreal_hq|unreal_lq|linear|linear_directional, uv <set>, shadow
     *  none|distance_field|shadowmask, stationary <0-4>, probes on|off, reflection <0-2>, mips unreal|unity|filament (both
     *  cubes), mips0 / mips1, lightmap_texture, direction_texture, shadow_texture, sky_occlusion_texture, ambient_occlusion_texture, cube0, cube1 <resource name>,
     *  group <resource group>, directional_specular on|off (the specular light of the dominant direction, on by default),
     *  instance_biases <texture coordinate, 0: none>
     */
    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Instanced drawing (CInstancedCellRenderable): the float4 per instance on a texture coordinate holds the lightmap uv
     *  bias (xy) and the shadow map uv bias (zw) of the instance, added to the coordinate after the scale and bias of the
     *  binding (Unreal: LightMapCoordinate * scale + bias + the per instance bias). 0 (the default): none.
     */
    void SetInstanceBiases( UInt32 texCoord );
    UInt32 GetInstanceBiases( void ) const;

    /** Whether the state gives diffuse light: a lightmap or the probes */
    bool HasDiffuse( void ) const;

    void SetLightmap( ELightmap lightmap, UInt32 uvSet, const Ogre::String& texture, const Ogre::String& directionTexture );
    ELightmap GetLightmap( void ) const;
    void SetShadow( EShadow shadow, const Ogre::String& texture );
    EShadow GetShadow( void ) const;
    void SetStationaryLightCount( UInt32 count );
    UInt32 GetStationaryLightCount( void ) const;
    void SetUsesProbes( bool usesProbes );
    bool GetUsesProbes( void ) const;
    /** 'index' below MaxReflections; an empty texture removes that cube and those after it */
    void SetReflection( UInt32 index, const Ogre::String& cube, EMips mips );
    UInt32 GetReflectionCount( void ) const;
    /** Unreal: the reflections are mixed with the luminance of the baked diffuse light over the average brightness of the capture */
    void SetReflectionMixing( bool isMixing );
    bool IsReflectionMixing( void ) const;
    /** Unreal stationary sky light: the sky occlusion map (bent normal, visibility) at the lightmap coordinate; empty: none */
    void SetSkyOcclusion( const Ogre::String& texture );
    const Ogre::String& GetSkyOcclusion( void ) const;
    /** The ambient occlusion mask (red) at the lightmap coordinate; empty: none */
    void SetAmbientOcclusion( const Ogre::String& texture );
    const Ogre::String& GetAmbientOcclusion( void ) const;
    /** Whether a lightmap with a direction gives specular light, true at first */
    void SetDirectionalSpecular( bool isSpecular );
    bool IsDirectionalSpecular( void ) const;
    void SetResourceGroup( const Ogre::String& group );

    virtual void updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                          const Ogre::Pass* pass                   ,
                                          const Ogre::AutoParamDataSource* source  ,
                                          const Ogre::LightList* lightList         ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool AddTexture( Ogre::Pass* dstPass, const Ogre::String& name, Ogre::TextureType type, bool isFiltered, Int32& samplerIndex );

    ELightmap m_lightmap;
    UInt32 m_uvSet;
    UInt32 m_instanceBiasTexCoord;
    EShadow m_shadow;
    UInt32 m_lightCount;
    Ogre::String m_materialName;            /**< the material of the pass, for what is refused of it */
    bool m_usesProbes;
    UInt32 m_reflectionCount;
    EMips m_mips[ MaxReflections ];
    Ogre::String m_lightmapTexture;
    Ogre::String m_directionTexture;
    Ogre::String m_shadowTexture;
    Ogre::String m_skyOcclusionTexture;
    Ogre::String m_ambientOcclusionTexture;
    bool m_isDirectionalSpecular;
    bool m_isPbr;                           /**< the pass has the metal roughness lighting, known from preAddToRenderState() on */
    bool m_isReflectionMixing;
    Ogre::String m_cubes[ MaxReflections ];
    Ogre::String m_group;
    Int32 m_lightmapSampler;
    Int32 m_directionSampler;
    Int32 m_shadowSampler;
    Int32 m_dfgSampler;
    Int32 m_cubeSamplers[ MaxReflections ];
    Int32 m_skyOcclusionSampler;
    Int32 m_ambientOcclusionSampler;
    Ogre::GpuSharedParametersPtr m_sharedParameters;
    Ogre::RTShader::UniformParameterPtr m_sharedConstants[ CSkyAmbientSubRenderState::SharedConstantCount ];
    size_t m_sharedIndices[ CSkyAmbientSubRenderState::SharedConstantCount ];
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */
