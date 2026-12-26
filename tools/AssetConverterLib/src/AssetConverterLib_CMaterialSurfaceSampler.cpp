/*
 *  AssetConverterLib: reads what the materials of a mesh show at a point of its surface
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#include "gucefIMAGE_CMipChainSettings.h"
#define GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#endif /* GUCEF_IMAGE_CMIPCHAINSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CMaterialSurfaceSampler.h"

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

typedef MATH::TFloat32Vector3D TVector3;

const char* const ReportSource = "MaterialSurfaceSampler";

Float32
SrgbByteToLinear( UInt32 value )
{GUCEF_TRACE;

    const Float32 c = (Float32) value / 255.0f;
    return c <= 0.04045f ? c / 12.92f : powf( ( c + 0.055f ) / 1.055f, 2.4f );
}

TVector3
NormalizedOr( const TVector3& v, const TVector3& fallback )
{GUCEF_TRACE;

    TVector3 unit;
    return v.TryNormalize( unit, 1.0e-12f ) ? unit : fallback;
}

UInt32
WrapIndex( Int32 index, Int32 size, IMAGE::TWrapMode mode )
{GUCEF_TRACE;

    if ( IMAGE::WRAPMODE_CLAMP == mode )
        return (UInt32) ( index < 0 ? 0 : ( index >= size ? size - 1 : index ) );
    if ( IMAGE::WRAPMODE_MIRROR == mode )
    {
        const Int32 period = 2 * size;
        const Int32 m = ( index % period + period ) % period;
        return (UInt32) ( m < size ? m : period - 1 - m );
    }
    return (UInt32) ( ( index % size + size ) % size );
}

/** A tiling of 0 counts as 1 */
Float32
TilingOf( Float32 tiling )
{GUCEF_TRACE;

    return 0.0f != tiling ? tiling : 1.0f;
}

/** The value that a stream of the submesh with 'components' per vertex has at the weights */
TVector3
BlendVectors( const CAssetSubMesh::TFloatVector& stream, UInt32 components, const UInt32 vertex[ 3 ], const Float32 weight[ 3 ] )
{GUCEF_TRACE;

    const Float32* const a = &stream[ (size_t) vertex[ 0 ] * components ];
    const Float32* const b = &stream[ (size_t) vertex[ 1 ] * components ];
    const Float32* const c = &stream[ (size_t) vertex[ 2 ] * components ];
    return TVector3( weight[ 0 ] * a[ 0 ] + weight[ 1 ] * b[ 0 ] + weight[ 2 ] * c[ 0 ],
                     weight[ 0 ] * a[ 1 ] + weight[ 1 ] * b[ 1 ] + weight[ 2 ] * c[ 1 ],
                     weight[ 0 ] * a[ 2 ] + weight[ 1 ] * b[ 2 ] + weight[ 2 ] * c[ 2 ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CMap::CMap( void )
    : picture( -1 )
    , uvSet( 0 )
    , hasTransform( false )
    , rotation( 0.0f )
    , wrapS( IMAGE::WRAPMODE_REPEAT )
    , wrapT( IMAGE::WRAPMODE_REPEAT )
{GUCEF_TRACE;

    offset[ 0 ] = offset[ 1 ] = 0.0f;
    tiling[ 0 ] = tiling[ 1 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::CMap::Transform( Float32& u, Float32& v ) const
{GUCEF_TRACE;

    if ( !hasTransform )
        return;
    // KHR_texture_transform: T * R * S with R = [ cos sin; -sin cos ]
    const Float32 su = u * TilingOf( tiling[ 0 ] ), sv = v * TilingOf( tiling[ 1 ] );
    const Float32 c = cosf( rotation ), s = sinf( rotation );
    u = offset[ 0 ] + c * su + s * sv;
    v = offset[ 1 ] - s * su + c * sv;
}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CSurface::CSurface( void )
    : baseColour()
    , metallicRoughness()
    , normal()
    , occlusion()
    , emission()
    , roughnessFactor( 1.0f )
    , metalnessFactor( 1.0f )
    , normalScale( 1.0f )
    , occlusionStrength( 1.0f )
    , alphaMode( ALPHAMODE_OPAQUE )
    , alphaCutoff( 0.5f )
    , doubleSided( false )
    , useVertexColours( false )
{GUCEF_TRACE;

    baseColourFactor[ 0 ] = baseColourFactor[ 1 ] = baseColourFactor[ 2 ] = baseColourFactor[ 3 ] = 1.0f;
    emissionFactor[ 0 ] = emissionFactor[ 1 ] = emissionFactor[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CHit::CHit( void )
    : subMesh( 0 )
    , triangle( 0 )
    , u( 0.0f )
    , v( 0.0f )
    , footprint( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CSample::CSample( void )
    : opacity( 1.0f )
    , normal( 0.0f, 0.0f, 1.0f )
    , roughness( 1.0f )
    , metalness( 0.0f )
    , occlusion( 1.0f )
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = 1.0f;
    emission[ 0 ] = emission[ 1 ] = emission[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CLevel::CLevel( void )
    : picture()
    , texels( GUCEF_NULL )
    , width( 0 )
    , height( 0 )
    , channels( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CLevel::CLevel( const IMAGE::TPixelMapPtr& map )
    : picture( map )
    , texels( static_cast< const UInt8* >( map->GetDataPtr() ) )
    , width( map->GetWidthInPixels() )
    , height( map->GetHeightInPixels() )
    , channels( map->GetNumberOfChannelsPerPixel() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CPicture::CPicture( void )
    : largest()
    , hasZ( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CCorners::CCorners( void )
    : subMesh( GUCEF_NULL )
    , vertexCount( 0 )
    , edge1( 0.0f, 0.0f, 0.0f )
    , edge2( 0.0f, 0.0f, 0.0f )
{GUCEF_TRACE;

    vertex[ 0 ] = vertex[ 1 ] = vertex[ 2 ] = 0;
    weight[ 0 ] = 1.0f;
    weight[ 1 ] = weight[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CMaterialSurfaceSampler::CCorners::GetFaceNormal( void ) const
{GUCEF_TRACE;

    return NormalizedOr( edge1.Cross( edge2 ), TVector3( 0.0f, 1.0f, 0.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::CCorners::GetUv( UInt32 set, Float32& u, Float32& v ) const
{GUCEF_TRACE;

    if ( set >= CAssetSubMesh::MaxUvSets || subMesh->m_uvSets[ set ].size() < (size_t) vertexCount * 2 )
        return false;
    const CAssetSubMesh::TFloatVector& uvs = subMesh->m_uvSets[ set ];
    const size_t a = (size_t) vertex[ 0 ] * 2, b = (size_t) vertex[ 1 ] * 2, c = (size_t) vertex[ 2 ] * 2;
    u = weight[ 0 ] * uvs[ a ] + weight[ 1 ] * uvs[ b ] + weight[ 2 ] * uvs[ c ];
    v = weight[ 0 ] * uvs[ a+1 ] + weight[ 1 ] * uvs[ b+1 ] + weight[ 2 ] * uvs[ c+1 ];
    return true;
}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::CMaterialSurfaceSampler( void )
    : m_surfaces()
    , m_defaultSurface()
    , m_pictures()
    , m_readPictures()
    , m_mesh( GUCEF_NULL )
    , m_usesMipmaps( true )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<256; ++i )
        m_linear[ i ] = SrgbByteToLinear( i );
}

/*-------------------------------------------------------------------------*/

CMaterialSurfaceSampler::~CMaterialSurfaceSampler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::Clear( void )
{GUCEF_TRACE;

    m_surfaces.clear();
    m_pictures.clear();
    m_readPictures.clear();
    m_mesh = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::SetUsesMipmaps( bool usesMipmaps )
{GUCEF_TRACE;

    m_usesMipmaps = usesMipmaps;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::GetUsesMipmaps( void ) const
{GUCEF_TRACE;

    return m_usesMipmaps;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::LoadMap( const CAssetScene& scene, const CORE::CString& materialName, const CAssetTextureReference& reference, bool isWanted, CMap& map, CConversionReport& report, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !isWanted || !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= scene.m_textures.size() )
        return true;
    const CAssetTexture& texture = scene.m_textures[ reference.textureIndex ];
    if ( texture.IsCube() )
    {
        problem = "the material " + materialName + " uses the cube texture " + texture.m_name + ", which has no texture coordinates to read";
        return false;
    }
    if ( reference.texCoord >= CAssetSubMesh::MaxUvSets )
    {
        problem = "the material " + materialName + " reads " + texture.m_name + " with the UV set " + CORE::UInt32ToString( reference.texCoord ) + ", which a mesh does not have";
        return false;
    }
    map.uvSet = reference.texCoord;
    map.hasTransform = reference.hasTransform;
    for ( UInt32 c=0; c<2; ++c )
    {
        map.offset[ c ] = reference.offset[ c ];
        map.tiling[ c ] = reference.tiling[ c ];
    }
    map.rotation = reference.rotation;
    map.wrapS = texture.m_wrapS;
    map.wrapT = texture.m_wrapT;
    if ( texture.m_missing || texture.m_sources.empty() || texture.m_sources[ 0 ].IsNULLOrEmpty() )
        return true;

    const bool hasOperations = texture.HasTexelOperations();
    const size_t sourceCount = hasOperations ? texture.m_sources.size() : 1;
    CORE::CString key = texture.GetChainKeyText();
    for ( size_t i=0; i<sourceCount; ++i )
        key += "|" + CVfsPaths::Normalize( texture.m_sources[ i ] );
    TPictureIndexMap::const_iterator known = m_readPictures.find( key );
    if ( known != m_readPictures.end() )
    {
        map.picture = (*known).second;
        return true;
    }

    CTextureBaker::TPixelMapVector sources;
    IMAGE::TPixelMapPtr picture;
    CORE::CString why;
    bool isRead = true;
    for ( size_t i=0; i<sourceCount && isRead; ++i )
    {
        IMAGE::TPixelMapPtr source;
        isRead = CTextureBaker::LoadPicture( CVfsPaths::Normalize( texture.m_sources[ i ] ), source, why ) && !source.IsNULL();
        sources.push_back( source );
    }
    if ( isRead && hasOperations )
        isRead = CTextureBaker::ApplyOperations( texture, sources, picture, why ) && !picture.IsNULL();
    else if ( isRead )
        picture = sources[ 0 ];
    if ( isRead && GUCEF::DATATYPE_UINT8 != picture->GetPixelComponentDataType() && !picture->ConvertFormatTo( GUCEF::DATATYPE_UINT8 ) )
    {
        isRead = false;
        why = "its channels cannot be converted to 8 bits";
    }
    if ( isRead )
    {
        map.picture = AddPicture( picture );
        isRead = map.picture >= 0;
        why = "it has no channels in the order red green blue (alpha) or grey";
    }
    if ( isRead )
        m_readPictures[ key ] = map.picture;
    else
        report.AddWarning( ReportSource, texture.m_name, "the picture cannot be read (" + why + "): the surface of " + materialName + " is without it" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::LoadSurface( const CAssetScene& scene, const CAssetSubMesh& subMesh, UInt32 index, UInt32 maps, CSurface& surface, CConversionReport& report, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    surface.useVertexColours = subMesh.HasBaseColourTint() && vertexCount > 0 && subMesh.m_colours.size() >= (size_t) vertexCount * 3;
    if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() )
        return true;
    const CAssetMaterial& material = scene.m_materials[ subMesh.m_materialIndex ];
    if ( GUCEF_NULL != material.m_extensions.FindChild( "GUCEF_material_graph" ) )
    {
        problem = "the material " + material.m_name + " of sub mesh " + CORE::UInt32ToString( index ) + " is a material graph, which has no fixed surface";
        return false;
    }
    if ( CAssetMaterial::DOMAIN_SURFACE != material.m_domain )
    {
        problem = "the material " + material.m_name + " of sub mesh " + CORE::UInt32ToString( index ) + " is not a surface material";
        return false;
    }
    for ( UInt32 c=0; c<4; ++c )
        surface.baseColourFactor[ c ] = material.m_baseColorFactor[ c ];
    surface.alphaMode = material.m_alphaMode;
    surface.alphaCutoff = material.m_alphaCutoff;
    surface.doubleSided = material.m_doubleSided;
    if ( !LoadMap( scene, material.m_name, material.m_baseColorTexture, 0 != ( maps & MAP_COLOUR ), surface.baseColour, report, problem ) )
        return false;
    if ( material.m_unlit )
    {
        surface.metalnessFactor = 0.0f;
        return true;
    }
    surface.roughnessFactor = material.m_roughnessFactor;
    surface.metalnessFactor = material.m_metallicFactor;
    surface.normalScale = material.m_normalTexture.scale;
    surface.occlusionStrength = material.m_occlusionTexture.scale;
    for ( UInt32 c=0; c<3; ++c )
        surface.emissionFactor[ c ] = material.m_emissiveFactor[ c ] * material.m_emissiveStrength;
    return LoadMap( scene, material.m_name, material.m_normalTexture, 0 != ( maps & MAP_NORMAL ), surface.normal, report, problem ) &&
           LoadMap( scene, material.m_name, material.m_metallicRoughnessTexture, 0 != ( maps & MAP_ROUGHNESS_METALNESS ), surface.metallicRoughness, report, problem ) &&
           LoadMap( scene, material.m_name, material.m_occlusionTexture, 0 != ( maps & MAP_OCCLUSION ), surface.occlusion, report, problem ) &&
           LoadMap( scene, material.m_name, material.m_emissiveTexture, 0 != ( maps & MAP_EMISSION ), surface.emission, report, problem );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::SetMesh( const CAssetScene& scene, const CAssetMesh& mesh, CConversionReport& report, CORE::CString& problem, UInt32 maps )
{GUCEF_TRACE;

    m_surfaces.clear();
    if ( !SetGeometry( mesh ) )
    {
        problem = "the mesh has no triangles";
        return false;
    }
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CSurface surface;
        if ( !LoadSurface( scene, mesh.subMeshes[ s ], (UInt32) s, maps, surface, report, problem ) )
        {
            m_surfaces.clear();
            m_mesh = GUCEF_NULL;
            return false;
        }
        AddSurface( surface );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialSurfaceSampler::AddPicture( const IMAGE::TPixelMapPtr& picture )
{GUCEF_TRACE;

    if ( picture.IsNULL() || 0 == picture->GetPixelCount() || GUCEF::DATATYPE_UINT8 != picture->GetPixelComponentDataType() )
        return -1;
    IMAGE::TPixelMapPtr ordered = picture;
    const IMAGE::TPixelStorageFormat format = picture->GetPixelStorageFormat();
    if ( ( IMAGE::PSF_BGR == format && !IMAGE::CChannelOperations::Swizzle( *picture, "RGB", ordered ) ) ||
         ( IMAGE::PSF_BGRA == format && !IMAGE::CChannelOperations::Swizzle( *picture, "RGBA", ordered ) ) )
        return -1;

    CPicture added;
    added.largest = CLevel( ordered );
    const UInt32 channels = added.largest.channels;
    if ( 1 != channels && 3 != channels && 4 != channels )
        return -1;
    const size_t texelCount = (size_t) added.largest.width * added.largest.height;
    added.hasZ = channels < 3;
    for ( size_t i=0; i<texelCount && !added.hasZ; ++i )
        added.hasZ = 0 != added.largest.texels[ i * channels + 2 ];
    m_pictures.push_back( added );
    return (Int32) m_pictures.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::PrepareMap( const CMap& map, EUse use )
{GUCEF_TRACE;

    if ( map.picture < 0 || (size_t) map.picture >= m_pictures.size() )
        return;
    CPicture& picture = m_pictures[ map.picture ];
    TLevelVector& mipmaps = picture.mipmaps[ use ];
    if ( !mipmaps.empty() || ( picture.largest.width < 2 && picture.largest.height < 2 ) || ( USE_NORMAL == use && picture.largest.channels < 3 ) )
        return;
    // the box filter reads no texel beyond the border of a level that halves, so one chain serves all wrap modes
    IMAGE::CMipChainSettings settings;
    settings.filter = IMAGE::RESAMPLEFILTER_BOX;
    settings.content = USE_NORMAL == use ? IMAGE::IMAGECONTENT_NORMALMAP : ( USE_DATA == use ? IMAGE::IMAGECONTENT_DATA : IMAGE::IMAGECONTENT_COLOUR );
    settings.colourSpace = IMAGE::IMAGECONTENT_COLOUR == settings.content ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR;
    settings.alphaWeighted = USE_COLOUR_WITH_OPACITY == use;
    IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
    if ( !IMAGE::CMipChainGenerator::Generate( *picture.largest.picture, settings, levels ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MaterialSurfaceSampler: a picture of " << picture.largest.width << " x " << picture.largest.height << " texels gets no mipmaps" );
        return;
    }
    for ( size_t l=1; l<levels.size(); ++l )
        mipmaps.push_back( CLevel( levels[ l ] ) );
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::AddSurface( const CSurface& surface )
{GUCEF_TRACE;

    m_surfaces.push_back( surface );
    if ( !m_usesMipmaps )
        return;
    PrepareMap( surface.baseColour, ALPHAMODE_OPAQUE == surface.alphaMode ? USE_COLOUR : USE_COLOUR_WITH_OPACITY );
    PrepareMap( surface.normal, USE_NORMAL );
    PrepareMap( surface.metallicRoughness, USE_DATA );
    PrepareMap( surface.occlusion, USE_DATA );
    PrepareMap( surface.emission, USE_COLOUR );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::SetGeometry( const CAssetMesh& mesh )
{GUCEF_TRACE;

    m_mesh = &mesh;
    CCorners corners;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        for ( UInt32 t=0; t<mesh.subMeshes[ s ].GetTriangleCount(); ++t )
            if ( GetCorners( (UInt32) s, t, corners ) )
                return true;
    m_mesh = GUCEF_NULL;
    return false;
}

/*-------------------------------------------------------------------------*/

const CAssetMesh*
CMaterialSurfaceSampler::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::GetPictureSize( Int32 picture, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    if ( picture < 0 || (size_t) picture >= m_pictures.size() )
        return false;
    width = m_pictures[ (size_t) picture ].largest.width;
    height = m_pictures[ (size_t) picture ].largest.height;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaterialSurfaceSampler::GetSurfaceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_surfaces.size();
}

/*-------------------------------------------------------------------------*/

const CMaterialSurfaceSampler::CSurface&
CMaterialSurfaceSampler::GetSurface( UInt32 subMesh ) const
{GUCEF_TRACE;

    return subMesh < m_surfaces.size() ? m_surfaces[ subMesh ] : m_defaultSurface;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::GetCorners( UInt32 subMesh, UInt32 triangle, CCorners& corners ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_mesh || subMesh >= m_mesh->subMeshes.size() )
        return false;
    const CAssetSubMesh& source = m_mesh->subMeshes[ subMesh ];
    const size_t first = (size_t) triangle * 3;
    if ( first + 2 >= source.m_indices.size() )
        return false;
    corners.subMesh = &source;
    corners.vertexCount = (UInt32) ( source.m_positions.size() / 3 );
    TVector3 position[ 3 ];
    for ( UInt32 k=0; k<3; ++k )
    {
        const UInt32 vertex = source.m_indices[ first + k ];
        if ( vertex >= corners.vertexCount )
            return false;
        corners.vertex[ k ] = vertex;
        const Float32* const p = &source.m_positions[ (size_t) vertex * 3 ];
        position[ k ] = TVector3( p[ 0 ], p[ 1 ], p[ 2 ] );
    }
    corners.edge1 = position[ 1 ] - position[ 0 ];
    corners.edge2 = position[ 2 ] - position[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::GetCorners( const CHit& hit, CCorners& corners ) const
{GUCEF_TRACE;

    corners.weight[ 0 ] = 1.0f - hit.u - hit.v;
    corners.weight[ 1 ] = hit.u;
    corners.weight[ 2 ] = hit.v;
    return GetCorners( hit.subMesh, hit.triangle, corners );
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::ReadLevel( const CLevel& level, const CMap& map, bool isColour, Float32 u, Float32 v, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    Float32 x = u * (Float32) level.width - 0.5f;
    Float32 y = v * (Float32) level.height - 0.5f;
    // coordinates that no texel index can hold, or that are no number
    if ( !( fabsf( x ) < 1.0e9f ) )
        x = 0.0f;
    if ( !( fabsf( y ) < 1.0e9f ) )
        y = 0.0f;
    const Float32 fx = floorf( x ), fy = floorf( y );
    const Float32 wx = x - fx, wy = y - fy;
    value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    for ( UInt32 k=0; k<4; ++k )
    {
        const UInt32 px = WrapIndex( (Int32) fx + (Int32) ( k & 1 ), (Int32) level.width, map.wrapS );
        const UInt32 py = WrapIndex( (Int32) fy + (Int32) ( k >> 1 ), (Int32) level.height, map.wrapT );
        const Float32 weight = ( ( k & 1 ) ? wx : 1.0f - wx ) * ( ( k >> 1 ) ? wy : 1.0f - wy );
        const UInt8* const texel = level.texels + ( (size_t) py * level.width + px ) * level.channels;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt8 byte = texel[ level.channels >= 3 ? c : 0 ];
            value[ c ] += weight * ( isColour ? m_linear[ byte ] : (Float32) byte / 255.0f );
        }
        value[ 3 ] += weight * (Float32) ( 4 == level.channels ? texel[ 3 ] : 255 ) / 255.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::ReadMap( const CMap& map, EUse use, const CCorners& corners, Float32 footprint, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    Float32 u = 0.0f, v = 0.0f;
    if ( map.picture < 0 || (size_t) map.picture >= m_pictures.size() || !corners.GetUv( map.uvSet, u, v ) )
        return false;
    map.Transform( u, v );
    const CPicture& picture = m_pictures[ map.picture ];
    const TLevelVector& mipmaps = picture.mipmaps[ use ];

    // the texels that the footprint covers on a side, from the areas of the triangle in the picture and on the surface
    Float32 depth = 0.0f;
    if ( footprint > 0.0f && !mipmaps.empty() )
    {
        const CAssetSubMesh::TFloatVector& uvs = corners.subMesh->m_uvSets[ map.uvSet ];
        const size_t a = (size_t) corners.vertex[ 0 ] * 2, b = (size_t) corners.vertex[ 1 ] * 2, c = (size_t) corners.vertex[ 2 ] * 2;
        Float32 inPicture = fabsf( ( uvs[ b ] - uvs[ a ] ) * ( uvs[ c+1 ] - uvs[ a+1 ] ) - ( uvs[ c ] - uvs[ a ] ) * ( uvs[ b+1 ] - uvs[ a+1 ] ) ) * (Float32) picture.largest.width * (Float32) picture.largest.height;
        if ( map.hasTransform )
            inPicture *= fabsf( TilingOf( map.tiling[ 0 ] ) * TilingOf( map.tiling[ 1 ] ) );
        const Float32 onSurface = corners.edge1.Cross( corners.edge2 ).GetLength();
        const Float32 texels = onSurface > 0.0f ? footprint * sqrtf( inPicture / onSurface ) : 0.0f;
        if ( texels > 1.0f )
            depth = logf( texels ) / logf( 2.0f );
        if ( depth > (Float32) mipmaps.size() )
            depth = (Float32) mipmaps.size();
    }

    const bool isColour = USE_COLOUR == use || USE_COLOUR_WITH_OPACITY == use;
    const size_t upper = (size_t) depth;
    const Float32 share = depth - (Float32) upper;
    ReadLevel( 0 == upper ? picture.largest : mipmaps[ upper - 1 ], map, isColour, u, v, value );
    if ( 0 == upper && USE_NORMAL == use && !picture.hasZ )
    {
        const Float32 x = 2.0f * value[ 0 ] - 1.0f, y = 2.0f * value[ 1 ] - 1.0f;
        const Float32 zz = 1.0f - x * x - y * y;
        value[ 2 ] = 0.5f + 0.5f * ( zz > 0.0f ? sqrtf( zz ) : 0.0f );
    }
    if ( share > 0.0f )
    {
        Float32 lower[ 4 ];
        ReadLevel( mipmaps[ upper ], map, isColour, u, v, lower );
        for ( UInt32 i=0; i<4; ++i )
            value[ i ] += share * ( lower[ i ] - value[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::ReadColour( const CSurface& surface, const CCorners& corners, Float32 footprint, Float32 colour[ 4 ] ) const
{GUCEF_TRACE;

    colour[ 0 ] = colour[ 1 ] = colour[ 2 ] = colour[ 3 ] = 1.0f;
    ReadMap( surface.baseColour, ALPHAMODE_OPAQUE == surface.alphaMode ? USE_COLOUR : USE_COLOUR_WITH_OPACITY, corners, footprint, colour );
    for ( UInt32 c=0; c<4; ++c )
        colour[ c ] *= surface.baseColourFactor[ c ];
    const CAssetSubMesh::TFloatVector& colours = corners.subMesh->m_colours;
    const UInt32 components = (UInt32) ( colours.size() / corners.vertexCount );
    if ( surface.useVertexColours && components >= 3 )
    {
        const Float32* const a = &colours[ (size_t) corners.vertex[ 0 ] * components ];
        const Float32* const b = &colours[ (size_t) corners.vertex[ 1 ] * components ];
        const Float32* const c = &colours[ (size_t) corners.vertex[ 2 ] * components ];
        for ( UInt32 i=0; i<4 && i<components; ++i )
            colour[ i ] *= corners.weight[ 0 ] * a[ i ] + corners.weight[ 1 ] * b[ i ] + corners.weight[ 2 ] * c[ i ];
    }
    if ( ALPHAMODE_OPAQUE == surface.alphaMode )
        colour[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CMaterialSurfaceSampler::ReadNormal( const CSurface& surface, const CCorners& corners, Float32 footprint, MATH::TFloat32Vector3D& normal ) const
{GUCEF_TRACE;

    const CAssetSubMesh& subMesh = *corners.subMesh;
    normal = corners.GetFaceNormal();
    if ( subMesh.m_normals.size() >= (size_t) corners.vertexCount * 3 )
        normal = NormalizedOr( BlendVectors( subMesh.m_normals, 3, corners.vertex, corners.weight ), normal );
    Float32 texel[ 4 ];
    if ( !ReadMap( surface.normal, USE_NORMAL, corners, footprint, texel ) )
        return;

    TVector3 tangent( 0.0f, 0.0f, 0.0f );
    Float32 handedness = 1.0f;
    if ( subMesh.m_tangents.size() >= (size_t) corners.vertexCount * 4 )
    {
        tangent = BlendVectors( subMesh.m_tangents, 4, corners.vertex, corners.weight );
        handedness = subMesh.m_tangents[ (size_t) corners.vertex[ 0 ] * 4 + 3 ] < 0.0f ? -1.0f : 1.0f;
    }
    else
    {
        const CAssetSubMesh::TFloatVector& uvs = subMesh.m_uvSets[ surface.normal.uvSet ];
        const size_t a = (size_t) corners.vertex[ 0 ] * 2, b = (size_t) corners.vertex[ 1 ] * 2, c = (size_t) corners.vertex[ 2 ] * 2;
        const Float32 du1 = uvs[ b ] - uvs[ a ], dv1 = uvs[ b+1 ] - uvs[ a+1 ];
        const Float32 du2 = uvs[ c ] - uvs[ a ], dv2 = uvs[ c+1 ] - uvs[ a+1 ];
        const Float32 determinant = du1 * dv2 - du2 * dv1;
        if ( fabsf( determinant ) > 1.0e-12f )
        {
            // texture v runs down, the tangent frame of the normal map has its green axis up
            tangent = ( corners.edge1 * dv2 - corners.edge2 * dv1 ) / determinant;
            const TVector3 down = ( corners.edge2 * du1 - corners.edge1 * du2 ) / determinant;
            handedness = normal.Cross( tangent ).Dot( down ) < 0.0f ? 1.0f : -1.0f;
        }
    }
    tangent -= normal * normal.Dot( tangent );
    if ( !( tangent.Dot( tangent ) > 1.0e-12f ) )
        return;
    tangent = NormalizedOr( tangent, tangent );
    const TVector3 bitangent = normal.Cross( tangent ) * handedness;
    const Float32 x = ( 2.0f * texel[ 0 ] - 1.0f ) * surface.normalScale, y = ( 2.0f * texel[ 1 ] - 1.0f ) * surface.normalScale, z = 2.0f * texel[ 2 ] - 1.0f;
    normal = NormalizedOr( tangent * x + bitangent * y + normal * z, normal );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::GetFaceNormal( UInt32 subMesh, UInt32 triangle, MATH::TFloat32Vector3D& normal ) const
{GUCEF_TRACE;

    CCorners corners;
    if ( !GetCorners( subMesh, triangle, corners ) )
        return false;
    normal = corners.GetFaceNormal();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::AddDataMap( const CAssetScene& scene, const CORE::CString& materialName, const CAssetTextureReference& reference, CMap& map, CConversionReport& report, CORE::CString& problem )
{GUCEF_TRACE;

    map = CMap();
    if ( !LoadMap( scene, materialName, reference, true, map, report, problem ) )
        return false;
    if ( m_usesMipmaps )
        PrepareMap( map, USE_DATA );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::SampleData( const CHit& hit, const CMap& map, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    CCorners corners;
    return GetCorners( hit, corners ) && ReadMap( map, USE_DATA, corners, hit.footprint, value );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::SampleColour( const CHit& hit, Float32 colour[ 4 ] ) const
{GUCEF_TRACE;

    CCorners corners;
    if ( !GetCorners( hit, corners ) )
        return false;
    ReadColour( GetSurface( hit.subMesh ), corners, hit.footprint, colour );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::SampleNormal( const CHit& hit, MATH::TFloat32Vector3D& normal ) const
{GUCEF_TRACE;

    CCorners corners;
    if ( !GetCorners( hit, corners ) )
        return false;
    ReadNormal( GetSurface( hit.subMesh ), corners, hit.footprint, normal );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialSurfaceSampler::Sample( const CHit& hit, CSample& sample ) const
{GUCEF_TRACE;

    CCorners corners;
    if ( !GetCorners( hit, corners ) )
        return false;
    const CSurface& surface = GetSurface( hit.subMesh );
    Float32 value[ 4 ];
    ReadColour( surface, corners, hit.footprint, value );
    for ( UInt32 c=0; c<3; ++c )
        sample.colour[ c ] = value[ c ];
    sample.opacity = value[ 3 ];
    ReadNormal( surface, corners, hit.footprint, sample.normal );

    sample.roughness = surface.roughnessFactor;
    sample.metalness = surface.metalnessFactor;
    if ( ReadMap( surface.metallicRoughness, USE_DATA, corners, hit.footprint, value ) )
    {
        sample.roughness *= value[ 1 ];
        sample.metalness *= value[ 2 ];
    }
    sample.occlusion = 1.0f;
    if ( ReadMap( surface.occlusion, USE_DATA, corners, hit.footprint, value ) )
        sample.occlusion += surface.occlusionStrength * ( value[ 0 ] - 1.0f );
    const bool hasEmission = ReadMap( surface.emission, USE_COLOUR, corners, hit.footprint, value );
    for ( UInt32 c=0; c<3; ++c )
        sample.emission[ c ] = hasEmission ? surface.emissionFactor[ c ] * value[ c ] : surface.emissionFactor[ c ];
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
