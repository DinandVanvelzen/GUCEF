/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#ifndef PROJECTGENNUGETPACKAGES_CNUGETPACKAGEPROVIDER_H
#define PROJECTGENNUGETPACKAGES_CNUGETPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>
#include <map>

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#include "ProjectGenNuGetPackages_macros.h"
#include "ProjectGenNuGetPackages_CJsonValue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace NUGETPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One version of a package as the registration resource of a NuGet v3 feed lists it */
struct PROJECTGENNUGETPACKAGES_EXPORT_CPP SRegistrationEntry
{
    SRegistrationEntry( void );

    std::string id;
    std::string version;
    std::string hash;                           /**< base64 hash of the .nupkg when the feed has it */
    std::string hashAlgorithm;                  /**< SHA512 for nuget.org */
    std::vector< std::string > dependencies;    /**< the ids of the packages it depends on, of all target frameworks */
    bool listed;
};
typedef std::vector< SRegistrationEntry > TRegistrationEntryVector;

/*-------------------------------------------------------------------------*/

/**
 *  Packages of a NuGet v3 feed, for example the NuGet registry of a Forgejo or Gitea server, as ci_nuget.sh publishes
 *  them, or any other server that implements the service index, the flat container (PackageBaseAddress) and the
 *  registration resources of the NuGet v3 protocol. Native packages are the ones that matter here: their files are
 *  mapped to a prefix dir with include, lib, plugins, share and debug dirs, which is what CMake looks in.
 *
 *  Attributes of a feed:
 *      Url           the URL of the service index, for example http://server/api/packages/<owner>/nuget/index.json
 *      SetUrl        URL of a package set manifest (ci_nuget.sh writes set-nuget.xml), with {set} in the place of the id of
 *                    the set. The newest set has the id latest-nuget. Without SetUrl the newest version of every
 *                    requirement and of what it depends on is taken from the registration resource
 *      Prerelease    true: versions with a pre-release label, such as the scratch versions of CI, are taken too
 *      RuntimeId     the runtime identifier whose files are used, for example linux-x64. The one of this platform by default
 *      TokenEnvVar   the environment variable which holds the access token of the feed
 *
 *  A package that a BinaryPackage definition names (see DescribePackage) is taken in exactly the version of the definition and
 *  unpacked below a dir of its own.
 *
 *  A <Require Module="gucefCORE" /> names the packages of a module: gucefcore and gucefcore.dev, the packages ci_nuget.sh
 *  makes, of which at least one must exist. A <Require Package="..." /> names a package by its id as the feed spells it.
 *
 *  The checksum a package gets in the lock is the hash of the registration resource when the feed has one (sha512), and
 *  otherwise the sha256 of the package file as it is when the lock is made. Fetching checks it either way.
 *
 *  A package is unpacked into nuget-packages/<id>/<version> in the dir the packages of the feed are unpacked into, and
 *  Describe() maps the files of all of them into the dir nuget next to it:
 *      include/, build/native/include/                  -> include
 *      lib/native/<rid>, build/native/lib[/<rid>]       -> lib
 *      runtimes/<rid>/native                            -> lib, and its plugins dir -> plugins
 *      share/, build/native/share/                      -> share
 *      debug/<rid>                                      -> debug
 *  Needs unzip, or on Windows the tar of the system, and curl for http feeds.
 */
class PROJECTGENNUGETPACKAGES_EXPORT_CPP CNuGetPackageProvider : public CIPackageProvider
{
    public:

    CNuGetPackageProvider( void );

    virtual ~CNuGetPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) GUCEF_VIRTUAL_OVERRIDE;

    /** A feed of this type serves the packages that BinaryPackage definitions name */
    virtual bool ServesPackageDefinitions( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Describes a package named by a definition for the modules that depend on it: the include dir (build/native/include or
     *  include) and, for win32 (x86) and win64 (x64), the import libraries of the first of build/native/<configuration>/lib/<arch>,
     *  build/native/lib/<arch>, build/native/lib/win-<arch>, lib/native/<arch>, lib/native/win-<arch> that has some. The option
     *  Configuration of the definition (release by default) names the <configuration> dir.
     */
    virtual bool DescribePackage( const CPackageFeed& feed                       ,
                                  const CPackageRecord& package                  ,
                                  const CPackageFeed::SRequirement& definition   ,
                                  const CORE::CString& packageDir                ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackageFeed& feed          ,
                        const CPackageRecord& package     ,
                        const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE;

    /** Handles "sha512:" checksums, and passes the rest on */
    virtual bool Verify( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Unpack( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath ,
                         const CORE::CString& destDir  ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Describe( const CPackageFeed& feed      ,
                           const CORE::CString& destDir  ,
                           CPackageContent& content      ) GUCEF_VIRTUAL_OVERRIDE;

    /** The URL of the first resource of the types, in the order of the types, in a service index. False when it has none */
    static bool FindResource( const CJsonValue& serviceIndex                ,
                              const std::vector< std::string >& types       ,
                              std::string& url                              );

    /**
     *  Collects the versions a registration index or page lists. Pages that do not carry their items are added to
     *  pageUrls, to be downloaded and collected in turn
     */
    static void CollectRegistrationEntries( const CJsonValue& node                  ,
                                            TRegistrationEntryVector& entries       ,
                                            std::vector< std::string >& pageUrls    );

    /** The highest listed version. A version with a pre-release label counts only when includePrerelease is set */
    static bool SelectNewest( const TRegistrationEntryVector& entries ,
                              bool includePrerelease                  ,
                              SRegistrationEntry& selected            );

    /** The location of a package file below the PackageBaseAddress of the feed: <id>/<version>/<id>.<version>.nupkg, in lower case */
    static CORE::CString GetPackageLocation( const std::string& id, const std::string& version );

    /** The dir below the dir of the feed in which Describe() puts the mapped files of all packages */
    static const CORE::CString& GetPrefixDirName( void );

    /** The dir below the dir of the feed which holds the unpacked packages, one dir per package and version */
    static const CORE::CString& GetPackagesDirName( void );

    private:

    bool ResolveFromSetManifest( const CPackageFeed& feed        ,
                                 const CORE::CString& snapshotId ,
                                 const CORE::CString& workDir    ,
                                 CPackageSnapshot& snapshot      );

    bool ResolveFromRegistrations( const CPackageFeed& feed     ,
                                   const CORE::CString& workDir ,
                                   CPackageSnapshot& snapshot   );

    bool FetchJson( const CPackageFeed& feed        ,
                    const CORE::CString& url        ,
                    const CORE::CString& filePath   ,
                    CJsonValue& json                );

    /** Finds the versions of one package. False when the feed has no such package */
    bool ReadRegistration( const CPackageFeed& feed             ,
                           const CORE::CString& registrationUrl ,
                           const CORE::CString& workDir         ,
                           TRegistrationEntryVector& entries    );

    bool GetPackageBaseAddress( const CPackageFeed& feed      ,
                                const CORE::CString& workFile ,
                                CORE::CString& baseAddress    );

    private:

    CORE::CString m_feedType;
    std::map< CORE::CString, CORE::CString > m_baseAddresses;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace NUGETPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENNUGETPACKAGES_CNUGETPACKAGEPROVIDER_H ? */
