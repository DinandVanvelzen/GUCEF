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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#include "AssetConverterLib_CFoliageClusterBuilder.h"
#define ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECLUSTERBUILDER_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImpostorCook::SSettings::SSettings( void )
    : enabled( true )
    , isForTreesOnly( true )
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
    const CORE::CVariant enabledValue = node->GetAttributeValueOrChildValueByName( "enabled" );
    if ( enabledValue.IsInitialized() )
    {
        enabled = enabledValue.AsBool( enabled );
        isForTreesOnly = false;
    }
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
    , m_surfaces()
    , m_trees( scene.m_meshes.size(), 0 )
{GUCEF_TRACE;

    m_surfaces.SetUsesMipmaps( false );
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
    m_trees.assign( m_scene.m_meshes.size(), 0 );
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::IsTree( UInt32 meshIndex )
{GUCEF_TRACE;

    if ( meshIndex >= m_scene.m_meshes.size() )
        return false;
    // a cook can add meshes to its scene
    if ( meshIndex >= m_trees.size() )
        m_trees.resize( m_scene.m_meshes.size(), 0 );
    if ( 0 == m_trees[ meshIndex ] )
    {
        ASSETCONVERTER::CFoliageClusterBuilder::TBoolVector isFoliage;
        m_trees[ meshIndex ] = ASSETCONVERTER::CFoliageClusterBuilder::FindFoliage( m_scene, m_scene.m_meshes[ meshIndex ], m_settings.minRadius, isFoliage ) ? 2 : 1;
    }
    return 2 == m_trees[ meshIndex ];
}

/*-------------------------------------------------------------------------*/

bool
CImpostorCook::IsWanted( UInt32 meshIndex )
{GUCEF_TRACE;

    return m_settings.enabled && ( !m_settings.isForTreesOnly || IsTree( meshIndex ) );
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
        triangles = triangles || subMesh.m_indices.size() >= 3;
        for ( size_t v=0; v+2<subMesh.m_positions.size(); v+=3 )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 p = subMesh.m_positions[ v+c ];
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
CImpostorCook::MakeSurfaces( const ASSETCONVERTER::CAssetMesh& mesh, bool& lit, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_surfaces.SetMesh( m_scene, mesh, m_report, problem, CImpostorBaker::SurfaceMaps ) )
        return false;
    bool anyLit = false, anyUnlit = false, notCarried = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const Int32 index = mesh.subMeshes[ s ].m_materialIndex;
        if ( index < 0 || (size_t) index >= m_scene.m_materials.size() )
        {
            anyLit = true;
            continue;
        }
        const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ index ];
        ( material.m_unlit ? anyUnlit : anyLit ) = true;
        notCarried = notCarried || ( !material.m_unlit && ( material.m_metallicRoughnessTexture.IsUsed() || material.m_occlusionTexture.IsUsed() || material.m_metallicFactor > 0.0f || material.m_roughnessFactor < 1.0f ) );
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
    quad.name = m_scene.m_meshes[ meshIndex ].name;
    ASSETCONVERTER::CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { -1, 1 }, { 1, 1 }, { 1, -1 }, { -1, -1 } };
    for ( UInt32 c=0; c<4; ++c )
    {
        subMesh.m_positions.push_back( result.centre.x + corners[ c ][ 0 ] * result.radius );
        subMesh.m_positions.push_back( result.centre.y + corners[ c ][ 1 ] * result.radius );
        subMesh.m_positions.push_back( result.centre.z );
        subMesh.m_normals.push_back( 0.0f ); subMesh.m_normals.push_back( 0.0f ); subMesh.m_normals.push_back( 1.0f );
        subMesh.m_uvSets[ 0 ].push_back( 0.5f + 0.5f * corners[ c ][ 0 ] );
        subMesh.m_uvSets[ 0 ].push_back( 0.5f - 0.5f * corners[ c ][ 1 ] );
    }
    const UInt32 indices[ 6 ] = { 0, 3, 2, 0, 2, 1 };
    for ( UInt32 i=0; i<6; ++i )
        subMesh.m_indices.push_back( indices[ i ] );
    subMesh.m_materialIndex = 0;
    quad.subMeshes.push_back( subMesh );
    quadScene.m_meshes.push_back( quad );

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
    settings.m_format = format;
    settings.m_container = ASSETCONVERTER::CTextureEncoder::GetContainer( format, profile.m_container );
    settings.m_quality = profile.m_textureQuality;
    settings.m_colourSpace = isNormal ? IMAGE::COLOURSPACE_LINEAR : IMAGE::COLOURSPACE_SRGB;
    settings.m_content = isNormal ? IMAGE::IMAGECONTENT_NORMALMAP : IMAGE::IMAGECONTENT_COLOUR;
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
    if ( !IsWanted( meshIndex ) || meshIndex >= m_scene.m_meshes.size() )
        return OUTCOME_SKIPPED;
    const ASSETCONVERTER::CAssetMesh& mesh = m_scene.m_meshes[ meshIndex ];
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

    bool lit = true;
    CORE::CString problem;
    if ( !MakeSurfaces( mesh, lit, problem ) )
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
    if ( !baker.Bake( m_surfaces, settings, result, problem ) )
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
    const CORE::CString albedoExtension = albedoFormat.IsNULLOrEmpty() ? CORE::CString( "dds" ) : ASSETCONVERTER::CTextureEncoder::GetContainer( albedoFormat, profile.m_container );
    const CORE::CString normalExtension = normalFormat.IsNULLOrEmpty() ? CORE::CString( "dds" ) : ASSETCONVERTER::CTextureEncoder::GetContainer( normalFormat, profile.m_container );
    const CORE::CString albedoName = m_names.MakeFileName( base + "_impostor_albedo", albedoExtension, "impostor_albedo" + indexText );
    const CORE::CString normalName = lit ? m_names.MakeFileName( base + "_impostor_normal", normalExtension, "impostor_normal" + indexText ) : CORE::CString::Empty;
    const CORE::CString definitionName = m_names.MakeFileName( base + "_impostor", "gupimpostor." + m_codec, "impostor" + indexText );
    const CORE::CString scriptName = m_names.MakeFileName( base + "_impostor", GetMaterialExtension(), "impostor" + indexText );
    const CORE::CString quadName = m_names.MakeFileName( base + "_impostor", "mesh", "impostor" + indexText );
    const CORE::CString materialName = m_names.MakeMaterialName( base + ".impostor", "impostor" + indexText, "impostor:" + indexText );

    CORE::CDynamicBuffer albedoBytes, normalBytes;
    CImpostorBaker::TPixelMapPtrVector albedoLevels, normalLevels;
    const UInt32 levelCount = profile.m_generateMips ? CImpostorBaker::GetLevelCount( result.atlasSize, result.framesPerSide ) : 1;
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
