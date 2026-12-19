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

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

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

class CMaterialGraphSubRenderState;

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
 *  - clearCoat: defaultLit with Filament's clear coat layer (Filament.md "Clear coat model") from the graph outputs clearCoat
 *    (strength, default 1) and clearCoatRoughness (perceptual, default 0): the coat lobe D_GGX x V_Kelemen x F_Schlick(0.04) x
 *    strength, the base layer attenuated by 1 - Fcc, the f0 of the base seen through the coat (the exact conversion at the
 *    index of refraction 1.5) and the roughness of the base at least that of the coat. The coat takes the normal of the base
 *    layer (the output clearCoatNormal is refused by name).
 *  - subsurfaceProfile: defaultLit with the subsurface profile of the graph ("subsurfaceProfile", or the script option
 *    profile <resource>): the reflectance of the specular lobes from the index of refraction of the profile, the dual
 *    lobes lerp( S( r roughness0 ), S( r roughness1 ), lobeMix ) of the roughness r of the surface, and the thin
 *    transmission ( 1 / 4 exp( -t / d ) + 3 / 4 exp( -t / ( 3 d ) ) ) x transmissionTint x saturate( -N.L ) of the Burley
 *    profile through the thickness t = lerp( thicknessRemap, graph output thickness ) of a light behind the surface. With
 *    the script option split the programs of a material scheme of the subsurface pass (CSubsurfaceSchemeSubRenderState) write the
 *    diffuse light (with the ambient light) to the first colour output and the specular light and the emissive colour to the
 *    second, the two targets of the screen space scattering pass (CSubsurfaceCompositor): the alpha of the first output is the view
 *    depth (the distance along the viewing axis in metres), the alpha of the second is 1 + the slot of the profile. In every other
 *    scheme the pass draws the sum. A split pass that blends (opacity below 1: a translucent or additive material) is refused by
 *    name: the scattering pass has no layers.
 *    A profile with controls of the engine of its source that the runtime does not have is refused by name
 *    (CSubsurfaceProfileLibrary). A profile of the transmission mode regular has transmission only with the graph output
 *    thickness: the thickness through the object from the shadow map is not available.
 *  - hair: the strands of a groom (the vertex layout of CHairRibbonSubRenderState, which the pass needs: the vertex normal is the
 *    tangent of the strand root to tip, the colour of the point multiplies the base colour) lit as CHairLightingSubRenderState lights them
 *    (marschner or kajiyaKay; its lights, rect lights, shadow density, ambient light), from the graph outputs baseColor (the base
 *    colour of the hair), roughness, specular (scales the R lobe, marschner; the white highlight, kajiyaKay), metallic (the scatter,
 *    the scale of the multiple scattering diffuse term: the pin of Unreal's hair model that takes the place of the metallic pin is
 *    named Scatter), customData0 (the backlit scale of the TT lobe, marschner), ambientOcclusion (scales the ambient light), emissive
 *    and opacity. The lobe model (script option hair_model marschner|kajiyaKay, default marschner) and the cuticle shift (hair_shift,
 *    radians, default 0.035) are options of the state, a graph has no output for them. The graph outputs normal, tangent and
 *    anisotropy are refused by name (the normal of the hair is the tangent of the strand). The light profiles, the image based
 *    lighting layers and the baked reflections have no hair term and are not added to it.
 *  The other shading models of a graph (preintegratedSkin, thinTranslucent, singleLayerWater, eye, perPixel) are
 *  not available: the script refuses them by name. The graph compiler refuses the translucency lighting modes other than
 *  surfacePerPixel.
 *  Without a graph, defaultLit lights the pass as Ogre's CookTorrance lighting does (the base colour is the diffuse colour
 *  of the pass times the colour of the stages before, the roughness is the red and the metallic the green of the specular
 *  colour of the pass, the reflectance 0.04) and unlit leaves the colour of the stages before.
 *  The position and normal are those GUCEF_Transform publishes when it runs a graph (so a world position offset is lit
 *  where it moved the vertex), else the world view transform of the vertex as CookTorrance does.
 *
 *  Script (in rtshader_system): gucef_lighting defaultLit|unlit|subsurface|twoSidedFoliage|cloth|clearCoat|subsurfaceProfile|hair
 *  [normal_scale <s>] [profile <resource>] [split on|off] [hair_model marschner|kajiyaKay] [hair_shift <radians>]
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
        SHADING_MODEL_CLOTH,                /**< GUCEF_PBR_MODEL_CLOTH */
        SHADING_MODEL_CLEAR_COAT,           /**< GUCEF_PBR_MODEL_CLEAR_COAT */
        SHADING_MODEL_SUBSURFACE_PROFILE,   /**< GUCEF_PBR_MODEL_SUBSURFACE_PROFILE */
        SHADING_MODEL_HAIR                  /**< the strands of a groom, lit by GucefHairLighting.glsl; no value in GucefPbr.glsl */
    };

    /** The type of the state: "GucefPbrLighting" */
    static const Ogre::String& GetTypeName( void );

    /** The name of a shading model as the graph and the script write it: "defaultLit", "unlit", "subsurface", "twoSidedFoliage", "cloth", "clearCoat", "subsurfaceProfile", "hair" */
    static const char* GetShadingModelName( EShadingModel model );

    /** The name of the pixel program local that holds the normal of the reflection vector of the base layer (Filament's bent normal for an anisotropic surface); absent for an isotropic surface without clear coat */
    static const char* GetReflectNormalName( void );

    /** The name of the pixel program local (float2) that holds the clear coat layer for the image based lighting: Fresnel x strength, the perceptual roughness of the coat; absent without a clear coat */
    static const char* GetCoatName( void );

    /** The model of a name; false for a name of no model this state has */
    static bool ParseShadingModel( const Ogre::String& name, EShadingModel& model );

    /**
     *  Whether the name is a shading model of the material graph format that this state does not have, and why: true for
     *  preintegratedSkin, thinTranslucent, singleLayerWater, eye and perPixel
     */
    static bool IsUnavailableShadingModel( const Ogre::String& name, Ogre::String& reason );

    /** Whether the render state has this state with the shading model hair: the pass has no PixelParams of the metal roughness lighting */
    static bool IsHair( const Ogre::RTShader::RenderState& renderState );

    /** Whether the model takes the light (every model but unlit) */
    static bool IsLitModel( EShadingModel model );

    /**
     *  Whether the render state has this state with the shading model unlit: such a pass writes its emissive colour, it makes no
     *  lighting parameters and takes no sky light, baked light or cloud shadow
     */
    static bool IsUnlit( const Ogre::RTShader::RenderState& renderState );

    /**
     *  Whether the render state has this state with the shading model subsurfaceProfile and the option split on: in a material scheme
     *  of the subsurface pass (CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme()) the pass is drawn by that pass
     */
    static bool IsSplitSubsurface( const Ogre::RTShader::RenderState& renderState );

    /**
     *  The second colour output of the fragment program 'psMain': the specular light of a pass that writes the diffuse and the specular
     *  light apart (see the class), NULL for a pass that writes their sum. The states that add light after this one (sky reflection,
     *  baked reflection, exposure, fog) take the output that holds the term they add to.
     */
    static Ogre::RTShader::ParameterPtr GetSplitSpecularOutput( Ogre::RTShader::Function& psMain );

    CPbrLightingSubRenderState( void );

    virtual ~CPbrLightingSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;

    /** "model": a name of ParseShadingModel(); "normal_scale": a number (SetNormalScale); "profile": a resource name (SetProfile); "split": on or off (SetSplitOutput); "hair_model": marschner or kajiyaKay; "hair_shift": a number of -0.5 to 0.5 */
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

    /** The resource name of the subsurface profile (the model subsurfaceProfile) in place of that of the graph; empty: the profile of the graph */
    void SetProfile( const Ogre::String& resourceName );

    const Ogre::String& GetProfile( void ) const;

    /** Whether the programs write the diffuse and the specular light apart (see the class), for the model subsurfaceProfile */
    void SetSplitOutput( bool split );

    bool IsSplitOutput( void ) const;

    /** The lobe model of the shading model hair (default marschner) and the tilt of its cuticle scales in radians (-0.5 to 0.5, default 0.035) */
    void SetHairModel( CHairLightingSubRenderState::EHairModel model );

    CHairLightingSubRenderState::EHairModel GetHairModel( void ) const;

    bool SetHairShift( Float32 shift );

    Float32 GetHairShift( void ) const;

    /** Whether the programs of the last render state that used this state write the diffuse and the specular light to two colour outputs */
    bool IsWritingSplitOutput( void ) const;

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

    /**
     *  The terms that GucefPbr reads the thickness from a shadow map with, from the matrix that takes a world position to the image space
     *  of the shadow camera (the auto constant texture view projection matrix of Ogre): ( 0, depth per metre ) for an orthographic camera,
     *  ( 1, P22, P23 ) for a perspective camera, P22 and P23 the third row of its projection matrix, so that the distance along the axis of
     *  the camera of a depth z of the image space is P23 / ( z + P22 ). Depth is the native depth of the render system. A matrix
     *  whose depth is not that of an orthographic or perspective camera (a warped shadow camera) gives the terms ( 2, 0, 0, 0 ) and
     *  false: no thickness can be read from its shadow map.
     */
    static bool MakeShadowDepthTerms( const Ogre::Matrix4& textureViewProjection, Ogre::Vector4& terms );

    /**
     *  Whether the programs of the last render state that used this state take the thickness of the transmission of a subsurface profile
     *  (transmission mode regular) from the shadow maps of the shadow mapping state
     */
    bool IsUsingShadowThickness( void ) const;

    private:

    void CreateViewPosition( Ogre::RTShader::ProgramSet& programSet, Ogre::RTShader::ParameterPtr& viewPos, Ogre::RTShader::ParameterPtr& viewNormal, bool needsNormal );
    void AddLights( Ogre::RTShader::ProgramSet& programSet, const Ogre::RTShader::ParameterPtr& viewNormal, const Ogre::RTShader::ParameterPtr& viewPos,
                    const Ogre::RTShader::ParameterPtr& pixel, const Ogre::RTShader::ParameterPtr& outDiffuse, bool hasModelTerms );
    bool CreateHairPrograms( Ogre::RTShader::ProgramSet& programSet, const CMaterialGraphSubRenderState& graphState );
    typedef GUCEF::vector< Ogre::RTShader::UniformParameterPtr > TUniformParameterVector;
    typedef GUCEF::vector< Ogre::RTShader::ParameterPtr > TParameterVector;

    static bool FindShadowTextures( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, TUniformParameterVector& samplers,
                                    TParameterVector& positions, CORE::CString& reason );
    bool CanReadShadowThickness( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, CORE::CString& reason ) const;
    void AddShadowThickness( Ogre::RTShader::ProgramSet& programSet );

    CPbrLightingSubRenderState( const CPbrLightingSubRenderState& src );
    CPbrLightingSubRenderState& operator=( const CPbrLightingSubRenderState& src );

    EShadingModel m_shadingModel;
    Float32 m_normalScale;
    Ogre::String m_profileName;
    bool m_splitOutput;
    bool m_isSplit;
    bool m_isSubsurfaceScheme;                     /**< the pass is drawn in a material scheme of the subsurface pass */
    bool m_isBlended;                              /**< the pass blends with what is behind it */
    UInt32 m_profileSlot;                          /**< the slot of the profile in the subsurface pass (CSubsurfaceCompositor) */
    Ogre::Vector4 m_sss0;
    Ogre::Vector4 m_sss1;
    Ogre::Vector4 m_sss2;
    Ogre::RTShader::ParameterPtr m_specularOut;
    const Ogre::RTShader::RenderState* m_renderState;
    CORE::CString m_materialName;                  /**< the material of the pass this state is linked for, named in the messages */
    UInt32 m_lightCount;
    bool m_isSurfaceFromGraph;
    bool m_isUsingLightProfiles;
    bool m_isAnisotropic;
    Int32 m_profileSamplerIndex;
    bool m_isUsingAreaLights;
    bool m_isSkippingAreaLights;                   /**< the scene has rect lights that this pass cannot light: they add nothing */
    Int32 m_ltcSamplerIndex;                       /**< the texture unit of the LTC matrix table; the BRDF and sphere tables follow */
    Ogre::RTShader::UniformParameterPtr m_profiles;
    bool m_isUsingShadowThickness;                 /**< the transmission takes the thickness from the shadow maps */
    bool m_isWarpedShadowReported;                 /**< a shadow camera that has no depth terms was named in the log */
    UInt32 m_shadowTextureCount;                   /**< the shadow textures of the shadow mapping state the thickness is read from */
    Ogre::RTShader::UniformParameterPtr m_shadowDepthTerms;
    Ogre::RTShader::ParameterPtr m_shadowThickness;
    CHairLightingSubRenderState::EHairModel m_hairModel;
    Float32 m_hairShift;
    bool m_isHairUsingAreaLights;                  /**< the shading model hair and the scene has rect lights: GucefHairLighting integrates over them */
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
