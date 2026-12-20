/*
 *  pluginglueOGRE: the scene textures of a viewport: the opaque scene and its depth for translucent surfaces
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H
#define GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H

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
 *  The scene textures that translucent surfaces read (sceneColor, sceneDepth, depthFade, refraction of the material graphs, see
 *  CMaterialGraphCompiler), as a compositor in the chain of a viewport. The chain of the compositor:
 *
 *  1. the opaque scene (the render queues below RENDER_QUEUE_TRANSPARENTS, which holds every pass that blends or does not write
 *     depth: Ogre puts the passes of the default queue group there) is drawn into a 16 bit float target with its own depth buffer;
 *  2. the same render queues are drawn into a depth texture (the draw is made again: the depth buffer of step 1 cannot be read
 *     as a texture), without the shadow maps, which step 1 made;
 *  3. the colour of step 1 is copied into the colour texture, which a translucent surface reads while it draws into the target of
 *     step 1 (a target is not read while it is written);
 *  4. the render queues from RENDER_QUEUE_TRANSPARENTS on are drawn into the target of step 1 on its depth buffer, which now holds
 *     the translucent surfaces over the opaque scene;
 *  5. the target of step 1 is copied to the output of the compositor.
 *
 *  The textures are those of the compositor 'GetCompositorName()': the texture units that CMaterialGraphSubRenderState adds
 *  to a pass reference them by GetColourTextureName() and GetDepthTextureName(), so the compositor of every viewport serves its own
 *  materials. The order of the compositors of a viewport: this one first (the targets of the later compositors are made from
 *  its output), then the subsurface compositor (CSubsurfaceCompositor), then the compositor of the scene look (CSceneLook, which applies
 *  the tone mapping): Create() puts the compositor first in the chain, so it is created after the other two.
 *  A viewport without the compositor has no scene textures: a pass that reads them samples nothing.
 *
 *  The compositor runs only when a material that reads the scene textures was made (NoteSceneTextureMaterial()): the passes of the
 *  compositor draw the scene once more than a viewport without it does.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneTextureCompositor
{
    public:

    /** The name of the compositor that the texture units of the passes reference */
    static const char* GetCompositorName( void );

    /** The names of the textures of the compositor: the colour of the opaque scene and its depth */
    static const char* GetColourTextureName( void );
    static const char* GetDepthTextureName( void );

    /** Whether the render system holds what the compositor needs: float textures, depth textures as targets and the data of the copy pass */
    static bool IsSupported( void );

    /** The material graph state calls this when it makes the programs of a material that reads the scene textures: from then on the compositors of the process run */
    static void NoteSceneTextureMaterial( void );

    /** Whether such a material was made since the start or since ForgetSceneTextureMaterials() */
    static bool HasSceneTextureMaterials( void );

    static void ForgetSceneTextureMaterials( void );

    /**
     *  What the ambient occlusion that a surface reads of the opaque scene (sceneTexture 3 of a graph) is made with: the radius in metres, the share of it over
     *  which a sample fades out, the exponent on the visibility and the intensity (MATERIAL::CScreenSpaceSettings), 0 while the scene has no
     *  ambient occlusion. CSceneLook sets it
     */
    static void SetSharedOcclusion( Float32 radius, Float32 falloffRange, Float32 finalPower, Float32 intensity );
    static void GetSharedOcclusion( Float32 values[ 4 ] );

    CSceneTextureCompositor( void );

    virtual ~CSceneTextureCompositor();

    /** Adds the compositor to the chain of 'viewport' as its first compositor. False with 'problem' when the render system cannot make the targets */
    bool Create( Ogre::Viewport* viewport, const CORE::CString& resourceGroup, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Switches the compositor in the chain: off, the scene is drawn as it is. It runs while a material wants it (see NoteSceneTextureMaterial()); Update() keeps it so */
    void SetEnabled( bool enabled );

    bool IsEnabled( void ) const;

    /** Runs the compositor of the chain when it is switched on and a material wants it: called once a frame by the owner */
    void Update( void );

    /** Whether the compositor is in the chain and runs */
    bool IsRunning( void ) const;

    Ogre::CompositorInstance* GetInstance( void ) const;

    private:

    CSceneTextureCompositor( const CSceneTextureCompositor& src );              /**< not implemented */
    CSceneTextureCompositor& operator=( const CSceneTextureCompositor& src );   /**< not implemented */

    Ogre::Viewport* m_viewport;
    Ogre::CompositorInstance* m_instance;
    bool m_isEnabled;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H ? */
