/*
 *  ProjectGenCargoPackages: ProjectGen plugin which provides packages from Cargo registries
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

#ifndef PROJECTGENCARGOPACKAGES_CCARGOPACKAGEPROVIDER_H
#define PROJECTGENCARGOPACKAGES_CCARGOPACKAGEPROVIDER_H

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
namespace CARGOPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Packages of a Cargo registry that serves the sparse protocol, for example the Cargo registry of a Forgejo or Gitea
 *  server (<server>/api/packages/<owner>/cargo). A package is a crate: a gzip compressed tar archive with the sources
 *  of the crate in a folder <name>-<version>. The crates are unpacked below the packages dir of the repository, each in
 *  a folder of its own: nothing is installed on the system and no root is needed. Needs curl and tar.
 *
 *  Attributes of a feed:
 *      Url           the base URL of the registry, where config.json is. A "sparse+" prefix is removed. A local dir
 *                    or file:// URL works too, which is a registry that is served as static files
 *      SetUrl        URL of a package set manifest, with {set} in the place of the id of the set. The newest set has
 *                    the id latest-cargo. Without SetUrl the index of the registry is read for the crates that are
 *                    wanted, and for the crates they need
 *      Crates        crates to take besides the packages the feed lists as requirements, separated by ;
 *
 *  A requirement of a feed names a Package, the name of a crate, or a Module: that is looked up as the crate
 *  ci_cargo.sh makes of the module, which has the name of the module in lower case with - for _ and gucef- before it
 *  unless it starts with gucef or gup.
 *      TokenEnvVar   the environment variable which holds the access token of the registry, if it needs one
 *
 *  The index files are read by crate name: 1/<name>, 2/<name>, 3/<first letter>/<name> and
 *  <first two letters>/<next two letters>/<name>. Without a package set the newest version of a wanted crate that is
 *  not yanked is taken, and for each of its normal, non optional and not target specific dependencies the newest
 *  version that fits the version requirement of the dependency. The SHA-256 of the crate comes from the index (cksum).
 *
 *  What a crate offers to a C++ build is declared in its Cargo.toml:
 *
 *      [package.metadata.gucef]
 *      module           = "gucefCORE"              name of the CMake package and of the module, default the crate name
 *      include-dirs     = ["include"]              header dirs, relative to the crate
 *      lib-dirs         = ["lib"]                  dirs with the libraries to link
 *      lib-names        = ["gucefCORE"]            names of the libraries (without lib prefix or extension), default the
 *                                                  name of the lib target of the crate
 *      runtime-lib-dirs = ["lib"]                  dirs with shared libraries and plugins needed at run time
 *      cmake-prefix     = "."                      a dir with lib/cmake/<package>, if the crate has CMake config files
 *      module-info      = ["share/gucef/modules/gucefCORE/ModuleInfo.xml"]
 *      build-files-dir  = "share/gucef"            a dir with the build files needed to use the packages
 *      debug-symbol-dirs = ["lib/debug"]           dirs with separate debug symbols
 *
 *  A crate without that table that has a [lib] with crate-type cdylib or staticlib offers the libraries in
 *  target/release and an include dir with the headers of cbindgen, when the crate has them. A crate with include-dirs or
 *  lib-dirs but without CMake config files gets a CMake package, generated in the packages dir, which has an imported
 *  target of the name of the module.
 */
class CCargoPackageProvider : public CIPackageProvider
{
    public:

    CCargoPackageProvider( void );

    virtual ~CCargoPackageProvider() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetFeedType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackageFeed& feed          ,
                          const CORE::CString& snapshotId   ,
                          const CORE::CString& workDir      ,
                          CPackageSnapshot& snapshot        ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetPackageFileName( const CPackageRecord& package ) const GUCEF_VIRTUAL_OVERRIDE;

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

    CORE::CString m_feedType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CARGOPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENCARGOPACKAGES_CCARGOPACKAGEPROVIDER_H ? */
