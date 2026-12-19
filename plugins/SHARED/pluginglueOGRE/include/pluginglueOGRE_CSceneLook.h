/*
 *  pluginglueOGRE: the look of a scene on screen: exposure, tonemapping, grading, fog, sky and sun for one scene manager and viewport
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#include "gucefMATERIAL_CLookSettings.h"
#define GUCEF_MATERIAL_CLOOKSETTINGS_H
#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#include "gucefMATERIAL_CColourGradingLut.h"
#define GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#endif /* GUCEF_MATERIAL_CCOLOURGRADINGLUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#include "pluginglueOGRE_CCloudShadowMap.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#include "pluginglueOGRE_CSkyLightCapture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#include "pluginglueOGRE_CSceneLookBloom.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#include "pluginglueOGRE_CScreenSpaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H
#include "pluginglueOGRE_CVolumetricFogCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H ? */

#include "OgreSceneManager.h"
#include "OgreCompositorInstance.h"
#include "OgreTexture.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
class SceneNode;
class Viewport;
class Camera;
class Light;
class RenderTarget;
}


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
 *  The look of a scene on screen, for one scene manager and one viewport: it gives the viewport a material scheme of its
 *  own ("GucefSceneLook", or "GucefSceneLook<n>" while that name is taken by another look) in which every material gets
 *  the exposure and height fog sub render states (COgreShaderTechniqueResolver::SetSchemeSubRenderStates()), adds the
 *  high dynamic range compositor "GucefSceneLook/Hdr" with its luminance chain and the tonemap pass, bakes the grading
 *  table, and owns the atmosphere tables, the sky, the sky light capture and the sun. Helper materials of resource
 *  groups that are registered with COgreShaderTechniqueResolver::AddUnexposedResourceGroup() (grids, gizmos, overlays;
 *  Ogre's internal group) keep techniques without the look. The light power scales are left as they are: the exposure
 *  sub render state exposes every light term.
 *
 *  Every frame Update() blends the volumes of the definition for the position of the camera (the volume nodes are found
 *  by name in the scene manager), sets the exposure, bakes and uploads the grading table when the blended grading
 *  changed, moves the sun and refreshes the tables and the capture. The exposure is fixed (EV100 and compensation of the
 *  settings; a scene in relative units multiplies by 2^compensation only), held by SetExposureOverride(), or automatic:
 *  the luminance chain of the last drawn frame is read back (the 1 x 1 average, or the 64 x 64 texels for the histogram
 *  mode, whose percentiles are taken on the CPU), divided by the exposure that frame was drawn with, metered to a target
 *  EV100 between the limits (MATERIAL::CExposureMath::TargetEv100) and approached with the adaptation speeds. The exposure scale
 *  is written to the shared parameter set "GucefSceneLook" right before the scene of the viewport is drawn (the scene
 *  manager listener sees the viewport or the scene target of the compositor), so several looks on several viewports
 *  each draw with their own.
 *
 *  The grading table of the source (MATERIAL::CLookSettings::gradingLutTexture) is read from the resource group of the look: a
 *  strip of N slices of N x N texels side by side (N^2 x N, red along a slice, green down it from the first row, blue
 *  from slice to slice, sRGB encoded), the layout of the Unreal colour grading strip; converters write other layouts in
 *  this one. When a compositor "GucefSceneLook/Bloom" exists it is put before the high dynamic range compositor (its
 *  output goes into the 16 bit scene texture) while bloom is enabled.
 *
 *  The screen space effects of the definition (MATERIAL::CScreenSpaceSettings: ambient occlusion, reflections, depth of field, motion blur; one
 *  feature each) and the froxel volumetric fog (MATERIAL::CVolumetricFogSettings, FEATURE_VOLUMETRIC_FOG) are compositors in front of the bloom
 *  and high dynamic range compositors, in the order ambient occlusion, reflections, fog, depth of field, motion blur, behind a capture
 *  compositor at the front of the chain that makes the depth of the scene available (CScreenSpaceCompositor). They run when their
 *  feature is on and the definition has values that switch them on. While the froxel fog runs, the fog of the definition is written to
 *  the height fog states as mode none: the froxel fog replaces the density of the height fog (the aerial perspective stays). Update()
 *  notes the camera for the motion blur: call it once a frame before the scene is drawn. Where a render system cannot make the capture
 *  target the effects are not in the chain (a warning is logged) and the look draws without them.
 *
 *  The screen space subsurface scattering (CSubsurfaceCompositor) is the first compositor of the chain while FEATURE_SUBSURFACE
 *  is on and the render system supports it (CSubsurfaceCompositor::IsSupported()): the look makes the material scheme
 *  "<scheme of the look>/Subsurface" with the sub render states of the look and CSubsurfaceSchemeSubRenderState, in which
 *  the materials with the shading model subsurfaceProfile and the option split on write their diffuse and specular light
 *  apart. The scene is drawn a second time into that pass (the passes that scatter nothing fail the depth test, so the cost
 *  is the vertex work of the scene). The compositor runs from the frame after the first material with the option split on
 *  was made (CSubsurfaceCompositor::HasSplitMaterials()), so a scene without such materials pays nothing. Without the
 *  compositor (feature off, not running or not supported) such materials draw the sum of the two terms in the scheme of
 *  the look: unscattered, as with the option split off.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneLook : public Ogre::SceneManager::Listener        ,
                                                   public Ogre::CompositorInstance::Listener
{
    public:

    static const char* const SchemeName;            /**< "GucefSceneLook": the material scheme of the first look */
    static const char* const CompositorName;        /**< "GucefSceneLook/Hdr" */
    static const char* const BloomCompositorName;   /**< "GucefSceneLook/Bloom", provided by the bloom work */

    /** The parts of the look that can be switched off */
    enum EFeature
    {
        FEATURE_EXPOSURE = 0,
        FEATURE_TONEMAP,
        FEATURE_BLOOM,
        FEATURE_VIGNETTE,
        FEATURE_FOG,
        FEATURE_SKY,
        FEATURE_CLOUDS,
        FEATURE_SKY_LIGHT,
        FEATURE_SUBSURFACE,                         /**< the screen space subsurface scattering pass, CSubsurfaceCompositor */
        FEATURE_AMBIENT_OCCLUSION,                  /**< the screen space effects of MATERIAL::CSceneLookDefinition::screenSpace, CScreenSpaceCompositor */
        FEATURE_REFLECTIONS,
        FEATURE_DEPTH_OF_FIELD,
        FEATURE_MOTION_BLUR,
        FEATURE_VOLUMETRIC_FOG,                     /**< the froxel volumetric fog of MATERIAL::CSceneLookDefinition::volumetricFog, CVolumetricFogCompositor */
        FEATURE_COUNT
    };

    CSceneLook( void );

    virtual ~CSceneLook();

    /**
     *  Builds the look of 'definition' on a scene manager and viewport. The definition is copied. 'resourceGroup' is the
     *  group the generated materials and textures go in. The sun is the first light at or under the node
     *  'definition.sunNode'. Needs the run time shader system of COgreRootSetup. False with 'problem' when a part could not
     *  be made; nothing is left behind then.
     */
    bool Create( Ogre::SceneManager* sceneManager, Ogre::Viewport* viewport, const MATERIAL::CSceneLookDefinition& definition,
                 const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Per frame: 'deltaSeconds' since the last call, 'camera' for the volume blending and the sky position */
    void Update( Float32 deltaSeconds, Ogre::Camera* camera );

    /** Adds the look sub render states to the shader generator scheme 'schemeName' (for example a shadow scheme variant of the stage) */
    bool AttachToScheme( const CORE::CString& schemeName, CORE::CString& problem );

    /** Holds the exposure at 'ev100' whatever the settings say (no compensation) */
    void SetExposureOverride( Float32 ev100 );

    /** Lets the settings decide the exposure again */
    void ClearExposureOverride( void );

    /** The direction towards the sun (unit vector, up is +Y); turns the sun node */
    void SetSunDirection( const Float32 direction[ 3 ] );

    /**
     *  Puts the sun where it stands at a local solar time ('hours', 0..24), latitude in degrees and day of the year, with
     *  the scene north at 'northAzimuth' radians from +Z about the up axis (MATERIAL::CAtmosphereModel::SolarPosition).
     */
    bool SetTimeOfDay( Float32 hours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32 northAzimuth, CORE::CString& problem );

    void Enable( EFeature feature, bool enabled );

    bool IsEnabled( EFeature feature ) const;

    /** The exposure in EV100 of the last Update() */
    Float32 GetCurrentEv100( void ) const;

    /** The scale the scene colour is multiplied by since the last Update(): 2^compensation / ( 1.2 x 2^EV100 ) */
    Float32 GetCurrentExposureScale( void ) const;

    /** The scene luminance (cd/m2 in a physical scene: the metered value divided by the exposure it was drawn with) of the last read back; false before one */
    bool GetMeteredSceneLuminance( Float32& luminance ) const;

    /** The blended settings of the last Update() */
    const MATERIAL::CLookSettings& GetCurrentSettings( void ) const;

    /** The material scheme of the viewport while the look exists */
    const CORE::CString& GetSchemeName( void ) const;

    /** The light of the sun node, NULL without one */
    Ogre::Light* GetSunLight( void ) const;

    /**
     *  The capture of the sky light: created when the definition takes the ambient light from the sky (SSky::ambientFromSky,
     *  SAmbient::fromSky) or names a sky light cube (SSky::skyLightCubemap) and FEATURE_SKY_LIGHT is on
     */
    const CSkyLightCapture& GetSkyLightCapture( void ) const;

    /** Whether the sky light lights the scene: its sub render states are in the look scheme and the scene ambient light is black */
    bool IsSkyLightActive( void ) const;

    /** Whether the subsurface scattering pass is in the chain of the viewport and switched on: FEATURE_SUBSURFACE and a render system that supports it (it runs once a material with the option split is made) */
    bool IsSubsurfaceActive( void ) const;

    /** The subsurface scattering pass of the look; not created when FEATURE_SUBSURFACE was off at Create() until it is switched on */
    const CSubsurfaceCompositor& GetSubsurfaceCompositor( void ) const;

    /**
     *  The materials with the option split that the subsurface pass does not draw (or does not light completely), each with the reason: a blended
     *  surface, a ninth subsurface profile, mixed baked lights that have no split term. The list is of the process (the passes are made per
     *  material scheme by every look) and as long as the programs of the materials stand; the reasons are also in the error log.
     */
    void GetSubsurfaceRefusals( CSubsurfaceCompositor::TRefusedMaterialVector& refused ) const;

    /** Whether the compositor of an effect is in the chain and runs (its feature is on and the definition switches it on) */
    bool IsScreenSpaceEffectActive( CScreenSpaceCompositor::EEffect effect ) const;

    /** Whether the froxel fog runs */
    bool IsVolumetricFogActive( void ) const;

    const CScreenSpaceCompositor& GetScreenSpaceCompositor( void ) const;

    const CVolumetricFogCompositor& GetVolumetricFogCompositor( void ) const;

    /**
     *  Makes 'definition' the new values of the screen space effects and the volumetric fog; false with 'problem' when they do not validate
     *  or the fog grid cannot be made. The rest of the look is not touched.
     */
    bool SetScreenSpaceSettings( const MATERIAL::CScreenSpaceSettings& screenSpace, const MATERIAL::CVolumetricFogSettings& volumetricFog, CORE::CString& problem );

    /** The sky of the look, NULL without one (no sky kind, FEATURE_SKY off at Create() or the sky could not be made) */
    const CSkyRenderable* GetSky( void ) const;

    /**
     *  The cloud shadow map: created with the sky when the sky of the definition has clouds, redrawn by Update() while
     *  FEATURE_CLOUDS is on and the sun is above the horizon
     */
    const CCloudShadowMap& GetCloudShadowMap( void ) const;

    /**
     *  Whether the clouds shadow the scene: the map exists and FEATURE_CLOUDS is on. The sub render state
     *  GucefCloudShadow is then in the look schemes and the terrain materials (CGupTerrainMaterialGenerator) read the map.
     */
    bool IsCloudShadowActive( void ) const;

    /** Removes everything that Create() made and restores the viewport */
    void Destroy( void );

    bool IsCreated( void ) const;

    virtual void preFindVisibleObjects( Ogre::SceneManager* source                       ,
                                        Ogre::SceneManager::IlluminationRenderStage irs  ,
                                        Ogre::Viewport* viewport                         ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSceneLook( const CSceneLook& src );                /**< not implemented */
    CSceneLook& operator=( const CSceneLook& src );     /**< not implemented */

    typedef GUCEF::vector< Ogre::SceneNode* > TSceneNodeVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    /** The sub render state types of the look scheme for the current features and definition */
    void GetSchemeSubRenderStates( GUCEF::vector< Ogre::String >& types ) const;

    /** Bakes the grading table for the current settings and features and uploads it */
    bool UpdateGradingTable( CORE::CString& problem );

    /** Reads the grading table of the source texture of the settings into the baker; no texture: none */
    bool LoadSourceLut( const CORE::CString& textureName, CORE::CString& problem );

    /** The exposure for this frame */
    void UpdateExposure( Float32 deltaSeconds );

    /** Reads the luminance chain of the last drawn frame: the weighted mean of the log2 of the exposed luminance */
    bool ReadMeteredLog2Luminance( Float32& log2Luminance );

    /** Turns the node of the sun light so the light shines from 'direction' */
    void TurnSun( const Float32 direction[ 3 ] );

    /** Sets the world transforms of the volumes from their nodes */
    void UpdateVolumeTransforms( void );

    /** The sun illuminance above the atmosphere for the sky and the fog, and the colour of the sun light through the atmosphere at 'cameraAltitude' */
    void UpdateSun( Float32 cameraAltitude );

    /** Writes the fog, sun and aerial perspective of the look into the shared parameters of CHeightFogSubRenderState */
    void WriteSharedParameters( void );

    /** Finds the nodes with the user data "skyMesh" true and puts their entities in the render queue of the sky */
    void CollectSkyMeshes( void );

    /** The sky of the definition as drawn with the current features: without clouds when FEATURE_CLOUDS is off */
    MATERIAL::CSceneLookDefinition::SSky GetDrawnSky( void ) const;

    /** Makes the sky light capture and, for a sky light cube, the sky that draws that cube into the capture */
    bool CreateSkyLight( CORE::CString& problem );

    /** Captures the sky light when the capture needs it and writes it into the shared parameters of the sky light states */
    void UpdateSkyLight( Float32 deltaSeconds, const Float32 cameraPosition[ 3 ] );

    /** Sets the ambient light of the scene: black while the sky light is active, else that of the definition or the one before Create() */
    void ApplySceneAmbient( void );

    /** Gives the look schemes (own and attached) the sub render states and the textures of the current features */
    void ApplySchemeSubRenderStates( void );

    /** Makes the material scheme of the subsurface pass and the compositor; the look is a created look */
    bool CreateSubsurface( CORE::CString& problem );

    /** Gives the material scheme of the subsurface pass the sub render states and the textures of the look and the state that marks it */
    void ApplySubsurfaceScheme( void );

    /** True when one of the screen space effects or the volumetric fog is switched on */
    bool IsScreenSpaceFeatureOn( void ) const;

    /** Makes the screen space compositors and the fog compositor for the current definition and features; a failure is logged, the look goes on without them */
    void CreateScreenSpace( void );

    /** Switches the effect compositors and the fog on or off for the current features */
    void UpdateScreenSpace( void );

    /** Gives one scheme the textures of the look: the aerial perspective table and the environment cube */
    void SetSchemeTextures( const Ogre::String& schemeName );

    Ogre::SceneManager* m_sceneManager;
    Ogre::Viewport* m_viewport;
    Ogre::RenderTarget* m_sceneTarget;      /**< the scene texture of the compositor */
    CORE::CString m_resourceGroup;
    CORE::CString m_schemeName;
    CORE::CString m_previousScheme;
    CORE::CString::StringVector m_attachedSchemes;
    MATERIAL::CSceneLookDefinition m_definition;
    MATERIAL::CLookSettings m_currentSettings;
    MATERIAL::CLookSettings m_bakedSettings;
    CORE::CString m_sourceLutTexture;
    MATERIAL::CColourGradingLut m_gradingLut;
    CAtmosphereLuts m_atmosphereLuts;
    CSkyRenderable* m_sky;
    CCloudShadowMap m_cloudShadowMap;
    CSkyLightCapture m_skyLight;
    CSkyRenderable* m_skyLightSource;       /**< the sky that draws the sky light cube of the definition into the capture, NULL for the sky as drawn */
    Ogre::CompositorInstance* m_compositor;
    Ogre::CompositorInstance* m_bloomCompositor;
    CSceneLookBloom m_bloom;
    CSubsurfaceCompositor m_subsurface;
    CScreenSpaceCompositor m_screenSpace;
    CVolumetricFogCompositor m_volumetricFog;
    CORE::CString m_subsurfaceScheme;
    Ogre::TexturePtr m_lutTexture;
    Ogre::Light* m_sun;
    TSceneNodeVector m_volumeNodes;
    TFloatVector m_readback;
    Float32 m_currentEv100;
    Float32 m_exposureScale;
    Float32 m_drawnExposureScale;           /**< the exposure scale of the last frame drawn, which the luminance chain holds */
    Float32 m_autoEv100;
    Float32 m_meteredSceneLuminance;
    Float32 m_exposureOverrideEv100;
    Float32 m_sunDirection[ 3 ];
    bool m_hasExposureOverride;
    bool m_hasAutoEv100;
    bool m_hasDrawnFrame;
    bool m_hasMeteredLuminance;
    bool m_isGradingBaked;
    bool m_isSrgbTarget;
    bool m_features[ FEATURE_COUNT ];
    Ogre::ColourValue m_previousAmbient;
    TSceneNodeVector m_skyMeshNodes;
    GUCEF::vector< Ogre::Vector3 > m_skyMeshOffsets;        /**< the world positions of the sky mesh nodes, relative to the camera */
    GUCEF::vector< Ogre::MovableObject* > m_skyMeshEntities;
    GUCEF::vector< Ogre::uint8 > m_skyMeshQueues;           /**< the render queue groups the sky mesh entities had */
    Float32 m_sunIlluminance[ 3 ];          /**< above the atmosphere: the light colour times its power scale */
    Float32 m_sunSourceDiffuse[ 3 ];
    Float32 m_sunSourceSpecular[ 3 ];
    Float32 m_sunSourcePower;
    bool m_isSunColourChanged;
    Float32 m_skyTime;                      /**< seconds of Update() since Create(): the time of the cloud wind */
    Float32 m_cloudTransmittance;           /**< the share of the sun light that the clouds let through at the camera */
    bool m_isAmbientSet;
    bool m_created;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */
