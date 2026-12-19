/*
 *  assetcookerOGRECOMMON: Makes the files of the impostor level of a mesh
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
#include <algorithm>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#include "assetcookerOGRECOMMON_CImpostorCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CImpostorBaker::SMap::EWrap
ToWrap( IMAGE::TWrapMode mode )
{
    switch ( mode )
    {
        case IMAGE::WRAPMODE_CLAMP : return CImpostorBaker::SMap::WRAP_CLAMP;
        case IMAGE::WRAPMODE_MIRROR : return CImpostorBaker::SMap::WRAP_MIRROR;
        default : return CImpostorBaker::SMap::WRAP_REPEAT;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorCook::SSettings::SSettings( void )
    : enabled( false )
    , minRadius( 2.0f )
    , screenRelativeHeight( 0.1f )
    , framesPerSide( 8 )
    , atlasSize( 1024 )
    , mapping( SFX::CImpostorMath::MAPPING_HEMI_OCTAHEDRAL )
    , dilation( 4 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::SSettings::Read( const CORE::CDataNode& lodSettings, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* node = lodSettings.FindChild( "impostor" );
    if ( GUCEF_NULL == node )
        return true;
    enabled = node->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled );
    minRadius = node->GetAttributeValueOrChildValueByName( "minRadius" ).AsFloat32( minRadius );
    screenRelativeHeight = node->GetAttributeValueOrChildValueByName( "screenRelativeHeight" ).AsFloat32( screenRelativeHeight );
    framesPerSide = node->GetAttributeValueOrChildValueByName( "framesPerSide" ).AsUInt32( framesPerSide );
    atlasSize = node->GetAttributeValueOrChildValueByName( "atlasSize" ).AsUInt32( atlasSize );
    dilation = node->GetAttributeValueOrChildValueByName( "dilation" ).AsUInt32( dilation );
    const CORE::CString mappingName = node->GetAttributeValueOrChildValueByName( "mapping" ).AsString();
    if ( !mappingName.IsNULLOrEmpty() && !SFX::CImpostorMath::ParseMapping( mappingName, mapping ) )
    {
        problem = "the impostor mapping \"" + mappingName + "\" is not known (known: hemiOctahedral, octahedral)";
        return false;
    }
    if ( framesPerSide < 1 || atlasSize < framesPerSide || 0 != atlasSize % framesPerSide )
    {
        problem = "the impostor atlas size " + CORE::UInt32ToString( atlasSize ) + " is not a multiple of the " + CORE::UInt32ToString( framesPerSide ) + " frames per side";
        return false;
    }
    if ( !( screenRelativeHeight > 0.0f ) || minRadius < 0.0f )
    {
        problem = "the impostor screenRelativeHeight must be above 0 and the minRadius at least 0";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CImpostorCook::CImpostorCook( const ASSETCONVERTER::CAssetScene& scene, COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourceName )
    : m_scene( scene )
    , m_names( names )
    , m_textures( textures )
    , m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_resourcePath( resourcePath )
    , m_sourceName( sourceName )
    , m_report( report )
    , m_settings()
    , m_codec( CDataObjectCook::DefaultCodec )
    , m_addFile( GUCEF_NULL )
    , m_addFileContext( GUCEF_NULL )
    , m_addReference( GUCEF_NULL )
    , m_addReferenceContext( GUCEF_NULL )
    , m_images()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorCook::~CImpostorCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CImpostorCook::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

const CImpostorCook::SSettings&
CImpostorCook::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CImpostorCook::SetCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_codec = codec;
}

/*-------------------------------------------------------------------------*/

void
CImpostorCook::SetFileSink( TFileCallback callback, void* context )
{GUCEF_TRACE;

    m_addFile = callback;
    m_addFileContext = context;
}

/*-------------------------------------------------------------------------*/

void
CImpostorCook::SetReferenceSink( TReferenceCallback callback, void* context )
{GUCEF_TRACE;

    m_addReference = callback;
    m_addReferenceContext = context;
}

/*-------------------------------------------------------------------------*/

Float32
CImpostorCook::GetBoundingRadius( const ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    Float32 minimum[ 3 ] = { 0, 0, 0 }, maximum[ 3 ] = { 0, 0, 0 };
    bool first = true;
    bool triangles = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        triangles = triangles || subMesh.indices.size() >= 3;
        for ( size_t v=0; v+2<subMesh.positions.size(); v+=3 )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 p = subMesh.positions[ v+c ];
                if ( first || p < minimum[ c ] ) minimum[ c ] = p;
                if ( first || p > maximum[ c ] ) maximum[ c ] = p;
            }
            first = false;
        }
    }
    if ( !triangles )
        return 0.0f;
    const Float32 dx = maximum[ 0 ] - minimum[ 0 ], dy = maximum[ 1 ] - minimum[ 1 ], dz = maximum[ 2 ] - minimum[ 2 ];
    return 0.5f * sqrtf( dx * dx + dy * dy + dz * dz );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CConversionReport&
CImpostorCook::GetReport( void )
{GUCEF_TRACE;

    return m_report;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::LoadImage( const ASSETCONVERTER::CAssetTextureReference& reference, CImpostorBaker::SImage& image, CImpostorBaker::SMap& map, const CORE::CString& materialName, CORE::CString& problem )
{GUCEF_TRACE;

    image = CImpostorBaker::SImage();
    if ( !reference.IsUsed() )
        return true;
    if ( reference.textureIndex < 0 || (size_t) reference.textureIndex >= m_scene.textures.size() )
        return true;
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.textures[ reference.textureIndex ];
    if ( texture.IsCube() )
    {
        problem = "the material " + materialName + " uses the cube texture " + texture.name + ", which has no texture coordinates to bake";
        return false;
    }
    if ( reference.texCoord >= ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
    {
        problem = "the material " + materialName + " reads " + texture.name + " with the UV set " + CORE::UInt32ToString( reference.texCoord ) + ", which a mesh does not have";
        return false;
    }
    map.uvSet = reference.texCoord;
    map.hasTransform = reference.hasTransform;
    map.offset[ 0 ] = reference.offset[ 0 ]; map.offset[ 1 ] = reference.offset[ 1 ];
    map.tiling[ 0 ] = reference.tiling[ 0 ]; map.tiling[ 1 ] = reference.tiling[ 1 ];
    map.rotation = reference.rotation;
    map.wrapS = ToWrap( texture.wrapS );
    map.wrapT = ToWrap( texture.wrapT );
    if ( texture.missing || texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
        return true;    // the material is cooked without the texture, so is its impostor

    TImageMap::const_iterator known = m_images.find( reference.textureIndex );
    if ( known != m_images.end() )
    {
        image = (*known).second;
        return true;
    }
    IMAGE::TPixelMapPtr picture;
    CORE::CString why;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( ASSETCONVERTER::CVfsPaths::Normalize( texture.sources[ 0 ] ), picture, why ) || picture.IsNULL() )
    {
        m_report.AddWarning( m_sourceName, texture.name, "the picture cannot be read for the impostor (" + why + "): the impostor is baked without it" );
        return true;
    }
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    if ( GUCEF::DATATYPE_UINT8 != picture->GetPixelComponentDataType() || ( 1 != channels && 3 != channels && 4 != channels ) || 0 == picture->GetPixelCount() )
    {
        problem = "the picture of " + texture.name + " has no 8 bit channels in the order red green blue (alpha) or grey";
        return false;
    }
    image.width = picture->GetWidthInPixels();
    image.height = picture->GetHeightInPixels();
    image.rgba.resize( (size_t) image.width * image.height * 4 );
    const UInt8* source = static_cast< const UInt8* >( picture->GetDataPtr() );
    for ( size_t p=0; p<(size_t) image.width * image.height; ++p )
    {
        const UInt8* in = source + p * channels;
        UInt8* out = &image.rgba[ p * 4 ];
        out[ 0 ] = in[ 0 ];
        out[ 1 ] = channels >= 3 ? in[ 1 ] : in[ 0 ];
        out[ 2 ] = channels >= 3 ? in[ 2 ] : in[ 0 ];
        out[ 3 ] = 4 == channels ? in[ 3 ] : 255;
    }
    m_images[ reference.textureIndex ] = image;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::MakeSurfaces( const ASSETCONVERTER::CAssetMesh& mesh, CImpostorBaker::TSurfaceVector& surfaces, bool& lit, CORE::CString& problem )
{GUCEF_TRACE;

    surfaces.clear();
    bool anyLit = false, anyUnlit = false, notCarried = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        CImpostorBaker::SSurface surface;
        const UInt32 vertexCount = (UInt32) ( subMesh.positions.size() / 3 );
        surface.useVertexColours = subMesh.HasBaseColourTint() && vertexCount > 0 && subMesh.colours.size() >= (size_t) vertexCount * 3;
        const Int32 index = subMesh.materialIndex;
        if ( index >= 0 && (size_t) index < m_scene.materials.size() )
        {
            const ASSETCONVERTER::CAssetMaterial& material = m_scene.materials[ index ];
            if ( GUCEF_NULL != material.extensions.FindChild( "GUCEF_material_graph" ) )
            {
                problem = "the material " + material.name + " of sub mesh " + CORE::UInt32ToString( (UInt32) s ) + " is a material graph, which has no fixed base colour to bake";
                return false;
            }
            if ( ASSETCONVERTER::CAssetMaterial::DOMAIN_SURFACE != material.domain )
            {
                problem = "the material " + material.name + " of sub mesh " + CORE::UInt32ToString( (UInt32) s ) + " is not a surface material";
                return false;
            }
            for ( UInt32 c=0; c<4; ++c )
                surface.baseColourFactor[ c ] = material.baseColorFactor[ c ];
            surface.alphaMasked = ASSETCONVERTER::ALPHAMODE_MASK == material.alphaMode;
            surface.alphaBlended = ASSETCONVERTER::ALPHAMODE_BLEND == material.alphaMode;
            surface.alphaCutoff = material.alphaCutoff;
            surface.doubleSided = material.doubleSided;
            const Float32 emissive = std::max( material.emissiveFactor[ 0 ], std::max( material.emissiveFactor[ 1 ], material.emissiveFactor[ 2 ] ) ) * material.emissiveStrength;
            surface.hasEmission = !material.unlit && emissive > 0.0f;
            if ( !LoadImage( material.baseColorTexture, surface.baseColour, surface.baseColourMap, material.name, problem ) )
                return false;
            if ( !material.unlit )
            {
                if ( !LoadImage( material.normalTexture, surface.normal, surface.normalMap, material.name, problem ) )
                    return false;
                surface.normalScale = material.normalTexture.scale;
                notCarried = notCarried || material.metallicRoughnessTexture.IsUsed() || material.occlusionTexture.IsUsed() || material.metallicFactor > 0.0f || material.roughnessFactor < 1.0f;
            }
            ( material.unlit ? anyUnlit : anyLit ) = true;
        }
        else
        {
            anyLit = true;
        }
        surfaces.push_back( surface );
    }
    if ( anyLit && anyUnlit )
    {
        problem = "the mesh mixes lit and unlit surfaces: an impostor is either lit with its normal atlas or unlit";
        return false;
    }
    lit = !anyUnlit;
    if ( notCarried )
        m_report.AddApproximation( m_sourceName, mesh.name, "the impostor is lit per pixel from base colour and normal: the metallic, roughness and occlusion of the materials are not carried" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::WriteQuad( UInt32 meshIndex, const CORE::CString& quadName, const CORE::CString& materialName, const CImpostorBaker::SResult& result, const CORE::CString::StringVector& references )
{GUCEF_TRACE;

    // one quad in the plane through the centre: the shader of the impostor replaces its corners, the texture coordinates place them
    ASSETCONVERTER::CAssetScene quadScene;
    ASSETCONVERTER::CAssetMesh quad;
    quad.name = m_scene.meshes[ meshIndex ].name;
    ASSETCONVERTER::CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
    for ( UInt32 c=0; c<4; ++c )
    {
        subMesh.positions.push_back( result.centre.x + corners[ c ][ 0 ] * result.radius );
        subMesh.positions.push_back( result.centre.y + corners[ c ][ 1 ] * result.radius );
        subMesh.positions.push_back( result.centre.z );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        subMesh.uvSets[ 0 ].push_back( 0.5f + 0.5f * corners[ c ][ 0 ] );
        subMesh.uvSets[ 0 ].push_back( 0.5f - 0.5f * corners[ c ][ 1 ] );
    }
    const UInt32 indices[ 6 ] = { 0, 3, 2, 0, 2, 1 };
    for ( UInt32 i=0; i<6; ++i )
        subMesh.indices.push_back( indices[ i ] );
    subMesh.materialIndex = 0;
    quad.subMeshes.push_back( subMesh );
    quadScene.meshes.push_back( quad );

    const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( m_profileDir, COutputNames::ToOutputPath( quadName, m_resourcePath ) );
    if ( !SaveQuad( quadScene, quadName, materialName, result, path ) )
        return false;
    m_addReference( m_addReferenceContext, quadName, references );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::WriteAtlas( const CImpostorBaker::TPixelMapPtrVector& levels, bool isNormal, const CORE::CString& format, const CORE::CString& label, CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    if ( format.IsNULLOrEmpty() )
        return CImpostorBaker::WriteLevels( levels, !isNormal, file );
    const ASSETCONVERTER::CCookProfile& profile = m_textures.GetProfile();
    ASSETCONVERTER::CTextureEncodeSettings settings;
    settings.format = format;
    settings.container = ASSETCONVERTER::CTextureEncoder::GetContainer( format, profile.container );
    settings.quality = profile.textureQuality;
    settings.colourSpace = isNormal ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
    settings.content = isNormal ? IMAGE::IMAGECONTENT_NORMALMAP : IMAGE::IMAGECONTENT_COLOUR;
    CORE::CString problem;
    if ( ASSETCONVERTER::CTextureEncoder::EncodeLevels( levels, settings, file, problem ) )
        return true;
    m_report.AddError( m_sourceName, label, "the impostor atlas cannot be compressed: " + problem );
    return false;
}

/*-------------------------------------------------------------------------*/

CImpostorCook::EOutcome
CImpostorCook::Cook( UInt32 meshIndex, const CORE::CString& meshName, CORE::CString& impostorMesh )
{GUCEF_TRACE;

    impostorMesh.Clear();
    if ( !m_settings.enabled || meshIndex >= m_scene.meshes.size() )
        return OUTCOME_SKIPPED;
    const ASSETCONVERTER::CAssetMesh& mesh = m_scene.meshes[ meshIndex ];
    const Float32 radius = GetBoundingRadius( mesh );
    if ( !( radius > 0.0f ) || radius < m_settings.minRadius )
        return OUTCOME_SKIPPED;
    if ( GUCEF_NULL == m_addFile || GUCEF_NULL == m_addReference )
        return OUTCOME_FAILED;
    const CORE::CString label = mesh.name.IsNULLOrEmpty() ? meshName : mesh.name;
    if ( !ASSETCONVERTER::CDataFileCodec::IsCodecAvailable( CORE::CString( "x." ) + m_codec ) )
    {
        m_report.AddError( m_sourceName, label, "the data node codec \"" + m_codec + "\" of the setting " + CDataObjectCook::CodecSetting + " is not registered: the impostor definition cannot be written" );
        return OUTCOME_FAILED;
    }

    CImpostorBaker::TSurfaceVector surfaces;
    bool lit = true;
    CORE::CString problem;
    if ( !MakeSurfaces( mesh, surfaces, lit, problem ) )
    {
        m_report.AddSkipped( m_sourceName, label, "no impostor: " + problem );
        return OUTCOME_SKIPPED;
    }
    CImpostorBaker::SSettings settings;
    settings.framesPerSide = m_settings.framesPerSide;
    settings.atlasSize = m_settings.atlasSize;
    settings.mapping = m_settings.mapping;
    settings.dilation = m_settings.dilation;
    CImpostorBaker baker;
    CImpostorBaker::SResult result;
    if ( !baker.Bake( mesh, surfaces, settings, result, problem ) )
    {
        m_report.AddSkipped( m_sourceName, label, "no impostor: " + problem );
        return OUTCOME_SKIPPED;
    }

    const CORE::CString base = mesh.name.IsNULLOrEmpty() ? "mesh" + CORE::UInt32ToString( meshIndex ) : mesh.name;
    const CORE::CString indexText = CORE::UInt32ToString( meshIndex );
    // the shader reads the three components of the normal. A size that is not made of whole blocks stays as it is
    const ASSETCONVERTER::CCookProfile& profile = m_textures.GetProfile();
    CORE::CString albedoFormat, normalFormat;
    if ( 0 == result.atlasSize % 4 )
    {
        if ( !m_textures.CanCompress( ASSETCONVERTER::TEXTUREUSAGE_COLOUR, ASSETCONVERTER::CTextureCooker::READER_OPACITY, true, albedoFormat, m_report ) )
            albedoFormat.Clear();
        if ( lit && !m_textures.CanCompress( ASSETCONVERTER::TEXTUREUSAGE_NORMAL, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, true, normalFormat, m_report ) )
            normalFormat.Clear();
    }
    const CORE::CString albedoExtension = albedoFormat.IsNULLOrEmpty() ? CORE::CString( "dds" ) : ASSETCONVERTER::CTextureEncoder::GetContainer( albedoFormat, profile.container );
    const CORE::CString normalExtension = normalFormat.IsNULLOrEmpty() ? CORE::CString( "dds" ) : ASSETCONVERTER::CTextureEncoder::GetContainer( normalFormat, profile.container );
    const CORE::CString albedoName = m_names.MakeFileName( base + "_impostor_albedo", albedoExtension, "impostor_albedo" + indexText );
    const CORE::CString normalName = lit ? m_names.MakeFileName( base + "_impostor_normal", normalExtension, "impostor_normal" + indexText ) : CORE::CString::Empty;
    const CORE::CString definitionName = m_names.MakeFileName( base + "_impostor", "gupimpostor." + m_codec, "impostor" + indexText );
    const CORE::CString scriptName = m_names.MakeFileName( base + "_impostor", GetMaterialExtension(), "impostor" + indexText );
    const CORE::CString quadName = m_names.MakeFileName( base + "_impostor", "mesh", "impostor" + indexText );
    const CORE::CString materialName = m_names.MakeMaterialName( base + ".impostor", "impostor" + indexText, "impostor:" + indexText );

    CORE::CDynamicBuffer albedoBytes, normalBytes;
    CImpostorBaker::TPixelMapPtrVector albedoLevels, normalLevels;
    const UInt32 levelCount = profile.generateMips ? CImpostorBaker::GetLevelCount( result.atlasSize, result.framesPerSide ) : 1;
    if ( !CImpostorBaker::MakeLevels( result, levelCount, albedoLevels, normalLevels ) || !WriteAtlas( albedoLevels, false, albedoFormat, label, albedoBytes ) ||
         ( lit && !WriteAtlas( normalLevels, true, normalFormat, label, normalBytes ) ) )
    {
        m_report.AddError( m_sourceName, label, "the impostor atlases cannot be made into texture files" );
        return OUTCOME_FAILED;
    }
    CORE::CString::StringVector none, atlasFiles, definitionFiles, scriptFiles;
    atlasFiles.push_back( albedoName );
    if ( lit )
        atlasFiles.push_back( normalName );
    definitionFiles.push_back( definitionName );
    scriptFiles.push_back( definitionName );
    SFX::CImpostorDefinition definition = CImpostorBaker::MakeDefinition( result, base + "_impostor", albedoName, normalName );
    CORE::CDataNode document;
    CORE::CDynamicBuffer definitionBytes( 4096, true );
    if ( !definition.IsValid( problem ) || !definition.Serialize( document ) || !ASSETCONVERTER::CDataFileCodec::ToBuffer( document, definitionName, definitionBytes ) )
    {
        m_report.AddError( m_sourceName, definitionName, "the impostor definition cannot be made: " + problem );
        return OUTCOME_FAILED;
    }
    const CORE::CString script = MakeMaterial( materialName, definitionName, lit, result.blended );
    CORE::CDynamicBuffer scriptBytes;
    scriptBytes.CopyFrom( script.ByteSize() > 0 ? script.ByteSize() - 1 : 0, script.C_String() );
    if ( !m_addFile( m_addFileContext, albedoName, albedoBytes, none ) ||
         ( lit && !m_addFile( m_addFileContext, normalName, normalBytes, none ) ) ||
         !m_addFile( m_addFileContext, definitionName, definitionBytes, atlasFiles ) ||
         !m_addFile( m_addFileContext, scriptName, scriptBytes, scriptFiles ) )
        return OUTCOME_FAILED;
    CORE::CString::StringVector quadFiles;
    quadFiles.push_back( scriptName );
    if ( !WriteQuad( meshIndex, quadName, materialName, result, quadFiles ) )
    {
        m_report.AddError( m_sourceName, quadName, "the impostor quad cannot be written" );
        return OUTCOME_FAILED;
    }
    m_report.AddInfo( m_sourceName, label, "impostor of " + CORE::UInt32ToString( settings.framesPerSide ) + "x" + CORE::UInt32ToString( settings.framesPerSide ) + " frames in " +
                      CORE::UInt32ToString( settings.atlasSize ) + " texel atlases (" + ( lit ? "lit" : "unlit" ) + ( result.blended ? ", alpha blended" : "" ) + "), sphere radius " + CORE::FloatToString( result.radius ) );
    impostorMesh = quadName;
    return OUTCOME_MADE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
