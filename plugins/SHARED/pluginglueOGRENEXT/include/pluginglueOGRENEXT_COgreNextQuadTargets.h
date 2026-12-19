/*
 *  pluginglueOGRENEXT: full screen quads into faces and levels of textures, outside of the frame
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreMaterial.h"
#include "OgrePixelFormatGpu.h"
#include "OgreTextureGpu.h"
#include "OgreVector4.h"
#include "Compositor/OgreCompositorWorkspaceListener.h"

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
 *  Draws full screen quads one after the other into render textures, each into one face or slice of one level: the tables, cubes and maps
 *  that are made now and then and that the materials of the scene read afterwards.
 *
 *  Add() the quads, Create(), then Draw() as often as they are needed, between two frames. A later quad can read the texture of an earlier
 *  one. After Draw() the pixel shaders can read the textures. The fragment programs get the vector of their quad as the constant
 *  'passParams'. Every texture unit of the materials needs a texture when Draw() is called.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextQuadTargets : private Ogre::CompositorWorkspaceListener
{
    public:

    COgreNextQuadTargets( void );

    virtual ~COgreNextQuadTargets();

    /** A render texture of one or more levels without a depth buffer. Throws what Ogre throws */
    static Ogre::TextureGpu* MakeTexture( const CORE::CString& name, Ogre::TextureTypes::TextureTypes type, UInt32 width, UInt32 height, UInt32 levels, Ogre::PixelFormatGpu format );

    /** Sets the pointer to NULL */
    static void RemoveTexture( Ogre::TextureGpu*& texture );

    /** Before Create() */
    void Add( const Ogre::MaterialPtr& material, Ogre::TextureGpu* target, UInt32 slice = 0, UInt32 level = 0, const Ogre::Vector4& passParams = Ogre::Vector4::ZERO );

    bool Create( Ogre::SceneManager* sceneManager, CORE::CString& problem );

    bool Draw( CORE::CString& problem );

    /** Forgets the quads as well */
    void Destroy( void );

    bool IsCreated( void ) const;

    private:

    /** One quad */
    class CQuad
    {
        public:

        Ogre::MaterialPtr material;
        Ogre::TextureGpu* target;
        UInt32 slice;
        UInt32 level;
        Ogre::Vector4 passParams;
    };

    typedef GUCEF::vector< CQuad > TQuadVector;
    typedef GUCEF::vector< Ogre::TextureGpu* > TTextureVector;

    virtual void passPreExecute( Ogre::CompositorPass* pass ) GUCEF_VIRTUAL_OVERRIDE;

    COgreNextQuadTargets( const COgreNextQuadTargets& src );              /**< not implemented */
    COgreNextQuadTargets& operator=( const COgreNextQuadTargets& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    CORE::CString m_name;
    TQuadVector m_quads;
    TTextureVector m_textures;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */
