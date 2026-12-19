/*
 *  pluginglueOGRE: the compositors of the screen space effects of a viewport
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCompositorInstance.h"
#include "OgreViewport.h"
#include "OgreCamera.h"
#include "OgreTexture.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#include "gucefMATERIAL_CScreenSpaceSettings.h"
#define GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#endif /* GUCEF_MATERIAL_CSCREENSPACESETTINGS_H ? */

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
 *  The screen space effects of a viewport (MATERIAL::CScreenSpaceSettings) as compositors in its chain. The chain of an owner (CSceneLook):
 *
 *  1. "GucefScreenSpace/Capture", the first compositor: the scene is drawn into a colour texture and a depth texture (the depth
 *     texture is the depth buffer of that draw, no depth buffer of the pool is attached), and copied on to the next compositor. It is
 *     in the chain while any effect or the froxel fog runs. Every pass that needs the depth of the scene reads this texture, whatever
 *     compositors come between (the subsurface scattering pass has its own depth);
 *  2. the effects in the order ambient occlusion, reflections, depth of field, motion blur, each a compositor of its own in front of
 *     the compositor named in Create() (the bloom or the high dynamic range compositor of the look): occlusion and reflections work
 *     on the lit scene, the blur of the lens and of the motion come after them.
 *
 *  A reflection ray that finds no surface in the depth (it leaves the picture, goes behind the near plane or ends in front of
 *  the surfaces of the picture) leaves the pixel as the scene has it: the colour of the lit scene already holds the reflection
 *  of the sky where the material has the sky reflection sub render state, so a miss falls back to the sky reflection.
 *
 *  The normal of a surface is rebuilt from the depth, the view position from the depth and the projection of the camera of the
 *  viewport. NoteCamera() must be called once a frame before the scene is drawn: the view projection matrix of the previous frame is
 *  the motion blur's reference. The effect passes are refused by name when the render system has no depth texture as a render target
 *  with a colour target (CScreenSpaceCompositor::IsSupported()).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CScreenSpaceCompositor : public Ogre::CompositorInstance::Listener
{
    public:

    enum EEffect
    {
        EFFECT_AMBIENT_OCCLUSION = 0,
        EFFECT_REFLECTIONS,
        EFFECT_DEPTH_OF_FIELD,
        EFFECT_MOTION_BLUR,
        EFFECT_COUNT
    };

    static const Ogre::uint32 PassCapture = 100;        /**< the identifiers of the passes of the compositors */
    static const Ogre::uint32 PassAmbientOcclusion = 101;
    static const Ogre::uint32 PassAmbientOcclusionBlur = 102;
    static const Ogre::uint32 PassAmbientOcclusionApply = 103;
    static const Ogre::uint32 PassReflections = 104;
    static const Ogre::uint32 PassDepthOfField = 105;
    static const Ogre::uint32 PassMotionBlur = 106;

    /** The name of the compositor of an effect in the chain */
    static const char* GetEffectCompositorName( EEffect effect );

    /** Whether the render system holds what the compositors need: float textures, a depth texture next to a colour texture in one target, and the data of the passes is loaded */
    static bool IsSupported( void );

    /**
     *  Sets the parameters that every pass that reads the depth of the scene needs, from the camera of 'viewport': ( width, height, 1/width,
     *  1/height ) of the targets, the projection of the camera and the decoding of the stored depth
     */
    static void SetViewParameters( Ogre::GpuProgramParametersSharedPtr parameters, Ogre::Viewport* viewport );

    /** Sets the texture units of the passes as constants (GLSL before 4.2 has no binding of a sampler in the source) */
    static void SetTextureUnits( Ogre::GpuProgramParametersSharedPtr parameters );

    /** The fragment program parameters of the first pass of a material, with missing parameters ignored; empty without a program */
    static Ogre::GpuProgramParametersSharedPtr GetFragmentParameters( Ogre::MaterialPtr& material );

    CScreenSpaceCompositor( void );

    virtual ~CScreenSpaceCompositor();

    /**
     *  Adds the capture compositor as the first compositor of the chain of 'viewport' and the effect compositors in front of the compositor
     *  'beforeCompositor' (at the end of the chain when it is not there). They are all switched off until SetSettings(). False with
     *  'problem' when the render system cannot make the targets; nothing is left behind then.
     */
    bool Create( Ogre::Viewport* viewport, const CORE::CString& resourceGroup, const CORE::CString& beforeCompositor, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Puts the capture compositor first in the chain again: a compositor that was added to the front after Create() has to be behind it */
    bool MoveCaptureToFront( CORE::CString& problem );

    /** Makes the effects of 'settings' run; an effect that is on in the settings and enabled with SetEnabled() runs */
    void SetSettings( const MATERIAL::CScreenSpaceSettings& settings );

    const MATERIAL::CScreenSpaceSettings& GetSettings( void ) const;

    void SetEnabled( EEffect effect, bool enabled );

    bool IsEnabled( EEffect effect ) const;

    /** Whether the compositor of an effect is in the chain and runs */
    bool IsRunning( EEffect effect ) const;

    /** Makes the capture run for another user of the depth (the froxel fog) too: count of such users */
    void SetDepthUsers( UInt32 count );

    /** Whether the capture compositor runs: the depth texture is the one of the last frame */
    bool IsDepthAvailable( void ) const;

    /** Notes the camera of the frame about to be drawn: its view projection matrix is the current one, the one of the last call the previous */
    void NoteCamera( Ogre::Camera* camera );

    /** The depth texture of the capture, empty while it is not running */
    Ogre::TexturePtr GetDepthTexture( void ) const;

    /** Puts the depth texture in the second texture unit of the first pass of 'material'; the passes that read the depth call this every frame, the texture is recreated with the target */
    void BindDepth( Ogre::MaterialPtr& material );

    /** The colour and depth target the scene is drawn into, NULL while it is not running */
    Ogre::RenderTarget* GetSceneTarget( void ) const;

    virtual void notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CScreenSpaceCompositor( const CScreenSpaceCompositor& src );              /**< not implemented */
    CScreenSpaceCompositor& operator=( const CScreenSpaceCompositor& src );   /**< not implemented */

    void UpdateRunning( void );

    Ogre::Viewport* m_viewport;
    CORE::CString m_before;
    MATERIAL::CScreenSpaceSettings m_settings;
    Ogre::CompositorInstance* m_capture;
    Ogre::CompositorInstance* m_effects[ EFFECT_COUNT ];
    bool m_enabled[ EFFECT_COUNT ];
    UInt32 m_depthUsers;
    Ogre::Matrix4 m_viewProjection;
    Ogre::Matrix4 m_previousViewProjection;
    bool m_hasCamera;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H ? */
