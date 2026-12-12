/*
 *  ProjectGenConanPackages: ProjectGen plugin which provides packages from Conan package feeds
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

#ifndef PROJECTGENCONANPACKAGES_CCONANPACKAGEPROVIDER_H
#define PROJECTGENCONANPACKAGES_CCONANPACKAGEPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef PROJECTGENCONANPACKAGES_MACROS_H
#include "ProjectGenConanPackages_macros.h"
#define PROJECTGENCONANPACKAGES_MACROS_H
#endif /* PROJECTGENCONANPACKAGES_MACROS_H ? */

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
namespace CONANPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Packages of a Conan 2 remote, for example the Conan registry of a Forgejo or Gitea server, as ci_conan.sh publishes
 *  them. A package set manifest (ci_package_set.py write-conan) names the exact binaries: the Conan reference with
 *  recipe revision, package id and package revision. They are downloaded with the conan command line client into a Conan
 *  home of the packages dir, so nothing of the Conan configuration of the user is touched, and unpacked together into one
 *  prefix below the dir of the feed: nothing is installed on the system and no root is needed. Needs conan 2.
 *
 *  Attributes of a feed:
 *      Url           the URL of the Conan remote
 *      SetUrl        URL of a package set manifest, with {set} in the place of the id of the set. The newest set has the id
 *                    latest-conan. Required: a Conan remote has no list of what belongs together
 *      Remote        the name the remote gets in the Conan home of the feed, gucef-feed by default
 *      User          the user name for the access token, when the remote needs one
 *      TokenEnvVar   the environment variable which holds the access token of the feed. It reaches conan through the
 *                    CONAN_LOGIN_USERNAME_<REMOTE> and CONAN_PASSWORD_<REMOTE> variables of the conan process only,
 *                    never on a command line or in the environment of this process
 *      Conan         the conan program, conan by default
 */
class PROJECTGENCONANPACKAGES_EXPORT_CPP CConanPackageProvider : public CIPackageProvider
{
    public:

    CConanPackageProvider( void );

    virtual ~CConanPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetPackageFileName( const CPackageRecord& package ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackageFeed& feed          ,
                        const CPackageRecord& package     ,
                        const CORE::CString& destFilePath ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Checks "conan-prev:<package revision>" checksums: the archive holds exactly the package revision the set names.
     *  The member names of the archive are checked before conan restores it, conan checks the files against the
     *  manifest of the package (conan cache check-integrity), and the manifest has to be that of the revision
     *  (GetManifestRevision()). A tampered archive fails.
     */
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

    /** The dir below the dir of the feed in which the packages are unpacked together */
    static const CORE::CString& GetPrefixDirName( void );

    /**
     *  The package revision a conanmanifest.txt belongs to, as Conan computes it: the md5 of its "<path>: <md5>" lines.
     *  False when the file cannot be read
     */
    static bool GetManifestRevision( const CORE::CString& manifestPath, CORE::CString& revision );

    private:

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CONANPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENCONANPACKAGES_CCONANPACKAGEPROVIDER_H ? */
