/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#include "vfspluginGUPPACK_CGupPackArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H
#include "vfspluginGUPPACK_CGupPackDeltaArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#include "vfspluginGUPPACK_CGupPackLayeredArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKLAYEREDARCHIVE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#include "vfspluginGUPPACK_CGupPackArchiveWriter.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKARCHIVEWRITER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKWORKERS_H
#include "gucefGUPPACK_CGupPackWorkers.h"
#define GUCEF_GUPPACK_CGUPPACKWORKERS_H
#endif /* GUCEF_GUPPACK_CGUPPACKWORKERS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "vfspluginGUPPACK.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTFactory< VFS::CArchive, CGupPackArchive, MT::CMutex >               TGupPackArchiveFactory;
typedef CORE::CTFactory< VFS::CIArchiveWriter, CGupPackArchiveWriter, MT::CMutex >  TGupPackArchiveWriterFactory;
typedef CORE::CTFactory< VFS::CArchive, CGupPackDeltaArchive, MT::CMutex >          TGupPackDeltaArchiveFactory;
typedef CORE::CTFactory< VFS::CArchive, CGupPackLayeredArchive, MT::CMutex >        TGupPackLayeredArchiveFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

// Made when the plugin is loaded and destroyed when it is unloaded: as static objects they could be destroyed
// at process exit while they are still registered with the VFS
static TGupPackArchiveFactory* archiveFactory = GUCEF_NULL;
static TGupPackArchiveWriterFactory* archiveWriterFactory = GUCEF_NULL;
static TGupPackDeltaArchiveFactory* deltaArchiveFactory = GUCEF_NULL;
static TGupPackLayeredArchiveFactory* layeredArchiveFactory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on VFS plugin GUPPACK" );

    if ( GUCEF_NULL == archiveFactory )
        archiveFactory = GUCEF_NEW TGupPackArchiveFactory();
    if ( GUCEF_NULL == archiveWriterFactory )
        archiveWriterFactory = GUCEF_NEW TGupPackArchiveWriterFactory();
    if ( GUCEF_NULL == deltaArchiveFactory )
        deltaArchiveFactory = GUCEF_NEW TGupPackDeltaArchiveFactory();
    if ( GUCEF_NULL == layeredArchiveFactory )
        layeredArchiveFactory = GUCEF_NEW TGupPackLayeredArchiveFactory();

    // The type name is a literal and not a static object of this module: such an object can already be destroyed
    // by the time the plugin is unloaded at process exit.
    PACKLIB::CGupPackGlobal::Instance();        // made here, before any pack is mounted
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.RegisterArchiveFactory( "guppack", *archiveFactory );
    vfs.SetArchiveTypeFileExtensions( "guppack", CORE::CString( "guppack" ).ParseUniqueElements( ';', false ) );
    vfs.RegisterArchiveWriterFactory( "guppack", *archiveWriterFactory );
    vfs.RegisterArchiveFactory( "guppackdelta", *deltaArchiveFactory );
    vfs.SetArchiveTypeFileExtensions( "guppackdelta", CORE::CString( "guppackdelta" ).ParseUniqueElements( ';', false ) );
    vfs.RegisterArchiveFactory( "guppacklayers", *layeredArchiveFactory );
    return 1;
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on VFS plugin GUPPACK" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.UnregisterArchiveFactory( "guppack" );
    vfs.UnregisterArchiveWriterFactory( "guppack" );
    vfs.UnregisterArchiveFactory( "guppackdelta" );
    vfs.UnregisterArchiveFactory( "guppacklayers" );

    // the threads of the plugin end before the code that they run is unloaded
    PACKLIB::CGupPackWorkers::Deinstance();

    GUCEF_DELETE archiveFactory;
    archiveFactory = GUCEF_NULL;
    GUCEF_DELETE archiveWriterFactory;
    archiveWriterFactory = GUCEF_NULL;
    GUCEF_DELETE deltaArchiveFactory;
    deltaArchiveFactory = GUCEF_NULL;
    GUCEF_DELETE layeredArchiveFactory;
    layeredArchiveFactory = GUCEF_NULL;
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    versionInfo->major = 1;
    versionInfo->minor = 0;
    versionInfo->patch = 0;
    versionInfo->release = 0;
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "GUCEF plugin for the guppack asset package format";
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefMT,gucefCORE,gucefVFS,gucefGUPPACK";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
