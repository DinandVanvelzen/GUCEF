/*
 *  assetpluginASSIMP: CAssimpFormats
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file extensions the importer "assimp" claims: the model formats that the module assimp has an importer for and that no
 *  importer of the asset converter reads itself. FBX, OBJ, glTF and GLB, Blender and BVH are left out for that reason.
 *  The formats that are not models or that share their extension with other files (xml, raw, prj, scn, mot, bsp, pk3, 3d,
 *  uc, assbin) are left out as well.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpFormats
{
    public:

    /** The extensions, lower case without the dot, ending with a NULL pointer */
    static const char* const* GetExtensions( void );

    /** Whether the extension (lower case, without the dot) is one of those that GetExtensions() lists */
    static bool IsClaimed( const CORE::CString& extension );

    private:

    CAssimpFormats( void );
    ~CAssimpFormats();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPFORMATS_H ? */
