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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreArchiveManager.h"
#include "OgreArchive.h"
#include "OgreResourceGroupManager.h"
#include "OgreHlmsManager.h"
#include "OgreGpuProgramManager.h"
#include "Vao/OgreVaoManager.h"
#include "OgreHlmsUnlit.h"
#include "OgreHlmsPbs.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H ? */

#include "pluginglueOGRENEXT_COgreNextHlmsSetup.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextHlmsSetup::ModuleMain = "OgreNextMain";
const CORE::CString COgreNextHlmsSetup::ModuleHlmsPbs = "OgreNextHlmsPbs";
const CORE::CString COgreNextHlmsSetup::ModuleHlmsUnlit = "OgreNextHlmsUnlit";
const CORE::CString COgreNextHlmsSetup::ModuleGlue = "pluginglueOGRENEXT";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHlmsSetup::COgreNextHlmsSetup( void )
    : m_registeredRoot( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextHlmsSetup::~COgreNextHlmsSetup()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsSetup::IsRegistered( const Ogre::Root* root ) const
{GUCEF_TRACE;

    return GUCEF_NULL != root && m_registeredRoot == root;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsSetup::Reset( void )
{GUCEF_TRACE;

    m_registeredRoot = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextHlmsSetup::GetShadingLanguageFolder( const CORE::CString& renderSystemName )
{GUCEF_TRACE;

    // the choice of HlmsPbs::getDefaultPaths() and HlmsUnlit::getDefaultPaths(): GLSL also serves Vulkan and the NULL render system
    if ( renderSystemName == "OpenGL ES 2.x Rendering Subsystem" )
        return "GLSLES";
    if ( renderSystemName == "Direct3D11 Rendering Subsystem" )
        return "HLSL";
    if ( renderSystemName == "Metal Rendering Subsystem" )
        return "Metal";
    return "GLSL";
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextHlmsSetup::GetVfsPathOfHlmsPath( const CORE::CString& hlmsPath )
{GUCEF_TRACE;

    // "Hlms/<Common|Pbs|Unlit>/...": the second element names the media that the path belongs to
    CORE::CString::StringVector elements = hlmsPath.ParseElements( '/', false );
    if ( elements.size() < 2 )
        return CORE::CString::Empty;

    const CORE::CString& kind = elements[ 1 ];
    if ( kind == "Common" )
        return ModuleMain + '/' + hlmsPath;
    if ( kind == "Pbs" )
        return ModuleHlmsPbs + '/' + hlmsPath;
    if ( kind == "Unlit" )
        return ModuleHlmsUnlit + '/' + hlmsPath;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsSetup::AddInternalResourceLocations( const CORE::CString& languageFolder )
{GUCEF_TRACE;

    // the set of resources2.cfg of the OgreNext samples, with the compute media that the plugin set keeps and those of this module
    const CORE::CString main = ModuleMain + '/';
    CORE::CString::StringVector folders;
    folders.push_back( main + "Materials/Common" );
    folders.push_back( main + "Materials/Common/Any" );
    folders.push_back( main + "Materials/Common/" + languageFolder );
    folders.push_back( main + "Hlms/Common/Any" );
    folders.push_back( main + "Hlms/Common/" + languageFolder );
    folders.push_back( main + "Compute/Algorithms/IBL" );
    folders.push_back( main + "Compute/Tools" );
    folders.push_back( main + "Compute/Tools/Any" );
    folders.push_back( main + "Compute/Tools/" + languageFolder );
    folders.push_back( main + "Compute/VR" );
    folders.push_back( ModuleHlmsPbs + "/Hlms/Pbs/Any" );
    folders.push_back( ModuleHlmsPbs + "/VCT" );
    folders.push_back( ModuleHlmsPbs + "/Compute/Algorithms/IrradianceFields" );
    folders.push_back( ModuleGlue + "/Compute" );

    bool totalSuccess = true;
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    CORE::CString::StringVector::const_iterator i = folders.begin();
    while ( i != folders.end() )
    {
        try
        {
            groups.addResourceLocation( (*i).C_String(), "GucefVFS", Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, false );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: Failed to add the internal resource location " << (*i) << ": " << e.getFullDescription() );
            totalSuccess = false;
        }
        ++i;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHlmsSetup::RegisterHlms( Ogre::Root& root, UInt32 textureBufferSize, bool occlusionMaps, bool gucefPbs )
{GUCEF_TRACE;

    if ( IsRegistered( &root ) )
        return true;

    Ogre::RenderSystem* renderSystem = root.getRenderSystem();
    if ( !root.isInitialised() || GUCEF_NULL == renderSystem )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The HLMS can only be registered on a Root that is initialised with a render system" );
        return false;
    }
    if ( GUCEF_NULL == renderSystem->getVaoManager() )
    {
        // the render systems make the device managers with the first window
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The render system " << renderSystem->getName() << " has no device managers yet, make the first window before registering the HLMS" );
        return false;
    }
    if ( !Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The archive factory GucefVFS is not registered, load the plugin OgreNextPlugin_GucefVFS first" );
        return false;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountModuleData( ModuleMain ) || !vfs.MountModuleData( ModuleHlmsPbs ) || !vfs.MountModuleData( ModuleHlmsUnlit ) || !vfs.MountModuleData( ModuleGlue ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The data files of the OgreNext modules and of " << ModuleGlue << " cannot be mounted" );
        return false;
    }

    COgreNextRenderContextScope contextScope;

    try
    {
        Ogre::ArchiveManager& archiveManager = Ogre::ArchiveManager::getSingleton();
        Ogre::HlmsManager* hlmsManager = root.getHlmsManager();

        // the data folder and the library folders of each HLMS, as that HLMS names them, opened as archives over the data files of the modules
        Ogre::String unlitDataFolder;
        Ogre::StringVector unlitLibraryFolders;
        Ogre::HlmsUnlit::getDefaultPaths( unlitDataFolder, unlitLibraryFolders );
        Ogre::String pbsDataFolder;
        Ogre::StringVector pbsLibraryFolders;
        Ogre::HlmsPbs::getDefaultPaths( pbsDataFolder, pbsLibraryFolders );

        // the folders as archives; the archive manager keeps each of them loaded once however often it is asked for
        Ogre::Archive* unlitData = archiveManager.load( GetVfsPathOfHlmsPath( unlitDataFolder.c_str() ).C_String(), "GucefVFS", true );
        Ogre::ArchiveVec unlitLibraries;
        for ( size_t i=0; i<unlitLibraryFolders.size(); ++i )
            unlitLibraries.push_back( archiveManager.load( GetVfsPathOfHlmsPath( unlitLibraryFolders[ i ].c_str() ).C_String(), "GucefVFS", true ) );
        Ogre::Archive* pbsData = archiveManager.load( GetVfsPathOfHlmsPath( pbsDataFolder.c_str() ).C_String(), "GucefVFS", true );
        Ogre::ArchiveVec pbsLibraries;
        for ( size_t i=0; i<pbsLibraryFolders.size(); ++i )
            pbsLibraries.push_back( archiveManager.load( GetVfsPathOfHlmsPath( pbsLibraryFolders[ i ].c_str() ).C_String(), "GucefVFS", true ) );

        // the pieces of GUCEF replace pieces of the libraries before them
        if ( gucefPbs )
        {
            Ogre::Archive* airLibrary = archiveManager.load( ( ModuleGlue + '/' + COgreNextHlmsUnlit::AirLibraryFolder ).C_String(), "GucefVFS", true );
            unlitLibraries.push_back( airLibrary );
            unlitLibraries.push_back( archiveManager.load( ( ModuleGlue + '/' + COgreNextHlmsUnlit::LibraryFolder ).C_String(), "GucefVFS", true ) );
            pbsLibraries.push_back( airLibrary );
            pbsLibraries.push_back( archiveManager.load( ( ModuleGlue + '/' + COgreNextHlmsPbs::LibraryFolder ).C_String(), "GucefVFS", true ) );
        }

        Ogre::HlmsUnlit* hlmsUnlit = GUCEF_NULL;
        if ( gucefPbs )
            hlmsUnlit = OGRE_NEW COgreNextHlmsUnlit( unlitData, &unlitLibraries );
        else
            hlmsUnlit = OGRE_NEW Ogre::HlmsUnlit( unlitData, &unlitLibraries );
        hlmsManager->registerHlms( hlmsUnlit );
        Ogre::HlmsPbs* hlmsPbs = GUCEF_NULL;
        if ( gucefPbs )
        {
            COgreNextHlmsPbs* extendedPbs = OGRE_NEW COgreNextHlmsPbs( pbsData, &pbsLibraries );
            extendedPbs->SetOcclusionEnabled( occlusionMaps );
            hlmsPbs = extendedPbs;
        }
        else
            hlmsPbs = OGRE_NEW Ogre::HlmsPbs( pbsData, &pbsLibraries );
        hlmsManager->registerHlms( hlmsPbs );

        const CORE::CString renderSystemName( renderSystem->getName().c_str() );
        if ( renderSystemName == "Direct3D11 Rendering Subsystem" )
        {
            hlmsUnlit->setTextureBufferDefaultSize( textureBufferSize );
            hlmsPbs->setTextureBufferDefaultSize( textureBufferSize );
        }

        // the internal resource group: the programs and materials that the compositors and the HLMS need, and the jobs of the compute passes
        m_registeredRoot = &root;
        bool totalSuccess = AddInternalResourceLocations( GetShadingLanguageFolder( renderSystemName ) );
        if ( GUCEF_NULL != Ogre::GpuProgramManager::getSingletonPtr() )
        {
            Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup( Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME, false );
        }
        else
        {
            // the scripts of the group declare GPU programs, which a render system without a GPU program manager cannot take
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The render system " << renderSystemName
                << " has no GPU program manager: the scripts of the internal resource group are not parsed, its files can be opened" );
        }

        // the lookup tables of the area lights are textures of the internal group
        if ( GUCEF_NULL != renderSystem->getTextureGpuManager() )
            hlmsPbs->loadLtcMatrix();
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: The render system " << renderSystemName << " has no texture manager: the lookup tables of the area lights are not loaded" );
        }

        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: Registered the HLMS Unlit and PBS for the render system " << renderSystemName );
        return totalSuccess;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: Failed to register the HLMS: " << e.getFullDescription() );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextHlmsSetup: Failed to register the HLMS: unknown exception" );
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
