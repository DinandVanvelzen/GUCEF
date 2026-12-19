/*
 *  AssetStoreConverterHook: the settings of the captures of the render hook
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

#ifndef ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H
#define ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETSTORECONVERTERHOOK_MACROS_H
#include "AssetStoreConverterHook_macros.h"
#define ASSETSTORECONVERTERHOOK_MACROS_H
#endif /* ASSETSTORECONVERTERHOOK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of the captures of CWorkbenchProcessRenderHook, the section "RenderHook" of the settings of the program
 *  that serves the tools. Read strictly: a member that is not known or out of range refuses the settings.
 *
 *  - "enabled" (true): whether contact sheets are made at all.
 *  - "workbench": the AssetWorkbench executable that captures; empty: the one in the folder of this program.
 *  - "directory": a folder of the disk that belongs to the captures alone: the cache of the sheets, the work folders of
 *    the running captures and the home folder of the capture process. Empty: what the program chooses.
 *  - "bootstrap": the bootstrap file of the workbench (--bootstrap); empty: the one next to the executable.
 *  - "renderer": "OpenGL" or "Vulkan"; empty: the choice of the workbench.
 *  - "previewTarget" ("ogre"): the cook target whose engine draws the stages "source" and "intermediate" of a capture that names
 *    no target. The stage "cooked" follows the cook target of the capture ("ogre" without one). One bootstrap file of the
 *    workbench serves every target.
 *  - "captureTimeoutMs" (120000): how long one capture process may run before it is ended; also how long a call waits
 *    for its turn.
 *  - "maxConcurrentCaptures" (1) and "maxQueuedCaptures" (4): capture processes at once, and calls that wait for one;
 *    a call beyond that is refused as busy.
 *  - "maxCacheBytes" (256 MiB) and "maxCacheEntries" (1000): the bounds of the sheet cache; 0 entries keeps no cache.
 *  - "maxStagedFiles" (4096) and "maxStagedBytes" (1 GiB): the files and bytes of one asset a capture may take.
 *  - "passEnvironment": names of environment variables of this program that the capture process gets besides the
 *    ones it always gets. It gets no others.
 */
class ASSETSTORECONVERTERHOOK_PUBLIC_CPP CCaptureSettings
{
    public:

    static const UInt32 MinCaptureTimeoutMs = 1000;
    static const UInt32 MaxCaptureTimeoutMs = 240000;
    static const UInt32 HardMaxConcurrentCaptures = 8;
    static const UInt32 HardMaxQueuedCaptures = 64;

    bool enabled;
    CORE::CString workbench;
    CORE::CString directory;
    CORE::CString bootstrap;
    CORE::CString renderer;
    CORE::CString previewTarget;
    UInt32 captureTimeoutMs;
    UInt32 maxConcurrentCaptures;
    UInt32 maxQueuedCaptures;
    UInt32 maxCacheEntries;
    UInt64 maxCacheBytes;
    UInt32 maxStagedFiles;
    UInt64 maxStagedBytes;
    CORE::CString::StringVector passEnvironment;

    /** The cook target that is used when none is named */
    static const CORE::CString DefaultCookTarget;

    CCaptureSettings( void );

    /** Whether the text is the id of a cook target: 1 to 32 characters of a to z, 0 to 9, '-' and '_' */
    static bool IsCookTargetId( const CORE::CString& text );

    /** Every member back to its default, then what the object says; false with the reason */
    bool LoadStrict( const CORE::CDataNode& node, CORE::CString& problem );

    /** The path of the executable: "workbench", or the AssetWorkbench next to this program; variables of the path resolved */
    CORE::CString GetWorkbenchPath( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETSTORECONVERTERHOOK_CCAPTURESETTINGS_H ? */
