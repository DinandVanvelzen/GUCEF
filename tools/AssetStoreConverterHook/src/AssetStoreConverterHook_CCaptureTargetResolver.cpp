/*
 *  AssetStoreConverterHook: finds the files of a target of a capture and decides whether they may be shown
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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#include "gucefASSETSTORE_CAssetContentExposureGate.h"
#define GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#endif /* GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_ASSETSERVICEPAGES_H
#include "gucefASSETSTORE_AssetServicePages.h"
#define GUCEF_ASSETSTORE_ASSETSERVICEPAGES_H
#endif /* GUCEF_ASSETSTORE_ASSETSERVICEPAGES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#include "AssetStoreConverterHook_CCaptureTargetResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const StageSource = "source";
const char* const StageIntermediate = "intermediate";
const char* const StageCooked = "cooked";

/** The files that are looked at for a source that was never converted, besides the asset itself */
const char* const SupportExtensions[] = { "png", "jpg", "jpeg", "tga", "bmp", "dds", "tif", "tiff", "psd", "exr", "hdr", "ktx", "mtl", "bin", "material", "skeleton", "program" };

const UInt32 MaxListedFiles = 20000;                    /**< of a folder that is searched */
const UInt64 MaxScannedBytes = 64 * 1024 * 1024;        /**< of a cooked file that is searched for the names it uses */

CORE::CString
Normalize( const CORE::CString& path )
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::Normalize( path );
}

bool
IsBelow( const CORE::CString& folder, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString relative;
    return !folder.IsNULLOrEmpty() && ASSETCONVERTER::CVfsPaths::MakeRelative( folder, path, relative ) && !relative.IsNULLOrEmpty();
}

/** A relative name that can be made below a folder: no "..", "." or empty parts, no control characters, no backslash */
bool
IsPlainRelativeName( const CORE::CString& relative )
{GUCEF_TRACE;

    if ( relative.IsNULLOrEmpty() || '/' == relative[ 0 ] )
        return false;
    for ( UInt32 i=0; i+1<relative.ByteSize(); ++i )
    {
        const unsigned char c = (unsigned char) relative.C_String()[ i ];
        if ( c < 0x20 || 0x7F == c || '\\' == c || ':' == c )
            return false;
    }
    const CORE::CString::StringVector parts = relative.ParseElements( '/', true );
    for ( size_t i=0; i<parts.size(); ++i )
        if ( parts[ i ].IsNULLOrEmpty() || "." == parts[ i ] || ".." == parts[ i ] )
            return false;
    return true;
}

bool
HasExtension( const CORE::CString& path, const char* extension )
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::ExtensionOf( path ) == extension;
}

bool
IsPictureName( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path );
    for ( UInt32 i=0; i<11; ++i )
        if ( extension == SupportExtensions[ i ] )
            return true;
    return false;
}

/** Whether the bytes of the name are in the buffer */
bool
Contains( const CORE::CDynamicBuffer& buffer, const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 length = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( 0 == length || buffer.GetDataSize() < length )
        return false;
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    const char* end = data + buffer.GetDataSize() - length;
    const char first = name.C_String()[ 0 ];
    for ( const char* at = data; at <= end; ++at )
        if ( *at == first && 0 == memcmp( at, name.C_String(), length ) )
            return true;
    return false;
}

/**
 *  The folder that the names inside a file are relative to, from one of the files it references: the longest end of
 *  the path of that file that is written in it is the name it is used by. False when no end of the path is
 */
bool
FindNameRoot( const CORE::CDynamicBuffer& content, const CORE::CString& referenced, CORE::CString& root )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = Normalize( referenced ).ParseElements( '/', false );
    for ( size_t first=0; first<parts.size(); ++first )
    {
        CORE::CString name;
        for ( size_t i=first; i<parts.size(); ++i )
            name += ( i > first ? CORE::CString( "/" ) : CORE::CString::Empty ) + parts[ i ];
        if ( !Contains( content, name ) )
            continue;
        root.Clear();
        for ( size_t i=0; i<first; ++i )
            root += ( i > 0 ? CORE::CString( "/" ) : CORE::CString::Empty ) + parts[ i ];
        // a bare file name says nothing of where names start
        return first + 1 < parts.size();
    }
    return false;
}

/** Whether the name is that of the default cook target, or none is named */
bool
IsDefaultTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    return cookTarget.IsNULLOrEmpty() || cookTarget == ASSETSTORE::CAssetTargetTable::DefaultTargetId;
}

/** Whether a recorded path lies in the area of another enabled target than the one of the area name, or, for a target other than the default, not in its own */
bool
IsOfOtherTarget( const CORE::CString& recordedPath, const CORE::CString& ownArea, bool ownRequired )
{GUCEF_TRACE;

    const CORE::CString path = "/" + Normalize( recordedPath ) + "/";
    CORE::CString::StringVector areas;
    ASSETSTORE::CPackStorageLayout::GetTargetAreas( areas );
    for ( size_t a=0; a<areas.size(); ++a )
        if ( areas[ a ] != ownArea && path.HasSubstr( "/" + areas[ a ] + "/", true ) >= 0 )
            return true;
    return ownRequired && path.HasSubstr( "/" + ownArea + "/", true ) < 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureTargetResolver::CCaptureTargetResolver( ASSETSTORE::CIAssetStoreService& service  ,
                                                const ASSETSTORE::TAssetToolRootVector& roots ,
                                                UInt32 maxFiles                           ,
                                                UInt64 maxBytes                           ,
                                                const CORE::CString::StringSet& withheldRestrictions )
    : m_service( service )
    , m_roots( roots )
    , m_maxFiles( maxFiles )
    , m_maxBytes( maxBytes )
    , m_withheldRestrictions( withheldRestrictions )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::IsInFolder( const CORE::CString& folder, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CString relative;
    if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( folder, vfsPath, relative ) || !IsPlainRelativeName( relative ) )
        return false;
    // a symbolic link below the folder may lead anywhere: where the file is on the disk counts
    ASSETSTORE::CAssetToolRoot root;
    root.id = "pack";
    CORE::CString diskPath;
    if ( VFS::CVfsGlobal::Instance()->GetVfs().GetNativePath( folder, diskPath, false ) && CORE::DirExists( diskPath ) )
        root.diskPath = diskPath;
    CORE::CString problem;
    if ( !ASSETSTORE::CAssetRootedPath::IsInsideRootOnDisk( root, relative, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CCaptureTargetResolver: " << vfsPath << " is left out: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::AddFile( CCaptureTarget& target, const CORE::CString& folder, const CORE::CString& relativeBase, const CORE::CString& vfsPath,
                                 CORE::CString& reason ) const
{GUCEF_TRACE;

    const CORE::CString path = Normalize( vfsPath );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString relative;
    if ( !IsInFolder( folder, path ) || !ASSETCONVERTER::CVfsPaths::MakeRelative( relativeBase, path, relative ) ||
         !IsPlainRelativeName( relative ) || !vfs.FileExists( path ) )
        return true;    // left out
    if ( target.HasFile( relative ) )
        return true;
    CCaptureTarget::SFile file;
    file.vfsPath = path;
    file.relative = relative;
    file.bytes = vfs.GetFileSize( path );
    if ( (UInt32) target.files.size() >= m_maxFiles )
    {
        reason = "the asset has more files than a capture takes";
        return false;
    }
    if ( file.bytes > m_maxBytes || target.GetByteCount() + file.bytes > m_maxBytes )
    {
        reason = "the files of the asset are larger than a capture takes";
        return false;
    }
    target.files.push_back( file );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::PlaceConverterPack( const SRequest& request, SPlaces& places, CORE::CString& reason ) const
{GUCEF_TRACE;

    TConverterPackVector packs;
    CConverterPack::Discover( m_roots, packs );
    const CConverterPack* pack = GUCEF_NULL;
    for ( size_t i=0; i<packs.size() && GUCEF_NULL == pack; ++i )
        if ( packs[ i ].packId == request.packId )
            pack = &packs[ i ];
    if ( GUCEF_NULL == pack )
    {
        reason = "there is no pack with this id";
        return false;
    }
    if ( pack->ambiguous )
    {
        reason = "several manifests have this pack id";
        return false;
    }
    if ( !pack->runnable )
    {
        reason = "the folders of the manifest of the pack are not within the roots: " + pack->runnableReason;
        return false;
    }
    places.assetPath = Normalize( request.assetPath );
    places.sourceFolder = Normalize( pack->manifest.GetSourcePath() );
    places.intermediateFolder = Normalize( pack->manifest.GetIntermediatePath() );
    places.cookTarget = request.cookTarget;
    places.cookedFolder = Normalize( pack->manifest.GetOutputPath() );
    if ( GUCEF_NULL != pack->manifest.FindTargetOutput( request.cookTarget ) )
    {
        // the manifest names the output folder of the target: the pipeline writes the cooked files of the target there and nowhere else
        places.cookedFolder = Normalize( pack->manifest.GetTargetOutputPath( request.cookTarget, pack->manifest.GetOutputPath() ) );
    }
    else if ( !IsDefaultTarget( request.cookTarget ) )
        places.cookedFolder = ASSETCONVERTER::CVfsPaths::Join( places.cookedFolder, request.cookTarget );
    places.cookedAreaName = ASSETCONVERTER::CVfsPaths::NameOf( places.cookedFolder );
    places.profile = request.profile;
    if ( places.profile.IsNULLOrEmpty() && !pack->manifest.m_cookProfiles.empty() )
        places.profile = pack->manifest.m_cookProfiles[ 0 ].m_name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::PlaceStoreAsset( const SRequest& request, SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    ASSETSTORE::CAssetRecord asset;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service.GetAsset( request.storeAssetId, asset ) || asset.m_packId.IsNULLOrEmpty() )
    {
        reason = "there is no asset with this id in the primary store";
        return false;
    }
    ASSETSTORE::CAssetPackRecord pack;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service.GetPack( asset.m_packId, pack ) )
    {
        reason = "the pack of the asset cannot be read";
        return false;
    }
    ASSETSTORE::CAssetLocationPage locations;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service.GetLocations( locations ) )
    {
        reason = "the storage locations cannot be read";
        return false;
    }
    CORE::CString locationRoot;
    bool online = false;
    for ( size_t i=0; i<locations.entries.size(); ++i )
    {
        if ( locations.entries[ i ].location.locationId == pack.m_locationId )
        {
            locationRoot = Normalize( locations.entries[ i ].location.vfsRoot );
            online = locations.entries[ i ].online;
        }
    }
    if ( locationRoot.IsNULLOrEmpty() || !online )
    {
        reason = "the storage location of the pack is not reachable";
        return false;
    }

    const ASSETSTORE::CPackStorageLayout layout( pack.m_rootPath );
    places.store = true;
    places.profile = request.profile;
    const CORE::CString profile = places.profile.IsNULLOrEmpty() ? ASSETCONVERTER::CCookProfile().m_name : places.profile;
    places.sourceFolder = Normalize( layout.GetOriginalFolder( locationRoot ) );
    places.intermediateFolder = Normalize( layout.GetIntermediateFolder( locationRoot, profile ) );
    places.cookTarget = request.cookTarget;
    if ( IsDefaultTarget( request.cookTarget ) )
    {
        places.cookedFolder = Normalize( layout.GetCookedFolder( locationRoot, profile ) );
        places.cookedAreaName = layout.IsAreaLayout() ? ASSETSTORE::CPackStorageLayout::CookedArea : CORE::CString( "converted" );
    }
    else
    {
        // a target that is unknown, disabled or has no area in this layout has no cooked files: the stage fails with its own reason
        places.cookedFolder = Normalize( layout.GetCookedFolder( locationRoot, profile, request.cookTarget ) );
        places.cookedAreaName = ASSETSTORE::CPackStorageLayout::GetTargetArea( request.cookTarget );
    }
    const CORE::CString original = Normalize( layout.Resolve( locationRoot, asset.m_originalPath ) );
    if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( places.sourceFolder, original, places.assetPath ) || !IsPlainRelativeName( places.assetPath ) )
    {
        reason = "the asset has no file of its own among the sources of its pack";
        return false;
    }
    ASSETSTORE::CAssetFileSet fileSet;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK == m_service.GetAssetFileSet( request.storeAssetId, fileSet ) )
        for ( size_t i=0; i<fileSet.files.size(); ++i )
            if ( "converted" != fileSet.files[ i ].role )
                places.companions.push_back( fileSet.files[ i ].path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::IsGateOpen( const CCaptureTarget& target, const CORE::CString& stage, CORE::CString& reason ) const
{GUCEF_TRACE;

    const ASSETSTORE::CAssetContentExposureGate gate( &m_service, m_withheldRestrictions );
    return gate.IsAllowed( target.converterPackId, target.storePackId, target.storeAssetId, stage, reason );
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::CheckOtherIdentities( const CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( m_roots.empty() )
        return true;
    TConverterPackVector packs;
    CConverterPack::Discover( m_roots, packs );
    for ( size_t p=0; p<packs.size(); ++p )
    {
        const CConverterPack& pack = packs[ p ];
        if ( !target.converterPackId.IsNULLOrEmpty() && pack.packId == target.converterPackId && !pack.ambiguous )
            continue;
        CORE::CString why;
        bool flagged = false;
        for ( CORE::CString::StringSet::const_iterator r = m_withheldRestrictions.begin(); r != m_withheldRestrictions.end(); ++r )
            flagged = flagged || ( pack.licence.recordFound && pack.licence.record.HasRestriction( (*r) ) );
        const bool sourceWithheld = flagged || pack.licence.IsStageWithheld( StageSource, why );
        const bool otherWithheld = flagged || pack.licence.IsStageWithheld( StageCooked, why );
        if ( !sourceWithheld && !otherWithheld )
            continue;
        const CORE::CString source = Normalize( pack.manifest.GetSourcePath() );
        const CORE::CString intermediate = Normalize( pack.manifest.GetIntermediatePath() );
        const CORE::CString output = Normalize( pack.manifest.GetOutputPath() );
        for ( size_t f=0; f<target.files.size(); ++f )
        {
            const CORE::CString& path = target.files[ f ].vfsPath;
            if ( ( sourceWithheld && !pack.manifest.m_source.IsNULLOrEmpty() && ( path == source || IsBelow( source, path ) ) ) ||
                 ( otherWithheld && !pack.manifest.m_intermediate.IsNULLOrEmpty() && IsBelow( intermediate, path ) ) ||
                 ( otherWithheld && !pack.manifest.m_output.IsNULLOrEmpty() && IsBelow( output, path ) ) )
            {
                reason = "files of the asset belong to the pack " + pack.packId + " too, which withholds its content";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::MayBeShown( const CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    return IsGateOpen( target, target.stage, reason ) && CheckOtherIdentities( target, reason );
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::LoadCacheEntry( const SPlaces& places, ASSETCONVERTER::CAssetCacheEntry& entry ) const
{GUCEF_TRACE;

    if ( places.intermediateFolder.IsNULLOrEmpty() )
        return false;
    const CORE::CString path = Normalize( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( places.intermediateFolder, places.assetPath ) );
    return IsInFolder( places.intermediateFolder, path ) && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) && entry.Load( path );
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::CollectSource( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = places.sourceFolder;
    if ( folder.IsNULLOrEmpty() )
    {
        reason = "the pack names no sources";
        return false;
    }
    // the archive files the asset is in are opened as folders; the sources of a pack may be one archive file
    CORE::CString problem;
    CORE::CString::StringVector assetPaths;
    if ( !vfs.DirExists( folder ) && vfs.FileExists( folder ) )
    {
        assetPaths.push_back( ASSETCONVERTER::CVfsPaths::NameOf( folder ) + "/" + places.assetPath );
        target.GetLease().OpenFor( ASSETCONVERTER::CVfsPaths::FolderOf( folder ), assetPaths, problem );
    }
    assetPaths.clear();
    assetPaths.push_back( places.assetPath );
    target.GetLease().OpenFor( folder, assetPaths, problem );

    CORE::CString main = ASSETCONVERTER::CVfsPaths::Join( folder, places.assetPath );
    if ( !vfs.FileExists( main ) && places.assetPath.HasChar( '/' ) < 0 && IsPictureName( places.assetPath ) )
    {
        // a picture named without its folder, as the slots of a material do: the one file of that name below the sources
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, folder, true, true, CORE::CString::Empty, MaxListedFiles );
        const CORE::CString wanted = places.assetPath.Lowercase();
        UInt32 found = 0;
        for ( VFS::CVFS::TStringVector::const_iterator f=files.begin(); f!=files.end(); ++f )
        {
            if ( ASSETCONVERTER::CVfsPaths::NameOf( Normalize( (*f) ) ).Lowercase() == wanted )
            {
                main = Normalize( (*f) );
                ++found;
            }
        }
        if ( found != 1 )
            main = ASSETCONVERTER::CVfsPaths::Join( folder, places.assetPath );
    }
    if ( !IsInFolder( folder, main ) || !vfs.FileExists( main ) )
    {
        reason = "there is no such file among the sources of the pack";
        return false;
    }
    if ( !AddFile( target, folder, folder, main, reason ) )
        return false;
    if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( folder, main, target.mainRelative ) )
        return false;

    // what the conversion read besides the asset, and the files of the assets the asset uses
    ASSETCONVERTER::CAssetCacheEntry entry;
    const bool converted = LoadCacheEntry( places, entry );
    CORE::CString::StringVector others = places.companions;
    if ( converted )
        for ( ASSETCONVERTER::CAssetCacheEntry::THashMap::const_iterator d=entry.m_dependencies.begin(); d!=entry.m_dependencies.end(); ++d )
            others.push_back( places.store ? ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( (*d).first, folder, ASSETSTORE::CPackStorageLayout::OriginalArea, CORE::CString::Empty ) : (*d).first );
    for ( size_t i=0; i<others.size(); ++i )
    {
        const CORE::CString other = Normalize( others[ i ] );
        CORE::CString relative;
        if ( !ASSETCONVERTER::CVfsPaths::MakeRelative( folder, other, relative ) )
            continue;
        assetPaths.clear();
        assetPaths.push_back( relative );
        target.GetLease().OpenFor( folder, assetPaths, problem );
        if ( !AddFile( target, folder, folder, other, reason ) )
            return false;
    }

    if ( !converted )
    {
        // nothing says what the file needs: the pictures and material files in its folder and below go with it, as far
        // as the bounds allow
        const CORE::CString assetFolder = ASSETCONVERTER::CVfsPaths::FolderOf( main );
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, assetFolder, true, true, CORE::CString::Empty, MaxListedFiles );
        for ( VFS::CVFS::TStringVector::const_iterator f=files.begin(); f!=files.end(); ++f )
        {
            const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( (*f) );
            bool support = false;
            for ( UInt32 i=0; i<sizeof( SupportExtensions ) / sizeof( SupportExtensions[ 0 ] ) && !support; ++i )
                support = extension == SupportExtensions[ i ];
            CORE::CString ignored;
            if ( support && !AddFile( target, folder, folder, (*f), ignored ) )
                break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::CollectIntermediate( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetCacheEntry entry;
    if ( !LoadCacheEntry( places, entry ) )
    {
        reason = "the asset was not converted yet";
        return false;
    }
    const CORE::CString folder = places.intermediateFolder;
    CORE::CString::StringVector paths;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        const ASSETCONVERTER::CConversionReportFile& file = entry.m_files[ f ];
        if ( file.IsCooked() )
            continue;
        paths.push_back( file.path );
        paths.insert( paths.end(), file.references.begin(), file.references.end() );
    }
    const CORE::CString wantedStem = ASSETCONVERTER::CVfsPaths::WithoutExtension( places.assetPath );
    CORE::CString named, anyModel, anyPicture;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        const CORE::CString path = Normalize( ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( paths[ i ], folder, ASSETSTORE::CPackStorageLayout::IntermediateArea, CORE::CString::Empty ) );
        const size_t before = target.files.size();
        if ( !AddFile( target, folder, folder, path, reason ) )
            return false;
        if ( before == target.files.size() )
            continue;
        const CORE::CString& relative = target.files.back().relative;
        if ( HasExtension( relative, "gltf" ) || HasExtension( relative, "glb" ) )
        {
            if ( ASSETCONVERTER::CVfsPaths::WithoutExtension( relative ) == wantedStem )
                named = relative;
            if ( anyModel.IsNULLOrEmpty() )
                anyModel = relative;
        }
        else
        if ( anyPicture.IsNULLOrEmpty() && IsPictureName( relative ) )
            anyPicture = relative;
    }
    target.mainRelative = !named.IsNULLOrEmpty() ? named : ( !anyModel.IsNULLOrEmpty() ? anyModel : anyPicture );
    if ( target.mainRelative.IsNULLOrEmpty() )
    {
        reason = "the intermediate files of the asset hold nothing that can be shown";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::CollectCooked( const SPlaces& places, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetCacheEntry entry;
    if ( places.cookedFolder.IsNULLOrEmpty() || !LoadCacheEntry( places, entry ) )
    {
        reason = "the asset was not converted yet";
        return false;
    }
    if ( entry.m_cookPending )
    {
        reason = "the cooking of the asset did not finish";
        return false;
    }
    CORE::CString profile = places.profile;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        if ( entry.m_files[ f ].IsCooked() && ( profile.IsNULLOrEmpty() || ( places.profile.IsNULLOrEmpty() && ASSETCONVERTER::CCookProfile().m_name == entry.m_files[ f ].profile ) ) )
            profile = entry.m_files[ f ].profile;
    }
    const CORE::CString folder = places.cookedFolder;

    // the files of the profile as they lie now, with what each of them references
    CORE::CString::StringVector paths;
    CORE::CString::StringVector own;
    CORE::CString::StringSet referenced;
    GUCEF::vector< size_t > withReferences;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        const ASSETCONVERTER::CConversionReportFile& file = entry.m_files[ f ];
        if ( !file.IsCooked() || file.profile != profile )
            continue;
        // the entry records the files of every target that was cooked: only those of the target asked for are shown
        if ( places.store && IsOfOtherTarget( file.path, places.cookedAreaName, !IsDefaultTarget( places.cookTarget ) ) )
            continue;
        // the files of a converter pack carry the target they were cooked for
        if ( !places.store && !file.target.IsNULLOrEmpty() && file.target != ( IsDefaultTarget( places.cookTarget ) ? CORE::CString( ASSETSTORE::CAssetTargetTable::DefaultTargetId ) : places.cookTarget ) )
            continue;
        own.push_back( Normalize( ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( file.path, folder, places.cookedAreaName, profile ) ) );
        paths.push_back( own.back() );
        if ( !file.references.empty() )
            withReferences.push_back( f );
        for ( size_t r=0; r<file.references.size(); ++r )
        {
            const CORE::CString path = Normalize( ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( file.references[ r ], folder, places.cookedAreaName, profile ) );
            paths.push_back( path );
            referenced.insert( path );
        }
    }
    if ( own.empty() )
    {
        reason = "the asset was not cooked for the profile";
        return false;
    }

    // where the names the cooked files use for each other start
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString nameRoot;
    bool haveRoot = false;
    for ( size_t w=0; w<withReferences.size(); ++w )
    {
        const ASSETCONVERTER::CConversionReportFile& file = entry.m_files[ withReferences[ w ] ];
        const CORE::CString path = Normalize( ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( file.path, folder, places.cookedAreaName, profile ) );
        CORE::CDynamicBuffer content;
        if ( !IsInFolder( folder, path ) || !vfs.FileExists( path ) || vfs.GetFileSize( path ) > MaxScannedBytes || !vfs.LoadFile( content, path ) )
            continue;
        for ( size_t r=0; r<file.references.size(); ++r )
        {
            CORE::CString root;
            const CORE::CString reference = ASSETSTORE::CPackStorageLayout::RelocateRecordedPath( file.references[ r ], folder, places.cookedAreaName, profile );
            if ( FindNameRoot( content, reference, root ) && ( !haveRoot || root.Length() < nameRoot.Length() ) )
            {
                nameRoot = root;
                haveRoot = true;
            }
        }
    }
    if ( !haveRoot )
        nameRoot = folder;

    CORE::CString scene, rootMesh, anyMesh, material, picture;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        const size_t before = target.files.size();
        if ( !AddFile( target, folder, nameRoot, paths[ i ], reason ) )
            return false;
        if ( before == target.files.size() )
            continue;
        const CORE::CString& relative = target.files.back().relative;
        if ( HasExtension( relative, "scene" ) && scene.IsNULLOrEmpty() )
            scene = relative;
        else
        if ( HasExtension( relative, "mesh" ) )
        {
            if ( anyMesh.IsNULLOrEmpty() )
                anyMesh = relative;
            if ( rootMesh.IsNULLOrEmpty() && referenced.end() == referenced.find( paths[ i ] ) )
                rootMesh = relative;
        }
        else
        if ( HasExtension( relative, "material" ) && material.IsNULLOrEmpty() )
            material = relative;
        else
        if ( picture.IsNULLOrEmpty() && IsPictureName( relative ) && !HasExtension( relative, "material" ) && !HasExtension( relative, "skeleton" ) )
            picture = relative;
    }
    target.mainRelative = !scene.IsNULLOrEmpty() ? scene : ( !rootMesh.IsNULLOrEmpty() ? rootMesh : ( !anyMesh.IsNULLOrEmpty() ? anyMesh : ( !material.IsNULLOrEmpty() ? material : picture ) ) );
    target.profile = profile;
    if ( target.mainRelative.IsNULLOrEmpty() )
    {
        reason = "the cooked files of the asset hold nothing that can be shown";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTargetResolver::CollectStage( const SPlaces& places, const CORE::CString& stage, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    target.files.clear();
    target.mainRelative.Clear();
    target.profile.Clear();
    target.stage = stage;
    if ( StageCooked == stage )
        return CollectCooked( places, target, reason );
    if ( StageIntermediate == stage )
        return CollectIntermediate( places, target, reason );
    return CollectSource( places, target, reason );
}

/*-------------------------------------------------------------------------*/

CCaptureTargetResolver::EResult
CCaptureTargetResolver::Resolve( const SRequest& request, CCaptureTarget& target, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    SPlaces places;
    target.converterPackId = request.storeAssetId.IsNULLOrEmpty() ? request.packId : CORE::CString::Empty;
    target.storeAssetId = request.storeAssetId;
    if ( !request.storeAssetId.IsNULLOrEmpty() )
    {
        // a target of the store may name a converter pack as well: both must allow
        if ( !request.packId.IsNULLOrEmpty() )
            target.converterPackId = request.packId;
        ASSETSTORE::CAssetRecord asset;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == m_service.GetAsset( request.storeAssetId, asset ) && !asset.m_packId.IsNULLOrEmpty() )
        {
            target.storePackId = asset.m_packId;
            target.owners.insert( "store:" + asset.m_packId );
        }
    }
    if ( !target.converterPackId.IsNULLOrEmpty() )
        target.owners.insert( "pack:" + target.converterPackId );

    // the gate before anything is read: for the stage asked for, else for what every stage asks
    if ( !IsGateOpen( target, request.stage, reason ) )
        return WITHHELD;

    if ( !request.storeAssetId.IsNULLOrEmpty() )
    {
        if ( !PlaceStoreAsset( request, places, target, reason ) )
            return FAILED;
    }
    else
    if ( !PlaceConverterPack( request, places, reason ) )
        return FAILED;

    CORE::CString::StringVector stages;
    if ( !request.stage.IsNULLOrEmpty() )
        stages.push_back( request.stage );
    else
    {
        stages.push_back( StageCooked );
        stages.push_back( StageIntermediate );
        stages.push_back( StageSource );
    }
    CORE::CString firstProblem;
    for ( size_t s=0; s<stages.size(); ++s )
    {
        if ( !IsGateOpen( target, stages[ s ], reason ) )
            return WITHHELD;
        CORE::CString problem;
        if ( !CollectStage( places, stages[ s ], target, problem ) )
        {
            if ( firstProblem.IsNULLOrEmpty() )
                firstProblem = problem;
            continue;
        }
        // the files of a converter pack may be those of a pack of the primary store: that licence counts too
        if ( target.storePackId.IsNULLOrEmpty() && !target.files.empty() )
        {
            ASSETSTORE::CAssetPackRecord storePack;
            const ASSETSTORE::TAssetStoreStatus status = m_service.FindPackOfPath( target.files[ 0 ].vfsPath, storePack );
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status && !storePack.m_packId.IsNULLOrEmpty() )
            {
                target.storePackId = storePack.m_packId;
                target.owners.insert( "store:" + storePack.m_packId );
            }
        }
        if ( !MayBeShown( target, reason ) )
            return WITHHELD;
        return RESOLVED;
    }
    reason = firstProblem;
    return FAILED;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
