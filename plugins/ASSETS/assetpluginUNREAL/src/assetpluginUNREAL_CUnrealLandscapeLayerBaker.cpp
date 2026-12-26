/*
 *  assetpluginUNREAL: Bakes the surface of one landscape layer by evaluating the landscape material in the layer mode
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

#include <math.h>

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#include "assetpluginUNREAL_CUnrealLandscapeLayerBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SourceName = "unreal";

Float32
Clamp01( Float32 value )
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

UInt8
Byte( Float32 value )
{
    return MATH::ColourQuantize( Clamp01( value ), 255 );
}

CORE::CString
FileNameOf( const CORE::CString& name )
{GUCEF_TRACE;

    const char* text = name.C_String();
    const UInt32 byteCount = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    CORE::CString out;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const char c = text[ i ];
        out += ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c ) ? c : '_';
    }
    return out;
}

/** Writes the RGBA bytes as a PNG and adds the texture to the scene; the index, -1 when the file cannot be written */
Int32
AddPicture( const GUCEF::vector< UInt8 >& bytes, UInt32 size, const CORE::CString& file, const CORE::CString& name, ASSETCONVERTER::TTextureUsage usage,
            ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const IMAGE::CPixelMap picture( &bytes[ 0 ], size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    if ( !ASSETCONVERTER::CTextureBaker::SavePng( file, picture ) )
    {
        report.AddWarning( SourceName, name, "The baked picture cannot be written to " + file );
        return -1;
    }
    report.AddOutputFile( file, CORE::CString::StringVector() );
    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = name;
    texture.m_sources.push_back( file );
    texture.m_usage = usage;
    scene.m_textures.push_back( texture );
    return (Int32) scene.m_textures.size() - 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealLandscapeLayerBaker::SBaked::SBaked( void )
    : baseColorTexture( -1 )
    , normalTexture( -1 )
    , packedTexture( -1 )
    , hasOcclusion( false )
    , hasRoughness( false )
    , hasMetallic( false )
    , size( 0 )
    , approximations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLandscapeLayerBaker::SHeightBaked::SHeightBaked( void )
    : texture( -1 )
    , constant( 0.0f )
    , size( 0 )
    , approximations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeLayerBaker::BakeHeight( const CUnrealResolvedMaterial& material                   ,
                                        Int32 blendNode                                           ,
                                        UInt32 layerIndex                                         ,
                                        const CORE::CString& layerName                            ,
                                        const Float32 uvPerQuad[ 2 ]                              ,
                                        CUnrealMaterialGraphEvaluator::CITextureSampler& sampler  ,
                                        UInt32 size                                               ,
                                        const CORE::CString& folder                               ,
                                        const CORE::CString& baseName                             ,
                                        ASSETCONVERTER::CAssetScene& scene                        ,
                                        ASSETCONVERTER::CConversionReport& report                 ,
                                        SHeightBaked& out                                         ,
                                        CORE::CString& error                                      )
{GUCEF_TRACE;

    out = SHeightBaked();
    CUnrealMaterialGraphEvaluator evaluator( material, sampler );
    evaluator.SetLandscapeLayer( layerName );
    if ( 0 == size )
        size = 128;
    const Float32 repeatU = uvPerQuad[ 0 ] > 0.0f ? 1.0f / uvPerQuad[ 0 ] : 8.0f;
    const Float32 repeatV = uvPerQuad[ 1 ] > 0.0f ? 1.0f / uvPerQuad[ 1 ] : 8.0f;
    const CORE::CString input = "Layers[" + CORE::UInt32ToString( layerIndex ) + "].HeightInput";

    GUCEF::vector< Float32 > heights( (size_t) size * size, 0.0f );
    Float32 lowest = 0.0f, highest = 0.0f;
    bool clamped = false;
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const Float32 u = ( (Float32) x + 0.5f ) / (Float32) size * repeatU;
            const Float32 v = ( (Float32) y + 0.5f ) / (Float32) size * repeatV;
            CUnrealMaterialGraphEvaluator::SValue value;
            if ( !evaluator.EvaluateInput( blendNode, input, u, v, value ) )
            {
                error = "the height input cannot be evaluated";
                for ( CORE::CString::StringSet::const_iterator i = evaluator.GetUnsupported().begin(); i != evaluator.GetUnsupported().end(); ++i )
                    error += ": " + (*i);
                return false;
            }
            const Float32 height = value.Get( 0 );
            const size_t at = (size_t) y * size + x;
            heights[ at ] = height;
            if ( 0 == at ) { lowest = highest = height; }
            lowest = height < lowest ? height : lowest;
            highest = height > highest ? height : highest;
        }
    }
    out.size = size;
    out.approximations = evaluator.GetApproximations();
    if ( highest - lowest <= 1.0e-6f )
    {
        // the same height everywhere: no picture, the exact value
        out.constant = lowest;
        return true;
    }
    GUCEF::vector< UInt8 > picture( (size_t) size * size * 4, 255 );
    for ( size_t i=0; i<heights.size(); ++i )
    {
        clamped = clamped || heights[ i ] < 0.0f || heights[ i ] > 1.0f;
        const UInt8 byte = Byte( heights[ i ] );
        picture[ i * 4 ] = picture[ i * 4 + 1 ] = picture[ i * 4 + 2 ] = byte;
    }
    if ( clamped )
        out.approximations.insert( "layer " + layerName + ": the height input leaves the range 0..1 (" + CORE::FloatToString( lowest ) + " to " + CORE::FloatToString( highest ) + "): clamped in the baked height picture" );
    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Join( folder, FileNameOf( baseName ) );
    out.texture = AddPicture( picture, size, prefix + "_baked_height.png", baseName + " baked height", ASSETCONVERTER::TEXTUREUSAGE_MASK, scene, report );
    if ( out.texture < 0 )
    {
        error = "the baked height cannot be written";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeLayerBaker::Bake( const CUnrealResolvedMaterial& material                           ,
                                  const CORE::CString& layerName                                     ,
                                  const Float32 uvPerQuad[ 2 ]                                       ,
                                  CUnrealMaterialGraphEvaluator::CITextureSampler& sampler           ,
                                  UInt32 size                                                        ,
                                  const CORE::CString& folder                                        ,
                                  const CORE::CString& baseName                                      ,
                                  ASSETCONVERTER::CAssetScene& scene                                 ,
                                  ASSETCONVERTER::CConversionReport& report                          ,
                                  SBaked& out                                                        ,
                                  CORE::CString& error                                               )
{GUCEF_TRACE;

    out = SBaked();
    CUnrealMaterialGraphEvaluator evaluator( material, sampler );
    evaluator.SetLandscapeLayer( layerName );
    if ( !evaluator.HasOutput( "BaseColor" ) )
    {
        error = "the material has no base colour";
        return false;
    }
    const bool hasNormal = evaluator.HasOutput( "Normal" );
    const bool hasRoughness = evaluator.HasOutput( "Roughness" );
    const bool hasMetallic = evaluator.HasOutput( "Metallic" );
    const bool hasOcclusion = evaluator.HasOutput( "AmbientOcclusion" );
    if ( 0 == size )
        size = 128;
    const Float32 repeatU = uvPerQuad[ 0 ] > 0.0f ? 1.0f / uvPerQuad[ 0 ] : 8.0f;      // quads per repeat
    const Float32 repeatV = uvPerQuad[ 1 ] > 0.0f ? 1.0f / uvPerQuad[ 1 ] : 8.0f;

    GUCEF::vector< UInt8 > colour( (size_t) size * size * 4, 255 );
    GUCEF::vector< UInt8 > normal( hasNormal ? (size_t) size * size * 4 : 0, 255 );
    const bool packed = hasRoughness || hasMetallic || hasOcclusion;
    GUCEF::vector< UInt8 > orm( packed ? (size_t) size * size * 4 : 0, 255 );
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const Float32 u = ( (Float32) x + 0.5f ) / (Float32) size * repeatU;
            const Float32 v = ( (Float32) y + 0.5f ) / (Float32) size * repeatV;
            const size_t at = ( (size_t) y * size + x ) * 4;
            CUnrealMaterialGraphEvaluator::SValue value;
            if ( !evaluator.Evaluate( "BaseColor", u, v, value ) )
            {
                error = "the base colour cannot be evaluated";
                for ( CORE::CString::StringSet::const_iterator i = evaluator.GetUnsupported().begin(); i != evaluator.GetUnsupported().end(); ++i )
                    error += ": " + (*i);
                return false;
            }
            for ( UInt32 c=0; c<3; ++c )
                colour[ at + c ] = MATH::ColourQuantize( MATH::LinearToSrgb( Clamp01( value.Get( c ) ) ), 255 );
            if ( hasNormal )
            {
                if ( !evaluator.Evaluate( "Normal", u, v, value ) )
                {
                    error = "the normal cannot be evaluated";
                    return false;
                }
                for ( UInt32 c=0; c<3; ++c )
                    normal[ at + c ] = Byte( value.Get( c ) * 0.5f + 0.5f );
            }
            if ( packed )
            {
                orm[ at + 0 ] = 255; orm[ at + 1 ] = 255; orm[ at + 2 ] = 0;
                if ( hasOcclusion && evaluator.Evaluate( "AmbientOcclusion", u, v, value ) )
                    orm[ at + 0 ] = Byte( value.Get( 0 ) );
                if ( hasRoughness && evaluator.Evaluate( "Roughness", u, v, value ) )
                    orm[ at + 1 ] = Byte( value.Get( 0 ) );
                if ( hasMetallic && evaluator.Evaluate( "Metallic", u, v, value ) )
                    orm[ at + 2 ] = Byte( value.Get( 0 ) );
            }
        }
    }

    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Join( folder, FileNameOf( baseName ) );
    out.size = size;
    out.baseColorTexture = AddPicture( colour, size, prefix + "_baked_colour.png", baseName + " baked colour", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, scene, report );
    if ( out.baseColorTexture < 0 )
    {
        error = "the baked base colour cannot be written";
        return false;
    }
    if ( hasNormal )
        out.normalTexture = AddPicture( normal, size, prefix + "_baked_normal.png", baseName + " baked normal", ASSETCONVERTER::TEXTUREUSAGE_NORMAL, scene, report );
    if ( packed )
        out.packedTexture = AddPicture( orm, size, prefix + "_baked_orm.png", baseName + " baked packed", ASSETCONVERTER::TEXTUREUSAGE_MASK, scene, report );
    out.hasOcclusion = hasOcclusion;
    out.hasRoughness = hasRoughness;
    out.hasMetallic = hasMetallic;
    out.approximations = evaluator.GetApproximations();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
