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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#include "pluginglueOGRE_CLookSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#include "pluginglueOGRE_CColourGradingLut.h"
#define GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCOLOURGRADINGLUT_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CExposureSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHeightFogSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATEFACTORY_H ? */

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
class Viewport;
class Camera;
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
 *  The look of a scene on screen, for one scene manager and one viewport: it owns the exposure and height fog sub render
 *  states (added to a scheme of its own, "GucefSceneLook", that it sets on the viewport), the high dynamic range target
 *  and its compositor with the luminance chain, the baked grading table, the atmosphere tables, the sky, the sky light
 *  capture and the sun. Every frame Update() blends the volumes of the definition for the position of the camera, adjusts
 *  the exposure (fixed, or automatic from the luminance of the previous frame), bakes the grading table when the blended
 *  settings changed, moves the sun and refreshes the tables and the capture. Helper materials of resource groups that were
 *  registered with COgreShaderTechniqueResolver::AddUnexposedResourceGroup() (grids, gizmos, overlays) keep the
 *  techniques without the look.
 *
 *  STUB: filled in by the sub work package WS21c (the core), with the parts of WS21d (fog), WS21e1 to WS21e3 (sky, sun,
 *  capture) called through their classes. Until then Create() fails with a problem text and Update() does nothing.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneLook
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
        FEATURE_COUNT
    };

    CSceneLook( void );

    ~CSceneLook();

    /**
     *  Builds the look of 'definition' on a scene manager and viewport. The definition is copied. 'resourceGroup' is the
     *  group the generated materials and textures go in. The sun is the light of the node 'definition.sunNode'. False
     *  with 'problem' when a part could not be made; nothing is left behind then.
     */
    bool Create( Ogre::SceneManager* sceneManager, Ogre::Viewport* viewport, const CSceneLookDefinition& definition,
                 const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Per frame: 'deltaSeconds' since the last call, 'camera' for the volume blending and the sky position */
    void Update( Float32 deltaSeconds, Ogre::Camera* camera );

    /** Adds the look sub render states to the shader generator scheme 'schemeName' (for example a shadow scheme variant of the stage) */
    bool AttachToScheme( const CORE::CString& schemeName, CORE::CString& problem );

    /** Holds the exposure at 'ev100' whatever the settings say */
    void SetExposureOverride( Float32 ev100 );

    /** Lets the settings decide the exposure again */
    void ClearExposureOverride( void );

    /** The direction towards the sun (unit vector, up is +Y); turns the sun node */
    void SetSunDirection( const Float32 direction[ 3 ] );

    /**
     *  Puts the sun where it stands at a local solar time ('hours', 0..24), latitude in degrees and day of the year, with
     *  the scene north at 'northAzimuth' radians from +Z about the up axis (CAtmosphereModel::SolarPosition).
     */
    bool SetTimeOfDay( Float32 hours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32 northAzimuth, CORE::CString& problem );

    void Enable( EFeature feature, bool enabled );

    bool IsEnabled( EFeature feature ) const;

    /** The exposure in EV100 of the last Update() */
    Float32 GetCurrentEv100( void ) const;

    /** The blended settings of the last Update() */
    const CLookSettings& GetCurrentSettings( void ) const;

    /** Removes everything that Create() made and restores the viewport */
    void Destroy( void );

    bool IsCreated( void ) const;

    private:

    CSceneLook( const CSceneLook& src );                /**< not implemented */
    CSceneLook& operator=( const CSceneLook& src );     /**< not implemented */

    Ogre::SceneManager* m_sceneManager;
    Ogre::Viewport* m_viewport;
    CORE::CString m_resourceGroup;
    CSceneLookDefinition m_definition;
    CLookSettings m_currentSettings;
    CColourGradingLut m_gradingLut;
    CAtmosphereLuts m_atmosphereLuts;
    CSkyRenderable* m_sky;
    CSkyLightCapture m_skyLight;
    CExposureSubRenderStateFactory m_exposureFactory;
    CHeightFogSubRenderStateFactory m_heightFogFactory;
    Float32 m_currentEv100;
    Float32 m_exposureOverrideEv100;
    Float32 m_sunDirection[ 3 ];
    bool m_hasExposureOverride;
    bool m_features[ FEATURE_COUNT ];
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
