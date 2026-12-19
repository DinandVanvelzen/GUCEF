/*
 *  pluginglueOGRE: the froxel volumetric fog compositor of a viewport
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H
#define GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCompositorInstance.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#include "gucefMATERIAL_CVolumetricFogSettings.h"
#define GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#endif /* GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#include "pluginglueOGRE_CScreenSpaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H ? */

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
 *  The froxel volumetric fog of a viewport (Wronski 2014; Hillaire 2015), a compositor in front of the compositor named in Create(),
 *  behind the screen space effects. The froxel grid (MATERIAL::CVolumetricFogSettings) is view aligned: every froxel is a cell of the picture
 *  by a slice of view depth. The grid is stored as an atlas, the slices side by side in a float texture. Per frame, in three passes
 *  and without any history (nothing is reprojected):
 *
 *  1. inject: for every froxel the extinction (the density scale of the medium at the position of the froxel centre) and the radiance
 *     per metre that the medium scatters towards the camera: scattering x ( ambient + sum of the lights x attenuation x phase
 *     function ), the Henyey-Greenstein phase function of the angle between the direction the light travels and the direction to the
 *     camera, the light colour times its power scale times the exposure scale of the look, the attenuation and spot formulas of the
 *     shader generator of Ogre (what the lighting of the scene uses). The directional, point and spot lights of the frustum are
 *     injected, the strongest settings.maxLights of them;
 *  2. integrate: for every froxel the front to back accumulation from the camera to the start of its slice, over the slices before it:
 *     L += T ( S - S exp( -sigma dz ) ) / sigma, T *= exp( -sigma dz ), exact for a medium constant over a slice; dz is the length of
 *     the view ray inside the slice. The radiance and the transmittance are two atlases (the transmittance has a value per colour channel);
 *  3. composite: at the view depth of a pixel (from the depth texture of CScreenSpaceCompositor) the accumulation up to the start of the
 *     slice that holds the depth, continued over the part of the slice before the depth with the values of the slice: scene colour x
 *     transmittance + radiance. A pixel without geometry takes the whole range. Beyond the range the transmittance stays that of the range.
 *
 *  Precedence with CHeightFogSubRenderState: while this fog runs the owner writes a fog of mode none to the height fog states (the density,
 *  the height falloff and the second layer of the fog of the definition do not apply), so a surface is fogged once; the aerial perspective
 *  of the sky stays with the height fog state.
 *
 *  Not in the pass: the visibility of the lights through their shadow maps (the shadow cameras of the stage are not read: the light of
 *  a light that casts shadows reaches every froxel, so a medium in shadow is lit).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CVolumetricFogCompositor : public Ogre::CompositorInstance::Listener
{
    public:

    static const Ogre::uint32 PassInject = 107;         /**< the identifiers of the passes */
    static const Ogre::uint32 PassIntegrateRadiance = 108;
    static const Ogre::uint32 PassIntegrateTransmittance = 109;
    static const Ogre::uint32 PassComposite = 110;

    /** Whether the render system holds what the passes need: float textures and the screen space passes */
    static bool IsSupported( void );

    CVolumetricFogCompositor( void );

    virtual ~CVolumetricFogCompositor();

    /**
     *  Adds the compositor to the chain of 'viewport' in front of 'beforeCompositor' (the end of the chain when it is not there), with the
     *  grid of 'settings'. 'depthSource' (it must outlive this object) provides the depth of the scene and runs while the fog does.
     */
    bool Create( Ogre::Viewport* viewport, const MATERIAL::CVolumetricFogSettings& settings, CScreenSpaceCompositor* depthSource, const CORE::CString& beforeCompositor, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** New values; a new grid size makes the compositor again, false with 'problem' when that fails (the fog is gone then) */
    bool SetSettings( const MATERIAL::CVolumetricFogSettings& settings, CORE::CString& problem );

    const MATERIAL::CVolumetricFogSettings& GetSettings( void ) const;

    /** Switches the fog off or on without changing the settings */
    void SetEnabled( bool enabled );

    bool IsEnabled( void ) const;

    /** Whether the compositor runs: it is created, enabled, the settings have a medium and the depth of the scene is available */
    bool IsRunning( void ) const;

    /** The scale that the look multiplies the scene light by (CSceneLook::GetCurrentExposureScale()); it multiplies every light and the ambient light injected */
    void SetExposureScale( Float32 scale );

    /** The size of the atlas of the grid: slices per row, rows, texels */
    void GetAtlasLayout( UInt32& slicesPerRow, UInt32& rows, UInt32& width, UInt32& height ) const;

    virtual void notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CVolumetricFogCompositor( const CVolumetricFogCompositor& src );              /**< not implemented */
    CVolumetricFogCompositor& operator=( const CVolumetricFogCompositor& src );   /**< not implemented */

    bool Build( CORE::CString& problem );

    void UpdateRunning( void );

    Ogre::Viewport* m_viewport;
    CScreenSpaceCompositor* m_depthSource;
    CORE::CString m_before;
    CORE::CString m_compositorName;
    MATERIAL::CVolumetricFogSettings m_settings;
    Ogre::CompositorInstance* m_instance;
    Float32 m_exposureScale;
    bool m_isEnabled;
    bool m_isCounted;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H ? */
