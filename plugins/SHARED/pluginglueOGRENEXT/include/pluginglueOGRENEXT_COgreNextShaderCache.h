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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares Ogre::Root, which lives in a build dependent namespace of OgreNext */

namespace Ogre { class RenderSystem; class Hlms; }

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
 *  Loads and saves the shader caches of OgreNext in a folder: the compiled programs (microcode cache of the GPU program
 *  manager) and the disk cache of each registered HLMS.
 *
 *  OgreNext identifies neither its build nor the device in the microcode cache and reads it without bounds checks.
 *  Each file is therefore written here with a header of its own: a magic, a format version, an identity (OgreNext
 *  version, render system name, device name and driver version), the size of the payload and a checksum of it. Only a
 *  payload whose header and checksum are as expected is handed to OgreNext; a file that fails is deleted and the cache
 *  starts empty.
 *
 *  Files: "<folder>/microcode-<renderer>.cache" and "<folder>/hlms-<type>-<renderer>.cache".
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextShaderCache
{
    public:

    static const CORE::CString FileMagic;       /**< the first 8 bytes of every file */
    static const UInt32 FileFormatVersion;      /**< the version of the header layout */

    /** @param folder the folder of the cache files, made when a file is saved */
    explicit COgreNextShaderCache( const CORE::CString& folder );

    ~COgreNextShaderCache();

    const CORE::CString& GetFolder( void ) const;

    /**
     *  Reads the microcode cache of the active render system of the Root and hands it to the GPU program manager, and
     *  the disk cache of each registered HLMS and applies it. Enables the saving of the microcodes.
     *  @return the number of cache files that were accepted
     */
    UInt32 LoadAll( Ogre::Root& root );

    /**
     *  Writes the microcode cache when the GPU program manager reports it as changed, and the disk cache of each
     *  registered HLMS.
     *  @return the number of cache files written
     */
    UInt32 SaveAll( Ogre::Root& root );

    /** The path of the microcode cache file for the render system */
    CORE::CString GetMicrocodeFilePath( Ogre::RenderSystem& renderSystem ) const;

    /** The path of the disk cache file of an HLMS for the render system */
    CORE::CString GetHlmsFilePath( Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const;

    /** The identity written in the header: OgreNext version, render system name, device name and driver version of the render system */
    static CORE::CString GetIdentity( Ogre::RenderSystem& renderSystem );

    /** Makes the content of a cache file: header and payload */
    static bool EncodeFile( const CORE::CString& identity, const void* payload, UInt32 payloadSize, CORE::CDynamicBuffer& file );

    /**
     *  Checks the content of a cache file against the identity that is expected.
     *  @param payloadOffset the offset of the payload in the file, set when the file is accepted
     *  @param payloadSize the size of the payload, set when the file is accepted
     *  @param rejectReason what is wrong with the file, set when it is rejected
     */
    static bool DecodeFile( const CORE::CDynamicBuffer& file    ,
                            const CORE::CString& identity       ,
                            UInt32& payloadOffset               ,
                            UInt32& payloadSize                 ,
                            CORE::CString& rejectReason         );

    private:

    COgreNextShaderCache( const COgreNextShaderCache& src );              /**< not implemented */
    COgreNextShaderCache& operator=( const COgreNextShaderCache& src );   /**< not implemented */

    /** Reads a file and checks it, the file is deleted when it is rejected */
    bool ReadCacheFile( const CORE::CString& path, const CORE::CString& identity, CORE::CDynamicBuffer& file, UInt32& payloadOffset, UInt32& payloadSize ) const;

    bool WriteCacheFile( const CORE::CString& path, const CORE::CString& identity, const CORE::CDynamicBuffer& payload ) const;

    bool LoadMicrocodeCache( Ogre::RenderSystem& renderSystem ) const;

    bool SaveMicrocodeCache( Ogre::RenderSystem& renderSystem ) const;

    bool LoadHlmsCache( Ogre::Root& root, Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const;

    bool SaveHlmsCache( Ogre::Root& root, Ogre::Hlms& hlms, Ogre::RenderSystem& renderSystem ) const;

    private:

    CORE::CString m_folder;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSHADERCACHE_H ? */
