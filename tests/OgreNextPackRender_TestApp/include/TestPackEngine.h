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

#ifndef TESTPACKENGINE_H
#define TESTPACKENGINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The engine with a pack as its only source of files: the plugins, the mount of the pack at the root of the VFS and OgreNext with a window without a display */
class CPackEngine
{
    public:

    /** The resource group that has the files of the pack, the one that the scene importer of OgreNext reads from */
    static const char* const GroupName;

    /** Loads a plugin from the folder of the application */
    static bool LoadPlugin( const char* pluginName, const char* groupName, bool isOgrePlugin );

    /** Mounts the pack file on the disk at the root of the VFS, with the settings of the mount description beside it */
    static bool MountPack( const GUCEF::CORE::CString& packFile );

    static void UnmountPack( void );

    /** Whether nothing is mounted but the pack */
    static bool HasOnlyThePack( GUCEF::CORE::CString& others );

    /** Whether every resource location of OgreNext reads from the VFS */
    static bool HasOnlyVfsLocations( GUCEF::CORE::CString& others );

    /** Makes the root, the window without a display, the HLMS and the group with the files of the pack */
    static bool Start( void );

    static void Stop( void );

    /**
     *  Loads the materials that lie in the folder of a scene and below it ("*.material.json"), once. The group with the files of the pack is not initialised, so
     *  that the scripts of the engine media in the pack, which the root and HLMS set up already, are not parsed a second time.
     */
    static bool LoadMaterials( const GUCEF::CORE::CString& scene );

    private:

    CPackEngine( void );    /**< not implemented: only static functions */
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKENGINE_H ? */
