/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#include "gucefMATERIAL_CColourGradingLut.h"
#define GUCEF_MATERIAL_CCOLOURGRADINGLUT_H
#endif /* GUCEF_MATERIAL_CCOLOURGRADINGLUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#include "pluginglueOGRENEXT_COgreNextBloom.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBLOOM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H
#include "pluginglueOGRENEXT_COgreNextHeightFog.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHEIGHTFOG_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H
#include "pluginglueOGRENEXT_COgreNextExposureMeter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H
#include "pluginglueOGRENEXT_COgreNextAerialPerspective.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H
#include "pluginglueOGRENEXT_COgreNextCloudShadow.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H
#include "pluginglueOGRENEXT_COgreNextIndirectLight.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINDIRECTLIGHT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#include "pluginglueOGRENEXT_COgreNextSky.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#include "pluginglueOGRENEXT_COgreNextSkyAtmosphere.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H
#include "pluginglueOGRENEXT_COgreNextSkyLight.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYLIGHT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#include "pluginglueOGRENEXT_COgreNextOutline.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#include "pluginglueOGRENEXT_COgreNextScreenSpace.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H
#include "pluginglueOGRENEXT_COgreNextScreenWarp.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H
#include "pluginglueOGRENEXT_COgreNextSubsurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#include "pluginglueOGRENEXT_COgreNextVolumetricFog.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreColourValue.h"
#include "OgreImage2.h"
#include "OgreMaterial.h"
#include "Compositor/OgreCompositorWorkspaceListener.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look of a scene on screen (MATERIAL::CSceneLookDefinition, the files .guplook) as one compositor workspace for a camera and a target: the scene is
 *  drawn into a float texture in linear light, its exposure is that of the settings or metered (COgreNextExposureMeter), and one pass puts the
 *  bloom (COgreNextBloom), the vignette and the grading table with the tone mapping (MATERIAL::CColourGradingLut) into the target. The formulas and
 *  settings are those of CSceneLook of pluginglueOGRE; the exposure is applied to the finished picture and not in the materials.
 *
 *  Every frame Update() blends the volumes of the definition for the place of the camera (their nodes are found by name in the scene manager)
 *  and gives the passes the values as constants. The workspace is made again only when a node of it comes or goes: the bloom, the metering.
 *
 *  The exposure is
 *  - fixed: the EV100 and the compensation of the settings, or in a scene with relative units the compensation alone;
 *  - held by SetExposureOverride();
 *  - automatic: metered and adapted on the GPU, so a frame is drawn with its own exposure. GetCurrentEv100() is some frames behind then.
 *  The material graphs get the exposure that the CPU knows (COgreNextGraphPassData::SetExposure()).
 *
 *  The render queues from GetUnexposedQueue() up and the overlays are drawn on the finished picture, without its depth.
 *
 *  The fog is that of the definition (COgreNextHeightFog) on the PBS of GUCEF, in the workspace of the look and not in the render queues
 *  above. The sun is the light of the node of the definition, or without one that of its elevation and azimuth from +Z.
 *
 *  The sky is that of the definition (COgreNextSky) with its atmosphere (COgreNextSkyAtmosphere), clouds and their shadow
 *  (COgreNextCloudShadow), the aerial perspective (COgreNextAerialPerspective) and the light of the sky on the scene (COgreNextSkyLight),
 *  which takes the place of the ambient light. With an atmosphere the light of the sun gets the colour that the air leaves of it, until
 *  Destroy() gives it back. Update() draws the tables and maps of the sky, so call it between two frames.
 *
 *  The screen space effects are those of COgreNextScreenSpace, the volumetric fog is that of COgreNextVolumetricFog, and the light below the surface of
 *  the materials with a subsurface profile is that of COgreNextSubsurface. With one of them, or with a material graph that reads the opaque scene, the
 *  scene is drawn in two parts: the render queues below AfterOpaqueQueue, which have the opaque objects and the sky, and those from there on. The second part reads the
 *  depth and the colour of the first one. The order is: the depth, the occlusion, the opaque scene, the light below the surfaces, the volumetric fog, the second part, the
 *  depth of field, the motion blur, the exposure and the bloom.
 *
 *  The light that the surfaces throw on each other is that of COgreNextIndirectLight, by the setting indirectLighting of the definition. Its automatic value
 *  is the irradiance field for a scene without baked light (SetBakedLight()) on a render system with compute shaders, and nothing otherwise.
 *
 *  Of the definition the mesh of a sky and the scale of the indirect light on lightmaps are not drawn; Create() logs which of them it has. An ambient light with a colour is set in the scene manager until Destroy().
 *
 *  The scene manager, the camera and the target have to stay until Destroy(). Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSceneLook : private Ogre::CompositorWorkspaceListener
{
    public:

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
        FEATURE_AERIAL_PERSPECTIVE,
        FEATURE_AMBIENT_OCCLUSION,
        FEATURE_REFLECTIONS,
        FEATURE_DEPTH_OF_FIELD,
        FEATURE_MOTION_BLUR,
        FEATURE_VOLUMETRIC_FOG,
        FEATURE_SUBSURFACE,         /**< the blur of the light below the surface */
        FEATURE_INDIRECT_LIGHT,     /**< the light between the surfaces */
        FEATURE_ANTIALIASING,       /**< the filter on the finished picture */
        FEATURE_OUTLINE,            /**< the line around hidden objects */
        FEATURE_SCREEN_WARP,        /**< the distortion and the fringe */
        FEATURE_COLOUR_FILTER,
        FEATURE_COUNT
    };

    /** The first render queue that is drawn after the opaque scene and can read it */
    static const UInt8 AfterOpaqueQueue = 213;

    COgreNextSceneLook( void );

    virtual ~COgreNextSceneLook();

    /** The shadow node of the scene pass, empty for none. Before Create() */
    void SetShadowNode( const CORE::CString& name );

    /** The colour behind the scene in linear light, black at first. Before Create() */
    void SetBackground( const Ogre::ColourValue& colour );

    /** The first render queue that is drawn after the tone mapping, 254 at first. Before Create() */
    void SetUnexposedQueue( UInt8 queue );
    UInt8 GetUnexposedQueue( void ) const;

    /** Whether the scene has baked light, which the automatic indirect light leaves to it; false at first */
    void SetBakedLight( bool hasBakedLight );

    /** Makes the light between the surfaces again, for objects that moved or have other materials */
    void InvalidateIndirectLight( void );

    /** For its resolution and range before Create(), and for its state */
    COgreNextIndirectLight& GetIndirectLight( void );

    /**
     *  The antialiasing of the finished picture, 0 to 1; 1 at first. It smooths the steps of the edges that the picture has. A target with several samples for a pixel
     *  gets none
     */
    void SetAntialiasingStrength( Float32 strength );
    Float32 GetAntialiasingStrength( void ) const;

    /** The line around objects that are behind others. The settings can change at any time and hold after Destroy() */
    COgreNextOutline& GetOutline( void );

    /** The distortion of the picture and the colour filter. The settings can change at any time and hold after Destroy() */
    COgreNextScreenWarp& GetScreenWarp( void );

    /** Makes the look with a copy of 'definition'. 'resourceGroup' has its grading tables. False with the reason; nothing is left behind then */
    bool Create( Ogre::SceneManager* sceneManager, Ogre::TextureGpu* target, Ogre::Camera* camera, const MATERIAL::CSceneLookDefinition& definition,
                 const CORE::CString& resourceGroup, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Before a frame, with the time since the last one */
    void Update( Float32 deltaSeconds );

    /** Holds the exposure at 'ev100' whatever the settings say, without the compensation */
    void SetExposureOverride( Float32 ev100 );

    void ClearExposureOverride( void );

    void Enable( EFeature feature, bool enabled );

    bool IsEnabled( EFeature feature ) const;

    /** The settings of the last Update(), with the volumes */
    const MATERIAL::CLookSettings& GetCurrentSettings( void ) const;

    /** The exposure in EV100, and the factor on the light of the scene: 2^compensation / ( 1.2 x 2^EV100 ) */
    Float32 GetCurrentEv100( void ) const;
    Float32 GetCurrentExposureScale( void ) const;

    /** The luminance of the scene that was metered last; false when the exposure is not automatic or before there is one */
    bool GetMeteredSceneLuminance( Float32& luminance ) const;

    /** NULL without a look. It can be another one after each Update() */
    Ogre::CompositorWorkspace* GetWorkspace( void ) const;

    /** The parts of the sky; they are not created when the look has none */
    const COgreNextSky& GetSky( void ) const;
    const COgreNextSkyAtmosphere& GetSkyAtmosphere( void ) const;
    const COgreNextSkyLight& GetSkyLight( void ) const;
    const COgreNextCloudShadow& GetCloudShadow( void ) const;

    /** NULL while the look has none or it is switched off */
    const COgreNextVolumetricFog* GetVolumetricFog( void ) const;

    /** Whether the scene is drawn in two parts */
    bool IsSceneSplit( void ) const;

    /** The unit vector towards the sun of the last Update() */
    const Ogre::Vector3& GetSunDirection( void ) const;

    /** How often the workspace was made since Create() */
    UInt32 GetBuildCount( void ) const;

    private:

    typedef GUCEF::vector< Ogre::SceneNode* > TSceneNodeVector;

    /** What a workspace is made with */
    enum EPart
    {
        PART_BLOOM = 1,
        PART_METER = 2,
        PART_OCCLUSION = 4,
        PART_REFLECTION = 8,
        PART_LENS = 16,             /**< depth of field or motion blur */
        PART_FOG = 32,
        PART_SUBSURFACE = 64,
        PART_SCENEREADERS = 128,    /**< materials that read the opaque scene */
        PART_SURFACEREADERS = 256,  /**< materials that read the materials of the opaque scene; with PART_SCENEREADERS */
        PART_FINISH = 512,          /**< a last pass on the finished picture */
        PART_OUTLINE = 1024,        /**< the outline in that pass; with PART_FINISH */

        PARTS_WITH_DEPTH = PART_OCCLUSION | PART_REFLECTION | PART_LENS | PART_FOG | PART_SUBSURFACE | PART_SCENEREADERS | PART_OUTLINE
    };

    virtual void workspacePreUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void passEarlyPreExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void passPreExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void passSceneAfterShadowMaps( Ogre::CompositorPassScene* pass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void passPosExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void workspacePosUpdate( Ogre::CompositorWorkspace* workspace ) GUCEF_VIRTUAL_OVERRIDE;

    /** The settings for the place of the camera */
    void BlendVolumes( void );

    bool IsBuiltWith( UInt32 part ) const;
    bool IsBloomOn( void ) const;

    bool IsMetering( void ) const;

    void UpdateExposure( void );

    /** Gives the shaders the direction and the light of the sun, and the light its colour behind the atmosphere */
    void UpdateSun( void );

    /** A part of the sky that cannot be made is left out with a warning */
    void CreateSky( void );

    void DestroySky( void );

    /** Draws the tables, the clouds and the light of the sky that are out of date */
    void UpdateSky( Float32 deltaSeconds );

    bool HasSkyLight( void ) const;

    /** The indirect light that the definition and the scene ask for */
    COgreNextIndirectLight::EKind GetWantedIndirectLight( void ) const;

    void UpdateIndirectLight( Float32 deltaSeconds );

    /** Sets the ambient light of the definition or none beside the light of the sky */
    void UpdateAmbient( void );

    /** The bits of EPart that the workspace needs */
    UInt32 GetWantedParts( void );

    /** The settings of the definition without the effects that are switched off */
    MATERIAL::CScreenSpaceSettings GetScreenSpaceSettings( void ) const;

    /** Makes what the parts of a workspace need */
    bool PrepareParts( UInt32 parts, CORE::CString& problem );

    /** Adds the passes of the scene up to the finished picture in linear light */
    void AddScenePasses( Ogre::CompositorNodeDef& node, UInt32 parts );

    Ogre::CompositorPassSceneDef* AddScenePass( Ogre::CompositorNodeDef& node, const CORE::CString& target, UInt8 firstQueue, UInt8 endQueue, UInt32 identifier, bool isFirst ) const;

    bool IsAntialiasingOn( void ) const;

    /** The material of the last pass with the outline or without it */
    CORE::CString GetFinishMaterialName( bool withOutline ) const;

    /** Switches what the features add to the materials on for the passes of the look */
    void SetFeaturesActive( bool isActive );

    /** Bakes the grading table when the settings of it changed and gives it to the GPU */
    bool UpdateGradingTable( CORE::CString& problem );

    bool LoadSourceLut( const CORE::CString& textureName, CORE::CString& problem );

    void UpdateConstants( void );

    void UpdateFinishConstants( void );

    bool Build( CORE::CString& problem );

    void RemoveWorkspace( void );

    COgreNextSceneLook( const COgreNextSceneLook& src );               /**< not implemented */
    COgreNextSceneLook& operator=( const COgreNextSceneLook& src );    /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::TextureGpu* m_target;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    CORE::CString m_name;                   /**< of the workspace, its node and the materials */
    CORE::CString m_resourceGroup;
    CORE::CString m_shadowNode;
    Ogre::CompositorShadowNode* m_disabledShadowNode;   /**< during a pass that has no light with a shadow */
    Ogre::ColourValue m_background;
    UInt8 m_unexposedQueue;
    MATERIAL::CSceneLookDefinition m_definition;
    TSceneNodeVector m_volumeNodes;
    MATERIAL::CLookSettings m_settings;
    MATERIAL::CLookSettings m_bakedSettings;
    bool m_isGradingBaked;
    CORE::CString m_sourceLutTexture;
    MATERIAL::CColourGradingLut m_gradingLut;
    Ogre::Image2 m_gradingImage;
    Ogre::TextureGpu* m_gradingTexture;
    Ogre::MaterialPtr m_material;
    COgreNextBloom m_bloom;
    COgreNextExposureMeter m_meter;
    COgreNextHeightFog m_fog;
    COgreNextSkyAtmosphere m_atmosphere;
    COgreNextSky m_sky;
    COgreNextSky m_skyLightSource;          /**< the cube of the definition for the light of the sky, when it has one */
    COgreNextSkyLight m_skyLight;
    COgreNextCloudShadow m_cloudShadow;
    COgreNextAerialPerspective m_aerialPerspective;
    COgreNextScreenSpace m_screenSpace;
    COgreNextVolumetricFog m_volumetricFog;
    COgreNextSubsurface m_subsurface;
    COgreNextOutline m_outline;
    COgreNextScreenWarp m_screenWarp;
    Float32 m_antialiasingStrength;
    Ogre::MaterialPtr m_finishMaterials[ 2 ];   /**< without and with the outline */
    COgreNextIndirectLight m_indirectLight;
    COgreNextIndirectLight::EKind m_failedIndirectLight;    /**< what could not be made, for one message */
    bool m_hasBakedLight;
    UInt32 m_materialChangeCount;           /**< of the materials of the PBS when m_hasSceneReaders was found */
    bool m_hasSceneReaders;
    bool m_hasSurfaceReaders;
    Float32 m_skySeconds;                   /**< for the wind of the clouds */
    bool m_isSkyLightWithClouds;
    Ogre::Light* m_sun;
    Ogre::Vector3 m_sunDirection;
    Ogre::ColourValue m_sunColours[ 2 ];    /**< the diffuse and specular colour of the light above the atmosphere */
    bool m_features[ FEATURE_COUNT ];
    bool m_hasExposureOverride;
    Float32 m_exposureOverride;
    Float32 m_ev100;
    Float32 m_exposureScale;
    Float32 m_undrawnSeconds;               /**< the time since the last frame that was drawn */
    UInt32 m_builtParts;                    /**< the bits of EPart of the workspace */
    UInt32 m_buildCount;
    bool m_isAmbientSet;
    Ogre::ColourValue m_previousAmbient[ 2 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */
