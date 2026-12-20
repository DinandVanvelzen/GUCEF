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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H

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

#include "OgreGpuProgram.h"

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
 *  The low level programs of this library: the sources "data/shaders/<source>_vs.glsl" and "<source>_fs.glsl" for the render systems
 *  GL3Plus and Vulkan, "<source>.hlsl" for Direct3D 11 and "<source>.metal" for Metal, read through the VFS from the data of the module. A
 *  line #include "file" gets the text of that file of the same folder.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLowLevelProgram
{
    public:

    /**
     *  Makes the program 'name' unless it exists. The entry points of the HLSL and Metal sources are "<entryPoint>VS" and
     *  "<entryPoint>PS". 'defines' are the preprocessor definitions of a variant, "NAME=1,OTHER=2". 'vertexProgram' is the name of the
     *  vertex program, made before, that a fragment program is used with: Metal finds the parameters of a fragment program with the two
     *  together. False with the reason in 'problem'
     */
    static bool Make( const char* name, Ogre::GpuProgramType type, const char* source, const char* entryPoint, Ogre::PrefabRootLayout::PrefabRootLayout layout, CORE::CString& problem,
                      const CORE::CString& defines = CORE::CString::Empty, const char* vertexProgram = GUCEF_NULL );

    /**
     *  The text of a program as Make() gives it to the render system, in 'language' "glsl", "glslvk", "hlsl" or "metal", whichever render
     *  system is in use. The HLSL and Metal texts hold the vertex and the fragment program. False with the reason in 'problem'
     */
    static bool GetSource( const char* source, const char* language, Ogre::GpuProgramType type, Ogre::String& text, CORE::CString& problem );

    private:

    COgreNextLowLevelProgram( void );   /**< not implemented: static functions only */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOWLEVELPROGRAM_H ? */
