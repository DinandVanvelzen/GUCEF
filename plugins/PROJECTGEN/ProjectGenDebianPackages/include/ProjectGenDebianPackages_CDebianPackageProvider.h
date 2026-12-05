/*
 *  ProjectGenDebianPackages: ProjectGen plugin which provides packages from Debian package feeds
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

#ifndef PROJECTGENDEBIANPACKAGES_CDEBIANPACKAGEPROVIDER_H
#define PROJECTGENDEBIANPACKAGES_CDEBIANPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
namespace DEBIANPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Packages of a Debian package feed, for example the Debian registry of a Forgejo or Gitea server. The packages are
 *  unpacked below the packages dir of the repository: nothing is installed on the system and no root is needed.
 *  Needs curl and dpkg-deb.
 *
 *  Attributes of a feed:
 *      Url           the base URL of the feed, package locations are relative to it. A local dir works too
 *      SetUrl        URL of a package set manifest, with {set} in the place of the id of the set. The newest set has
 *                    the id latest-<Distribution>. Without SetUrl the apt index of the feed is read instead
 *      Distribution  the distribution of the feed, for example bookworm
 *      Component     the component of the apt index, main by default
 *      Architecture  amd64 by default
 *      TokenEnvVar   the environment variable which holds the access token of the feed, if it needs one
 */
class CDebianPackageProvider : public CIPackageProvider
{
    public:

    CDebianPackageProvider( void );

    virtual ~CDebianPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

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

    bool ResolveFromAptIndex( const CPackageFeed& feed     ,
                              const CORE::CString& workDir ,
                              CPackageSnapshot& snapshot   );

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEBIANPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENDEBIANPACKAGES_CDEBIANPACKAGEPROVIDER_H ? */
