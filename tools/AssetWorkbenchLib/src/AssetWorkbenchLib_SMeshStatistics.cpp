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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "AssetWorkbenchLib_SMeshStatistics.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SMeshStatistics::SMeshStatistics( void )
    : subMeshCount( 0 )
    , vertexCount( 0 )
    , triangleCount( 0 )
    , boneCount( 0 )
    , animationCount( 0 )
    , lodLevelCount( 0 )
    , materialCount( 0 )
    , textureCount( 0 )
    , uvSetCount( 0 )
    , textureMemory( 0 )
    , hasNormals( false )
    , hasTangents( false )
    , hasVertexColours( false )
    , hasSkeleton( false )
    , boundingRadius( 0.0f )
    , materialNames()
    , textureNames()
    , subMeshVertexCounts()
    , subMeshTriangleCounts()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        boundsMin[ i ] = 0.0f;
        boundsMax[ i ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
