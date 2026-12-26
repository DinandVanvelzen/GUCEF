/*
 *  AssetWorkbenchLib: what a mesh holds, as the inspector lists it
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

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H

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

/** What a mesh holds, as the inspector lists it */
class ASSETWORKBENCHLIB_PUBLIC_CPP SMeshStatistics
{
    public:

    UInt32 subMeshCount;
    UInt32 vertexCount;
    UInt32 triangleCount;
    UInt32 boneCount;
    UInt32 animationCount;
    UInt32 lodLevelCount;
    UInt32 materialCount;
    UInt32 textureCount;
    UInt32 uvSetCount;              /**< the most texture coordinate sets of a sub mesh */
    UInt64 textureMemory;           /**< bytes of the textures the materials use, as the render system holds them */
    bool hasNormals;                /**< every sub mesh has them */
    bool hasTangents;
    bool hasVertexColours;
    bool hasSkeleton;
    Float32 boundsMin[ 3 ];
    Float32 boundsMax[ 3 ];
    Float32 boundingRadius;
    CORE::CString::StringVector materialNames;
    CORE::CString::StringVector textureNames;
    GUCEF::vector< UInt32 > subMeshVertexCounts;     /**< the vertices every sub mesh draws from (a shared vertex set counts for each of them) */
    GUCEF::vector< UInt32 > subMeshTriangleCounts;
    SMeshStatistics( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */
