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

#include "AssetConverterLib_CAssetFoliageType.h"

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

namespace {

const char* const g_scalingNames[] = { "uniform", "free", "lockXY", "lockXZ", "lockYZ" };

}

/*-------------------------------------------------------------------------*/

CAssetFoliageType::CAssetFoliageType( void )
    : name()
    , mesh()
    , overrideMaterials()
    , density( 0.0f )
    , radius( 0.0f )
    , scaling( SCALING_UNIFORM )
    , alignToNormal( false )
    , alignMaxAngle( 0.0f )
    , randomYaw( false )
    , randomPitchAngle( 0.0f )
    , groundSlopeMin( 0.0f )
    , groundSlopeMax( 90.0f )
    , heightMin( 0.0f )
    , heightMax( 0.0f )
    , zOffsetMin( 0.0f )
    , zOffsetMax( 0.0f )
    , cullStart( 0.0f )
    , cullEnd( 0.0f )
    , windDisableDistance( 0.0f )
    , castShadows( true )
    , collisionProfile()
    , includeLayers()
    , excludeLayers()
    , minimumLayerWeight( 0.0f )
    , minimumExclusionLayerWeight( 0.0f )
    , useGrid( false )
    , placementJitter( 0.0f )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        scaleMin[ i ] = scaleMax[ i ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CAssetFoliageType::ConvertSpace( Float32 scale )
{GUCEF_TRACE;

    radius *= scale;
    heightMin *= scale;
    heightMax *= scale;
    zOffsetMin *= scale;
    zOffsetMax *= scale;
    cullStart *= scale;
    cullEnd *= scale;
    windDisableDistance *= scale;
    if ( scale != 0.0f )
        density /= ( scale * scale );
}

/*-------------------------------------------------------------------------*/

bool
CAssetFoliageType::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "mesh", mesh );
    if ( !overrideMaterials.empty() )
        node.SetValuesOfChildByName( "overrideMaterials", overrideMaterials );
    node.SetAttribute( "density", density );
    node.SetAttribute( "radius", radius );
    node.SetAttribute( "scaling", g_scalingNames[ scaling ] );
    node.SetAttribute( "scaleMinX", scaleMin[ 0 ] );
    node.SetAttribute( "scaleMinY", scaleMin[ 1 ] );
    node.SetAttribute( "scaleMinZ", scaleMin[ 2 ] );
    node.SetAttribute( "scaleMaxX", scaleMax[ 0 ] );
    node.SetAttribute( "scaleMaxY", scaleMax[ 1 ] );
    node.SetAttribute( "scaleMaxZ", scaleMax[ 2 ] );
    node.SetAttribute( "alignToNormal", alignToNormal );
    node.SetAttribute( "alignMaxAngle", alignMaxAngle );
    node.SetAttribute( "randomYaw", randomYaw );
    node.SetAttribute( "randomPitchAngle", randomPitchAngle );
    node.SetAttribute( "groundSlopeMin", groundSlopeMin );
    node.SetAttribute( "groundSlopeMax", groundSlopeMax );
    node.SetAttribute( "heightMin", heightMin );
    node.SetAttribute( "heightMax", heightMax );
    node.SetAttribute( "zOffsetMin", zOffsetMin );
    node.SetAttribute( "zOffsetMax", zOffsetMax );
    node.SetAttribute( "cullStart", cullStart );
    node.SetAttribute( "cullEnd", cullEnd );
    node.SetAttribute( "windDisableDistance", windDisableDistance );
    node.SetAttribute( "castShadows", castShadows );
    node.SetAttribute( "collisionProfile", collisionProfile );
    if ( !includeLayers.empty() )
        node.SetValuesOfChildByName( "includeLayers", includeLayers );
    if ( !excludeLayers.empty() )
        node.SetValuesOfChildByName( "excludeLayers", excludeLayers );
    node.SetAttribute( "minimumLayerWeight", minimumLayerWeight );
    node.SetAttribute( "minimumExclusionLayerWeight", minimumExclusionLayerWeight );
    node.SetAttribute( "useGrid", useGrid );
    node.SetAttribute( "placementJitter", placementJitter );
    CORE::CDataNode* extrasNode = node.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetFoliageType::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetFoliageType type;
    type.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    type.mesh = node.GetAttributeValueOrChildValueByName( "mesh" ).AsString();
    node.GetValuesOfChildByName( "overrideMaterials", type.overrideMaterials );
    type.density = node.GetAttributeValueOrChildValueByName( "density" ).AsFloat32( type.density );
    type.radius = node.GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( type.radius );

    const CORE::CString scalingText = node.GetAttributeValueOrChildValueByName( "scaling" ).AsString();
    if ( !scalingText.IsNULLOrEmpty() )
    {
        bool found = false;
        for ( UInt32 i=0; i<sizeof( g_scalingNames ) / sizeof( g_scalingNames[ 0 ] ); ++i )
            if ( scalingText == g_scalingNames[ i ] )
            {
                type.scaling = (TScaling) i;
                found = true;
                break;
            }
        if ( !found )
            return false;
    }

    static const char* const axes[ 3 ] = { "X", "Y", "Z" };
    for ( UInt32 i=0; i<3; ++i )
    {
        type.scaleMin[ i ] = node.GetAttributeValueOrChildValueByName( CORE::CString( "scaleMin" ) + axes[ i ] ).AsFloat32( type.scaleMin[ i ] );
        type.scaleMax[ i ] = node.GetAttributeValueOrChildValueByName( CORE::CString( "scaleMax" ) + axes[ i ] ).AsFloat32( type.scaleMax[ i ] );
    }
    type.alignToNormal = node.GetAttributeValueOrChildValueByName( "alignToNormal" ).AsBool( type.alignToNormal );
    type.alignMaxAngle = node.GetAttributeValueOrChildValueByName( "alignMaxAngle" ).AsFloat32( type.alignMaxAngle );
    type.randomYaw = node.GetAttributeValueOrChildValueByName( "randomYaw" ).AsBool( type.randomYaw );
    type.randomPitchAngle = node.GetAttributeValueOrChildValueByName( "randomPitchAngle" ).AsFloat32( type.randomPitchAngle );
    type.groundSlopeMin = node.GetAttributeValueOrChildValueByName( "groundSlopeMin" ).AsFloat32( type.groundSlopeMin );
    type.groundSlopeMax = node.GetAttributeValueOrChildValueByName( "groundSlopeMax" ).AsFloat32( type.groundSlopeMax );
    type.heightMin = node.GetAttributeValueOrChildValueByName( "heightMin" ).AsFloat32( type.heightMin );
    type.heightMax = node.GetAttributeValueOrChildValueByName( "heightMax" ).AsFloat32( type.heightMax );
    type.zOffsetMin = node.GetAttributeValueOrChildValueByName( "zOffsetMin" ).AsFloat32( type.zOffsetMin );
    type.zOffsetMax = node.GetAttributeValueOrChildValueByName( "zOffsetMax" ).AsFloat32( type.zOffsetMax );
    type.cullStart = node.GetAttributeValueOrChildValueByName( "cullStart" ).AsFloat32( type.cullStart );
    type.cullEnd = node.GetAttributeValueOrChildValueByName( "cullEnd" ).AsFloat32( type.cullEnd );
    type.windDisableDistance = node.GetAttributeValueOrChildValueByName( "windDisableDistance" ).AsFloat32( type.windDisableDistance );
    type.castShadows = node.GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( type.castShadows );
    type.collisionProfile = node.GetAttributeValueOrChildValueByName( "collisionProfile" ).AsString();
    node.GetValuesOfChildByName( "includeLayers", type.includeLayers );
    node.GetValuesOfChildByName( "excludeLayers", type.excludeLayers );
    type.minimumLayerWeight = node.GetAttributeValueOrChildValueByName( "minimumLayerWeight" ).AsFloat32( type.minimumLayerWeight );
    type.minimumExclusionLayerWeight = node.GetAttributeValueOrChildValueByName( "minimumExclusionLayerWeight" ).AsFloat32( type.minimumExclusionLayerWeight );
    type.useGrid = node.GetAttributeValueOrChildValueByName( "useGrid" ).AsBool( type.useGrid );
    type.placementJitter = node.GetAttributeValueOrChildValueByName( "placementJitter" ).AsFloat32( type.placementJitter );
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        type.extras = *extrasNode;
        type.extras.SetName( "extras" );
    }
    *this = type;
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
