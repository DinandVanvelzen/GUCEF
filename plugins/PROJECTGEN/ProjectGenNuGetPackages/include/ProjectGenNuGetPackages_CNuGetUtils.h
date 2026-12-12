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

#ifndef PROJECTGENNUGETPACKAGES_CNUGETUTILS_H
#define PROJECTGENNUGETPACKAGES_CNUGETUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#include "ProjectGenNuGetPackages_macros.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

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

/**
 *  An entry of the central directory of a zip file, which is what a .nupkg is
 */
struct SZipEntry
{
    std::string name;
    bool isDirectory;
    bool isSymbolicLink;
    CORE::UInt64 uncompressedSize;
};
typedef std::vector< SZipEntry > TZipEntryVector;

/*-------------------------------------------------------------------------*/

/**
 *  NuGet versions, the safety checks of a package archive and what is needed to verify one
 */
class PROJECTGENNUGETPACKAGES_EXPORT_CPP CNuGetUtils
{
    public:

    /** The version as NuGet names it in URLs: lower case, without build metadata, numeric parts without leading zeros and
     *  a fourth part of zero dropped. 1.0.0.0, 01.0.0 and 1.0.0+abc all give 1.0.0 */
    static std::string NormalizeVersion( const std::string& version );

    /** Orders versions as SemVer 2 does: numeric parts, then a version with a pre-release label sorts before the same
     *  version without, labels are compared per dot separated identifier, build metadata is ignored. -1, 0 or 1 */
    static int CompareVersions( const std::string& a, const std::string& b );

    static bool IsPrerelease( const std::string& version );

    /** True for names that can be a single dir name below the packages dir: letters, digits, '.', '-', '_' and '+', not starting with '.' */
    static bool IsPlainName( const CORE::CString& name );

    /** Reads the central directory of a zip file. False when the file is not a zip file or the directory is damaged */
    static bool ReadZipEntries( const CORE::CString& filePath, TZipEntryVector& entries );

    /**
     *  Checks that unpacking the entries stays inside the dir they are unpacked into: no absolute or drive paths, no
     *  parent dir parts, no control characters, no entry below a symbolic link entry, and symbolic links only for shared
     *  library names. The problem is described when false
     */
    static bool ValidateZipEntries( const TZipEntryVector& entries, CORE::CString& problem );

    /** Checks that every symbolic link below a dir points at a file of the same dir by plain name */
    static bool ValidateLinks( const CORE::CString& dir, CORE::CString& problem );

    /** The hex form, lower case, of a base64 string. Empty when it is not base64 */
    static CORE::CString Base64ToHex( const std::string& base64 );

    /** The SHA-512 of a file in lower case hex, empty when the file cannot be read */
    static CORE::CString Sha512OfFile( const CORE::CString& filePath );

    /** The NuGet runtime identifier of the platform this runs on: linux-x64, win-x64, osx-arm64, ... */
    static CORE::CString GetDefaultRuntimeId( void );

    /** True for names of a runtime identifier folder such as win-x64, linux-arm64 or osx-x64 */
    static bool LooksLikeRuntimeId( const CORE::CString& name );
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

#endif /* PROJECTGENNUGETPACKAGES_CNUGETUTILS_H ? */
