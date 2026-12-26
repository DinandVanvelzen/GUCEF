/*
 *  AssetConverterLib: a named set of output settings of the cooking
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

#include <algorithm>

#include "AssetConverterLib_CCookProfile.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A table set up with aggregate initialisation: what the presets differ in */
struct SPreset
{
    const char* name;
    const char* platform;
    const char* formats[ TEXTUREUSAGE_COUNT ];      // colour, normal, mask, hdr
    const char* alphaFormat;
    const char* container;
    UInt32 maxTextureSize;
    UInt32 maxBones;
    UInt32 maxInfluences;
    Float32 lodBias;
    UInt32 minLod;
    TMaterialTier tier;
    Float32 particleScale;
    Float32 animationTolerance;
};

const SPreset Presets[] =
{
    { "desktop"       , ""       , { "BC7"     , "BC5"     , "BC4"     , "BC6H"    }, ""         , "dds", 0   , 70, 16, 0.0f, 0, MATERIALTIER_FULL   , 1.0f, 0.0002f },
    { "desktop-legacy", "desktop", { "BC1"     , "BC5"     , "BC4"     , "RGBA16F" }, "BC3"      , "dds", 2048, 70, 4 , 0.0f, 0, MATERIALTIER_REDUCED, 0.75f, 0.0002f },
    { "mobile"        , ""       , { "ASTC_6x6", "ASTC_4x4", "ASTC_6x6", "R11G11B10F" }, "ASTC_5x5" , "ktx", 2048, 70, 4 , 1.0f, 0, MATERIALTIER_FULL   , 0.5f, 0.0005f },
    { "mobile-es3"    , "mobile" , { "ETC2_RGB", "ETC2_RGB", "ETC2_RGB", "R11G11B10F" }, "ETC2_RGBA", "ktx", 1024, 60, 4 , 1.0f, 1, MATERIALTIER_REDUCED, 0.35f, 0.0005f },
    { "mobile-es2"    , "mobile" , { "png"     , "png"     , "png"     , "png"     }, ""         , "ktx", 1024, 60, 4 , 1.0f, 1, MATERIALTIER_BASIC  , 0.35f, 0.0005f },
    { "web"           , ""       , { "BC1"     , "BC3"     , "BC1"     , "R11G11B10F" }, "BC3"      , "dds", 1024, 60, 4 , 1.0f, 0, MATERIALTIER_REDUCED, 0.5f, 0.0005f },
    { "web-etc2"      , "web"    , { "ETC2_RGB", "ETC2_RGB", "ETC2_RGB", "R11G11B10F" }, "ETC2_RGBA", "ktx", 1024, 60, 4 , 1.0f, 0, MATERIALTIER_REDUCED, 0.5f, 0.0005f }
};

}

const UInt32 CCookProfile::MaxBonesPerSubMesh;
const UInt32 CCookProfile::MaxInfluences;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCookProfile::CCookProfile( void )
    : name( "desktop" )
{GUCEF_TRACE;

    ApplyPreset( name );
}

/*-------------------------------------------------------------------------*/

CCookProfile::CCookProfile( const CORE::CString& profileName )
    : name( profileName )
{GUCEF_TRACE;

    if ( !ApplyPreset( profileName ) )
        ApplyPreset( "desktop" );
}

/*-------------------------------------------------------------------------*/

bool
CCookProfile::ApplyPreset( const CORE::CString& presetName )
{GUCEF_TRACE;

    const UInt32 count = (UInt32) ( sizeof( Presets ) / sizeof( Presets[ 0 ] ) );
    UInt32 i = 0;
    while ( i < count && !presetName.Equals( Presets[ i ].name, false ) )
        ++i;
    if ( count == i )
        return false;

    const SPreset& preset = Presets[ i ];
    for ( UInt32 u=0; u<TEXTUREUSAGE_COUNT; ++u )
        textureFormats[ u ] = preset.formats[ u ];
    alphaTextureFormat = preset.alphaFormat;
    container = preset.container;
    textureQuality = 0.5f;
    maxTextureSize = preset.maxTextureSize;
    textureScale = 1.0f;
    pixelSizeAtNearest = 0.0f;
    texelsPerPixel = 1.0f;
    generateMips = true;
    lodBias = preset.lodBias;
    minLod = preset.minLod;
    packVertices = true;
    optimiseIndices = true;
    hardwareSkinning = MATERIALTIER_BASIC != preset.tier;
    maxBonesPerSubMesh = preset.maxBones;
    maxInfluences = preset.maxInfluences;
    materialTier = preset.tier;
    alphaToCoverage = MATERIALTIER_BASIC != preset.tier;
    particleScale = preset.particleScale;
    animationTolerance = preset.animationTolerance;
    platform = preset.platform;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CCookProfile::GetPresetNames( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    for ( UInt32 i=0; i<(UInt32) ( sizeof( Presets ) / sizeof( Presets[ 0 ] ) ); ++i )
        names.push_back( Presets[ i ].name );
    return names;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CCookProfile::GetTextureFormat( TTextureUsage usage ) const
{GUCEF_TRACE;

    return textureFormats[ usage < TEXTUREUSAGE_COUNT ? usage : TEXTUREUSAGE_COLOUR ];
}

/*-------------------------------------------------------------------------*/

bool
CCookProfile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    CORE::CDataNode* formats = node.AddChild( "textureFormats", GUCEF_DATATYPE_OBJECT );
    for ( UInt32 i=0; i<TEXTUREUSAGE_COUNT; ++i )
        formats->SetAttribute( ToString( (TTextureUsage) i ), textureFormats[ i ] );
    node.SetAttribute( "alphaTextureFormat", alphaTextureFormat );
    node.SetAttribute( "container", container );
    node.SetAttribute( "textureQuality", textureQuality );
    node.SetAttribute( "maxTextureSize", maxTextureSize );
    if ( 1.0f != textureScale )
        node.SetAttribute( "textureScale", textureScale );
    if ( pixelSizeAtNearest > 0.0f )
        node.SetAttribute( "pixelSizeAtNearest", pixelSizeAtNearest );
    if ( 1.0f != texelsPerPixel )
        node.SetAttribute( "texelsPerPixel", texelsPerPixel );
    node.SetAttribute( "generateMips", generateMips );
    node.SetAttribute( "lodBias", lodBias );
    node.SetAttribute( "minLod", minLod );
    node.SetAttribute( "packVertices", packVertices );
    node.SetAttribute( "optimiseIndices", optimiseIndices );
    node.SetAttribute( "hardwareSkinning", hardwareSkinning );
    node.SetAttribute( "maxBonesPerSubMesh", maxBonesPerSubMesh );
    node.SetAttribute( "maxInfluences", maxInfluences );
    node.SetAttribute( "materialTier", ToString( materialTier ) );
    node.SetAttribute( "alphaToCoverage", alphaToCoverage );
    node.SetAttribute( "particleScale", particleScale );
    node.SetAttribute( "animationTolerance", animationTolerance );
    node.SetAttribute( "platform", platform );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCookProfile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CCookProfile profile( node.GetAttributeValueOrChildValueByName( "name" ).AsString() );
    if ( profile.name.IsNULLOrEmpty() )
        return false;
    const CORE::CString preset = node.GetAttributeValueOrChildValueByName( "preset" ).AsString();
    if ( !preset.IsNULLOrEmpty() && !profile.ApplyPreset( preset ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CCookProfile: The profile " << profile.name << " starts from the preset " << preset << ", which is not there" );
        return false;
    }
    const CORE::CDataNode* formats = node.FindChild( "textureFormats" );
    if ( GUCEF_NULL != formats )
    {
        for ( UInt32 i=0; i<TEXTUREUSAGE_COUNT; ++i )
            profile.textureFormats[ i ] = formats->GetAttributeValueOrChildValueByName( ToString( (TTextureUsage) i ) ).AsString( profile.textureFormats[ i ] );
    }
    profile.alphaTextureFormat = node.GetAttributeValueOrChildValueByName( "alphaTextureFormat" ).AsString( profile.alphaTextureFormat );
    profile.container = node.GetAttributeValueOrChildValueByName( "container" ).AsString( profile.container );
    profile.textureQuality = std::min( std::max( node.GetAttributeValueOrChildValueByName( "textureQuality" ).AsFloat32( profile.textureQuality ), 0.0f ), 1.0f );
    profile.maxTextureSize = node.GetAttributeValueOrChildValueByName( "maxTextureSize" ).AsUInt32( profile.maxTextureSize );
    const Float32 textureScale = node.GetAttributeValueOrChildValueByName( "textureScale" ).AsFloat32( profile.textureScale );
    if ( textureScale > 0.0f )
        profile.textureScale = std::min( textureScale, 1.0f );
    profile.pixelSizeAtNearest = std::max( node.GetAttributeValueOrChildValueByName( "pixelSizeAtNearest" ).AsFloat32( profile.pixelSizeAtNearest ), 0.0f );
    const Float32 texelsPerPixel = node.GetAttributeValueOrChildValueByName( "texelsPerPixel" ).AsFloat32( profile.texelsPerPixel );
    if ( texelsPerPixel > 0.0f )
        profile.texelsPerPixel = texelsPerPixel;
    profile.generateMips = node.GetAttributeValueOrChildValueByName( "generateMips" ).AsBool( profile.generateMips );
    profile.lodBias = node.GetAttributeValueOrChildValueByName( "lodBias" ).AsFloat32( profile.lodBias );
    profile.minLod = node.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( profile.minLod );
    profile.packVertices = node.GetAttributeValueOrChildValueByName( "packVertices" ).AsBool( profile.packVertices );
    profile.optimiseIndices = node.GetAttributeValueOrChildValueByName( "optimiseIndices" ).AsBool( profile.optimiseIndices );
    profile.hardwareSkinning = node.GetAttributeValueOrChildValueByName( "hardwareSkinning" ).AsBool( profile.hardwareSkinning );
    profile.maxBonesPerSubMesh = std::min( std::max( node.GetAttributeValueOrChildValueByName( "maxBonesPerSubMesh" ).AsUInt32( profile.maxBonesPerSubMesh ), (UInt32) 1 ), (UInt32) MaxBonesPerSubMesh );
    profile.maxInfluences = std::min( std::max( node.GetAttributeValueOrChildValueByName( "maxInfluences" ).AsUInt32( profile.maxInfluences ), (UInt32) 1 ), (UInt32) MaxInfluences );
    const CORE::CString tier = node.GetAttributeValueOrChildValueByName( "materialTier" ).AsString();
    if ( !tier.IsNULLOrEmpty() && !FromString( tier, profile.materialTier ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CCookProfile: The profile " << profile.name << " has the material tier " << tier << ", which is not there: "
            << ToString( profile.materialTier ) << " is used" );
    }
    profile.alphaToCoverage = node.GetAttributeValueOrChildValueByName( "alphaToCoverage" ).AsBool( profile.alphaToCoverage );
    profile.particleScale = std::min( std::max( node.GetAttributeValueOrChildValueByName( "particleScale" ).AsFloat32( profile.particleScale ), 0.0f ), 1.0f );
    profile.animationTolerance = std::max( node.GetAttributeValueOrChildValueByName( "animationTolerance" ).AsFloat32( profile.animationTolerance ), 0.0f );
    profile.platform = node.GetAttributeValueOrChildValueByName( "platform" ).AsString( profile.platform );
    *this = profile;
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
