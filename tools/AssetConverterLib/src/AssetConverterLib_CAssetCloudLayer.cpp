/*
 *  AssetConverterLib: a cloud layer of the sky of a scene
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#include "AssetConverterLib_CAssetCloudLayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const KindNames[] = { "none", "volumetric", "layer2d" };

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCloudLayer::CAssetCloudLayer( void )
    : kind( CLOUDS_NONE )
    , bottomAltitude( 5000.0f )
    , thickness( 10000.0f )
    , coverage( 0.5f )
    , density( 1.0f )
    , shapeScale( 1.0f )
    , erosion( 0.3f )
    , windSpeed( 0.0f )
    , opacity( 1.0f )
    , castsShadows( true )
    , sourceMaterial()
{GUCEF_TRACE;

    windDirection[ 0 ] = 1.0f;
    windDirection[ 1 ] = 0.0f;
    albedo[ 0 ] = albedo[ 1 ] = albedo[ 2 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloudLayer::IsDefault( void ) const
{GUCEF_TRACE;

    CORE::CDataNode node( "clouds", GUCEF_DATATYPE_OBJECT );
    Serialize( node );
    return CAssetValueCodec::IsEmptyNode( node );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloudLayer::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetCloudLayer d;
    typedef CAssetValueCodec C;

    if ( kind != d.kind )
        node.SetAttribute( "kind", KindNames[ kind ] );
    C::WriteFloat( node, "bottomAltitude", bottomAltitude, d.bottomAltitude );
    C::WriteFloat( node, "thickness", thickness, d.thickness );
    C::WriteFloat( node, "coverage", coverage, d.coverage );
    C::WriteFloat( node, "density", density, d.density );
    C::WriteFloat( node, "shapeScale", shapeScale, d.shapeScale );
    C::WriteFloat( node, "erosion", erosion, d.erosion );
    C::WriteFloats( node, "windDirection", windDirection, d.windDirection, 2 );
    C::WriteFloat( node, "windSpeed", windSpeed, d.windSpeed );
    C::WriteFloats( node, "albedo", albedo, d.albedo, 3 );
    C::WriteFloat( node, "opacity", opacity, d.opacity );
    C::WriteBool( node, "castsShadows", castsShadows, d.castsShadows );
    C::WriteString( node, "sourceMaterial", sourceMaterial, d.sourceMaterial );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloudLayer::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetCloudLayer d;
    typedef CAssetValueCodec C;
    *this = d;

    const CORE::CString kindName = C::ReadString( node, "kind", "" );
    for ( UInt32 i=0; i<3; ++i )
        if ( kindName == KindNames[ i ] )
            kind = (EKind) i;
    bottomAltitude = C::ReadFloat( node, "bottomAltitude", d.bottomAltitude );
    thickness = C::ReadFloat( node, "thickness", d.thickness );
    coverage = C::ReadFloat( node, "coverage", d.coverage );
    density = C::ReadFloat( node, "density", d.density );
    shapeScale = C::ReadFloat( node, "shapeScale", d.shapeScale );
    erosion = C::ReadFloat( node, "erosion", d.erosion );
    C::ReadFloats( node, "windDirection", windDirection, d.windDirection, 2 );
    windSpeed = C::ReadFloat( node, "windSpeed", d.windSpeed );
    C::ReadFloats( node, "albedo", albedo, d.albedo, 3 );
    opacity = C::ReadFloat( node, "opacity", d.opacity );
    castsShadows = C::ReadBool( node, "castsShadows", d.castsShadows );
    sourceMaterial = C::ReadString( node, "sourceMaterial", d.sourceMaterial );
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
