/*
 *  AssetConverterLib: the environment of a scene: ambient light, background, fog and sky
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

#include "AssetConverterLib_CAssetEnvironment.h"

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

static const char* const FogModeNames[] = { "none", "exp", "exp2", "linear" };

static void
WriteColour( CORE::CDataNode& node, const char* name, const Float32 colour[ 3 ] )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector values;
    for ( UInt32 i=0; i<3; ++i )
        values.push_back( CORE::CVariant( colour[ i ] ) );
    node.SetValuesOfChildByName( name, values );
}

/*-------------------------------------------------------------------------*/

static void
ReadColour( const CORE::CDataNode& node, const char* name, Float32 colour[ 3 ] )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector values;
    if ( node.GetValuesOfChildByName( name, values ) )
        for ( size_t i=0; i<3 && i<values.size(); ++i )
            colour[ i ] = values[ i ].AsFloat32( colour[ i ] );
}

/*-------------------------------------------------------------------------*/

/** Whether a fog value that the first versions of the environment did not have differs from its default */
static bool
HasFogAdditions( const CAssetEnvironment& environment )
{GUCEF_TRACE;

    const CAssetEnvironment d;
    for ( UInt32 i=0; i<3; ++i )
        if ( environment.fogDirectionalInscattering[ i ] != d.fogDirectionalInscattering[ i ] )
            return true;
    return environment.fogDirectionalExponent != d.fogDirectionalExponent || environment.fogDirectionalStart != d.fogDirectionalStart ||
           environment.fogSecondDensity != d.fogSecondDensity || environment.fogSecondHeightFalloff != d.fogSecondHeightFalloff ||
           environment.fogSecondHeightOffset != d.fogSecondHeightOffset;
}

/*-------------------------------------------------------------------------*/

CAssetEnvironment::CAssetEnvironment( void )
    : hasAmbient( false )
    , hasAmbientSH( false )
    , hasBackground( false )
    , fogMode( FOGMODE_NONE )
    , fogDensity( 0.0f )
    , fogStart( 0.0f )
    , fogEnd( 0.0f )
    , fogHeight( 0.0f )
    , fogHeightFalloff( 0.0f )
    , fogMaxOpacity( 1.0f )
    , sunNode( -1 )
    , skyKind()
    , skyTexture( -1 )
    , skyIntensity( 1.0f )
    , lightingUnits()
    , look()
    , sky()
    , source( "source", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<27; ++i )
        ambientSH[ i ] = 0.0f;
    ambientColour[ 0 ] = ambientColour[ 1 ] = ambientColour[ 2 ] = 0.0f;
    backgroundColour[ 0 ] = backgroundColour[ 1 ] = backgroundColour[ 2 ] = 0.0f;
    fogColour[ 0 ] = fogColour[ 1 ] = fogColour[ 2 ] = 0.5f;
    fogDirectionalInscattering[ 0 ] = fogDirectionalInscattering[ 1 ] = fogDirectionalInscattering[ 2 ] = 0.0f;
    fogDirectionalExponent = 4.0f;
    fogDirectionalStart = 100.0f;
    fogSecondDensity = 0.0f;
    fogSecondHeightFalloff = 0.0f;
    fogSecondHeightOffset = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CAssetEnvironment::IsEmpty( void ) const
{GUCEF_TRACE;

    return !hasAmbient && !hasAmbientSH && !hasBackground && FOGMODE_NONE == fogMode && sunNode < 0 && skyKind.IsNULLOrEmpty() &&
           skyTexture < 0 && !source.HasChildren() && 0 == source.GetAttCount() && lightingUnits.IsNULLOrEmpty() &&
           look.IsEmpty() && sky.IsDefault() && !HasFogAdditions( *this );
}

/*-------------------------------------------------------------------------*/

bool
CAssetEnvironment::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( hasAmbient )
        WriteColour( node, "ambientColour", ambientColour );
    if ( hasAmbientSH )
        CAssetValueCodec::WriteFloatList( node, "ambientSH", ambientSH, 27 );
    if ( hasBackground )
        WriteColour( node, "backgroundColour", backgroundColour );
    node.SetAttribute( "fogMode", FogModeNames[ fogMode ] );
    if ( FOGMODE_NONE != fogMode )
    {
        WriteColour( node, "fogColour", fogColour );
        node.SetAttribute( "fogDensity", fogDensity );
        node.SetAttribute( "fogStart", fogStart );
        node.SetAttribute( "fogEnd", fogEnd );
        node.SetAttribute( "fogHeight", fogHeight );
        node.SetAttribute( "fogHeightFalloff", fogHeightFalloff );
        node.SetAttribute( "fogMaxOpacity", fogMaxOpacity );
    }
    node.SetAttribute( "sunNode", sunNode );
    node.SetAttribute( "skyKind", skyKind );
    node.SetAttribute( "skyTexture", skyTexture );
    node.SetAttribute( "skyIntensity", skyIntensity );

    // what a scene of the first versions of the environment does not have is written only when it is set
    const CAssetEnvironment d;
    typedef CAssetValueCodec C;
    C::WriteString( node, "lightingUnits", lightingUnits, d.lightingUnits );
    C::WriteFloats( node, "fogDirectionalInscattering", fogDirectionalInscattering, d.fogDirectionalInscattering, 3 );
    C::WriteFloat( node, "fogDirectionalExponent", fogDirectionalExponent, d.fogDirectionalExponent );
    C::WriteFloat( node, "fogDirectionalStart", fogDirectionalStart, d.fogDirectionalStart );
    C::WriteFloat( node, "fogSecondDensity", fogSecondDensity, d.fogSecondDensity );
    C::WriteFloat( node, "fogSecondHeightFalloff", fogSecondHeightFalloff, d.fogSecondHeightFalloff );
    C::WriteFloat( node, "fogSecondHeightOffset", fogSecondHeightOffset, d.fogSecondHeightOffset );
    if ( !look.IsEmpty() )
    {
        CORE::CDataNode* lookNode = node.AddChild( "look", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == lookNode || !look.Serialize( *lookNode ) )
            return false;
    }
    if ( !sky.IsDefault() )
    {
        CORE::CDataNode* skyNode = node.AddChild( "sky", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == skyNode || !sky.Serialize( *skyNode ) )
            return false;
    }

    CORE::CDataNode* sourceNode = node.AddChild( source );
    if ( GUCEF_NULL == sourceNode )
        return false;
    sourceNode->SetName( "source" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetEnvironment::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector values;
    hasAmbient = node.GetValuesOfChildByName( "ambientColour", values ) && values.size() >= 3;
    if ( hasAmbient )
        ReadColour( node, "ambientColour", ambientColour );
    GUCEF::vector< Float32 > shValues;
    CAssetValueCodec::ReadFloatList( node, "ambientSH", shValues );
    hasAmbientSH = shValues.size() >= 27;
    for ( UInt32 i=0; i<27; ++i )
        ambientSH[ i ] = hasAmbientSH ? shValues[ i ] : 0.0f;
    hasBackground = node.GetValuesOfChildByName( "backgroundColour", values ) && values.size() >= 3;
    if ( hasBackground )
        ReadColour( node, "backgroundColour", backgroundColour );

    fogMode = FOGMODE_NONE;
    const CORE::CString mode = node.GetAttributeValueOrChildValueByName( "fogMode" ).AsString();
    for ( UInt32 i=0; i<4; ++i )
        if ( mode == FogModeNames[ i ] )
            fogMode = (EFogMode) i;
    ReadColour( node, "fogColour", fogColour );
    fogDensity = node.GetAttributeValueOrChildValueByName( "fogDensity" ).AsFloat32( fogDensity );
    fogStart = node.GetAttributeValueOrChildValueByName( "fogStart" ).AsFloat32( fogStart );
    fogEnd = node.GetAttributeValueOrChildValueByName( "fogEnd" ).AsFloat32( fogEnd );
    fogHeight = node.GetAttributeValueOrChildValueByName( "fogHeight" ).AsFloat32( fogHeight );
    fogHeightFalloff = node.GetAttributeValueOrChildValueByName( "fogHeightFalloff" ).AsFloat32( fogHeightFalloff );
    fogMaxOpacity = node.GetAttributeValueOrChildValueByName( "fogMaxOpacity" ).AsFloat32( fogMaxOpacity );
    sunNode = node.GetAttributeValueOrChildValueByName( "sunNode" ).AsInt32( -1 );
    skyKind = node.GetAttributeValueOrChildValueByName( "skyKind" ).AsString();
    skyTexture = node.GetAttributeValueOrChildValueByName( "skyTexture" ).AsInt32( -1 );
    skyIntensity = node.GetAttributeValueOrChildValueByName( "skyIntensity" ).AsFloat32( skyIntensity );

    const CAssetEnvironment d;
    typedef CAssetValueCodec C;
    lightingUnits = C::ReadString( node, "lightingUnits", d.lightingUnits );
    C::ReadFloats( node, "fogDirectionalInscattering", fogDirectionalInscattering, d.fogDirectionalInscattering, 3 );
    fogDirectionalExponent = C::ReadFloat( node, "fogDirectionalExponent", d.fogDirectionalExponent );
    fogDirectionalStart = C::ReadFloat( node, "fogDirectionalStart", d.fogDirectionalStart );
    fogSecondDensity = C::ReadFloat( node, "fogSecondDensity", d.fogSecondDensity );
    fogSecondHeightFalloff = C::ReadFloat( node, "fogSecondHeightFalloff", d.fogSecondHeightFalloff );
    fogSecondHeightOffset = C::ReadFloat( node, "fogSecondHeightOffset", d.fogSecondHeightOffset );
    look = CAssetLookSettings();
    const CORE::CDataNode* lookNode = node.FindChild( "look" );
    if ( GUCEF_NULL != lookNode && !look.Deserialize( *lookNode ) )
        return false;
    sky = CAssetSky();
    const CORE::CDataNode* skyNode = node.FindChild( "sky" );
    if ( GUCEF_NULL != skyNode && !sky.Deserialize( *skyNode ) )
        return false;

    const CORE::CDataNode* sourceNode = node.FindChild( "source" );
    if ( GUCEF_NULL != sourceNode )
    {
        source = *sourceNode;
        source.SetName( "source" );
    }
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
