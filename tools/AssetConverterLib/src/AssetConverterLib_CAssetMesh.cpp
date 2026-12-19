/*
 *  AssetConverterLib: a mesh of the intermediate model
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

#include "AssetConverterLib_CAssetMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetMesh::CAssetMesh( void )
    : name()
    , subMeshes()
    , lightmapUvSet( -1 )
    , lightmapResolution( 0 )
    , lightmapUvGenerated( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetMesh::HasLightmapFacts( void ) const
{GUCEF_TRACE;

    return lightmapUvSet >= 0 || 0 != lightmapResolution || lightmapUvGenerated;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMesh::GetVertexCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<subMeshes.size(); ++i )
        count += subMeshes[ i ].GetVertexCount();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetMesh::GetTriangleCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<subMeshes.size(); ++i )
        count += subMeshes[ i ].GetTriangleCount();
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
