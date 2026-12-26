/*
 *  AssetConverterLib: the weight of a grass type at every vertex of a terrain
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

#include "AssetConverterLib_CAssetTerrainGrassMap.h"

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

CAssetTerrainGrassMap::CAssetTerrainGrassMap( void )
    : grassType()
    , grassTypeVfsPath()
    , input()
    , layer( -1 )
    , density()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainGrassMap::IsValid( void ) const
{GUCEF_TRACE;

    return layer >= 0 || !density.m_sources.empty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainGrassMap::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "grassType", grassType );
    if ( !grassTypeVfsPath.IsNULLOrEmpty() )
        node.SetAttribute( "grassTypeVfsPath", grassTypeVfsPath );
    node.SetAttribute( "input", input );
    node.SetAttribute( "layer", layer );
    if ( !density.m_sources.empty() )
    {
        CORE::CDataNode* densityNode = node.AddChild( "density", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == densityNode || !density.Serialize( *densityNode ) )
            return false;
    }
    CORE::CDataNode* extrasNode = node.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainGrassMap::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetTerrainGrassMap map;
    map.grassType = node.GetAttributeValueOrChildValueByName( "grassType" ).AsString();
    map.grassTypeVfsPath = node.GetAttributeValueOrChildValueByName( "grassTypeVfsPath" ).AsString();
    map.input = node.GetAttributeValueOrChildValueByName( "input" ).AsString();
    map.layer = node.GetAttributeValueOrChildValueByName( "layer" ).AsInt32( map.layer );
    const CORE::CDataNode* densityNode = node.FindChild( "density" );
    if ( GUCEF_NULL != densityNode && !map.density.Deserialize( *densityNode ) )
        return false;
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        map.extras = *extrasNode;
        map.extras.SetName( "extras" );
    }
    *this = map;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
