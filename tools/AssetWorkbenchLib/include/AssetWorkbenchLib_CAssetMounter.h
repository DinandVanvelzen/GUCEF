/*
 *  AssetWorkbenchLib: mounting of folders and archives in the VFS and the resource groups of the engine over them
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

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CIWorkbenchStageBackend;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the workbench browses: the folders and archives the user gives with --mount <mountPoint>=<source>, mounted read only in
 *  the VFS. The source is a folder, an archive file (zip, unitypackage and the formats of libarchive: by the extension) or the
 *  VFS path of an archive file inside a mount that was made before, which is how a package inside a zip is reached.
 *
 *  The stage backend reads the assets through the same mounts: every mount gets a resource group of the engine with the mount itself as a
 *  location (names relative to the mount, "Assets/Models/House.fbx") and every folder below it that holds assets as a location
 *  of its own (names as a model refers to a texture next to it, "House.png"). The groups are made when an asset of the mount
 *  is first opened (EnsureResourceGroup()), never initialised: the scripts of a group are not read until a view asks for one.
 *
 *  An archive file inside a mount is not listed with the mount. A path that passes through one ("town/Houses.zip/Models/
 *  House.fbx") gets a resource group of the content of that archive file, made the same way, with names relative to it.
 *
 *  VFS paths in this class have '/' separators, no '/' first and none at the end: "town/Assets/Models/House.fbx".
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAssetMounter
{
    public:

    class ASSETWORKBENCHLIB_PUBLIC_CPP SMount
    {
        public:

        CORE::CString mountPoint;       /**< the first part of the VFS paths below it */
        CORE::CString source;           /**< the folder, the archive file or the VFS path of the archive file */
        CORE::CString archiveType;      /**< the archive type of the VFS ("FileSystem", "zip", "unitypackage", ...) */
        CORE::CString archiveName;      /**< the name the VFS knows the mount by */
        CORE::CString groupName;        /**< the resource group of the engine of this mount */
        bool groupReady;
        bool adopted;                   /**< the folder is mounted by someone else; it is not unmounted with the others */
        bool remote;                    /**< the folder is a location (or a pack of it) of a remote store service: its resource group is not made from a listing of everything below it */
        bool storeLocation;             /**< the folder is a storage location of a store as a whole: entering it is no request for the presentation of a pack */
        CORE::CString::StringVector archiveFolders;     /**< the archive files below the mount whose content has a resource group of its own */
        SMount( void );
    };
    typedef GUCEF::vector< SMount > TMountVector;

    static const CORE::CString LocalStoreRoot;          /**< "local-assetstore/local": the VFS root of the 'Local VFS' of the workbench */
    static const CORE::CString LocalDiskMountRoot;      /**< "local-assetstore/local/disk": where folders and archives of the disk are mounted, by their path */
    static const CORE::CString RemoteStoreRoot;         /**< "remote-assetstore": where the shares of a remote store are mounted, the 'Remote VFS' of the workbench */

    /** A mounter that makes its resource groups through the resource locations of the default stage backend, looked up at every use */
    CAssetMounter( void );

    /** A mounter that makes its resource groups through the resource locations of a stage backend; they must outlive the mounter */
    explicit CAssetMounter( CIStageResourceLocations& locations );

    ~CAssetMounter();

    /** The resource locations the mounter makes its resource groups through */
    CIStageResourceLocations& GetResourceLocations( void ) const;

    /** Uses these resource locations from here on, before any resource group is made; they must outlive the mounter */
    void SetResourceLocations( CIStageResourceLocations& locations );

    /** Splits "mountPoint=source"; false for a text without both parts */
    static bool ParseSpec( const CORE::CString& text, CORE::CString& mountPoint, CORE::CString& source );

    /** The path as this class has them: no leading or trailing '/', '/' separators */
    static CORE::CString NormalizePath( const CORE::CString& vfsPath );

    /** The archive type of the VFS for a file by its extension, empty for a file that is no archive the VFS can read */
    static CORE::CString GetArchiveType( const CORE::CString& path );

    /** Mounts a folder, an archive or an archive of a mount; false with a logged reason when that is not possible */
    bool Mount( const CORE::CString& mountPoint, const CORE::CString& source );

    /** The spelling of the mounter for a path of the disk: '/' separators, no '/' at the end, variables of the path resolved */
    static CORE::CString NormalizeDiskPath( const CORE::CString& diskPath );

    /**
     *  A mount point for a folder or archive of the disk, below LocalDiskMountRoot and made of the path of the disk itself: the drive
     *  letter (without ':') or the root of the path first, then every folder and the name. The name of an archive keeps its extension,
     *  so the file becomes the directory that holds its content (C:/x/foo.zip is mounted at "local-assetstore/local/disk/C/x/foo.zip",
     *  and the VFS has the directory "foo.zip/" next to the file). The same path of the disk always gives the same mount point; it
     *  gets a "_2" and so on only when something else is mounted or present there already
     */
    CORE::CString MakeMountPointName( const CORE::CString& diskPath ) const;

    /** The index of the mount that was made of this folder or archive of the disk; -1 when there is none */
    Int32 FindMountBySource( const CORE::CString& diskPath ) const;

    /**
     *  The index of the mount of a folder that holds the path of the disk (the path itself or something below it), with the path
     *  below the mount ("" for the mount itself); -1 when there is none. Archives are not looked in, only folders
     */
    Int32 FindMountOfDiskPath( const CORE::CString& diskPath, CORE::CString& relativePath ) const;

    /**
     *  Mounts a folder or archive of the disk at a mount point of MakeMountPointName(), or finds the mount that holds it already
     *  (the same source); 'mountPoint' tells which. False with a logged reason when it cannot be mounted
     */
    bool MountUnique( const CORE::CString& diskPath, CORE::CString& mountPoint );

    /**
     *  Takes a folder of the VFS that something else mounted (a storage location of a store) in as a mount of the workbench, under the
     *  VFS path it already has: its files can be opened like those of the other mounts. It is not unmounted by UnmountAll(); false
     *  when the path is a mount point already or no folder
     */
    bool Adopt( const CORE::CString& vfsFolder );

    /** Adopt() for a storage location of a store as a whole (SMount::storeLocation); a folder that was adopted already is marked as one */
    bool AdoptStoreLocation( const CORE::CString& vfsFolder );

    /**
     *  As Adopt() for a folder of a remote store service (ASSETSTORE::CRemoteAssetShares): the resource group of the mount has the mount as a
     *  place and nothing else, a listing of everything below a location of thousands of packs is never made. The packs that are opened bring their
     *  own folders (AdoptRemotePack())
     */
    bool AdoptRemote( const CORE::CString& vfsFolder );

    /**
     *  A pack of a remote store that is opened gets a mount of its own, so a resource group of its own, below the mount of its location: the group
     *  has the folder of the pack and the folders (inside it) that the files of the pack are in, as the catalogue gives them, so a texture is found by
     *  the name a model gives it. The number of folders that were added; 0 when the folder is no mount of this class, or the engine cannot make the group
     */
    UInt32 AdoptRemotePack( const CORE::CString& packFolder, const CORE::CString::StringVector& folders );

    /** Adds a folder of a mount as a place that resources of its group are found in (for example the folder of cooked files, whose materials name their pictures from there); false when the path is in no mount */
    bool AddResourceLocation( const CORE::CString& vfsFolder );

    /** A folder of the VFS as a place of a given resource group (a cooked mesh names its skeleton and pictures from an ancestor folder that another mount holds) */
    bool AddResourceLocation( const CORE::CString& vfsFolder, const CORE::CString& groupName );

    /**
     *  Adds the VFS folder 'root' to the resource group of the mount of its folder 'scope', with only the files below 'scope' listed
     *  (CIStageResourceLocations::AddScopedLocation()): they are found by their paths relative to 'root'. An empty scope adds all of 'root'.
     *  This is how the cooked files of a pack of a store are found: by their paths below the cooked area, listing only the pack.
     */
    bool AddScopedResourceLocation( const CORE::CString& root, const CORE::CString& scope );
    /** Takes an adopted mount out of the list of the workbench again and drops its resource group; the folder stays mounted in the VFS. False for a mount that is not adopted */
    bool Forget( const CORE::CString& mountPoint );
    /** Mounts what a list of "mountPoint=source" texts names; the number that was mounted */
    UInt32 MountAll( const CORE::CString::StringVector& specs );

    /** Takes every mount out of the VFS again, the one made last first, and drops the resource groups of the engine */
    void UnmountAll( void );

    UInt32 GetMountCount( void ) const;
    const SMount& GetMount( UInt32 index ) const;

    /** The mount a VFS path is in and the path below the mount ("" for the mount itself); false for a path outside of all mounts */
    bool FindMount( const CORE::CString& vfsPath, SMount& mount, CORE::CString& relativePath ) const;

    /**
     *  Makes the resource group of the mount in the engine when that was not done yet (the locations of the mount and of its folders
     *  with assets); false when the engine cannot do it
     */
    bool EnsureResourceGroup( const CORE::CString& mountPoint );

    /**
     *  Makes a resource group that this mounter made (of a mount or of an archive file in it) known to the resource locations of another
     *  stage backend, with the same locations, when that backend does not have the group yet; false when the group is not one of this
     *  mounter or the backend cannot do it. The group goes from that backend when it goes from the backend of the mounter: the backend is
     *  looked up by its cook target in the registry of the backends then
     */
    bool EnsureGroupIn( CIWorkbenchStageBackend& backend, const CORE::CString& groupName );

    /**
     *  Makes the places the engine holds for the folders at and below a VFS path, and for the folders that hold it, list their files again at their next
     *  query: the places live as long as the engine does, and what a conversion wrote or a transfer brought to a folder that was listed before is not in their
     *  listing. Returns how many archives were told. A resource group indexes the files of its locations when it is made, see InvalidateResourceGroup()
     */
    UInt32 InvalidateArchiveListings( const CORE::CString& vfsPath );

    /** Drops the resource group of the mount of a path, so that the next use makes it again with the folders as they are then (files were added to the mount, a conversion wrote them); false for a path in no mount */
    bool InvalidateResourceGroup( const CORE::CString& vfsPath );
    /**
     *  The name of the resource group a path is found in and its name there, empty when there is none; makes the group when needed.
     *  That is the group of the mount of the path; for a path that passes through an archive file below the mount it is the
     *  group of the content of the innermost one, which opens it
     */
    CORE::CString GetResourceGroup( const CORE::CString& vfsPath, CORE::CString& relativePath );

    private:

    CAssetMounter( const CAssetMounter& src );
    CAssetMounter& operator=( const CAssetMounter& src );

    void DropResourceGroup( SMount& mount );

    /** Takes a resource group out of the backend of the mounter and out of the others it was made known to */
    void RemoveGroupEverywhere( const CORE::CString& groupName );

    /** The resource locations of a backend that groups were made known to; NULL when it is gone, or is the one of the mounter */
    CIStageResourceLocations* FindOtherLocations( const CORE::CString& cookTarget ) const;

    static CORE::CString MakeGroupName( const CORE::CString& folder );

    /** Adds the folder as a place of the group (names relative to it) and, with 'withFolders', every folder below it that holds assets; 'folderCount' is the number of those. False when a place cannot be added */
    bool AddAssetLocations( CIStageResourceLocations& locations, const CORE::CString& groupName, const CORE::CString& folder, bool withFolders, UInt32& folderCount );

    /** The innermost archive file of the VFS that the path below the mount passes through; false when it passes through none */
    static bool FindArchiveFolder( const SMount& mount, const CORE::CString& relativePath, CORE::CString& archiveFolder, CORE::CString& inside );

    /** The resource group of the content of an archive file below a mount; empty when it cannot be made (also while the archive file is being opened) */
    CORE::CString EnsureArchiveGroup( const CORE::CString& mountPoint, const CORE::CString& archiveFolder );

    private:

    TMountVector m_mounts;
    CIStageResourceLocations* m_locations;
    CORE::CString::StringSet m_otherTargets;        /**< the cook targets of the backends that EnsureGroupIn() made groups in */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */
