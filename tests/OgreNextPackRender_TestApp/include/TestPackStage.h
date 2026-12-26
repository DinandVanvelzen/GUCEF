/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTPACKSTAGE_H
#define TESTPACKSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreImage2.h"
#include "OgreVector3.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

namespace Ogre
{
class Camera;
class CompositorWorkspace;
class SceneManager;
class TextureGpu;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A scene manager with a camera and light that is drawn into a picture */
class CPackStage
{
    public:

    CPackStage( GUCEF::UInt32 width, GUCEF::UInt32 height );

    ~CPackStage();

    Ogre::SceneManager& GetSceneManager( void );

    Ogre::Camera& GetCamera( void );

    Ogre::TextureGpu* GetTexture( void );

    /** A camera that sees a box, from the angles in degrees; 'fill' 1 has the box touch the edges of the picture */
    void Look( const Ogre::AxisAlignedBox& box, GUCEF::Float32 yaw, GUCEF::Float32 pitch, GUCEF::Float32 fill );

    /** Draws until the textures are there and takes the picture */
    void Draw( void );

    const Ogre::Image2& GetPicture( void ) const;

    /** The pixels with a channel that differs by more than 'tolerance' of 255 */
    GUCEF::UInt32 CountDifferent( const Ogre::Image2& other, GUCEF::Int32 tolerance ) const;

    /** The mean of red, green and blue over the picture, 0 to 255 */
    GUCEF::Float32 GetMean( void ) const;

    /** Writes the picture as a binary PPM to the disk */
    bool Save( const GUCEF::CORE::CString& filePath ) const;

    private:

    CPackStage( const CPackStage& src );                /**< not implemented */
    CPackStage& operator=( const CPackStage& src );     /**< not implemented */

    GUCEF::UInt32 m_width;
    GUCEF::UInt32 m_height;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    Ogre::Image2 m_image;
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKSTAGE_H ? */
