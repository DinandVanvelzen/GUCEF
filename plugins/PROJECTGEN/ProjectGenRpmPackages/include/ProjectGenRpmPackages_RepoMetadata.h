/*
 *  ProjectGenRpmPackages: ProjectGen plugin which provides packages from RPM package feeds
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

#ifndef PROJECTGENRPMPACKAGES_REPOMETADATA_H
#define PROJECTGENRPMPACKAGES_REPOMETADATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A metadata file a repomd.xml lists */
struct PROJECTGENRPMPACKAGES_EXPORT_CPP SRepoDataFile
{
    CORE::CString type;         /**< primary, filelists, ... */
    CORE::CString location;     /**< href, relative to the base of the repository */
    CORE::CString checksum;     /**< "<algorithm>:<hex digest>" of the (compressed) file, empty if the repomd has none */
};

/** The prefix of the name of a Provides entry that says which GUCEF module a package is part of: gucef-module(gucefCORE) */
extern PROJECTGENRPMPACKAGES_EXPORT_CPP const char* const GUCEF_MODULE_PROVIDES_PREFIX;

/**
 *  Reads the entry of the data file of the given type (primary) from a repomd.xml
 */
PROJECTGENRPMPACKAGES_EXPORT_CPP bool
ReadRepomd( const CORE::CString& repomdPath  ,
            const CORE::CString& dataType    ,
            SRepoDataFile& dataFile          );

typedef GUCEF::vector< CPackageRecord > TPackageRecordVector;

/**
 *  Reads the packages of a primary.xml (uncompressed) of the architecture asked for, or of an architecture that
 *  runs on every machine (noarch). Source packages are left out. A package version is [epoch:]version-release.
 *  The checksum of a package is "<algorithm>:<hex digest>" of the rpm file; its modules are the gucef-module(...)
 *  names it provides. When a name has several packages all of them are returned.
 */
PROJECTGENRPMPACKAGES_EXPORT_CPP bool
ReadPrimary( const CORE::CString& primaryPath             ,
             const CORE::CString& architecture            ,
             TPackageRecordVector& packages               );

/**
 *  Compares two RPM versions of the form [epoch:]version-release the way rpm does. Returns a negative number when
 *  a is older than b, 0 when equal and a positive number when a is newer
 */
PROJECTGENRPMPACKAGES_EXPORT_CPP int
CompareVersions( const CORE::CString& a, const CORE::CString& b );

/**
 *  Reduces the list to the newest version of every package name. The order of first appearance is kept
 */
PROJECTGENRPMPACKAGES_EXPORT_CPP TPackageRecordVector
SelectNewest( const TPackageRecordVector& packages );

/**
 *  Checks the payload of an rpm as a cpio archive (newc format, what rpm2cpio writes) before it is unpacked: only files,
 *  dirs and links; no absolute paths and no ".." that leads out (CIPackageProvider::ValidateArchiveEntries()); no
 *  member below a link; links relative and pointing into the tree. False with the problem otherwise
 */
PROJECTGENRPMPACKAGES_EXPORT_CPP bool
CheckCpioArchive( const CORE::CString& cpioPath, CORE::CString& problem );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RPMPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENRPMPACKAGES_REPOMETADATA_H ? */
