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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreArchive.h"
#include "OgreException.h"
#include "OgreHlmsManager.h"
#include "OgreRoot.h"
#include "OgreResourceGroupManager.h"
#include "OgreWindow.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#include "AssetConverterLib_CPackBuildMountDescription.h"
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "TestPackEngine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const EnginePluginGroup = "OgreNextPackRender_Engine";
static const char* const PackArchiveName = "OgreNextPackRender_Pack";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CPackEngine::GroupName = "SceneFormatImporter";

static CORE::CString::StringSet g_loadedMaterials;

/*-------------------------------------------------------------------------*/

bool
CPackEngine::LoadPlugin( const char* pluginName, const char* groupName, bool isOgrePlugin )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", CORE::CString( groupName ) );
    group->SetAttribute( "LoadImmediately", true );
    CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
    const CORE::CString name( pluginName );
    entry->SetAttribute( "Description", name );
    entry->SetAttribute( "Path", CORE::CString( "$MODULEDIR$" ) );
    entry->SetAttribute( "Filename", name );
    entry->SetAttribute( "AltFilename", name + "_d" );
    entry->SetAttribute( "LoadFailAllowed", false );
    if ( isOgrePlugin )
        entry->SetAttribute( "Type", CORE::CString( "OgreNextPlugin" ) );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

bool
CPackEngine::MountPack( const CORE::CString& packFile )
{GUCEF_TRACE;

    CORE::CString text;
    CORE::CDataNode node;
    CPackBuildMountDescription description;
    if ( !CORE::LoadTextFileAsString( packFile + "." + CPackBuildMountDescription::FileExtension, text ) || !CCanonicalJson::Parse( text, node ) || !description.Deserialize( node ) )
        return false;
    VFS::CArchiveSettings settings;
    settings.SetArchiveName( PackArchiveName );
    settings.SetMountPath( CORE::CString::Empty );
    settings.SetArchivePath( packFile );
    settings.SetActualArchivePath( packFile );
    settings.SetWriteableRequested( false );
    settings.SetAutoMountSubArchives( false );
    description.ApplyTo( settings );
    return VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings );
}

/*-------------------------------------------------------------------------*/

void
CPackEngine::UnmountPack( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( PackArchiveName );
}

/*-------------------------------------------------------------------------*/

bool
CPackEngine::HasOnlyThePack( CORE::CString& others )
{GUCEF_TRACE;

    VFS::CVFS::TStringSet mounted;
    VFS::CVfsGlobal::Instance()->GetVfs().GetMountedArchiveList( CORE::CString::Empty, "*", true, mounted );
    bool hasPack = false;
    others = CORE::CString::Empty;
    VFS::CVFS::TStringSet::const_iterator i = mounted.begin();
    while ( i != mounted.end() )
    {
        // the list has the mount paths: the pack is at the root
        if ( "/" == (*i) )
            hasPack = !VFS::CVfsGlobal::Instance()->GetVfs().GetMountedArchive( PackArchiveName ).IsNULL();
        else
            others += (*i) + ";";
        ++i;
    }
    return hasPack && others.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackEngine::HasOnlyVfsLocations( CORE::CString& others )
{GUCEF_TRACE;

    others = CORE::CString::Empty;
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const Ogre::StringVector names = groups.getResourceGroups();
    for ( size_t g=0; g<names.size(); ++g )
    {
        const Ogre::ResourceGroupManager::LocationList& locations = groups.getResourceLocationList( names[ g ] );
        Ogre::ResourceGroupManager::LocationList::const_iterator l = locations.begin();
        while ( l != locations.end() )
        {
            if ( "GucefVFS" != (*l)->archive->getType() )
                others += CORE::ToString( (*l)->archive->getType() ) + ":" + CORE::ToString( (*l)->archive->getName() ) + ";";
            ++l;
        }
    }
    return others.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackEngine::Start( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
        return false;
    const char* const plugins[] = { "OgreNextRenderSystem_GL3Plus", "OgreNextPlugin_GucefVFS", "OgreNextPlugin_ParticleFX", "OgreNextCodec_GucefIMAGE" };
    for ( size_t p=0; p<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++p )
        if ( !LoadPlugin( plugins[ p ], EnginePluginGroup, true ) )
            return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
    offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
    offscreen.name = "Interface";
    offscreen.value = "Headless EGL / PBuffer";
    setup.AddRenderSystemOption( offscreen );
    if ( !setup.InitialiseRoot( "OpenGL" ) || GUCEF_NULL == Ogre::Root::getSingletonPtr() ||
         GUCEF_NULL == Ogre::Root::getSingleton().createRenderWindow( "PackRender", 64, 64, false ) || !setup.RegisterHlms() )
        return false;
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( Ogre::BLANKSTRING, "GucefVFS", GroupName, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackEngine::LoadMaterials( const CORE::CString& scene )
{GUCEF_TRACE;

    CORE::CString::StringSet filters;
    filters.insert( "*.material.json" );
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, CVfsPaths::FolderOf( scene ), true, true, filters, GUCEF_UINT32MAX );
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString& file = files[ f ];
        if ( !g_loadedMaterials.insert( file ).second )
            continue;
        try
        {
            Ogre::Root::getSingleton().getHlmsManager()->loadMaterials( file.STL_String(), GroupName, GUCEF_NULL, Ogre::BLANKSTRING );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackRender: " << file << ": " << e.getFullDescription().c_str() );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackEngine::Stop( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    g_loadedMaterials.clear();
    pluginControl.UnloadPluginGroup( EnginePluginGroup );
    pluginControl.ClearMetaDataFromGroup( EnginePluginGroup );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/
