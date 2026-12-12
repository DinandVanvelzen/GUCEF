/*
 *  ProjectGenMavenPackages: ProjectGen plugin which provides packages from Maven repositories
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

#ifndef PROJECTGENMAVENPACKAGES_CMAVENPACKAGEPROVIDER_H
#define PROJECTGENMAVENPACKAGES_CMAVENPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef PROJECTGENMAVENPACKAGES_MACROS_H
#include "ProjectGenMavenPackages_macros.h"
#define PROJECTGENMAVENPACKAGES_MACROS_H
#endif /* PROJECTGENMAVENPACKAGES_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace MAVENPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Packages of a Maven repository: Google Maven, Maven Central, or any server that lays out artifacts as
 *  <group path>/<artifact>/<version>/<artifact>-<version>.<packaging>. Only packages that a BinaryPackage definition
 *  names are served (see CPackageReference): the ExternalPackageName of the definition is "<group>:<artifact>", its
 *  Version is exact. This is how the native part of Android libraries, such as androidx.games:games-activity, gets into
 *  a build: their .aar files carry a prefab package with headers and libraries per ABI.
 *
 *  Attributes of a feed:
 *      Url           the base URL of the repository, for example https://dl.google.com/android/maven2
 *      Abis          the ABIs whose libraries are kept, separated by ',' or ';'. arm64-v8a and x86_64 by default
 *      TokenEnvVar   the environment variable which holds the access token of the feed
 *
 *  Attributes of the Package element of a definition besides Feed, ExternalPackageName and Version:
 *      Packaging     aar (default), jar or zip: the extension of the artifact
 *      Prefab        the prefab modules of the package to use, separated by ';'. All of them by default
 *
 *  The checksum of a package in the lock is the SHA-256 which the repository publishes next to the artifact
 *  (<artifact>.<packaging>.sha256). A repository that does not publish one gets the SHA-256 of the file as it is when the
 *  lock is made, and a warning. Fetching checks the checksum either way.
 *
 *  An archive is unpacked below its prefab dir into the dir of the package. DescribePackage() writes the ModuleInfo.xml
 *  of the package: the include dir of every module of the prefab package, the library dir of its libraries with the
 *  token #$#TARGETABI#$# for the ABI of the build, the libraries to link, and the Maven coordinate for the build of
 *  the Java side of the library.
 *  Needs unzip, or on Windows the tar of the system, and curl for http feeds.
 */
class PROJECTGENMAVENPACKAGES_EXPORT_CPP CMavenPackageProvider : public CIPackageProvider
{
    public:

    CMavenPackageProvider( void );

    virtual ~CMavenPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ServesPackageDefinitions( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackageFeed& feed          ,
                        const CPackageRecord& package     ,
                        const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE;

    /** Unpacks the prefab dir of the archive into destDir and drops the libraries of the ABIs the feed does not name */
    virtual bool Unpack( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath ,
                         const CORE::CString& destDir  ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool DescribePackage( const CPackageFeed& feed                       ,
                                  const CPackageRecord& package                  ,
                                  const CPackageFeed::SRequirement& definition   ,
                                  const CORE::CString& packageDir                ) GUCEF_VIRTUAL_OVERRIDE;

    /** Nothing is shared between the packages of the feed: each one has a dir of its own */
    virtual bool Describe( const CPackageFeed& feed      ,
                           const CORE::CString& destDir  ,
                           CPackageContent& content      ) GUCEF_VIRTUAL_OVERRIDE;

    /** Splits "<group>:<artifact>". False when it is not that, or a part cannot be a part of a path */
    static bool SplitPackageName( const CORE::CString& packageName ,
                                  CORE::CString& group             ,
                                  CORE::CString& artifact          );

    /** True for a group, artifact or version: letters, digits, '.', '-', '_' and '+', not starting with '.' */
    static bool IsPlainPart( const CORE::CString& part );

    /** The location of the artifact below the base URL of the repository: <group path>/<artifact>/<version>/<artifact>-<version>.<packaging> */
    static CORE::CString GetArtifactLocation( const CORE::CString& group     ,
                                              const CORE::CString& artifact  ,
                                              const CORE::CString& version   ,
                                              const CORE::CString& packaging );

    /** The checksum a .sha256 file of a repository holds: the first word of it, when it is 64 hex digits, in lower case. Empty otherwise */
    static CORE::CString ParseChecksumFile( const CORE::CString& text );

    /** The ABIs of the feed, in the order it names them */
    static std::vector< CORE::CString > GetAbis( const CPackageFeed& feed );

    private:

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAVENPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENMAVENPACKAGES_CMAVENPACKAGEPROVIDER_H ? */
