/*
 *  AssetWorkbenchLib: the materials and textures the views draw with themselves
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H
#define ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the views make for themselves that needs no engine: the picture of the UV checker texture and the names of the pictures
 *  a material script uses. The materials and textures the engine makes of them are those of the stage backend of the line
 *  (COgreWorkbenchMaterials for Ogre 1.x).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchMaterials
{
    public:

    /** The names of the pictures a material script names ("texture <name>", quoted or not, also inside other lines), added to 'names' */
    static void GetScriptTextureNames( const CORE::CString& scriptText, GUCEF::set< CORE::CString >& names );

    /**
     *  The picture of the UvChecker texture: a square checkerboard of 8 x 8 cells, 256 x 256 pixels, PSF_RGBA of UInt8, that
     *  runs from dark to light in u and from red to green in v. Needs no engine
     */
    static IMAGE::TPixelMapPtr MakeCheckerPicture( void );

    private:

    CWorkbenchMaterials( void );
    CWorkbenchMaterials( const CWorkbenchMaterials& src );
    CWorkbenchMaterials& operator=( const CWorkbenchMaterials& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHMATERIALS_H ? */
