/*
 *  AssetConverterLib: the authored input files of the intermediate of a pack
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

#ifndef ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#define ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H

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
 *  The authored input files of the intermediate of a pack: files people or tools write beside the intermediate of an
 *  asset that a conversion reads and never makes. Which files they are is given as placements, path templates relative
 *  to the folder of the asset in the intermediate: "{stem}" is the file name of the asset without its extension, "{name}"
 *  any one part of a file name, every other character is literal ("{stem}.rigedit.json", "{stem}.authored-clips/{name}.gucanim").
 *  A run that names no placements has the default ones (GetDefaultPlacements()), so the authored files beside an asset
 *  take effect on every conversion path.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAuthoredInputFiles
{
    public:

    static const CORE::CString StemToken;   /**< "{stem}" */
    static const CORE::CString NameToken;   /**< "{name}" */

    /**
     *  Every authored input the converter reads: the rig edit document and rig mapping, the authored clips and their
     *  settings, the material parameters, the replacement textures and mesh, and the conversion override
     */
    static void GetDefaultPlacements( CORE::CString::StringVector& placements );

    /** The VFS paths of the files that the placements name for the asset (its path in the pack) below the intermediate folder, sorted */
    static void ListOfAsset( const CORE::CString& intermediateDir                ,
                             const CORE::CString& assetPath                      ,
                             const CORE::CString::StringVector& placements       ,
                             CORE::CString::StringVector& vfsPaths               );

    /** Whether a path ('/' separated, of any depth) ends in a file that one of the placements names for some asset */
    static bool IsAuthoredInput( const CORE::CString& path, const CORE::CString::StringVector& placements );

    /** The files below the intermediate folder that one of the placements names, relative to the folder, sorted */
    static void ListAll( const CORE::CString& intermediateDir                    ,
                         const CORE::CString::StringVector& placements           ,
                         CORE::CString::StringVector& relativePaths              );

    private:

    CAuthoredInputFiles( void );
    ~CAuthoredInputFiles();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H ? */
