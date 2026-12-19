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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H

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

#include "OgrePrerequisites.h"
#include "OgreMaterial.h"
#include "Compositor/OgreCompositorNodeDef.h"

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
 *  Materials and passes that draw a full screen quad with low level programs, for the nodes of post processing
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextQuadPass
{
    public:

    static const UInt32 MaxTextures = 5;

    /**
     *  Makes the material 'name' of the vertex program of the bloom (GucefBloom_vs) and the fragment program of the shader file 'source'
     *  (COgreNextLowLevelProgram), with a number of textures that are bilinear and clamped and that the program calls firstTexture,
     *  secondTexture, thirdTexture, fourthTexture and fifthTexture. NULL with the reason
     */
    static Ogre::MaterialPtr MakeMaterial( const CORE::CString& name, const char* source, UInt32 textureCount, CORE::CString& problem );

    /**
     *  The same with other names of the textures, as many as 'textureCount' and at most MaxTextures, a variant of the fragment program
     *  (COgreNextLowLevelProgram) and another vertex program, that of the shader file 'vertexSource'
     */
    static Ogre::MaterialPtr MakeMaterial( const CORE::CString& name, const char* source, const char* const* textureNames, UInt32 textureCount, const CORE::CString& defines,
                                           const char* vertexSource, CORE::CString& problem );

    static void RemoveMaterial( const CORE::CString& name );

    /** The parameters of the fragment program of a material that MakeMaterial() made */
    static Ogre::GpuProgramParametersSharedPtr GetParameters( const Ogre::MaterialPtr& material );

    /** Adds a target pass with the quad. A source that is NULL leaves the texture that the material has */
    static void Add( Ogre::CompositorNodeDef& node, const CORE::CString& target, const CORE::CString& material,
                     const char* first, const char* second = GUCEF_NULL, const char* third = GUCEF_NULL );

    /** The same with a list of sources. With 'isBlended' the quad goes on what the target has */
    static void Add( Ogre::CompositorNodeDef& node, const CORE::CString& target, const CORE::CString& material, const char* const* sources, UInt32 sourceCount, bool isBlended );

    /**
     *  Adds a texture without a depth buffer to a node, with a view of the same name to draw into. Without 'width' and 'height' it has the size of the target of the node. One that
     *  'isKept' has what was drawn into it in the last frame
     */
    static void AddTexture( Ogre::CompositorNodeDef& node, const CORE::CString& name, Ogre::PixelFormatGpu format, UInt32 width = 0, UInt32 height = 0, bool isKept = false );

    /** The texture 'name' of a node, NULL without one */
    static Ogre::TextureGpu* FindTexture( const Ogre::CompositorNode* node, const char* name );

    private:

    COgreNextQuadPass( void );      /**< not implemented: static functions only */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */
