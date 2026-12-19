/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#include "AssetConverterLib_CAssetTerrainDetailLayer.h"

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

CAssetTerrainDetailLayer::CAssetTerrainDetailLayer( void )
    : name()
    , grassType( -1 )
    , grassTypeName()
    , density()
    , resolution( 0 )
    , mode( DENSITYMODE_INSTANCECOUNT )
    , densityScale( 1.0f )
    , cullEnd( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetTerrainDetailLayer::ConvertSpace( Float32 scale )
{GUCEF_TRACE;

    cullEnd *= scale;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetTerrainDetailLayer::ToString( TDensityMode mode )
{GUCEF_TRACE;

    return DENSITYMODE_COVERAGE == mode ? "coverage" : "instanceCount";
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainDetailLayer::FromString( const CORE::CString& name, TDensityMode& mode )
{GUCEF_TRACE;

    if ( name.Equals( "instanceCount", false ) )
    {
        mode = DENSITYMODE_INSTANCECOUNT;
        return true;
    }
    if ( name.Equals( "coverage", false ) )
    {
        mode = DENSITYMODE_COVERAGE;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainDetailLayer::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "grassType", grassType );
    if ( !grassTypeName.IsNULLOrEmpty() )
        node.SetAttribute( "grassTypeName", grassTypeName );
    node.SetAttribute( "resolution", resolution );
    node.SetAttribute( "mode", ToString( mode ) );
    node.SetAttribute( "densityScale", densityScale );
    node.SetAttribute( "cullEnd", cullEnd );
    CORE::CDataNode* densityNode = node.AddChild( "density", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == densityNode || !density.Serialize( *densityNode ) )
        return false;
    CORE::CDataNode* extrasNode = node.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainDetailLayer::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetTerrainDetailLayer layer;
    layer.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    layer.grassType = node.GetAttributeValueOrChildValueByName( "grassType" ).AsInt32( layer.grassType );
    layer.grassTypeName = node.GetAttributeValueOrChildValueByName( "grassTypeName" ).AsString();
    layer.resolution = node.GetAttributeValueOrChildValueByName( "resolution" ).AsUInt32( layer.resolution );
    const CORE::CString modeText = node.GetAttributeValueOrChildValueByName( "mode" ).AsString();
    if ( !modeText.IsNULLOrEmpty() && !FromString( modeText, layer.mode ) )
        return false;
    layer.densityScale = node.GetAttributeValueOrChildValueByName( "densityScale" ).AsFloat32( layer.densityScale );
    layer.cullEnd = node.GetAttributeValueOrChildValueByName( "cullEnd" ).AsFloat32( layer.cullEnd );
    const CORE::CDataNode* densityNode = node.FindChild( "density" );
    if ( GUCEF_NULL != densityNode && !layer.density.Deserialize( *densityNode ) )
        return false;
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        layer.extras = *extrasNode;
        layer.extras.SetName( "extras" );
    }
    *this = layer;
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
