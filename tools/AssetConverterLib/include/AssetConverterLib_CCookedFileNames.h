/*
 *  AssetConverterLib: the names of cooked files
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

#ifndef ASSETCONVERTERLIB_CCOOKEDFILENAMES_H
#define ASSETCONVERTERLIB_CCOOKEDFILENAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The rules for the names of the files a cooker writes: characters that scripts, XML or file systems do not take become '_',
 *  and a cooked file has two names, its path below the output folder and its resource name, which is that path below the
 *  resource path (the folder of the cooked files of the pack below the root that the runtime loads from).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CCookedFileNames
{
    public:

    /** A name made safe for scripts, XML and file systems; 'fallback' when nothing is left */
    static CORE::CString Sanitize( const CORE::CString& name, const CORE::CString& fallback );

    /** Sanitizes every part of a path ('/' separated) */
    static CORE::CString SanitizePath( const CORE::CString& path );

    /** The path below the output folder of a resource name, which starts with the resource path ("site/Pack/a/b.mesh" with "site/Pack" gives "a/b.mesh"); a name that does not start with it is that path itself */
    static CORE::CString ToOutputPath( const CORE::CString& name, const CORE::CString& resourcePath );

    /** The resource name of a path below the output folder: the resource path and the path */
    static CORE::CString ToResourceName( const CORE::CString& outputPath, const CORE::CString& resourcePath );

    private:

    CCookedFileNames( void );
    ~CCookedFileNames();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCOOKEDFILENAMES_H ? */
