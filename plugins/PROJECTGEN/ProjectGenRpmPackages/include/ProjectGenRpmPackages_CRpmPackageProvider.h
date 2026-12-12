/*
 *  ProjectGenRpmPackages: ProjectGen plugin which provides packages from Rpm package feeds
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

#ifndef PROJECTGENRPMPACKAGES_CRPMPACKAGEPROVIDER_H
#define PROJECTGENRPMPACKAGES_CRPMPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef PROJECTGENRPMPACKAGES_MACROS_H
#include "ProjectGenRpmPackages_macros.h"
#define PROJECTGENRPMPACKAGES_MACROS_H
#endif /* PROJECTGENRPMPACKAGES_MACROS_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace RPMPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Packages of an RPM package feed (a repository with repodata/repomd.xml), for example the RPM registry of a Forgejo or
 *  Gitea server. The packages are unpacked below the packages dir of the repository: nothing is installed on the system
 *  and no root is needed. Needs curl, rpm2cpio and cpio, and gzip, xz, zstd or bzip2 for the compression of the metadata
 *  the repository uses. Resolving from the repository metadata and unpacking are for Linux hosts. The payload of a
 *  package is checked before it is unpacked: only files, dirs and links that stay in the dir.
 *
 *  Attributes of a feed:
 *      Url           the base URL of the repository, the dir that has repodata/. Package locations are relative to
 *                    it. A local dir works too
 *      SetUrl        URL of a package set manifest, with {set} in the place of the id of the set. The newest set has
 *                    the id latest-<Distribution>. Without SetUrl the repository metadata is read instead
 *      Distribution  names the set series, rpm by default
 *      Architecture  x86_64 by default. Packages of the architecture noarch are always taken
 *      TokenEnvVar   the environment variable which holds the access token of the feed, if it needs one
 *      AllowUnverifiedMetadata  "true" takes a primary metadata file that repomd.xml gives no sha256 checksum for. By
 *                    default it is refused: the checksums of the packages come from it
 *
 *  A package version is [epoch:]version-release. The modules of a package are the names it provides as
 *  gucef-module(<module>).
 */
class PROJECTGENRPMPACKAGES_EXPORT_CPP CRpmPackageProvider : public CIPackageProvider
{
    public:

    CRpmPackageProvider( void );

    virtual ~CRpmPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackageFeed& feed          ,
                        const CPackageRecord& package     ,
                        const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Unpack( const CPackageFeed& feed      ,
                         const CPackageRecord& package ,
                         const CORE::CString& filePath ,
                         const CORE::CString& destDir  ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Describe( const CPackageFeed& feed      ,
                           const CORE::CString& destDir  ,
                           CPackageContent& content      ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool ResolveFromSetManifest( const CPackageFeed& feed        ,
                                 const CORE::CString& snapshotId ,
                                 const CORE::CString& workDir    ,
                                 CPackageSnapshot& snapshot      );

    bool ResolveFromRepoMetadata( const CPackageFeed& feed     ,
                                  const CORE::CString& workDir ,
                                  CPackageSnapshot& snapshot   );

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RPMPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENRPMPACKAGES_CRPMPACKAGEPROVIDER_H ? */
