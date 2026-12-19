/*
 *  AssetConverterLib: a punctual light of the intermediate model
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

#include "AssetConverterLib_CAssetLight.h"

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

CAssetLight::CAssetLight( void )
    : name()
    , type( LIGHTTYPE_POINT )
    , intensity( 1.0f )
    , range( 0.0f )
    , innerConeAngle( 0.0f )
    , outerConeAngle( 0.785398163f )
    , sourceWidth( 0.0f )
    , sourceHeight( 0.0f )
    , sourceRadius( 0.0f )
    , lightProfile( -1 )
    , profileBrightness( 1.0f )
    , lightFunctionMaterial( -1 )
    , bakeMode( BAKEMODE_REALTIME )
    , shadowChannel( -1 )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLight::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    node.SetAttribute( "type", ToString( type ) );
    CORE::CDataNode::TVariantVector values;
    for ( UInt32 i=0; i<3; ++i )
        values.push_back( CORE::CVariant( colour[ i ] ) );
    node.SetValuesOfChildByName( "colour", values );
    node.SetAttribute( "intensity", intensity );
    node.SetAttribute( "range", range );
    if ( LIGHTTYPE_SPOT == type )
    {
        node.SetAttribute( "innerConeAngle", innerConeAngle );
        node.SetAttribute( "outerConeAngle", outerConeAngle );
    }
    if ( sourceWidth != 0.0f )
        node.SetAttribute( "sourceWidth", sourceWidth );
    if ( sourceHeight != 0.0f )
        node.SetAttribute( "sourceHeight", sourceHeight );
    if ( sourceRadius != 0.0f )
        node.SetAttribute( "sourceRadius", sourceRadius );
    if ( lightProfile >= 0 )
    {
        node.SetAttribute( "lightProfile", lightProfile );
        if ( 1.0f != profileBrightness )
            node.SetAttribute( "profileBrightness", profileBrightness );
    }
    if ( lightFunctionMaterial >= 0 )
        node.SetAttribute( "lightFunctionMaterial", lightFunctionMaterial );
    if ( BAKEMODE_REALTIME != bakeMode )
        node.SetAttribute( "bakeMode", BAKEMODE_MIXED == bakeMode ? "mixed" : "baked" );
    if ( shadowChannel >= 0 )
        node.SetAttribute( "shadowChannel", shadowChannel );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLight::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    if ( !FromString( node.GetAttributeValueOrChildValueByName( "type" ).AsString(), type ) )
        return false;
    CORE::CDataNode::TVariantVector values;
    if ( node.GetValuesOfChildByName( "colour", values ) )
        for ( size_t i=0; i<3 && i<values.size(); ++i )
            colour[ i ] = values[ i ].AsFloat32( colour[ i ] );
    intensity = node.GetAttributeValueOrChildValueByName( "intensity" ).AsFloat32( intensity );
    range = node.GetAttributeValueOrChildValueByName( "range" ).AsFloat32( range );
    innerConeAngle = node.GetAttributeValueOrChildValueByName( "innerConeAngle" ).AsFloat32( innerConeAngle );
    outerConeAngle = node.GetAttributeValueOrChildValueByName( "outerConeAngle" ).AsFloat32( outerConeAngle );
    sourceWidth = node.GetAttributeValueOrChildValueByName( "sourceWidth" ).AsFloat32( 0.0f );
    sourceHeight = node.GetAttributeValueOrChildValueByName( "sourceHeight" ).AsFloat32( 0.0f );
    sourceRadius = node.GetAttributeValueOrChildValueByName( "sourceRadius" ).AsFloat32( 0.0f );
    lightProfile = node.GetAttributeValueOrChildValueByName( "lightProfile" ).AsInt32( -1 );
    profileBrightness = node.GetAttributeValueOrChildValueByName( "profileBrightness" ).AsFloat32( 1.0f );
    lightFunctionMaterial = node.GetAttributeValueOrChildValueByName( "lightFunctionMaterial" ).AsInt32( -1 );
    const CORE::CString bakeName = node.GetAttributeValueOrChildValueByName( "bakeMode" ).AsString();
    bakeMode = bakeName == "mixed" ? BAKEMODE_MIXED : ( bakeName == "baked" ? BAKEMODE_BAKED : BAKEMODE_REALTIME );
    shadowChannel = node.GetAttributeValueOrChildValueByName( "shadowChannel" ).AsInt32( -1 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetLight::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    range *= scale;
    sourceWidth *= scale;
    sourceHeight *= scale;
    sourceRadius *= scale;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
