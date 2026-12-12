/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CZIPARCHIVE_H
#define GUCEF_PROJECTGEN_CZIPARCHIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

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

/** An entry of the central directory of a zip file, which is what a .nupkg and an .aar are */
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
 *  Zip files as package providers get them: the safety checks of an archive and unpacking it with the tools of the
 *  system. Nothing is unpacked before the central directory is known to stay inside the dir it is unpacked into.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CZipArchive
{
    public:

    /** Reads the central directory of a zip file. False when the file is not a zip file or the directory is damaged */
    static bool ReadEntries( const CORE::CString& filePath, TZipEntryVector& entries );

    /**
     *  Checks that unpacking the entries stays inside the dir they are unpacked into: no absolute or drive paths, no
     *  parent dir parts, no control characters, no entry below a symbolic link entry, and symbolic links only for shared
     *  library names. The problem is described when false
     */
    static bool ValidateEntries( const TZipEntryVector& entries, CORE::CString& problem );

    /** Checks that every symbolic link below a dir points at a file of the same dir by plain name */
    static bool ValidateLinks( const CORE::CString& dir, CORE::CString& problem );

    /**
     *  Unpacks a zip file into the dir, which is made when it does not exist: reads and validates the entries, unpacks
     *  with unzip (bsdtar when that fails, the tar of the system on Windows) and validates the links that came out. When
     *  onlyBelow is not empty only the entries below that dir of the archive are unpacked, for example "prefab".
     *  The dir is removed again when this fails.
     */
    static bool Extract( const CORE::CString& filePath   ,
                         const CORE::CString& destDir    ,
                         const CORE::CString& onlyBelow  );

    /** Same as above, all entries */
    static bool Extract( const CORE::CString& filePath   ,
                         const CORE::CString& destDir    );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CZIPARCHIVE_H ? */
