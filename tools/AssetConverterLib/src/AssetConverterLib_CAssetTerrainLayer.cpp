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

#include "AssetConverterLib_CAssetTerrainLayer.h"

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

CAssetTerrainLayer::CAssetTerrainLayer( void )
    : name()
    , material( -1 )
    , materialName()
    , rotation( 0.0f )
    , weights()
    , height()
    , heightTransition( 0.1f )
    , blendMode( TERRAINBLEND_WEIGHT )
    , noWeightBlend( false )
    , physicalMaterial( -1 )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    repeatLength[ 0 ] = repeatLength[ 1 ] = 1.0f;
    offset[ 0 ] = offset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTerrainLayer::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "material", material );
    if ( !materialName.IsNULLOrEmpty() )
        node.SetAttribute( "materialName", materialName );
    node.SetAttribute( "repeatLengthX", repeatLength[ 0 ] );
    node.SetAttribute( "repeatLengthY", repeatLength[ 1 ] );
    node.SetAttribute( "offsetX", offset[ 0 ] );
    node.SetAttribute( "offsetY", offset[ 1 ] );
    node.SetAttribute( "rotation", rotation );
    node.SetAttribute( "heightTransition", heightTransition );
    node.SetAttribute( "blendMode", ToString( blendMode ) );
    node.SetAttribute( "noWeightBlend", noWeightBlend );
    if ( physicalMaterial >= 0 )
        node.SetAttribute( "physicalMaterial", physicalMaterial );
    CORE::CDataNode* weightsNode = node.AddChild( "weights", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == weightsNode || !weights.Serialize( *weightsNode ) )
        return false;
    if ( !height.m_sources.empty() )
    {
        CORE::CDataNode* heightNode = node.AddChild( "height", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == heightNode || !height.Serialize( *heightNode ) )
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
CAssetTerrainLayer::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetTerrainLayer layer;
    layer.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    layer.material = node.GetAttributeValueOrChildValueByName( "material" ).AsInt32( layer.material );
    layer.materialName = node.GetAttributeValueOrChildValueByName( "materialName" ).AsString();
    layer.repeatLength[ 0 ] = node.GetAttributeValueOrChildValueByName( "repeatLengthX" ).AsFloat32( layer.repeatLength[ 0 ] );
    layer.repeatLength[ 1 ] = node.GetAttributeValueOrChildValueByName( "repeatLengthY" ).AsFloat32( layer.repeatLength[ 1 ] );
    layer.offset[ 0 ] = node.GetAttributeValueOrChildValueByName( "offsetX" ).AsFloat32( layer.offset[ 0 ] );
    layer.offset[ 1 ] = node.GetAttributeValueOrChildValueByName( "offsetY" ).AsFloat32( layer.offset[ 1 ] );
    layer.rotation = node.GetAttributeValueOrChildValueByName( "rotation" ).AsFloat32( layer.rotation );
    layer.heightTransition = node.GetAttributeValueOrChildValueByName( "heightTransition" ).AsFloat32( layer.heightTransition );
    const CORE::CString blendText = node.GetAttributeValueOrChildValueByName( "blendMode" ).AsString();
    if ( !blendText.IsNULLOrEmpty() && !FromString( blendText, layer.blendMode ) )
        return false;
    layer.noWeightBlend = node.GetAttributeValueOrChildValueByName( "noWeightBlend" ).AsBool( layer.noWeightBlend );
    layer.physicalMaterial = node.GetAttributeValueOrChildValueByName( "physicalMaterial" ).AsInt32( layer.physicalMaterial );
    const CORE::CDataNode* weightsNode = node.FindChild( "weights" );
    if ( GUCEF_NULL != weightsNode && !layer.weights.Deserialize( *weightsNode ) )
        return false;
    const CORE::CDataNode* heightNode = node.FindChild( "height" );
    if ( GUCEF_NULL != heightNode && !layer.height.Deserialize( *heightNode ) )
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
