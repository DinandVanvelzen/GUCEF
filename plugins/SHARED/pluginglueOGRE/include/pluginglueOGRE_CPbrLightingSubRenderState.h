/*
 *  pluginglueOGRE: physically based lighting of a surface as a run time shader system sub render state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
 *  Sub render state "GucefPbrLighting": the lighting of the shader generator (execution order FFP_LIGHTING, it replaces
 *  the lighting of the pass) with the shading models of a material graph. The formulas are those of Ogre's metal
 *  roughness lighting (SGXLib_CookTorrance, used through data/GucefPbr.glsl): GGX, Smith correlated visibility, Schlick
 *  Fresnel, Lambert diffuse, the ambient colour of the scene times the diffuse colour and the ambient occlusion.
 *
 *  With a material graph on the pass (GucefMaterialGraph) the surface is that of the graph:
 *  - defaultLit: base colour, metallic, roughness, ambient occlusion and the normal of the graph; the reflectance of a
 *    dielectric is 0.08 x specular (specular 0.5 is 0.04); the emissive colour is added to the lit colour; alpha = opacity.
 *    With the output anisotropy the specular lobe is Filament's anisotropic GGX (anisotropicLobe: at = max( a ( 1 +
 *    anisotropy ), MIN_ROUGHNESS ), ab = max( a ( 1 - anisotropy ), MIN_ROUGHNESS ), D_GGX_Anisotropic,
 *    V_SmithGGXCorrelated_Anisotropic) along the frame of the output tangent (CMaterialGraphSubRenderState::GetSurfaceTangentName).
 *  - unlit: the colour is the emissive colour, alpha = opacity; no light is evaluated.
 *  - subsurface, twoSidedFoliage, cloth: defaultLit with the terms of the models of Unreal Engine (ShadingModels.ush:
 *    SubsurfaceBxDF, TwoSidedBxDF, ClothBxDF) from the graph outputs subsurfaceColor (the fuzz colour of cloth), opacity
 *    (subsurface) and customData0 (the amount of cloth). The transmission of subsurface and twoSidedFoliage takes the
 *    shadow factor of the light (Unreal takes the transmission shadow, which needs the depth through the object). These
 *    models need a graph.
 *  The other shading models of a graph (subsurfaceProfile, preintegratedSkin, clearCoat, thinTranslucent,
 *  singleLayerWater, hair, eye, perPixel) are not available: the script refuses them by name. The script refuses the
 *  subsurface profile ("profile": the dual specular lobes and the screen space scattering of a profile belong to the
 *  subsurface scattering pass, which does not exist); the graph compiler refuses the translucency lighting modes other
 *  than surfacePerPixel.
 *  Without a graph, defaultLit lights the pass as Ogre's CookTorrance lighting does (the base colour is the diffuse colour
 *  of the pass times the colour of the stages before, the roughness is the red and the metallic the green of the specular
 *  colour of the pass, the reflectance 0.04) and unlit leaves the colour of the stages before.
 *  The position and normal are those GUCEF_Transform publishes when it runs a graph (so a world position offset is lit
 *  where it moved the vertex), else the world view transform of the vertex as CookTorrance does.
 *
 *  Script (in rtshader_system): gucef_lighting defaultLit|unlit|subsurface|twoSidedFoliage|cloth [normal_scale <s>]
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CPbrLightingSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    enum EShadingModel
    {
        SHADING_MODEL_DEFAULT_LIT = 0,
        SHADING_MODEL_UNLIT,
        SHADING_MODEL_SUBSURFACE,           /**< the value of GUCEF_PBR_MODEL_SUBSURFACE in data/GucefPbr.glsl */
        SHADING_MODEL_TWO_SIDED_FOLIAGE,    /**< GUCEF_PBR_MODEL_TWO_SIDED_FOLIAGE */
        SHADING_MODEL_CLOTH                 /**< GUCEF_PBR_MODEL_CLOTH */
    };

    /** The type of the state: "GucefPbrLighting" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a shading model as the graph and the script write it: "defaultLit", "unlit", "subsurface", "twoSidedFoliage", "cloth" */
    static const char* GetShadingModelName( EShadingModel model );

    /** The model of a name; false for a name of no model this state has */
    static bool ParseShadingModel( const Ogre::String& name, EShadingModel& model );

    /**
     *  Whether the name is a shading model of the material graph format that this state does not have, and why: true for
     *  subsurfaceProfile, preintegratedSkin, clearCoat, thinTranslucent, singleLayerWater, hair, eye and perPixel
     */
    static bool IsUnavailableShadingModel( const Ogre::String& name, Ogre::String& reason );

    /** Whether the model takes the light (every model but unlit) */
    static bool IsLitModel( EShadingModel model );

    CPbrLightingSubRenderState( void );

    virtual ~CPbrLightingSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /** "model": a name of ParseShadingModel(); "normal_scale": a number (SetNormalScale) */
    virtual bool setParameter( const Ogre::String& name, const Ogre::String& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /** Writes the light profiles of the lights of the renderable (CLightProfileBinder) when the programs sample them */
    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source,
                                          const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    void SetShadingModel( EShadingModel model );

    EShadingModel GetShadingModel( void ) const;

    /**
     *  The normal scale (script normal_scale, default 1): the tangent space normal output n of the graph becomes
     *  normalize( n * ( scale, scale, 1 ) ) before the normal of the surface is made from it, as glTF's normalTexture.scale.
     *  A scale other than 1 needs a graph with tangentSpaceNormal: without one the programs are not made.
     */
    void SetNormalScale( Float32 scale );

    Float32 GetNormalScale( void ) const;

    /**
     *  Whether the programs of the last render state that used this state light defaultLit with the anisotropic lobe: the
     *  graph has the output anisotropy
     */
    bool IsAnisotropic( void ) const;

    /** Whether the programs of the last render state that used this state light the surface of a material graph */
    bool IsSurfaceFromGraph( void ) const;

    /**
     *  Whether the programs of the last render state that used this state scale the lights by their light profiles: a lit
     *  model while the light profile library of COgreGlobal holds profiles
     */
    bool IsUsingLightProfiles( void ) const;

    private:

    void CreateViewPosition( Ogre::RTShader::ProgramSet& programSet, Ogre::RTShader::ParameterPtr& viewPos, Ogre::RTShader::ParameterPtr& viewNormal, bool needsNormal );
    void AddLights( Ogre::RTShader::ProgramSet& programSet, const Ogre::RTShader::ParameterPtr& viewNormal, const Ogre::RTShader::ParameterPtr& viewPos,
                    const Ogre::RTShader::ParameterPtr& pixel, const Ogre::RTShader::ParameterPtr& outDiffuse, bool hasModelTerms );

    CPbrLightingSubRenderState( const CPbrLightingSubRenderState& src );
    CPbrLightingSubRenderState& operator=( const CPbrLightingSubRenderState& src );

    EShadingModel m_shadingModel;
    Float32 m_normalScale;
    const Ogre::RTShader::RenderState* m_renderState;
    UInt32 m_lightCount;
    bool m_isSurfaceFromGraph;
    bool m_isUsingLightProfiles;
    bool m_isAnisotropic;
    Int32 m_profileSamplerIndex;
    Ogre::RTShader::UniformParameterPtr m_profiles;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */
