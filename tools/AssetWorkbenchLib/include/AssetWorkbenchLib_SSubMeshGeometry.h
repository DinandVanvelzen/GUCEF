/*
 *  AssetWorkbenchLib: the geometry of a sub mesh as plain arrays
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

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The geometry of a sub mesh as plain arrays, in the space of the mesh */
class ASSETWORKBENCHLIB_PUBLIC_CPP SSubMeshGeometry
{
    public:

    GUCEF::vector< Float32 > positions;     /**< three per vertex */
    GUCEF::vector< Float32 > normals;       /**< three per vertex, empty when the sub mesh has none */
    GUCEF::vector< Float32 > tangents;      /**< three per vertex, empty when the sub mesh has none */
    GUCEF::vector< Float32 > texCoords;     /**< two per vertex of the first set, empty when there is none */
    GUCEF::vector< UInt32 > indices;        /**< three per triangle, strips and fans written out as lists */
    UInt32 vertexCount;
    UInt32 triangleCount;
    SSubMeshGeometry( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */
