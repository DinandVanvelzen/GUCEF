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
    : m_kind( CLOUDS_NONE )
    , m_bottomAltitude( 5000.0f )
    , m_thickness( 10000.0f )
    , m_coverage( 0.5f )
    , m_density( 1.0f )
    , m_shapeScale( 1.0f )
    , m_erosion( 0.3f )
    , m_windSpeed( 0.0f )
    , m_opacity( 1.0f )
    , m_castsShadows( true )
    , m_sourceMaterial()
{GUCEF_TRACE;

    m_windDirection[ 0 ] = 1.0f;
    m_windDirection[ 1 ] = 0.0f;
    m_albedo[ 0 ] = m_albedo[ 1 ] = m_albedo[ 2 ] = 1.0f;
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

    if ( m_kind != d.m_kind )
        node.SetAttribute( "kind", KindNames[ m_kind ] );
    C::WriteFloat( node, "bottomAltitude", m_bottomAltitude, d.m_bottomAltitude );
    C::WriteFloat( node, "thickness", m_thickness, d.m_thickness );
    C::WriteFloat( node, "coverage", m_coverage, d.m_coverage );
    C::WriteFloat( node, "density", m_density, d.m_density );
    C::WriteFloat( node, "shapeScale", m_shapeScale, d.m_shapeScale );
    C::WriteFloat( node, "erosion", m_erosion, d.m_erosion );
    C::WriteFloats( node, "windDirection", m_windDirection, d.m_windDirection, 2 );
    C::WriteFloat( node, "windSpeed", m_windSpeed, d.m_windSpeed );
    C::WriteFloats( node, "albedo", m_albedo, d.m_albedo, 3 );
    C::WriteFloat( node, "opacity", m_opacity, d.m_opacity );
    C::WriteBool( node, "castsShadows", m_castsShadows, d.m_castsShadows );
    C::WriteString( node, "sourceMaterial", m_sourceMaterial, d.m_sourceMaterial );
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
            m_kind = (EKind) i;
    m_bottomAltitude = C::ReadFloat( node, "bottomAltitude", d.m_bottomAltitude );
    m_thickness = C::ReadFloat( node, "thickness", d.m_thickness );
    m_coverage = C::ReadFloat( node, "coverage", d.m_coverage );
    m_density = C::ReadFloat( node, "density", d.m_density );
    m_shapeScale = C::ReadFloat( node, "shapeScale", d.m_shapeScale );
    m_erosion = C::ReadFloat( node, "erosion", d.m_erosion );
    C::ReadFloats( node, "windDirection", m_windDirection, d.m_windDirection, 2 );
    m_windSpeed = C::ReadFloat( node, "windSpeed", d.m_windSpeed );
    C::ReadFloats( node, "albedo", m_albedo, d.m_albedo, 3 );
    m_opacity = C::ReadFloat( node, "opacity", d.m_opacity );
    m_castsShadows = C::ReadBool( node, "castsShadows", d.m_castsShadows );
    m_sourceMaterial = C::ReadString( node, "sourceMaterial", d.m_sourceMaterial );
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
