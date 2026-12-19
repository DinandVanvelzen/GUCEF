/*
 *  AssetWorkbenchStageOGRENEXT: the resource locations of the cook target "ogrenext"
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreResourceGroupManager.h>
#include <OgreArchiveManager.h>
#include <OgreHlmsManager.h>

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRECOMMON_COgreVfsArchive.h"

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageResourceLocations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXTCOMMON::COgreVfsArchive TVfsArchive;
typedef PLUGINGLUE::OGRENEXTCOMMON::COgreArchiveListing TArchiveListing;

/** The archive type of OgreNextPlugin_GucefVFS that reads a folder of the VFS */
const char* const OgreNextArchiveType = "GucefVFS";

/** The extension of the material scripts of the line */
const char* const MaterialScriptExtension = ".material.json";

/** "<group>|<root of the archive>/<file>" of the scripts that were read: per process, as the HlmsManager keeps the datablocks */
CORE::CString::StringSet g_loadedScripts;

/**
 *  An empty resource group that marks the Root the scripts were read for; the set is dropped when the Root has none. The address of the
 *  HlmsManager does not tell: the one of a new Root can be where the one before was
 */
const char* const LoadedScriptsMark = "AssetWorkbench/LoadedMaterialScripts";

CORE::CString
FolderOf( const CORE::CString& fileName )
{
    const Int32 slash = fileName.HasChar( '/', false );
    return slash >= 0 ? fileName.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

bool
IsMaterialScript( const CORE::CString& fileName )
{
    return fileName.Lowercase().EndsWith( MaterialScriptExtension );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageResourceLocations::COgreNextStageResourceLocations( void )
    : CIStageResourceLocations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageResourceLocations::~COgreNextStageResourceLocations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageResourceLocations&
COgreNextStageResourceLocations::GetDefault( void )
{GUCEF_TRACE;

    static COgreNextStageResourceLocations defaultLocations;
    return defaultLocations;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::IsAvailable( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive )
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return false;
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( group.STL_String() ) )
            groups.createResourceGroup( group.STL_String(), false );
        if ( !groups.resourceLocationExists( vfsPath.STL_String(), group.STL_String() ) )
            groups.addResourceLocation( vfsPath.STL_String(), OgreNextArchiveType, group.STL_String(), recursive );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The place " << vfsPath << " cannot be added: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::AddScopedLocation( const CORE::CString& group, const CORE::CString& cookedArea, const CORE::CString& packFolder )
{GUCEF_TRACE;

    if ( group.IsNULLOrEmpty() || cookedArea.IsNULLOrEmpty() || !IsAvailable() )
        return false;
    const Ogre::String name = TVfsArchive::MakeScopedName( cookedArea.STL_String(), packFolder.STL_String() );
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( group.STL_String() ) )
            groups.createResourceGroup( group.STL_String(), false );
        if ( !groups.resourceLocationExists( name, group.STL_String() ) )
            groups.addResourceLocation( name, OgreNextArchiveType, group.STL_String(), true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The place " << name << " cannot be added: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageResourceLocations::RemoveGroup( const CORE::CString& group )
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return;

    // the scripts of a group that is made again are read again
    const CORE::CString prefix = group + "|";
    CORE::CString::StringSet::iterator script = g_loadedScripts.begin();
    while ( script != g_loadedScripts.end() )
    {
        if ( (*script).StartsWith( prefix ) )
            g_loadedScripts.erase( script++ );
        else
            ++script;
    }

    // the resources of the group delete their objects of the graphics API in the context that is current
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( groups.resourceGroupExists( group.STL_String() ) )
            groups.destroyResourceGroup( group.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageResourceLocations: The resource group " << group << " cannot be dropped: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::GroupExists( const CORE::CString& group ) const
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return false;
    try
    {
        return Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( group.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageResourceLocations: The resource group " << group << " cannot be queried: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::InitialiseGroup( const CORE::CString& group )
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return false;
    // the group reads its "*.particle" scripts too, and a template that is known already would end that
    COgreStageParticlePreview::RemoveTemplatesOf( group );
    try
    {
        // the HlmsManager reads the "*.material.json" scripts of the group
        Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup( group.STL_String(), true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The resource group " << group << " cannot be initialised: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::Exists( const CORE::CString& group, const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return false;
    try
    {
        return Ogre::ResourceGroupManager::getSingleton().resourceExists( group.STL_String(), name.STL_String() );
    }
    catch ( const Ogre::Exception& )
    {
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageResourceLocations::List( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    if ( !IsAvailable() )
        return;
    try
    {
        Ogre::StringVectorPtr found = Ogre::ResourceGroupManager::getSingleton().findResourceNames( group.STL_String(), pattern.STL_String() );
        if ( !found )
            return;
        names.reserve( found->size() );
        for ( size_t i=0; i<found->size(); ++i )
            names.push_back( CORE::CString( (*found)[ i ] ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The resources " << pattern << " of the group " << group << " cannot be listed: " << e.getDescription() );
        names.clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::Open( const CORE::CString& group, const CORE::CString& name, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    content.Clear( true );
    if ( !IsAvailable() )
        return false;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), group.STL_String() );
        if ( !stream )
            return false;
        const size_t size = stream->size();
        if ( 0 == size )
            return true;
        content.SetDataSize( (UInt32) size );
        const size_t read = stream->read( content.GetBufferPtr(), size );
        if ( read != size )
        {
            content.Clear( true );
            return false;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The resource " << name << " of the group " << group << " cannot be read: " << e.getDescription() );
        content.Clear( true );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageResourceLocations::InvalidateListings( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::ArchiveManager::getSingletonPtr() )
        return 0;

    // the archives of OgreNext are kept by name for as long as it runs, also when the resource group that used them is gone: the
    // listing of one of them is what the groups that use it again are indexed from
    const Ogre::String path = TArchiveListing::Normalize( vfsPath.STL_String() );
    UInt32 invalidated = 0;
    Ogre::ArchiveManager::ArchiveMapIterator archives = Ogre::ArchiveManager::getSingleton().getArchiveIterator();
    while ( archives.hasMoreElements() )
    {
        Ogre::Archive* archive = archives.getNext();
        if ( GUCEF_NULL == archive || archive->getType() != OgreNextArchiveType )
            continue;
        TVfsArchive* vfsArchive = static_cast< TVfsArchive* >( archive );
        const Ogre::String root = TArchiveListing::Normalize( vfsArchive->GetRootPath() );

        // the archives that hold the path and the archives below it
        const bool holdsPath = path == root || ( path.size() > root.size() && 0 == path.compare( 0, root.size(), root ) && '/' == path[ root.size() ] );
        const bool belowPath = root.size() > path.size() && 0 == root.compare( 0, path.size(), path ) && '/' == root[ path.size() ];
        if ( holdsPath || belowPath )
        {
            vfsArchive->InvalidateListing();
            ++invalidated;
        }
    }
    return invalidated;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageResourceLocations::LoadMaterialScriptOnce( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    if ( GUCEF_NULL == hlmsManager )
        return false;

    // datablocks belong to the HlmsManager of the Root: the scripts of another Root were read into other datablocks
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    if ( !groups.resourceGroupExists( LoadedScriptsMark ) )
    {
        g_loadedScripts.clear();
        groups.createResourceGroup( LoadedScriptsMark, false );
    }

    // the file is known by the place it is in: one script can have two names in a group (relative to a mount and to a root above it)
    CORE::CString key = group + "|" + fileName;
    try
    {
        Ogre::FileInfoListPtr infos = Ogre::ResourceGroupManager::getSingleton().findResourceFileInfo( group.STL_String(), fileName.STL_String() );
        if ( infos && !infos->empty() && GUCEF_NULL != infos->front().archive )
            key = group + "|" + ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Normalize( TVfsArchive::RootOfName( infos->front().archive->getName() ).c_str() ),
                                                                 ASSETCONVERTER::CVfsPaths::Normalize( infos->front().filename.c_str() ) );
    }
    catch ( const Ogre::Exception& )
    {
    }
    if ( g_loadedScripts.end() != g_loadedScripts.find( key ) )
        return true;

    try
    {
        hlmsManager->loadMaterials( fileName.STL_String(), group.STL_String(), GUCEF_NULL, Ogre::BLANKSTRING );
    }
    catch ( const Ogre::Exception& e )
    {
        // a datablock that is there already was made from this script by the initialisation of the group
        if ( Ogre::Exception::ERR_DUPLICATE_ITEM != e.getNumber() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The script " << fileName << " cannot be read: " << e.getDescription() );
            return false;
        }
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageResourceLocations: The script " << fileName << " has datablocks that exist already: " << e.getDescription() );
    }
    g_loadedScripts.insert( key );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageResourceLocations::LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return 0;
    const CORE::CString folder = FolderOf( fileName );
    const CORE::CString prefix = folder.IsNULLOrEmpty() ? CORE::CString::Empty : folder + "/";
    Ogre::StringVectorPtr scripts;
    try
    {
        scripts = Ogre::ResourceGroupManager::getSingleton().findResourceNames( group.STL_String(), ( prefix + "*" + MaterialScriptExtension ).STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageResourceLocations: The material scripts next to " << fileName << " cannot be listed: " << e.getDescription() );
        return 0;
    }
    if ( !scripts )
        return 0;
    for ( size_t i=0; i<scripts->size(); ++i )
        LoadMaterialScriptOnce( group, CORE::CString( (*scripts)[ i ] ) );
    return (UInt32) scripts->size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageResourceLocations::LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    if ( !IsAvailable() || resourceRoot.IsNULLOrEmpty() )
        return 0;
    const CORE::CString root = ASSETCONVERTER::CVfsPaths::Normalize( resourceRoot );
    UInt32 loaded = 0;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString name;
        if ( !IsMaterialScript( files[ f ] ) ||
             !ASSETCONVERTER::CVfsPaths::MakeRelative( root, ASSETCONVERTER::CVfsPaths::Normalize( files[ f ] ), name ) )
            continue;
        LoadMaterialScriptOnce( group, name );
        ++loaded;
    }
    return loaded;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
