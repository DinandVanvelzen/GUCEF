/*
 *  AssetWorkbenchLib: finds the cooked Ogre output of an asset and says whether it is current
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSREMOTESTATISTICS_H
#include "gucefVFS_CVfsRemoteStatistics.h"
#define GUCEF_VFS_CVFSREMOTESTATISTICS_H
#endif /* GUCEF_VFS_CVFSREMOTESTATISTICS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPIPELINE_H
#include "AssetConverterLib_CAssetPipeline.h"
#define ASSETCONVERTERLIB_CASSETPIPELINE_H
#endif /* ASSETCONVERTERLIB_CASSETPIPELINE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#include "gucefASSETSTORE_CAssetSubArchiveLease.h"
#define GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#endif /* GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#include "AssetWorkbenchLib_CCookedOutputResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The parts of a path between the separators */
void
SplitSegments( const CORE::CString& path, CORE::CString::StringVector& segments )
{
    segments.clear();
    CORE::CString current;
    for ( UInt32 i=0; i<path.Length(); ++i )
    {
        if ( '/' == path[ i ] )
        {
            if ( !current.IsNULLOrEmpty() )
                segments.push_back( current );
            current.Clear();
        }
        else
        {
            current += path[ i ];
        }
    }
    if ( !current.IsNULLOrEmpty() )
        segments.push_back( current );
}

CORE::CString
JoinSegments( const CORE::CString::StringVector& segments, size_t first, size_t end )
{
    CORE::CString joined;
    for ( size_t i=first; i<end && i<segments.size(); ++i )
    {
        if ( !joined.IsNULLOrEmpty() )
            joined += "/";
        joined += segments[ i ];
    }
    return joined;
}

}

/*-------------------------------------------------------------------------*/

CCookedOutputResolver::SOptions::SOptions( void )
    : profile( "desktop" )
    , cookTarget( ASSETSTORE::CAssetTargetTable::DefaultTargetId )
    , cookedArea()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCookedOutputResolver::SCookedOutput::SCookedOutput( void )
    : state( STATE_ABSENT )
    , verified( false )
    , sourceVerified( false )
    , origin()
    , assetPath()
    , sourceVfsPath()
    , intermediateFolder()
    , cookedFolder()
    , profile()
    , cookTarget()
    , cookedArea()
    , cacheKey()
    , mainFile()
    , sidecarFile()
    , files()
    , resourceRoot()
    , resourceScope()
    , reason()
    , staleReason( STALEREASON_NONE )
    , converterOfThisProcess( true )
    , entry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCookedOutputResolver::SCookedOutput::IsCurrent( void ) const
{GUCEF_TRACE;

    return STATE_CURRENT == state;
}

/*-------------------------------------------------------------------------*/

bool
CCookedOutputResolver::SCookedOutput::IsLocated( void ) const
{GUCEF_TRACE;

    return !mainFile.IsNULLOrEmpty() && !cacheKey.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetCookedLabel( void )
{GUCEF_TRACE;

    return GetCookedLabel( ASSETSTORE::CAssetTargetTable::DefaultTargetId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetCookTargetLabel( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( "ogre" == cookTarget )
        return "Ogre v1";
    if ( "ogrenext" == cookTarget )
        return "OgreNext";
    return cookTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetCookTargetEngineName( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( "ogre" == cookTarget )
        return "Ogre";
    if ( "ogrenext" == cookTarget )
        return "OgreNext";
    return cookTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetConvertCommandText( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    return "Convert for " + GetCookTargetEngineName( cookTarget );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetCookedLabel( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    return "cooked " + GetCookTargetLabel( cookTarget ) + " output (" + GetKnownArea( cookTarget ) + ")";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetKnownArea( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    const ASSETSTORE::CAssetTarget* row = ASSETSTORE::CAssetStoreGlobal::Instance()->GetTargetTable().Find( cookTarget );
    return GUCEF_NULL != row && !row->area.IsNULLOrEmpty() ? row->area : cookTarget;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetCookedArea( const SOptions& options )
{GUCEF_TRACE;

    if ( !options.cookedArea.IsNULLOrEmpty() )
        return options.cookedArea;
    return ASSETSTORE::CPackStorageLayout::GetTargetArea( options.cookTarget );
}

/*-------------------------------------------------------------------------*/

bool
CCookedOutputResolver::IsCookedMainFile( const CORE::CString& path )
{GUCEF_TRACE;

    return "mesh" == CAssetTypeResolver::GetExtension( path ) || CAssetTypeResolver::IsCookedScene( path );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::GetStaleReasonText( EStaleReason reason )
{GUCEF_TRACE;

    switch ( reason )
    {
        case STALEREASON_ORIGINAL_CHANGED:      return "original changed";
        case STALEREASON_CONVERTER_UPDATED:     return "converter updated";
        case STALEREASON_INCOMPLETE:            return "conversion incomplete";
        default:                                return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::Describe( const SCookedOutput& output )
{GUCEF_TRACE;

    switch ( output.state )
    {
        case STATE_CURRENT:
            return "cooked output: current" + ( output.verified && !output.sourceVerified ? CORE::CString( " (the source is not there to compare with)" ) : CORE::CString::Empty );
        case STATE_STALE:
            return "cooked output: stale" + ( output.reason.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + output.reason + ")" );
        default:
            return "cooked output: none" + ( output.reason.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + output.reason + ")" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CCookedOutputResolver::SplitStorePath( const CORE::CString& vfsPath, CORE::CString& locationRoot, CORE::CString& packFolder, CORE::CString& relative )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector segments;
    SplitSegments( ASSETCONVERTER::CVfsPaths::Normalize( vfsPath ), segments );
    // the last area folder of that name that has a pack of this name ("<site folder>/<pack name>") beside it in the other areas
    const size_t folderParts = ASSETSTORE::CPackStorageLayout::PackFolderParts;
    CORE::CString::StringVector cookedAreas;
    ASSETSTORE::CPackStorageLayout::GetTargetAreas( cookedAreas );
    if ( cookedAreas.empty() )
        cookedAreas.push_back( ASSETSTORE::CPackStorageLayout::CookedArea );
    for ( Int32 i=(Int32) segments.size()-1-(Int32) folderParts; i>=0; --i )
    {
        if ( segments[ (size_t) i ] != ASSETSTORE::CPackStorageLayout::OriginalArea )
            continue;
        const CORE::CString root = JoinSegments( segments, 0, (size_t) i );
        const CORE::CString pack = JoinSegments( segments, (size_t) i + 1, (size_t) i + 1 + folderParts );
        bool inOtherArea = vfs.DirExists( ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::IntermediateArea ), pack ) );
        for ( size_t a=0; a<cookedAreas.size() && !inOtherArea; ++a )
            inOtherArea = vfs.DirExists( ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, cookedAreas[ a ] ), pack ) );
        if ( inOtherArea )
        {
            locationRoot = root;
            packFolder = pack;
            relative = JoinSegments( segments, (size_t) i + 1 + folderParts, segments.size() );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCookedOutputResolver::Reroot( const CORE::CString& recorded, const CORE::CString& cookedFolder, const CORE::CString& cookedArea, const CORE::CString& profile )
{GUCEF_TRACE;

    return ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( ASSETCONVERTER::CVfsPaths::Normalize( recorded ),
                                                                 ASSETCONVERTER::CVfsPaths::Normalize( cookedFolder ),
                                                                 cookedArea, profile );
}

/*-------------------------------------------------------------------------*/

void
CCookedOutputResolver::LocateInFolders( const CORE::CString& intermediateFolder, const CORE::CString& cookedFolder, const CORE::CString& assetPath, const CORE::CString& sourceVfsPath, const SOptions& options, SCookedOutput& output )
{GUCEF_TRACE;

    output = SCookedOutput();
    output.assetPath = ASSETCONVERTER::CVfsPaths::Normalize( assetPath );
    output.sourceVfsPath = sourceVfsPath;
    output.intermediateFolder = ASSETCONVERTER::CVfsPaths::Normalize( intermediateFolder );
    output.cookedFolder = ASSETCONVERTER::CVfsPaths::Normalize( cookedFolder );
    output.profile = options.profile;
    output.cookTarget = options.cookTarget;
    output.cookedArea = GetCookedArea( options );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( output.assetPath.IsNULLOrEmpty() || output.intermediateFolder.IsNULLOrEmpty() )
    {
        output.reason = "the asset has no place in a pack";
        return;
    }
    if ( output.cookedArea.IsNULLOrEmpty() )
    {
        output.reason = "the cook target " + options.cookTarget + " is not enabled in the store";
        return;
    }
    // the files of a remote store: its converter runs on the server, with plugins of its own versions
    VFS::CVfsRemoteStatistics remoteStatistics;
    output.converterOfThisProcess = !vfs.GetRemoteStatistics( output.intermediateFolder, remoteStatistics );
    const CORE::CString entryPath = ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( output.intermediateFolder, output.assetPath );
    ASSETCONVERTER::CAssetCacheEntry entry;
    if ( !vfs.FileExists( entryPath ) )
    {
        output.reason = "not converted yet";
        return;
    }
    if ( !entry.Load( entryPath ) )
    {
        output.reason = "the cache entry of the converter cannot be read";
        return;
    }

    // the cooked files of the profile
    CORE::CString::StringVector referenced;
    bool otherProfile = false;
    CORE::CString::StringVector missing;
    for ( size_t f=0; f<entry.files.size(); ++f )
    {
        const ASSETCONVERTER::CConversionReportFile& file = entry.files[ f ];
        // the entry has the files of every target the asset was cooked for
        if ( !file.IsCooked() || ( !file.target.IsNULLOrEmpty() && !options.cookTarget.IsNULLOrEmpty() && !file.target.Equals( options.cookTarget, false ) ) )
            continue;
        if ( file.profile != options.profile )
        {
            otherProfile = true;
            continue;
        }
        const CORE::CString path = Reroot( file.path, output.cookedFolder, output.cookedArea, options.profile );
        output.files.push_back( path );
        if ( !vfs.FileExists( path ) )
            missing.push_back( path );
        for ( size_t r=0; r<file.references.size(); ++r )
            referenced.push_back( Reroot( file.references[ r ], output.cookedFolder, output.cookedArea, options.profile ) );
    }
    if ( output.files.empty() )
    {
        output.reason = otherProfile ? "cooked, but not for the profile " + options.profile : "converted, not cooked for " + GetCookTargetLabel( options.cookTarget ) + " yet";
        return;
    }

    // what to show: the scene of the asset, else the mesh that no other cooked file refers to (the first level of detail, not the others)
    CORE::CString scene, root, anyMesh;
    for ( size_t i=0; i<output.files.size(); ++i )
    {
        const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( output.files[ i ] ).Lowercase();
        if ( CAssetTypeResolver::IsCookedScene( output.files[ i ] ) && scene.IsNULLOrEmpty() )
            scene = output.files[ i ];
        if ( "mesh" == extension )
        {
            if ( anyMesh.IsNULLOrEmpty() )
                anyMesh = output.files[ i ];
            bool isReferenced = false;
            for ( size_t r=0; r<referenced.size(); ++r )
                if ( referenced[ r ] == output.files[ i ] )
                    isReferenced = true;
            if ( !isReferenced && root.IsNULLOrEmpty() )
                root = output.files[ i ];
        }
    }
    output.mainFile = !scene.IsNULLOrEmpty() ? scene : ( !root.IsNULLOrEmpty() ? root : anyMesh );
    if ( output.mainFile.IsNULLOrEmpty() )
    {
        output.reason = "the cooked files hold no mesh or scene";
        return;
    }
    // a conversion of its own: the files name each other relative to the folder of the profile
    output.resourceRoot = ASSETCONVERTER::CVfsPaths::Join( output.cookedFolder, options.profile );
    const CORE::CString sidecar = ASSETCONVERTER::CConversionSidecar::GetPath( output.intermediateFolder, output.assetPath );
    if ( vfs.FileExists( sidecar ) )
        output.sidecarFile = sidecar;
    output.cacheKey = entry.key;
    output.entry = entry;
    output.state = STATE_CURRENT;
    if ( entry.cookPending )
    {
        output.state = STATE_STALE;
        output.staleReason = STALEREASON_INCOMPLETE;
        output.reason = "the cooking did not finish";
    }
    else
    if ( !missing.empty() )
    {
        output.state = STATE_STALE;
        output.staleReason = STALEREASON_INCOMPLETE;
        output.reason = "the cooked file " + missing[ 0 ] + " is gone";
    }
}

/*-------------------------------------------------------------------------*/

void
CCookedOutputResolver::LocateInStore( const CORE::CString& vfsPath, const CORE::CString& assetPath, const SOptions& options, SCookedOutput& output )
{GUCEF_TRACE;

    CORE::CString root, pack, relative;
    if ( !SplitStorePath( vfsPath, root, pack, relative ) )
    {
        output = SCookedOutput();
        output.reason = "not in the layout of a store";
        return;
    }
    const CORE::CString asset = assetPath.IsNULLOrEmpty() ? relative : ASSETCONVERTER::CVfsPaths::Normalize( assetPath );
    const CORE::CString intermediate = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::IntermediateArea ), pack );
    const CORE::CString cookedArea = GetCookedArea( options );
    const CORE::CString cooked = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, cookedArea ), pack );
    const CORE::CString source = ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( ASSETSTORE::CPackStorageLayout::Join( root, ASSETSTORE::CPackStorageLayout::OriginalArea ), pack ), asset );
    LocateInFolders( intermediate, cooked, asset, source, options, output );
    output.origin = "store";
    if ( !output.mainFile.IsNULLOrEmpty() )
        FindStoreResourceLocation( ASSETSTORE::CPackStorageLayout::Join( root, cookedArea ), pack, output );
}

/*-------------------------------------------------------------------------*/

void
CCookedOutputResolver::FindStoreResourceLocation( const CORE::CString& cookedArea, const CORE::CString& packFolder, SCookedOutput& output )
{GUCEF_TRACE;

    output.resourceRoot = ASSETCONVERTER::CVfsPaths::Join( output.cookedFolder, output.profile );
    output.resourceScope.Clear();
    CORE::CString relative;
    if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( output.cookedFolder, output.mainFile, relative ) )
        return;
    // what is between the folder of the pack and the folder of the asset: nothing, the profile, or (earlier layout) "<profile>/<pack id>"
    const CORE::CString assetFolder = ASSETCONVERTER::CVfsPaths::WithoutExtension( output.assetPath );
    const Int32 at = ( "/" + relative ).HasSubstr( "/" + assetFolder + "/", true );
    const CORE::CString between = at > 0 ? relative.SubstrToIndex( (UInt32) at - 1, true ) : CORE::CString::Empty;
    if ( at == 0 || ( at > 0 && between == output.profile ) )
    {
        output.resourceRoot = ASSETCONVERTER::CVfsPaths::Normalize( cookedArea );
        output.resourceScope = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Normalize( packFolder ), between );
        return;
    }
    if ( at > 0 && between.HasChar( '/' ) > 0 )
        output.resourceRoot = ASSETCONVERTER::CVfsPaths::Join( output.cookedFolder, ASSETCONVERTER::CVfsPaths::FolderOf( between ) );
}

/*-------------------------------------------------------------------------*/

void
CCookedOutputResolver::Verify( SCookedOutput& output )
{GUCEF_TRACE;

    output.verified = true;
    if ( !output.IsLocated() || STATE_STALE == output.state )
        return;
    CORE::CString detail;
    bool sourceVerified = false;

    // a member of an archive file of the pack (also a zip inside a zip): the digest of its bytes is that of the member as the archive file
    // gives it, so the archive files are held open as folders while it is read, and released after
    CORE::CString originalFolder;
    if ( output.sourceVfsPath.Length() > output.assetPath.Length() + 1 && output.sourceVfsPath.EndsWith( "/" + output.assetPath ) )
        originalFolder = output.sourceVfsPath.SubstrToIndex( output.sourceVfsPath.Length() - output.assetPath.Length() - 1, true );
    ASSETSTORE::CAssetSubArchiveLease lease( "workbench:cooked-output-" + CORE::ToString( (UInt64) (size_t) &output ) );
    // a remote store opens its archive files on the server (the member is read from there when the pack is open): holding one open here would fetch
    // all of it to this computer
    if ( !originalFolder.IsNULLOrEmpty() && output.converterOfThisProcess )
    {
        CORE::CString::StringVector assetPaths;
        assetPaths.push_back( output.assetPath );
        CORE::CString problem;
        if ( !lease.OpenFor( originalFolder, assetPaths, problem ) )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CCookedOutputResolver: The source of " << output.assetPath << " cannot be compared: " << problem );
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CCookedOutputResolver: checking the cache entry of " << output.assetPath << " against " << output.sourceVfsPath );
    const ASSETCONVERTER::TActivityReason reason = ASSETCONVERTER::CAssetPipeline::CheckStoredEntry( output.entry, output.sourceVfsPath, CORE::CString::Empty, detail, sourceVerified, output.converterOfThisProcess );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CCookedOutputResolver: the cache entry of " << output.assetPath << ": " << ASSETCONVERTER::ToString( reason ) << ( sourceVerified ? ", source compared" : ", source not compared" ) );
    lease.Close();
    output.sourceVerified = sourceVerified;
    if ( ASSETCONVERTER::ACTIVITYREASON_UNCHANGED != reason )
    {
        output.state = STATE_STALE;
        switch ( reason )
        {
            case ASSETCONVERTER::ACTIVITYREASON_SOURCE_CHANGED:
            case ASSETCONVERTER::ACTIVITYREASON_DEPENDENCY_CHANGED:     output.staleReason = STALEREASON_ORIGINAL_CHANGED; break;
            case ASSETCONVERTER::ACTIVITYREASON_OUTPUT_MISSING:
            case ASSETCONVERTER::ACTIVITYREASON_COOK_PENDING:           output.staleReason = STALEREASON_INCOMPLETE; break;
            default:                                                    output.staleReason = STALEREASON_CONVERTER_UPDATED; break;
        }
        output.reason = ASSETCONVERTER::ToString( reason ) + ( detail.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + detail );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CCookedOutputResolver: The cooked output of " << output.assetPath << " is stale: " << output.reason );
    }
}

/*-------------------------------------------------------------------------*/

void
CCookedOutputResolver::ResolveInStore( const CORE::CString& vfsPath, const CORE::CString& assetPath, const SOptions& options, SCookedOutput& output )
{GUCEF_TRACE;

    LocateInStore( vfsPath, assetPath, options, output );
    Verify( output );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
