/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#include "AssetConverterLib_CTextureOperation.h"
#define ASSETCONVERTERLIB_CTEXTUREOPERATION_H
#endif /* ASSETCONVERTERLIB_CTEXTUREOPERATION_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#include <math.h>

#include "assetpluginUSD_CUsdShadeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "usd";

/*-------------------------------------------------------------------------*/

CUsdShadeReader::CUsdShadeReader( CUsdImportContext& context )
    : m_context( &context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdShadeReader::FindBoundMaterialPath( const CUsdPrim& prim ) const
{GUCEF_TRACE;

    // the binding for all purposes and the one for the full render are preferred over the one for previews
    static const char* const bindings[] = { "material:binding:full", "material:binding", "material:binding:preview" };
    CUsdPrim current = prim;
    for ( ;; )
    {
        for ( UInt32 b=0; b<3; ++b )
        {
            CORE::CString::StringVector targets;
            current.GetRelationshipTargets( bindings[ b ], targets );
            if ( !targets.empty() )
                return targets[ 0 ];
        }
        CUsdPrim parent;
        if ( !current.GetParent( parent ) )
            return CORE::CString::Empty;
        current = parent;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdShadeReader::FindSurfaceShader( const CUsdPrim& material, CUsdPrim& shader ) const
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    names.push_back( "outputs:surface" );
    CORE::CString::StringVector properties;
    material.GetPropertyNames( properties );
    for ( size_t i=0; i<properties.size(); ++i )
        if ( properties[ i ].StartsWith( "outputs:" ) && properties[ i ].EndsWith( ":surface" ) )
            names.push_back( properties[ i ] );

    for ( size_t n=0; n<names.size(); ++n )
    {
        CORE::CString::StringVector targets;
        material.GetConnections( names[ n ], targets );
        if ( targets.empty() )
            continue;
        const CUsdPath target( targets[ 0 ] );
        const CUsdPath primPath = target.IsPropertyPath() ? target.GetParentPath() : target;
        if ( m_context->GetStage().GetPrim( primPath, shader ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUsdShadeReader::ResolveProperty( const CUsdPrim& prim, const CORE::CString& property, UInt32 depth, CUsdValue& value, CORE::CString& layerIdentifier, CUsdPrim& source, CORE::CString& sourceOutput ) const
{GUCEF_TRACE;

    // interface inputs connect to each other: a loop is not followed for ever
    if ( depth > 64 )
        return false;
    CORE::CString::StringVector targets;
    prim.GetConnections( property, targets );
    if ( !targets.empty() )
    {
        const CUsdPath target( targets[ 0 ] );
        const CORE::CString targetText = target.GetText();
        const Int32 dot = targetText.HasChar( '.' );
        if ( dot < 0 )
            return false;
        const CUsdPath primPath( targetText.SubstrFromRange( 0, (UInt32) dot ) );
        const CORE::CString name = targetText.SubstrFromRange( (UInt32) dot + 1, targetText.Length() );
        CUsdPrim connected;
        if ( !m_context->GetStage().GetPrim( primPath, connected ) )
            return false;
        if ( connected.GetTypeName() == "Shader" && name.StartsWith( "outputs:" ) )
        {
            source = connected;
            sourceOutput = name.SubstrFromRange( 8, name.Length() );
            return true;
        }
        return ResolveProperty( connected, name, depth + 1, value, layerIdentifier, source, sourceOutput );
    }
    return prim.GetAttributeWithLayer( property, value, layerIdentifier );
}

/*-------------------------------------------------------------------------*/

bool
CUsdShadeReader::ResolveInput( const CUsdPrim& shader, const CORE::CString& input, CUsdValue& value, CORE::CString& layerIdentifier, CUsdPrim& source, CORE::CString& sourceOutput ) const
{GUCEF_TRACE;

    return ResolveProperty( shader, "inputs:" + input, 0, value, layerIdentifier, source, sourceOutput );
}

/*-------------------------------------------------------------------------*/

Int32
CUsdShadeReader::AddTexture( const CORE::CString& file, ASSETCONVERTER::TTextureUsage usage, IMAGE::TWrapMode wrapS, IMAGE::TWrapMode wrapT )
{GUCEF_TRACE;

    const CORE::CString key = file + "|" + ASSETCONVERTER::ToString( usage ) + "|" + IMAGE::ToString( wrapS ) + IMAGE::ToString( wrapT );
    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_TEXTURE, key );
    if ( known >= 0 )
        return known;
    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = ASSETCONVERTER::CVfsPaths::NameOf( file );
    texture.m_sources.push_back( file );
    texture.m_usage = usage;
    texture.m_wrapS = wrapS;
    texture.m_wrapT = wrapT;
    scene.m_textures.push_back( texture );
    const Int32 index = (Int32) scene.m_textures.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_TEXTURE, key, index );
    if ( !m_context->GetStage().GetResolver().IsPackageFile( file ) )
    {
        scene.AddDependency( file );
        scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, file, CORE::CString::Empty );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUsdShadeReader::AddDerivedTexture( const CORE::CString::StringVector& sources, const GUCEF::vector< ASSETCONVERTER::CTextureOperation >& operations, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString key = "derived";
    for ( size_t s=0; s<sources.size(); ++s )
        key += "|" + sources[ s ];
    for ( size_t o=0; o<operations.size(); ++o )
        key += "|" + operations[ o ].ToKeyText();
    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_TEXTURE, key );
    if ( known >= 0 )
        return known;
    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    ASSETCONVERTER::CAssetTexture texture;
    texture.m_name = name;
    texture.m_sources = sources;
    texture.m_operations = operations;
    texture.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
    scene.m_textures.push_back( texture );
    const Int32 index = (Int32) scene.m_textures.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_TEXTURE, key, index );
    for ( size_t s=0; s<sources.size(); ++s )
        if ( !m_context->GetStage().GetResolver().IsPackageFile( sources[ s ] ) )
        {
            scene.AddDependency( sources[ s ] );
            scene.AddReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, sources[ s ], CORE::CString::Empty );
        }
    return index;
}

/*-------------------------------------------------------------------------*/

static IMAGE::TWrapMode
WrapFromToken( const CORE::CString& token )
{GUCEF_TRACE;

    if ( token == "clamp" || token == "black" )
        return IMAGE::WRAPMODE_CLAMP;
    if ( token == "mirror" )
        return IMAGE::WRAPMODE_MIRROR;
    return IMAGE::WRAPMODE_REPEAT;
}

/*-------------------------------------------------------------------------*/

bool
CUsdShadeReader::ReadTexture( const CUsdPrim& texture, const CORE::CString& output, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& file, Int32& channel, Float32* scale, Float32* bias )
{GUCEF_TRACE;

    CUsdValue fileValue;
    CORE::CString layerIdentifier;
    CUsdPrim ignoredSource;
    CORE::CString ignoredOutput;
    if ( !ResolveInput( texture, "file", fileValue, layerIdentifier, ignoredSource, ignoredOutput ) || CUsdValue::KIND_ASSET_PATH != fileValue.GetKind() || fileValue.GetString().IsNULLOrEmpty() )
    {
        m_context->Warning( texture.GetPath().GetText(), "The texture shader names no file: the slot stays empty" );
        return false;
    }
    file = m_context->GetStage().GetResolver().Resolve( layerIdentifier, fileValue.GetString() );
    if ( file.IsNULLOrEmpty() )
    {
        m_context->Warning( texture.GetPath().GetText(), "The texture file " + fileValue.GetString() + " is not found: the slot stays empty" );
        m_context->GetScene().AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, fileValue.GetString() );
        return false;
    }

    channel = -1;
    if ( output == "r" ) channel = 0;
    else if ( output == "g" ) channel = 1;
    else if ( output == "b" ) channel = 2;
    else if ( output == "a" ) channel = 3;

    IMAGE::TWrapMode wrapS = IMAGE::WRAPMODE_REPEAT;
    IMAGE::TWrapMode wrapT = IMAGE::WRAPMODE_REPEAT;
    CUsdValue value;
    if ( ResolveInput( texture, "wrapS", value, layerIdentifier, ignoredSource, ignoredOutput ) && !ignoredSource.IsValid() )
        wrapS = WrapFromToken( value.GetString() );
    if ( ResolveInput( texture, "wrapT", value, layerIdentifier, ignoredSource, ignoredOutput ) && !ignoredSource.IsValid() )
        wrapT = WrapFromToken( value.GetString() );
    for ( UInt32 c=0; c<4; ++c )
    {
        scale[ c ] = 1;
        bias[ c ] = 0;
    }
    CUsdPrim none;
    if ( ResolveInput( texture, "scale", value, layerIdentifier, none, ignoredOutput ) && !none.IsValid() && CUsdValue::KIND_NUMERIC == value.GetKind() )
        for ( UInt32 c=0; c<4 && c<value.GetNumberCount(); ++c )
            scale[ c ] = (Float32) value.GetReal( c );
    none = CUsdPrim();
    if ( ResolveInput( texture, "bias", value, layerIdentifier, none, ignoredOutput ) && !none.IsValid() && CUsdValue::KIND_NUMERIC == value.GetKind() )
        for ( UInt32 c=0; c<4 && c<value.GetNumberCount(); ++c )
            bias[ c ] = (Float32) value.GetReal( c );

    // the coordinates: a primvar reader, maybe through a 2d transform
    CORE::CString varName = "st";
    CUsdPrim coordinates;
    CORE::CString coordinatesOutput;
    reference = ASSETCONVERTER::CAssetTextureReference( AddTexture( file, usage, wrapS, wrapT ) );
    if ( ResolveInput( texture, "st", value, layerIdentifier, coordinates, coordinatesOutput ) && coordinates.IsValid() )
    {
        CORE::CString id;
        CUsdAttributeReader::GetText( coordinates, "info:id", id );
        if ( id == "UsdTransform2d" )
        {
            Float64 rotation = 0;
            Float64 scaleUv[ 2 ] = { 1, 1 };
            Float64 translation[ 2 ] = { 0, 0 };
            CUsdValue part;
            CUsdPrim inner;
            if ( ResolveInput( coordinates, "rotation", part, layerIdentifier, inner, coordinatesOutput ) && !inner.IsValid() && part.GetNumberCount() > 0 )
                rotation = part.GetReal( 0 );
            inner = CUsdPrim();
            if ( ResolveInput( coordinates, "scale", part, layerIdentifier, inner, coordinatesOutput ) && !inner.IsValid() && part.GetNumberCount() > 1 )
            {
                scaleUv[ 0 ] = part.GetReal( 0 );
                scaleUv[ 1 ] = part.GetReal( 1 );
            }
            inner = CUsdPrim();
            if ( ResolveInput( coordinates, "translation", part, layerIdentifier, inner, coordinatesOutput ) && !inner.IsValid() && part.GetNumberCount() > 1 )
            {
                translation[ 0 ] = part.GetReal( 0 );
                translation[ 1 ] = part.GetReal( 1 );
            }
            // the transform is for the coordinates with v up, the model for the coordinates with v down: v is turned
            const Float64 radians = rotation * 3.14159265358979323846 / 180.0;
            reference.hasTransform = true;
            reference.rotation = (Float32) radians;
            reference.tiling[ 0 ] = (Float32) scaleUv[ 0 ];
            reference.tiling[ 1 ] = (Float32) scaleUv[ 1 ];
            reference.offset[ 0 ] = (Float32) ( translation[ 0 ] - scaleUv[ 1 ] * sin( radians ) );
            reference.offset[ 1 ] = (Float32) ( 1.0 - translation[ 1 ] - scaleUv[ 1 ] * cos( radians ) );
            CUsdPrim reader;
            CUsdValue unused;
            if ( ResolveInput( coordinates, "in", unused, layerIdentifier, reader, coordinatesOutput ) && reader.IsValid() )
                coordinates = reader;
            else
                coordinates = CUsdPrim();
        }
        if ( coordinates.IsValid() )
        {
            CUsdPrim ignored;
            CORE::CString ignoredName;
            CUsdValue name;
            if ( ResolveInput( coordinates, "varname", name, layerIdentifier, ignored, ignoredName ) && ( CUsdValue::KIND_TOKEN == name.GetKind() || CUsdValue::KIND_STRING == name.GetKind() ) )
                varName = name.GetString();
        }
    }
    reference.texCoord = m_context->GetUvSetIndex( varName );
    if ( reference.texCoord >= ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
    {
        m_context->Skipped( texture.GetPath().GetText(), "The texture reads the coordinate set " + varName + ", which is beyond the " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + " sets of the model: the texture reads the first set" );
        reference.texCoord = 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::ReadColourInput( const CUsdPrim& shader, const char* input, Float32* factor, UInt32 count, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString* file )
{GUCEF_TRACE;

    CUsdValue value;
    CORE::CString layerIdentifier;
    CUsdPrim source;
    CORE::CString output;
    if ( !ResolveInput( shader, input, value, layerIdentifier, source, output ) )
        return;
    if ( source.IsValid() )
    {
        CORE::CString id;
        CUsdAttributeReader::GetText( source, "info:id", id );
        if ( id != "UsdUVTexture" )
        {
            m_context->Skipped( shader.GetPath().GetText(), "The input " + CORE::CString( input ) + " connects to a " + id + " shader: the node is not converted, the input keeps its default" );
            return;
        }
        CORE::CString textureFile;
        Int32 channel = -1;
        Float32 scale[ 4 ];
        Float32 bias[ 4 ];
        if ( !ReadTexture( source, output, usage, reference, textureFile, channel, scale, bias ) )
            return;
        if ( GUCEF_NULL != file )
            *file = textureFile;
        // the scale of the texture is the factor of the slot; a bias has no place in the model
        for ( UInt32 c=0; c<count; ++c )
            factor[ c ] = scale[ c < 4 ? c : 0 ];
        if ( 0.0f != bias[ 0 ] || 0.0f != bias[ 1 ] || 0.0f != bias[ 2 ] )
            if ( ASSETCONVERTER::TEXTUREUSAGE_NORMAL != usage )
                m_context->Approximated( shader.GetPath().GetText(), "The texture of the input " + CORE::CString( input ) + " has a bias, which the model has no place for: the bias is left out" );
        return;
    }
    if ( CUsdValue::KIND_NUMERIC == value.GetKind() )
        for ( UInt32 c=0; c<count && c<value.GetNumberCount(); ++c )
            factor[ c ] = (Float32) value.GetReal( c );
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::ConvertMetallicRoughness( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    CORE::CString files[ 2 ];
    Int32 channels[ 2 ] = { -1, -1 };
    static const char* const inputs[ 2 ] = { "roughness", "metallic" };
    Float32* factors[ 2 ] = { &material.m_roughnessFactor, &material.m_metallicFactor };
    for ( UInt32 i=0; i<2; ++i )
    {
        CUsdValue value;
        CORE::CString layerIdentifier;
        CUsdPrim source;
        CORE::CString output;
        if ( !ResolveInput( shader, inputs[ i ], value, layerIdentifier, source, output ) )
            continue;
        if ( !source.IsValid() )
        {
            if ( CUsdValue::KIND_NUMERIC == value.GetKind() && value.GetNumberCount() > 0 )
                *factors[ i ] = (Float32) value.GetReal( 0 );
            continue;
        }
        CUsdValue idValue;
        CORE::CString id;
        CUsdAttributeReader::GetText( source, "info:id", id );
        if ( id != "UsdUVTexture" )
        {
            m_context->Skipped( shader.GetPath().GetText(), "The input " + CORE::CString( inputs[ i ] ) + " connects to a " + id + " shader: the input keeps its default" );
            continue;
        }
        ASSETCONVERTER::CAssetTextureReference reference;
        Float32 scale[ 4 ];
        Float32 bias[ 4 ];
        if ( !ReadTexture( source, output, ASSETCONVERTER::TEXTUREUSAGE_MASK, reference, files[ i ], channels[ i ], scale, bias ) )
            continue;
        if ( channels[ i ] < 0 )
            channels[ i ] = 0;
        // the factor is the scale of the texture for the channel that is read
        *factors[ i ] = scale[ channels[ i ] ];
    }
    if ( files[ 0 ].IsNULLOrEmpty() && files[ 1 ].IsNULLOrEmpty() )
        return;

    // glTF: G roughness, B metallic
    CORE::CString::StringVector sources;
    GUCEF::vector< ASSETCONVERTER::CTextureOperation > operations;
    Int32 packSources[ 4 ] = { -1, -1, -1, -1 };
    UInt32 packChannels[ 4 ] = { 0, 0, 0, 0 };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( files[ i ].IsNULLOrEmpty() )
            continue;
        Int32 sourceIndex = -1;
        for ( size_t s=0; s<sources.size(); ++s )
            if ( sources[ s ] == files[ i ] )
                sourceIndex = (Int32) s;
        if ( sourceIndex < 0 )
        {
            sources.push_back( files[ i ] );
            sourceIndex = (Int32) sources.size() - 1;
        }
        packSources[ 1 + i ] = sourceIndex;
        packChannels[ 1 + i ] = (UInt32) channels[ i ];
    }
    operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( packSources, packChannels ) );
    const Int32 index = AddDerivedTexture( sources, operations, ASSETCONVERTER::CVfsPaths::StemOf( sources[ 0 ] ) + "_metallicRoughness" );
    if ( index >= 0 )
        material.m_metallicRoughnessTexture = ASSETCONVERTER::CAssetTextureReference( index );
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::ConvertOcclusion( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    CUsdValue value;
    CORE::CString layerIdentifier;
    CUsdPrim source;
    CORE::CString output;
    if ( !ResolveInput( shader, "occlusion", value, layerIdentifier, source, output ) || !source.IsValid() )
        return;
    CORE::CString id;
    CUsdAttributeReader::GetText( source, "info:id", id );
    if ( id != "UsdUVTexture" )
        return;
    ASSETCONVERTER::CAssetTextureReference reference;
    CORE::CString file;
    Int32 channel = -1;
    Float32 scale[ 4 ];
    Float32 bias[ 4 ];
    if ( !ReadTexture( source, output, ASSETCONVERTER::TEXTUREUSAGE_MASK, reference, file, channel, scale, bias ) )
        return;
    if ( channel <= 0 )
    {
        material.m_occlusionTexture = reference;
        return;
    }
    // the occlusion is in another channel than R: a texture that has it in R
    CORE::CString::StringVector sources;
    sources.push_back( file );
    GUCEF::vector< ASSETCONVERTER::CTextureOperation > operations;
    const Int32 packSources[ 4 ] = { 0, -1, -1, -1 };
    const UInt32 packChannels[ 4 ] = { (UInt32) channel, 0, 0, 0 };
    operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( packSources, packChannels ) );
    const Int32 index = AddDerivedTexture( sources, operations, ASSETCONVERTER::CVfsPaths::StemOf( file ) + "_occlusion" );
    material.m_occlusionTexture = ASSETCONVERTER::CAssetTextureReference( index, reference.texCoord );
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::ConvertOpacity( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& diffuseFile )
{GUCEF_TRACE;

    Float64 threshold = 0;
    CUsdValue value;
    CORE::CString layerIdentifier;
    CUsdPrim source;
    CORE::CString output;
    if ( ResolveInput( shader, "opacityThreshold", value, layerIdentifier, source, output ) && !source.IsValid() && value.GetNumberCount() > 0 )
        threshold = value.GetReal( 0 );

    bool translucent = false;
    source = CUsdPrim();
    if ( ResolveInput( shader, "opacity", value, layerIdentifier, source, output ) )
    {
        if ( !source.IsValid() )
        {
            if ( value.GetNumberCount() > 0 )
            {
                material.m_baseColorFactor[ 3 ] = (Float32) value.GetReal( 0 );
                translucent = value.GetReal( 0 ) < 1.0;
            }
        }
        else
        {
            translucent = true;
            ASSETCONVERTER::CAssetTextureReference reference;
            CORE::CString file;
            Int32 channel = -1;
            Float32 scale[ 4 ];
            Float32 bias[ 4 ];
            if ( ReadTexture( source, output, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, reference, file, channel, scale, bias ) )
            {
                if ( file == diffuseFile && 3 == channel )
                    material.m_baseColorFactor[ 3 ] = scale[ 3 ];
                else
                    m_context->Approximated( shader.GetPath().GetText(), "The opacity comes from a texture that is not the alpha channel of the base color texture: the model has the alpha of the base color only, the opacity texture is left out" );
            }
        }
    }
    if ( threshold > 0 )
    {
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_MASK;
        material.m_alphaCutoff = (Float32) threshold;
    }
    else
    if ( translucent )
        material.m_alphaMode = ASSETCONVERTER::ALPHAMODE_BLEND;
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::AddSourceProperties( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material ) const
{GUCEF_TRACE;

    CORE::CString::StringVector properties;
    shader.GetPropertyNames( properties );
    for ( size_t i=0; i<properties.size(); ++i )
    {
        if ( !properties[ i ].StartsWith( "inputs:" ) )
            continue;
        CUsdValue value;
        if ( !shader.GetAttribute( properties[ i ], value ) )
            continue;
        const CORE::CString name = properties[ i ].SubstrFromRange( 7, properties[ i ].Length() );
        if ( CUsdValue::KIND_NUMERIC == value.GetKind() && !value.IsArray() && 1 == value.GetTupleSize() && value.GetNumberCount() > 0 )
            material.m_source.properties.SetAttribute( name, (Float32) value.GetReal( 0 ) );
        else
        if ( CUsdValue::KIND_NUMERIC == value.GetKind() && !value.IsArray() && 3 == value.GetTupleSize() )
        {
            material.m_source.properties.SetAttribute( name + "R", (Float32) value.GetReal( 0 ) );
            material.m_source.properties.SetAttribute( name + "G", (Float32) value.GetReal( 1 ) );
            material.m_source.properties.SetAttribute( name + "B", (Float32) value.GetReal( 2 ) );
        }
        else
        if ( CUsdValue::KIND_TOKEN == value.GetKind() || CUsdValue::KIND_STRING == value.GetKind() || CUsdValue::KIND_ASSET_PATH == value.GetKind() )
            material.m_source.properties.SetAttribute( name, value.GetString() );
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdShadeReader::ConvertPreviewSurface( const CUsdPrim& shader, ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    // the base color: factor and texture
    Float32 diffuse[ 3 ] = { 1, 1, 1 };
    CORE::CString diffuseFile;
    ReadColourInput( shader, "diffuseColor", diffuse, 3, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_baseColorTexture, &diffuseFile );
    material.m_baseColorFactor[ 0 ] = diffuse[ 0 ];
    material.m_baseColorFactor[ 1 ] = diffuse[ 1 ];
    material.m_baseColorFactor[ 2 ] = diffuse[ 2 ];
    // UsdPreviewSurface has a default diffuse color of 0.18 when nothing is authored
    CUsdValue probe;
    CORE::CString probeLayer;
    CUsdPrim probeSource;
    CORE::CString probeOutput;
    const bool diffuseAuthored = ResolveInput( shader, "diffuseColor", probe, probeLayer, probeSource, probeOutput );
    if ( !diffuseAuthored )
        material.m_baseColorFactor[ 0 ] = material.m_baseColorFactor[ 1 ] = material.m_baseColorFactor[ 2 ] = 0.18f;

    material.m_metallicFactor = 0.0f;
    material.m_roughnessFactor = 0.5f;
    ConvertMetallicRoughness( shader, material );
    ConvertOcclusion( shader, material );

    Float32 emissive[ 3 ] = { 0, 0, 0 };
    ReadColourInput( shader, "emissiveColor", emissive, 3, ASSETCONVERTER::TEXTUREUSAGE_COLOUR, material.m_emissiveTexture );
    material.m_emissiveFactor[ 0 ] = emissive[ 0 ];
    material.m_emissiveFactor[ 1 ] = emissive[ 1 ];
    material.m_emissiveFactor[ 2 ] = emissive[ 2 ];

    Float32 normalScale[ 3 ] = { 1, 1, 1 };
    ReadColourInput( shader, "normal", normalScale, 3, ASSETCONVERTER::TEXTUREUSAGE_NORMAL, material.m_normalTexture );
    material.m_normalTexture.scale = 1.0f;

    ConvertOpacity( shader, material, diffuseFile );

    CUsdValue value;
    CORE::CString layerIdentifier;
    CUsdPrim source;
    CORE::CString output;
    if ( ResolveInput( shader, "ior", value, layerIdentifier, source, output ) && !source.IsValid() && value.GetNumberCount() > 0 && 1.5 != value.GetReal( 0 ) )
    {
        CORE::CDataNode* ior = material.m_extensions.AddChild( "KHR_materials_ior", GUCEF_DATATYPE_OBJECT );
        ior->SetAttribute( "ior", (Float32) value.GetReal( 0 ) );
    }
    Float32 clearcoat = 0;
    Float32 clearcoatRoughness = 0.01f;
    if ( ResolveInput( shader, "clearcoat", value, layerIdentifier, source, output ) && !source.IsValid() && value.GetNumberCount() > 0 )
        clearcoat = (Float32) value.GetReal( 0 );
    if ( ResolveInput( shader, "clearcoatRoughness", value, layerIdentifier, source, output ) && !source.IsValid() && value.GetNumberCount() > 0 )
        clearcoatRoughness = (Float32) value.GetReal( 0 );
    if ( clearcoat > 0 )
    {
        CORE::CDataNode* coat = material.m_extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
        coat->SetAttribute( "clearcoatFactor", clearcoat );
        coat->SetAttribute( "clearcoatRoughnessFactor", clearcoatRoughness );
    }
    bool useSpecular = false;
    if ( ResolveInput( shader, "useSpecularWorkflow", value, layerIdentifier, source, output ) && !source.IsValid() && value.GetNumberCount() > 0 )
        useSpecular = 0 != value.GetInt( 0 );
    if ( useSpecular )
    {
        m_context->Approximated( shader.GetPath().GetText(), "The material uses the specular workflow of UsdPreviewSurface: the model has the metallic workflow, the specular color is left out" );
    }
    if ( ResolveInput( shader, "displacement", value, layerIdentifier, source, output ) && ( source.IsValid() || ( value.GetNumberCount() > 0 && 0.0 != value.GetReal( 0 ) ) ) )
        m_context->Skipped( shader.GetPath().GetText(), "The displacement of the material is not converted" );
}

/*-------------------------------------------------------------------------*/

Int32
CUsdShadeReader::ReadMaterial( const CORE::CString& materialPath )
{GUCEF_TRACE;

    CUsdPrim material;
    if ( !m_context->GetStage().GetPrim( CUsdPath( materialPath ), material ) )
    {
        m_context->Warning( materialPath, "The material that is bound is not part of the stage: the surface has no material" );
        return -1;
    }
    const CORE::CString key = material.GetSourcePath().GetText();
    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_MATERIAL, key );
    if ( known >= 0 )
        return known;

    ASSETCONVERTER::CAssetMaterial result;
    result.m_name = material.GetName();
    CUsdPrim shader;
    if ( !FindSurfaceShader( material, shader ) )
    {
        m_context->Skipped( materialPath, "The material has no surface shader that is converted: it has the defaults of the model" );
        result.m_source.shaderName = "USD/none";
    }
    else
    {
        CORE::CString id;
        CUsdAttributeReader::GetText( shader, "info:id", id );
        result.m_source.shaderName = "USD/" + id;
        AddSourceProperties( shader, result );
        if ( id == "UsdPreviewSurface" )
            ConvertPreviewSurface( shader, result );
        else
            m_context->Skipped( materialPath, "The shader " + id + " is not converted (UsdPreviewSurface is): the material has the defaults of the model, the inputs of the shader are kept in its source" );
    }
    m_context->GetScene().m_materials.push_back( result );
    const Int32 index = (Int32) m_context->GetScene().m_materials.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_MATERIAL, key, index );
    return index;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
