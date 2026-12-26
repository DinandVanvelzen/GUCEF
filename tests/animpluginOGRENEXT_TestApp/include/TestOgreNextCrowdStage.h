/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDSTAGE_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreImage2.h"
#include "OgreVector3.h"
#include "Compositor/OgreCompositorWorkspaceListener.h"


#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class Camera; class CompositorWorkspace; class HlmsPbsDatablock; class Item; class Light; class Root; class SceneManager; class SceneNode; class TextureGpu; }

/** Runs 'tests' with the OgreNext systems on OpenGL and on Vulkan, or the ones of the platform, without a display. A renderer that cannot be used is a skipped test. 'traits' are those of the tests */
void
RunOnCrowdRenderers( const char* suite, void ( *tests )( const char* renderer ), GUCEF::UInt32 traits = 0 );

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A scene with a ground, a light with shadows and a camera, drawn to a texture */
class CCrowdStage
{
    public:

    CCrowdStage( GUCEF::UInt32 width, GUCEF::UInt32 height, bool withShadows = true, GUCEF::UInt32 workerCount = 1, Ogre::CompositorWorkspaceListener* listener = GUCEF_NULL );

    ~CCrowdStage();

    Ogre::SceneManager& GetSceneManager( void ) const {GUCEF_TRACE; return *m_sceneManager;}

    Ogre::Camera& GetCamera( void ) const {GUCEF_TRACE; return *m_camera;}

    /** The camera at a distance from a point, with its angle below the horizon in degrees */
    void Look( const Ogre::Vector3& at, GUCEF::Float32 distance, GUCEF::Float32 pitch );

    /** Draws a frame; the picture is read back only with 'withPicture' */
    void Draw( bool withPicture = true );

    /** Whether Draw() of any stage draws this one; stages are drawn in the order in which they were made */
    void SetEnabled( bool isEnabled );

    GUCEF::Int32 GetByte( GUCEF::UInt32 x, GUCEF::UInt32 y, GUCEF::UInt32 channel ) const;

    /** The mean difference of a byte from another picture of the size, within a rectangle */
    GUCEF::Float32 GetDifference( const Ogre::Image2& other, GUCEF::UInt32 x0, GUCEF::UInt32 y0, GUCEF::UInt32 x1, GUCEF::UInt32 y1 ) const;

    /** The pixels whose bytes differ by more than 'tolerance' in a channel */
    GUCEF::UInt32 CountDifferent( const Ogre::Image2& other, GUCEF::Int32 tolerance ) const;

    const Ogre::Image2& GetPicture( void ) const {GUCEF_TRACE; return m_image;}

    /** Writes the picture as '<name>.ppm' to the directory of GUCEF_TEST_SHOT_DIR; does nothing without it */
    void Save( const GUCEF::CORE::CString& name ) const;

    private:

    CCrowdStage( const CCrowdStage& src );              /**< not implemented */
    CCrowdStage& operator=( const CCrowdStage& src );   /**< not implemented */

    private:

    GUCEF::UInt32 m_width;
    GUCEF::UInt32 m_height;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    Ogre::Image2 m_image;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDSTAGE_H ? */
