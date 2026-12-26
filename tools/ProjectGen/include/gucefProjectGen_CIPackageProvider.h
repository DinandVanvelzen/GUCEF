/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>
#include <string>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A package feed as configured in PackageFeeds.xml. What the attributes mean is up to the provider of the feed type,
 *  except for: Name, Type, TokenEnvVar, TokenOrigins, AllowLocalLocations and SourceRootVariable (see
 *  CIPackageProvider::FetchUrl()).
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageFeed
{
    public:

    /**
     *  A package or module of the feed that is wanted. One of packageName and moduleName is set.
     *  A package named by a BinaryPackage definition (the Package element of a module in the packages dir, see
     *  CPackageReference) has the name of the package in the context of the feed in packageName, the exact version in
     *  version, the alias of the definition in definitionModule and the other attributes of the element in options.
     */
    struct SRequirement
    {
        CORE::CString packageName;
        CORE::CString moduleName;
        CORE::CString version;                  /**< exact version wanted, empty for any */
        CORE::CString definitionModule;         /**< alias of the BinaryPackage definition that names the package, empty for a <Require> */
        CORE::CStringMap options;               /**< provider options of the definition */
        CORE::CStringSet platforms;             /**< the platforms the package is for, as the definition names them (aliases resolved), empty for all */
    };
    typedef std::vector< SRequirement > TRequirementVector;

    CORE::CString name;                     /**< name of the feed, also the name of its dir under dependencies/external */
    CORE::CString type;                     /**< which package provider serves the feed: debian, ... */
    CORE::CStringMap attributes;            /**< all attributes of the feed element */
    TRequirementVector requirements;        /**< what to take from the feed, everything in it if empty */

    /** An attribute of the feed with variables such as $ENVVAR:NAME$ resolved, empty when the feed does not have it */
    CORE::CString GetAttribute( const CORE::CString& attributeName ) const;
};

/*-------------------------------------------------------------------------*/

/**
 *  One package of a feed, as a provider resolves it and as the lock file records it
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageRecord
{
    public:

    CPackageRecord( void );

    CORE::CString name;
    CORE::CString version;
    CORE::CString location;                 /**< where the provider gets it, relative to the feed */
    CORE::CString checksum;                 /**< "<algorithm>:<hex digest>" of the package file */
    CORE::CStringSet modules;               /**< the modules the package is part of */
    CORE::CStringSet dependencies;          /**< names of packages, or of what they provide, it needs. Not kept in the lock */
    CORE::CStringSet provides;              /**< further names the package satisfies. Not kept in the lock */
    bool isBuildTool;                       /**< part of the tools the build needs, ProjectGenerator among them */
    CORE::CString description;              /**< for a package that a BinaryPackage definition names: the ModuleInfo.xml the provider wrote for it, as one line, so that
                                                 the build files of a platform the package is not fetched for are the same as where it is */
};

/*-------------------------------------------------------------------------*/

/**
 *  A consistent set of packages of a feed
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageSnapshot
{
    public:

    typedef std::vector< CPackageRecord > TPackageRecordVector;

    CORE::CString id;                       /**< identifies the snapshot in the feed, empty for feeds without snapshots */
    CORE::CString sourceRevision;           /**< the revision of the sources the packages were built from, if known */
    TPackageRecordVector packages;
};

/*-------------------------------------------------------------------------*/

/**
 *  What the unpacked packages of a feed offer to a build
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageContent
{
    public:

    CORE::CStringSet cmakePrefixDirs;       /**< dirs CMake finds the packages in, see CMAKE_PREFIX_PATH */
    CORE::CStringSet runtimeLibraryDirs;    /**< dirs holding the shared libraries and plugins */
    CORE::CStringSet debugSymbolDirs;       /**< dirs with separate debug symbols, laid out as /usr/lib/debug */
    CORE::CStringSet moduleDefinitionFiles; /**< ModuleInfo.xml files which describe the modules to ProjectGen */
    CORE::CString buildFilesDir;            /**< a dir with the build files needed to use the packages, if any */
};

/*-------------------------------------------------------------------------*/

/**
 *  A package provider handles one type of package feed. Providers are plugins which register with
 *  CPackageProviderManager. CPackageManager drives them: Resolve() when the lock is updated, then per locked package
 *  Fetch(), Verify() and Unpack(), and Describe() once all packages of a feed are unpacked.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CIPackageProvider
{
    public:

    CIPackageProvider( void );

    virtual ~CIPackageProvider();

    /** The value of the Type attribute of the feeds this provider serves, in lower case */
    virtual const CORE::CString& GetFeedType( void ) const = 0;

    /**
     *  Lists the packages of a snapshot of the feed
     *
     *  @param snapshotId  the snapshot wanted, empty for the newest one
     *  @param workDir     an existing dir for temporary files
     */
    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) = 0;

    /**
     *  Whether the provider serves BinaryPackage definitions: packages named by a definition (see
     *  CPackageFeed::SRequirement) are unpacked by Unpack() into a dir of their own, instead of the dir shared by the
     *  packages of the feed, and described by DescribePackage(). A provider that does not says so here and its feeds
     *  take no definitions.
     */
    virtual bool ServesPackageDefinitions( void ) const;

    /**
     *  Writes the file ModuleInfo.xml into the dir of an unpacked package that a definition names. It has what the package
     *  adds to the module of the definition: include dirs and library dirs relative to the dir of the package, the libraries
     *  to link and what else the package carries for the dependents. The library dirs may use the token #$#TARGETABI#$#
     *  for the ABI of the build.
     */
    virtual bool DescribePackage( const CPackageFeed& feed                       ,
                                  const CPackageRecord& package                  ,
                                  const CPackageFeed::SRequirement& definition   ,
                                  const CORE::CString& packageDir                );

    /** The name of the file a package is downloaded as */
    virtual CORE::CString GetPackageFileName( const CPackageRecord& package ) const;

    /** Downloads the file of a package */
    virtual bool Fetch( const CPackageFeed& feed          ,
                        const CPackageRecord& package     ,
                        const CORE::CString& destFilePath ) = 0;

    /** Checks the downloaded file against the checksum of the package. The default handles "sha256:" checksums */
    virtual bool Verify( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath );

    /** Unpacks a package file into the dir of the feed, which all packages of the feed share */
    virtual bool Unpack( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath ,
                         const CORE::CString& destDir  ) = 0;

    /** Says what the unpacked packages of the feed offer */
    virtual bool Describe( const CPackageFeed& feed      ,
                           const CORE::CString& destDir  ,
                           CPackageContent& content      ) = 0;

    /**
     *  Gets a file from a http, https or file URL, or from a local path.
     *  A feed whose Url or SetUrl is on a server (IsRemoteFeed()) only gets http and https URLs: the locations its
     *  metadata names can be any text, a path or a file URL there would read a file of this computer. Local locations in
     *  the dir of a local Url or SetUrl of the feed (the part of a template before its first '{') are configuration,
     *  they are got. The feed attribute AllowLocalLocations="true" allows all local locations.
     *  A token is sent as an authorization header, read from the environment variable named by the TokenEnvVar attribute
     *  of the feed, and only to the URLs of the servers of the feed (IsTokenOrigin()), not to every server its metadata
     *  names.
     */
    static bool FetchUrl( const CPackageFeed& feed          ,
                          const CORE::CString& url          ,
                          const CORE::CString& destFilePath );

    /**
     *  Reads a package set manifest (ci_package_set.py) from a http, https or file URL: the snapshot a feed offers,
     *  with for each package its name, version, location, checksum, modules, dependencies and whether it is a build tool.
     *  For providers whose feed has package sets.
     */
    static bool ReadPackageSet( const CPackageFeed& feed        ,
                                const CORE::CString& url        ,
                                const CORE::CString& workDir    ,
                                CPackageSnapshot& snapshot      );

    /** Runs a program and waits for it. True when it exited with code 0 */
    static bool RunProgram( const CORE::CString& program               ,
                            const CORE::CString::StringVector& args    );

    /**
     *  Runs a program with environment variables set for it only, on top of the environment of this process, and waits
     *  for it. True when it exited with code 0. The variables are not set in this process: other threads and the other
     *  programs it starts do not see them.
     */
    static bool RunProgram( const CORE::CString& program               ,
                            const CORE::CString::StringVector& args    ,
                            const CORE::CStringMap& envOverrides       );

    /**
     *  Runs a program, with environment variables for it only, and gives what it wrote to its standard output. True when
     *  it exited with code 0
     */
    static bool RunProgramForOutput( const CORE::CString& program               ,
                                     const CORE::CString::StringVector& args    ,
                                     const CORE::CStringMap& envOverrides       ,
                                     CORE::CString& output                      );

    /**
     *  Checks the member names of an archive (as "tar -t" lists them, a dir ending with '/') before anything is unpacked:
     *  no absolute paths, drive letters or backslashes, no ".." parts, and no member below a member that is not a dir
     *  (which would be written through a link). False with the problem otherwise
     */
    static bool ValidateArchiveMemberNames( const CORE::CString::StringVector& names, CORE::CString& problem );

    /**
     *  "scheme://host:port" of a http or https URL, scheme and host in lower case and the port filled in when the URL has
     *  none. A "sparse+" prefix is left out. Empty for other URLs and for an authority that is not plain.
     */
    static CORE::CString GetUrlOrigin( const CORE::CString& url );

    /**
     *  Whether the token of the feed may be sent with a request for the URL: the URL is on the server (same scheme, host
     *  and port) of the Url or the SetUrl attribute of the feed, or of one of the URLs in its TokenOrigins attribute
     *  (separated by ';')
     */
    static bool IsTokenOrigin( const CPackageFeed& feed, const CORE::CString& url );

    /** Whether the Url or the SetUrl of the feed is a URL with a scheme other than file */
    static bool IsRemoteFeed( const CPackageFeed& feed );

    /**
     *  True when the location is a URL (scheme://), an absolute path ("/dir", "C:\dir", "C:/dir") or a UNC path, which a
     *  feed location is not joined to the base of the feed
     */
    static bool IsAbsoluteLocation( const CORE::CString& location );

    /** The SHA-256 of a file in lower case hex, empty when the file cannot be read */
    static CORE::CString Sha256OfFile( const CORE::CString& filePath );

    /**
     *  Returns the registered CompressionCodec with the given name (e.g. "gzip", "deflate", "zlib", "zstd", "lz4")
     *  from CCodecRegistry. Plugins providing compression codecs are loaded through application configuration and
     *  CPluginControl. Returns a null pointer when no provider for that codec is registered.
     */
    static CORE::CCodecRegistry::TICodecPtr GetCompressionCodec( const CORE::CString& codecName );

    /**
     *  Compresses sourcePath into destPath using the named GUCEF CompressionCodec plugin.
     *  Logs a critical error and returns false if the codec is unavailable or encoding fails.
     */
    static bool CompressFileWithCodec( const CORE::CString& codecName  ,
                                       const CORE::CString& sourcePath ,
                                       const CORE::CString& destPath   );

    /**
     *  Decompresses sourcePath into destPath using the named GUCEF CompressionCodec plugin.
     *  Logs a critical error and returns false if the codec is unavailable or decoding fails.
     */
    static bool DecompressFileWithCodec( const CORE::CString& codecName  ,
                                         const CORE::CString& sourcePath ,
                                         const CORE::CString& destPath   );

    /** Policy controlling which symbolic link entries ValidateArchiveEntries() permits */
    enum ESymlinkPolicy
    {
        SYMLINK_POLICY_FORBID = 0,         /**< reject every symbolic link entry */
        SYMLINK_POLICY_SHARED_LIB_ONLY,    /**< allow symbolic links for shared library names targeting a plain filename in the same directory */
        SYMLINK_POLICY_RELATIVE_IN_TREE    /**< allow relative symbolic links resolving inside the extracted directory tree */
    };

    /**
     *  Lists the raw entries (including pre-normalization paths, entry kinds and symlink targets) of an archive
     *  through the registered GUCEF VFS archive plugin for archiveType (e.g. "zip", "tar", "tgz", "cpio").
     */
    static bool ListArchiveEntries( const CORE::CString& archivePath                 ,
                                    const CORE::CString& archiveType                 ,
                                    VFS::CArchive::TArchiveEntryInfoVector& outEntries );

    /**
     *  Validates raw archive entries independent of container format: only regular files, directories and
     *  permitted symbolic links; no control characters, absolute or drive paths, or parent traversal segments;
     *  no entry beneath a symbolic link entry. Describes the failure in problem when false.
     */
    static bool ValidateArchiveEntries( const VFS::CArchive::TArchiveEntryInfoVector& entries ,
                                        ESymlinkPolicy symlinkPolicy                          ,
                                        CORE::CString& problem                                );

    /**
     *  Lists, validates and extracts an archive into destDir through the registered GUCEF VFS archive plugin.
     *  Validates all entries before creating or writing any output file. When onlyBelow is non-empty only entries
     *  under that directory prefix are extracted and at least one match is required. Optional stripComponents removes
     *  leading path segments. Adds to what destDir holds, an entry replaces a file of the same path. An archive that
     *  fails validation leaves destDir untouched, a failure while unpacking removes it. Both return false.
     */
    static bool ExtractArchive( const CORE::CString& archivePath                     ,
                                const CORE::CString& archiveType                     ,
                                const CORE::CString& destDir                         ,
                                const CORE::CString& onlyBelow = CORE::CString::Empty,
                                CORE::UInt32 stripComponents = 0                     ,
                                ESymlinkPolicy symlinkPolicy = SYMLINK_POLICY_FORBID );

    /**
     *  Creates an archive at destArchivePath from sourceDir/entryRootName (with archive entries rooted at
     *  entryRootName) through the registered GUCEF VFS archive writer plugin for archiveType (e.g. "tgz", "zip").
     *  Deletes destArchivePath and returns false on failure.
     */
    static bool CreateArchiveFromDir( const CORE::CString& sourceDir       ,
                                      const CORE::CString& entryRootName   ,
                                      const CORE::CString& destArchivePath ,
                                      const CORE::CString& archiveType     );

    private:

    CIPackageProvider( const CIPackageProvider& src );
    CIPackageProvider& operator=( const CIPackageProvider& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */
