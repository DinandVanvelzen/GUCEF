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

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  except for: Name, Type, TokenEnvVar and SourceRootVariable.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageFeed
{
    public:

    /** A package or module of the feed that is wanted. One of the two members is set */
    struct SRequirement
    {
        CORE::CString packageName;
        CORE::CString moduleName;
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
     *  Gets a file from a http, https or file URL, or from a local path. A token is sent as an authorization header,
     *  read from the environment variable named by the TokenEnvVar attribute of the feed.
     */
    static bool FetchUrl( const CPackageFeed& feed          ,
                          const CORE::CString& url          ,
                          const CORE::CString& destFilePath );

    /** Runs a program and waits for it. True when it exited with code 0 */
    static bool RunProgram( const CORE::CString& program               ,
                            const std::vector< CORE::CString >& args );

    /** The SHA-256 of a file in lower case hex, empty when the file cannot be read */
    static CORE::CString Sha256OfFile( const CORE::CString& filePath );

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
