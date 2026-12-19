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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H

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

#include "OgrePrerequisites.h"   /* forward declares Ogre::Root, which lives in a build dependent namespace of OgreNext */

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
 *  Registers the HLMS of OgreNext (Unlit and PBS) on the Root, with their templates and libraries read through the
 *  archive type "GucefVFS" from the data files of the modules OgreNextMain, OgreNextHlmsPbs, OgreNextHlmsUnlit and pluginglueOGRENEXT, and
 *  adds the locations of the internal resource group.
 *
 *  The Root must be initialised and have its first window (the paths of the HLMS follow the active render system, and the
 *  HLMS need the device managers that the render system makes with the first window),
 *  and the archive factory "GucefVFS" must be registered (plugin OgreNextPlugin_GucefVFS). The HLMS and the archives
 *  belong to the Root and are destroyed with it; this object only remembers that it registered them.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHlmsSetup
{
    public:

    /** The names of the modules whose data files hold the media of the HLMS, as mounted in the VFS */
    static const CORE::CString ModuleMain;          /**< "OgreNextMain" */
    static const CORE::CString ModuleHlmsPbs;       /**< "OgreNextHlmsPbs" */
    static const CORE::CString ModuleHlmsUnlit;     /**< "OgreNextHlmsUnlit" */
    static const CORE::CString ModuleGlue;          /**< "pluginglueOGRENEXT": the pieces that COgreNextHlmsPbs adds */

    COgreNextHlmsSetup( void );

    ~COgreNextHlmsSetup();

    /**
     *  Mounts the data files of the modules, makes and registers HlmsUnlit and the PBS of GUCEF (COgreNextHlmsPbs), sets the size of the texture
     *  buffer on Direct3D 11, adds the locations of the internal resource group, initialises that group (when the render system
     *  has a GPU program manager, as its scripts declare programs) and loads the
     *  lookup tables of the area lights of HlmsPbs. Registering more than once for the same Root is not an error.
     *  False, with the reason in the log, when a step failed; what was registered up to then stays registered.
     *  @param textureBufferSize the size in bytes of the texture buffer of the HLMS on Direct3D 11
     *  @param occlusionMaps whether the PBS draws the occlusion maps of datablocks
     *  @param gucefPbs whether the PBS is that of GUCEF; false registers the stock HlmsPbs of OgreNext, without what GUCEF adds
     */
    bool RegisterHlms( Ogre::Root& root, UInt32 textureBufferSize, bool occlusionMaps = true, bool gucefPbs = true );

    /** Whether the HLMS of the given Root were registered by this object and the Root is still the same */
    bool IsRegistered( const Ogre::Root* root ) const;

    /** Forgets the registration, to be called when the Root is gone */
    void Reset( void );

    /** The path of the data of an Ogre relative HLMS path in the VFS: "Hlms/Pbs/GLSL" gives "OgreNextHlmsPbs/Hlms/Pbs/GLSL" */
    static CORE::CString GetVfsPathOfHlmsPath( const CORE::CString& hlmsPath );

    /** The shading language folder of a render system name: GLSL, GLSLES, HLSL or Metal */
    static CORE::CString GetShadingLanguageFolder( const CORE::CString& renderSystemName );

    private:

    COgreNextHlmsSetup( const COgreNextHlmsSetup& src );              /**< not implemented */
    COgreNextHlmsSetup& operator=( const COgreNextHlmsSetup& src );   /**< not implemented */

    bool AddInternalResourceLocations( const CORE::CString& languageFolder );

    private:

    const Ogre::Root* m_registeredRoot;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSSETUP_H ? */
