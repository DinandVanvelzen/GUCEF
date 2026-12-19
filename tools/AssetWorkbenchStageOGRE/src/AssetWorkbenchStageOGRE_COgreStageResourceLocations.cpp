/*
 *  AssetWorkbenchStageOGRE: the resource groups and the material scripts of the Ogre 1.x stage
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

#include <Ogre.h>

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRECOMMON_COgreVfsArchive.h"

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const OgreArchiveType = "GucefVFS";

/** The material scripts parsed so far, as "<group>|<file>", with the first material each defines ("" for none) */
GUCEF::map< CORE::CString, CORE::CString >&
GetParsedScripts( void )
{
    static GUCEF::map< CORE::CString, CORE::CString > parsed;
    return parsed;
}

/** The name of the first material a script defines; empty when it defines none */
CORE::CString
GetFirstMaterialName( const CORE::CString& text )
{
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    for ( size_t l=0; l<lines.size(); ++l )
    {
        const CORE::CString line = lines[ l ].Trim( true ).Trim( false );
        if ( !line.StartsWith( "material " ) )
            continue;
        CORE::CString name = line.SubstrFromRange( 9, line.Length() ).Trim( true ).Trim( false );
        if ( name.Length() >= 2 && '"' == name[ 0 ] )
        {
            const Int32 end = name.SubstrFromRange( 1, name.Length() ).HasChar( '"', true );
            return end >= 0 ? name.SubstrFromRange( 1, 1 + (UInt32) end ) : CORE::CString::Empty;
        }
        const Int32 space = name.HasChar( ' ', true );
        return space > 0 ? name.SubstrToIndex( (UInt32) space, true ) : name;
    }
    return CORE::CString::Empty;
}

CORE::CString
FolderOf( const CORE::CString& fileName )
{
    const Int32 slash = fileName.HasChar( '/', false );
    return slash >= 0 ? fileName.SubstrFromRange( 0, (UInt32) slash ) : CORE::CString::Empty;
}

/** Parses a material script of a group once: Ogre refuses a material defined twice */
bool
ParseMaterialOnce( const CORE::CString& groupName, const CORE::CString& fileName )
{
    // the file is known by the place it is in: one script can have two names in a group (relative to a mount and to a root above it)
    CORE::CString key = groupName + "|" + fileName;
    try
    {
        Ogre::FileInfoListPtr infos = Ogre::ResourceGroupManager::getSingleton().findResourceFileInfo( groupName.STL_String(), fileName.STL_String() );
        if ( infos && !infos->empty() && GUCEF_NULL != infos->front().archive )
            key = groupName + "|" + ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Normalize( PLUGINGLUE::OGRECOMMON::COgreVfsArchive::RootOfName( infos->front().archive->getName() ).c_str() ),
                                                                     ASSETCONVERTER::CVfsPaths::Normalize( infos->front().filename.c_str() ) );
    }
    catch ( const Ogre::Exception& )
    {
    }
    // parsed before, and its materials are still there (a group that is made again has none of them)
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator known = GetParsedScripts().find( key );
    if ( known != GetParsedScripts().end() &&
         ( (*known).second.IsNULLOrEmpty() || Ogre::MaterialManager::getSingleton().resourceExists( (*known).second.STL_String(), groupName.STL_String() ) ) )
        return true;
    CORE::CString firstMaterial;
    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( fileName.STL_String(), groupName.STL_String() );
        firstMaterial = GetFirstMaterialName( CORE::CString( stream->getAsString() ) );
        stream = Ogre::ResourceGroupManager::getSingleton().openResource( fileName.STL_String(), groupName.STL_String() );
        Ogre::MaterialManager::getSingleton().parseScript( stream, groupName.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The script " << fileName << " cannot be parsed: " << e.getDescription() );
        return false;
    }
    GetParsedScripts()[ key ] = firstMaterial;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageResourceLocations::COgreStageResourceLocations( void )
    : CIStageResourceLocations()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageResourceLocations::~COgreStageResourceLocations()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageResourceLocations&
COgreStageResourceLocations::GetDefault( void )
{GUCEF_TRACE;

    static COgreStageResourceLocations defaultLocations;
    return defaultLocations;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::ParseMaterialScriptOnce( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    return ParseMaterialOnce( group, fileName );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::IsAvailable( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsAvailable() )
        return false;
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( group.STL_String() ) )
            groups.createResourceGroup( group.STL_String(), false );
        if ( !groups.resourceLocationExists( vfsPath.STL_String(), group.STL_String() ) )
            groups.addResourceLocation( vfsPath.STL_String(), OgreArchiveType, group.STL_String(), recursive );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The place " << vfsPath << " cannot be added: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::AddScopedLocation( const CORE::CString& group, const CORE::CString& cookedArea, const CORE::CString& packFolder )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( group.IsNULLOrEmpty() || cookedArea.IsNULLOrEmpty() || !IsAvailable() )
        return false;
    const Ogre::String name = PLUGINGLUE::OGRECOMMON::COgreVfsArchive::MakeScopedName( cookedArea.STL_String(), packFolder.STL_String() );
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( group.STL_String() ) )
            groups.createResourceGroup( group.STL_String(), false );
        if ( !groups.resourceLocationExists( name, group.STL_String() ) )
            groups.addResourceLocation( name, OgreArchiveType, group.STL_String(), true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The place " << name << " cannot be added: " << e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageResourceLocations::RemoveGroup( const CORE::CString& group )
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return;
    // the resources of the group delete their objects of the graphics API in the context that is current
    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( groups.resourceGroupExists( group.STL_String() ) )
            groups.destroyResourceGroup( group.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageResourceLocations: The resource group " << group << " cannot be dropped: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::GroupExists( const CORE::CString& group ) const
{GUCEF_TRACE;

    if ( !IsAvailable() )
        return false;
    try
    {
        return Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( group.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageResourceLocations: The resource group " << group << " cannot be queried: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::InitialiseGroup( const CORE::CString& group )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsAvailable() )
        return false;
    try
    {
        Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup( group.STL_String() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The resource group " << group << " cannot be initialised: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::Exists( const CORE::CString& group, const CORE::CString& name ) const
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
COgreStageResourceLocations::List( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names ) const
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The resources " << pattern << " of the group " << group << " cannot be listed: " << e.getDescription() );
        names.clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageResourceLocations::Open( const CORE::CString& group, const CORE::CString& name, CORE::CDynamicBuffer& content ) const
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The resource " << name << " of the group " << group << " cannot be read: " << e.getDescription() );
        content.Clear( true );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageResourceLocations::InvalidateListings( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::ArchiveManager::getSingletonPtr() )
        return 0;
    // the archives of Ogre are kept by name for as long as Ogre runs, also when the resource group that used them is gone: the
    // listing of one of them is what the groups that use it again are indexed from
    const Ogre::String path = PLUGINGLUE::OGRECOMMON::COgreArchiveListing::Normalize( vfsPath.STL_String() );
    UInt32 invalidated = 0;
    Ogre::ArchiveManager::ArchiveMapIterator archives = Ogre::ArchiveManager::getSingleton().getArchiveIterator();
    while ( archives.hasMoreElements() )
    {
        Ogre::Archive* archive = archives.getNext();
        if ( GUCEF_NULL == archive || archive->getType() != OgreArchiveType )
            continue;
        PLUGINGLUE::OGRECOMMON::COgreVfsArchive* vfsArchive = static_cast< PLUGINGLUE::OGRECOMMON::COgreVfsArchive* >( archive );
        const Ogre::String root = PLUGINGLUE::OGRECOMMON::COgreArchiveListing::Normalize( vfsArchive->GetRootPath() );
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

UInt32
COgreStageResourceLocations::LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() )
        return 0;
    const CORE::CString folder = FolderOf( fileName );
    const CORE::CString prefix = folder.IsNULLOrEmpty() ? CORE::CString::Empty : folder + "/";
    Ogre::StringVectorPtr materialScripts;
    try
    {
        materialScripts = Ogre::ResourceGroupManager::getSingleton().findResourceNames( group.STL_String(), ( prefix + "*.material" ).STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageResourceLocations: The material scripts next to " << fileName << " cannot be listed: " << e.getDescription() );
        return 0;
    }
    if ( !materialScripts )
        return 0;
    for ( size_t i=0; i<materialScripts->size(); ++i )
        ParseMaterialOnce( group, (*materialScripts)[ i ] );
    return (UInt32) materialScripts->size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageResourceLocations::LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() || resourceRoot.IsNULLOrEmpty() )
        return 0;
    const CORE::CString root = ASSETCONVERTER::CVfsPaths::Normalize( resourceRoot );
    UInt32 parsed = 0;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString name;
        if ( "material" != ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ f ] ).Lowercase() ||
             !ASSETCONVERTER::CVfsPaths::MakeRelative( root, ASSETCONVERTER::CVfsPaths::Normalize( files[ f ] ), name ) )
            continue;
        ParseMaterialOnce( group, name );
        ++parsed;
    }
    return parsed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
