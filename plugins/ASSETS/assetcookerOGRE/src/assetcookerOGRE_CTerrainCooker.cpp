/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#include "assetcookerOGRE_CTerrainCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the cooked grid (columns along +X, rows along +Z) reads the grid of the terrain */
struct CTerrainCooker::SGrid
{
    UInt32 columns;         /**< of the terrain */
    UInt32 rows;
    bool transposed;        /**< the columns of the terrain run along Z */
    bool flipX;             /**< the cooked X axis runs against the axis of the terrain it reads */
    bool flipZ;
    UInt32 nx;              /**< samples along the cooked X axis */
    UInt32 nz;

    /** The sample of the terrain at cooked (i, j), the last sample for coordinates beyond the grid */
    UInt32 Index( UInt32 i, UInt32 j ) const
    {
        if ( i >= nx ) i = nx - 1;
        if ( j >= nz ) j = nz - 1;
        UInt32 c, r;
        if ( !transposed )
        {
            c = flipX ? columns - 1 - i : i;
            r = flipZ ? rows - 1 - j : j;
        }
        else
        {
            r = flipX ? rows - 1 - i : i;
            c = flipZ ? columns - 1 - j : j;
        }
        return r * columns + c;
    }
};

struct CTerrainCooker::SLayerTextures
{
    CORE::CString albedoSpecular;
    CORE::CString normalHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
NextPowerOfTwo( UInt32 value )
{GUCEF_TRACE;

    UInt32 result = 1;
    while ( result < value && result < 0x80000000u )
        result <<= 1;
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
NearOne( Float32 value )
{GUCEF_TRACE;

    return fabsf( value - 1.0f ) < 1.0e-4f;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
Hex( UInt8 value )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    CORE::CString result;
    result += digits[ value >> 4 ];
    result += digits[ value & 0xF ];
    return result;
}

/*-------------------------------------------------------------------------*/

static UInt8
ToByte( Float32 value )
{GUCEF_TRACE;

    if ( !( value > 0.0f ) )
        return 0;
    if ( value >= 1.0f )
        return 255;
    return (UInt8) ( value * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

/** The path of the first source of a texture of a material, when it is usable */
static bool
SourceOf( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference, CORE::CString& path )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= scene.textures.size() )
        return false;
    const ASSETCONVERTER::CAssetTexture& texture = scene.textures[ reference.textureIndex ];
    if ( texture.missing || texture.sources.empty() || texture.sources[ 0 ].IsNULLOrEmpty() )
        return false;
    path = texture.sources[ 0 ];
    return true;
}

/*-------------------------------------------------------------------------*/

/** The last part of a path or object name: after the last '/' and the last '.' */
static CORE::CString
LastPart( const CORE::CString& name )
{GUCEF_TRACE;

    const char* text = name.C_String();
    UInt32 start = 0;
    for ( UInt32 i=0; GUCEF_NULL != text && '\0' != text[ i ]; ++i )
        if ( '/' == text[ i ] || '.' == text[ i ] )
            start = i + 1;
    return GUCEF_NULL != text ? CORE::CString( text + start ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static Int32
FindGrassType( const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes, const CORE::CString& reference )
{GUCEF_TRACE;

    const CORE::CString wanted = reference.Lowercase();
    const CORE::CString wantedLast = LastPart( reference ).Lowercase();
    for ( size_t g=0; g<grassTypes.size(); ++g )
        if ( grassTypes[ g ].name.Lowercase() == wanted )
            return (Int32) g;
    for ( size_t g=0; g<grassTypes.size(); ++g )
    {
        const CORE::CString name = grassTypes[ g ].name.Lowercase();
        if ( name == wantedLast || LastPart( grassTypes[ g ].name ).Lowercase() == wantedLast )
            return (Int32) g;
    }
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTerrainCooker::CTerrainCooker( COutputNames& names                         ,
                                CTextureCooker& textures                    ,
                                const CORE::CString& resourcePath           ,
                                ASSETCONVERTER::CConversionReport& report   )
    : m_names( names )
    , m_textures( textures )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_maxLayers( DefaultMaxLayers )
    , m_reported()
    , m_addReference( GUCEF_NULL )
    , m_context( GUCEF_NULL )
{GUCEF_TRACE;

    m_offset[ 0 ] = m_offset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetMaxLayers( UInt32 maxLayers )
{GUCEF_TRACE;

    m_maxLayers = maxLayers < 1 ? 1 : maxLayers;
}

/*-------------------------------------------------------------------------*/

const Float32*
CTerrainCooker::GetOffset( void ) const
{GUCEF_TRACE;

    return m_offset;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::ComputePages( UInt32 columns, UInt32 rows, UInt32& quads, UInt32& pagesX, UInt32& pagesZ )
{GUCEF_TRACE;

    const UInt32 longest = ( columns > rows ? columns : rows );
    UInt32 q = NextPowerOfTwo( longest > 1 ? longest - 1 : 1 );
    if ( q > MaxPageQuads )
        q = MaxPageQuads;
    if ( q < 2 )
        q = 2;
    quads = q;
    pagesX = columns > 1 ? ( columns - 1 + q - 1 ) / q : 1;
    pagesZ = rows > 1 ? ( rows - 1 + q - 1 ) / q : 1;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::ConvertWeights( const UInt8* weights, const UInt8* alpha, UInt32 count, UInt8* blend )
{GUCEF_TRACE;

    Float64 total = 0.0;
    for ( UInt32 k=0; k<count; ++k )
        if ( 0 == alpha[ k ] || 0 == k )
            total += weights[ k ];

    Float64 above = 0.0;
    for ( UInt32 k=count; k>1; --k )
    {
        const UInt32 layer = k - 1;
        Float64 value = 0.0;
        if ( 0 != alpha[ layer ] )
        {
            value = weights[ layer ] / 255.0;
        }
        else
        {
            const Float64 denominator = total - above;
            value = denominator > 0.0 ? weights[ layer ] / denominator : 0.0;
            above += weights[ layer ];
        }
        value = value * 255.0 + 0.5;
        blend[ layer - 1 ] = value >= 255.0 ? 255 : (UInt8) value;
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SelectLayers( const GUCEF::vector< Float64 >& sums, UInt32 maxLayers, GUCEF::vector< UInt32 >& kept, GUCEF::vector< UInt32 >& dropped )
{GUCEF_TRACE;

    kept.clear();
    dropped.clear();
    GUCEF::vector< UInt32 > used;
    for ( size_t l=0; l<sums.size(); ++l )
        if ( sums[ l ] > 0.0 )
            used.push_back( (UInt32) l );
    if ( used.empty() )
    {
        if ( !sums.empty() )
            kept.push_back( 0 );
        return;
    }
    if ( maxLayers < 1 )
        maxLayers = 1;
    // the largest sums stay, the earlier layer among equal sums
    while ( used.size() > maxLayers )
    {
        size_t smallest = 0;
        for ( size_t u=1; u<used.size(); ++u )
            if ( sums[ used[ u ] ] <= sums[ used[ smallest ] ] )
                smallest = u;
        dropped.push_back( used[ smallest ] );
        used.erase( used.begin() + smallest );
    }
    kept = used;
    std::sort( dropped.begin(), dropped.end() );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::LoadWeights( const ASSETCONVERTER::CAssetTerrainLayer& layer, UInt32 columns, UInt32 rows, GUCEF::vector< UInt8 >& weights )
{GUCEF_TRACE;

    weights.assign( (size_t) columns * rows, 0 );
    const CORE::CString path = !layer.weights.bakedPath.IsNULLOrEmpty() ? layer.weights.bakedPath : ( layer.weights.sources.empty() ? CORE::CString::Empty : layer.weights.sources[ 0 ] );
    if ( path.IsNULLOrEmpty() )
        return true;        // a layer without weights is painted nowhere
    IMAGE::TPixelMapPtr picture;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( path, picture ) || picture.IsNULL() )
        return false;
    if ( picture->GetWidthInPixels() != columns || picture->GetHeightInPixels() != rows )
        return false;
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    if ( channels < 1 || GUCEF_NULL == texels )
        return false;
    for ( size_t i=0; i<weights.size(); ++i )
        weights[ i ] = texels[ i * channels ];
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTerrainCooker::WriteFlatTexture( const CORE::CString& stem, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    const CORE::CString name = COutputNames::ToResourceName( "textures/" + stem + ".png", m_resourcePath );
    if ( m_reported.find( name ) != m_reported.end() )
        return name;
    GUCEF::vector< UInt8 > pixels( 4 * 4 * 4 );
    for ( size_t i=0; i<16; ++i )
    {
        pixels[ i * 4 ] = r;
        pixels[ i * 4 + 1 ] = g;
        pixels[ i * 4 + 2 ] = b;
        pixels[ i * 4 + 3 ] = a;
    }
    const IMAGE::CPixelMap picture( &pixels[ 0 ], 4, 4, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    const CORE::CString path = m_textures.ToVfsPath( name );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !ASSETCONVERTER::CTextureBaker::SavePng( path, picture ) )
    {
        m_report.AddWarning( SourceName, name, "the generated flat texture cannot be written to " + path );
        return CORE::CString::Empty;
    }
    m_reported.insert( name );
    if ( GUCEF_NULL != m_addReference )
        m_addReference( m_context, name, CORE::CString::StringVector() );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::MakeFlatTextures( const ASSETCONVERTER::CAssetMaterial* material, SLayerTextures& textures )
{GUCEF_TRACE;

    Float32 colour[ 3 ] = { 0.5f, 0.5f, 0.5f };
    Float32 roughness = 0.5f;
    if ( GUCEF_NULL != material )
    {
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] = material->baseColorFactor[ c ];
        roughness = material->roughnessFactor;
    }
    textures.albedoSpecular = WriteFlatTexture( "terrain_flat_" + Hex( ToByte( colour[ 0 ] ) ) + Hex( ToByte( colour[ 1 ] ) ) + Hex( ToByte( colour[ 2 ] ) ) + Hex( ToByte( 1.0f - roughness ) ),
                                                ToByte( colour[ 0 ] ), ToByte( colour[ 1 ] ), ToByte( colour[ 2 ] ), ToByte( 1.0f - roughness ) );
    textures.normalHeight = WriteFlatTexture( "terrain_flat_normal", 128, 128, 255, 255 );
    return !textures.albedoSpecular.IsNULLOrEmpty() && !textures.normalHeight.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookLayerTextures( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, SLayerTextures& textures )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial* material = GUCEF_NULL;
    if ( layer.material >= 0 && (size_t) layer.material < scene.materials.size() )
        material = &scene.materials[ layer.material ];
    else
    if ( !layer.materialName.IsNULLOrEmpty() )
        for ( size_t m=0; m<scene.materials.size() && GUCEF_NULL == material; ++m )
            if ( scene.materials[ m ].name == layer.materialName )
                material = &scene.materials[ m ];

    CORE::CString baseSource;
    if ( GUCEF_NULL == material )
    {
        m_report.AddWarning( SourceName, layer.name, "the terrain layer has no material: it gets a flat grey surface" );
        return MakeFlatTextures( GUCEF_NULL, textures );
    }
    if ( !SourceOf( scene, material->baseColorTexture, baseSource ) )
    {
        m_report.AddWarning( SourceName, layer.name, "the material " + material->name + " of the terrain layer has no usable base colour texture: the layer gets a flat colour" );
        return MakeFlatTextures( material, textures );
    }

    // albedo in RGB, specular (1 - roughness) in A
    ASSETCONVERTER::CAssetTexture derived;
    derived.name = layer.name + " albedo specular";
    derived.usage = ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
    derived.sources.push_back( baseSource );
    Int32 sources[ 4 ] = { 0, 0, 0, -1 };
    UInt32 channels[ 4 ] = { 0, 1, 2, 3 };
    CORE::CString roughnessSource;
    const bool hasRoughness = SourceOf( scene, material->metallicRoughnessTexture, roughnessSource );
    if ( hasRoughness )
    {
        if ( roughnessSource == baseSource )
            sources[ 3 ] = 0;
        else
        {
            derived.sources.push_back( roughnessSource );
            sources[ 3 ] = 1;
        }
        channels[ 3 ] = 1;
    }
    derived.operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    if ( hasRoughness )
    {
        if ( !NearOne( material->roughnessFactor ) )
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x8, material->roughnessFactor, 0.0f ) );
        derived.operations.push_back( ASSETCONVERTER::CTextureOperation::Invert( 0x8 ) );
    }
    else
    {
        derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x8, 0.0f, 1.0f - material->roughnessFactor ) );
    }
    for ( UInt32 c=0; c<3; ++c )
        if ( !NearOne( material->baseColorFactor[ c ] ) )
            derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, (Float32) pow( (Float64) material->baseColorFactor[ c ], 1.0 / 2.2 ), 0.0f ) );
    derived.operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
    if ( !m_textures.CookDerived( derived, textures.albedoSpecular, m_report ) )
    {
        m_report.AddWarning( SourceName, layer.name, "the albedo texture of the terrain layer cannot be made: the layer gets a flat colour" );
        return MakeFlatTextures( material, textures );
    }

    // the normal in RGB, 1 in A: no height texture
    CORE::CString normalSource;
    if ( SourceOf( scene, material->normalTexture, normalSource ) )
    {
        ASSETCONVERTER::CAssetTexture normal;
        normal.name = layer.name + " normal height";
        normal.usage = ASSETCONVERTER::TEXTUREUSAGE_NORMAL;
        normal.sources.push_back( normalSource );
        const Int32 normalSources[ 4 ] = { 0, 0, 0, -1 };
        const UInt32 normalChannels[ 4 ] = { 0, 1, 2, 3 };
        normal.operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( normalSources, normalChannels ) );
        normal.operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
        if ( !m_textures.CookDerived( normal, textures.normalHeight, m_report ) )
            textures.normalHeight.Clear();
    }
    if ( textures.normalHeight.IsNULLOrEmpty() )
        textures.normalHeight = WriteFlatTexture( "terrain_flat_normal", 128, 128, 255, 255 );

    if ( m_reported.insert( textures.albedoSpecular ).second && GUCEF_NULL != m_addReference )
        m_addReference( m_context, textures.albedoSpecular, CORE::CString::StringVector() );
    if ( m_reported.insert( textures.normalHeight ).second && GUCEF_NULL != m_addReference )
        m_addReference( m_context, textures.normalHeight, CORE::CString::StringVector() );
    return !textures.normalHeight.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::Cook( const ASSETCONVERTER::CAssetTerrain& terrain                              ,
                      const ASSETCONVERTER::CAssetScene& scene                                  ,
                      const CORE::CString& foliageFile                                          ,
                      const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes       ,
                      CORE::CString& definitionName                                             ,
                      CORE::CString::StringVector& files                                        ,
                      TFileCallback addFile                                                     ,
                      TReferenceCallback addReference                                           ,
                      void* context                                                             )
{GUCEF_TRACE;

    m_offset[ 0 ] = m_offset[ 1 ] = 0.0f;
    m_addReference = addReference;
    m_context = context;
    definitionName.Clear();
    files.clear();

    const CORE::CString subject = terrain.name.IsNULLOrEmpty() ? m_names.GetAssetStem() : terrain.name;
    if ( !terrain.IsValid() || terrain.columns < 2 || terrain.rows < 2 )
    {
        m_report.AddError( SourceName, subject, "the terrain has no grid of at least 2 by 2 vertices or no height file: not cooked" );
        return false;
    }

    // the axes: heights up along +Y, the grid along +X and +Z
    const Float32 tolerance = 0.01f;
    SGrid grid;
    grid.columns = terrain.columns;
    grid.rows = terrain.rows;
    const Float32* up = terrain.upAxis;
    const Float32* column = terrain.columnAxis;
    const Float32* row = terrain.rowAxis;
    bool axesOk = fabsf( up[ 0 ] ) < tolerance && fabsf( up[ 2 ] ) < tolerance && up[ 1 ] > 1.0f - tolerance;
    if ( axesOk && fabsf( column[ 1 ] ) < tolerance && fabsf( row[ 1 ] ) < tolerance )
    {
        if ( fabsf( column[ 0 ] ) > 1.0f - tolerance && fabsf( column[ 2 ] ) < tolerance && fabsf( row[ 2 ] ) > 1.0f - tolerance && fabsf( row[ 0 ] ) < tolerance )
        {
            grid.transposed = false;
            grid.flipX = column[ 0 ] < 0.0f;
            grid.flipZ = row[ 2 ] < 0.0f;
        }
        else
        if ( fabsf( column[ 2 ] ) > 1.0f - tolerance && fabsf( column[ 0 ] ) < tolerance && fabsf( row[ 0 ] ) > 1.0f - tolerance && fabsf( row[ 2 ] ) < tolerance )
        {
            grid.transposed = true;
            grid.flipX = row[ 0 ] < 0.0f;
            grid.flipZ = column[ 2 ] < 0.0f;
        }
        else
            axesOk = false;
    }
    else
        axesOk = false;
    if ( !axesOk )
    {
        m_report.AddError( SourceName, subject, "terrain axes not supported: the heights must run along +Y and the grid along X and Z" );
        return false;
    }
    grid.nx = grid.transposed ? terrain.rows : terrain.columns;
    grid.nz = grid.transposed ? terrain.columns : terrain.rows;
    const Float32 spacing = grid.transposed ? terrain.spacing[ 1 ] : terrain.spacing[ 0 ];
    const Float32 spacingZ = grid.transposed ? terrain.spacing[ 0 ] : terrain.spacing[ 1 ];
    if ( !( spacing > 0.0f ) || fabsf( spacing - spacingZ ) > 0.001f * spacing )
    {
        m_report.AddError( SourceName, subject, "the spacing along the columns and the rows differs: the terrain is not resampled, not cooked" );
        return false;
    }
    if ( grid.flipX || grid.flipZ )
    {
        if ( grid.flipX )
            m_offset[ 0 ] = - (Float32) ( grid.nx - 1 ) * spacing;
        if ( grid.flipZ )
            m_offset[ 1 ] = - (Float32) ( grid.nz - 1 ) * spacing;
        m_report.AddInfo( SourceName, subject, "the terrain is read mirrored or transposed into the layout of the runtime (columns along +X, rows along +Z)" );
    }

    GUCEF::vector< UInt16 > samples;
    if ( !ASSETCONVERTER::CAssetTerrain::ReadHeights( terrain.heightFile, terrain.columns, terrain.rows, samples ) )
    {
        m_report.AddError( SourceName, subject, "the heights " + terrain.heightFile + " cannot be read as " + CORE::UInt32ToString( terrain.columns ) + " by " + CORE::UInt32ToString( terrain.rows ) + " samples" );
        return false;
    }

    UInt32 quads = 0, pagesX = 0, pagesZ = 0;
    ComputePages( grid.nx, grid.nz, quads, pagesX, pagesZ );
    const UInt32 paddedX = pagesX * quads + 1;
    const UInt32 paddedZ = pagesZ * quads + 1;

    PLUGINGLUE::OGRE::CTerrainDefinition definition;
    const CORE::CString base = m_names.GetAssetStem() + "." + subject;

    // the heights of the padded grid
    {
        CORE::CDynamicBuffer bytes;
        bytes.SetBufferSize( (UInt32) ( (size_t) paddedX * paddedZ * 2 ), true );
        UInt8* out = static_cast< UInt8* >( bytes.GetBufferPtr() );
        size_t at = 0;
        for ( UInt32 j=0; j<paddedZ; ++j )
            for ( UInt32 i=0; i<paddedX; ++i )
            {
                const UInt16 sample = samples[ grid.Index( i, j ) ];
                out[ at++ ] = (UInt8) ( sample & 0xFF );
                out[ at++ ] = (UInt8) ( sample >> 8 );
            }
        bytes.SetDataSize( (UInt32) at );
        definition.heightFile = m_names.MakeFileName( base, "r16", "heights" );
        if ( !addFile( context, definition.heightFile, bytes, CORE::CString::StringVector() ) )
            return false;
        files.push_back( definition.heightFile );
    }
    samples.clear();
    if ( paddedX > grid.nx || paddedZ > grid.nz )
        m_report.AddInfo( SourceName, subject, "the terrain extends " + CORE::UInt32ToString( ( paddedX - grid.nx ) > ( paddedZ - grid.nz ) ? paddedX - grid.nx : paddedZ - grid.nz ) +
                          " quads beyond the landscape on the far edges: its last row and column repeat" );

    definition.name = subject;
    definition.foliageFile = foliageFile;
    definition.columns = paddedX;
    definition.rows = paddedZ;
    definition.heightScale = terrain.heightScale;
    definition.heightBias = terrain.heightBias;
    definition.spacing = spacing;
    definition.pageQuads = quads;
    definition.pagesX = pagesX;
    definition.pagesZ = pagesZ;

    // the layers: textures, grass types and the weights
    CORE::CString::StringVector references;
    references.push_back( definition.heightFile );
    const size_t layerCount = terrain.layers.size();
    GUCEF::vector< GUCEF::vector< UInt8 > > weights( layerCount );
    GUCEF::vector< bool > alpha( layerCount, false );
    bool heightBlend = false;
    bool rotated = false;
    bool anisotropic = false;
    for ( size_t l=0; l<layerCount; ++l )
    {
        const ASSETCONVERTER::CAssetTerrainLayer& source = terrain.layers[ l ];
        PLUGINGLUE::OGRE::CTerrainDefinition::SLayer layer;
        layer.name = source.name;
        SLayerTextures textures;
        if ( !CookLayerTextures( source, scene, textures ) )
        {
            m_report.AddError( SourceName, subject, "the textures of the terrain layer " + source.name + " cannot be made: not cooked" );
            return false;
        }
        layer.albedoSpecular = textures.albedoSpecular;
        layer.normalHeight = textures.normalHeight;
        references.push_back( layer.albedoSpecular );
        references.push_back( layer.normalHeight );
        Float32 repeat = grid.transposed ? source.repeatLength[ 1 ] : source.repeatLength[ 0 ];
        const Float32 repeatOther = grid.transposed ? source.repeatLength[ 0 ] : source.repeatLength[ 1 ];
        if ( !( repeat > 0.0f ) )
            repeat = spacing * 8.0f;
        else
        if ( repeatOther > 0.0f && fabsf( repeatOther - repeat ) > 0.001f * repeat )
            anisotropic = true;
        layer.repeat = repeat;
        rotated = rotated || fabsf( source.rotation ) > 1.0e-4f;
        heightBlend = heightBlend || ASSETCONVERTER::TERRAINBLEND_HEIGHT == source.blendMode;
        alpha[ l ] = source.noWeightBlend || ASSETCONVERTER::TERRAINBLEND_ALPHA == source.blendMode;

        const CORE::CDataNode* grassList = source.extras.FindChild( "grassTypes" );
        if ( GUCEF_NULL != grassList )
        {
            for ( const CORE::CDataNode* entry = grassList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                const CORE::CString reference = entry->GetAttributeValueOrChildValueByName( "grassType" ).AsString();
                const Int32 grass = foliageFile.IsNULLOrEmpty() ? -1 : FindGrassType( grassTypes, reference );
                if ( grass >= 0 )
                    layer.grassTypes.push_back( grassTypes[ grass ].name );
                else
                    m_report.AddWarning( SourceName, subject, "the grass type " + reference + " of the layer " + source.name + " is not a grass type of the foliage of the asset: not linked" );
            }
        }
        definition.layers.push_back( layer );

        if ( !LoadWeights( source, terrain.columns, terrain.rows, weights[ l ] ) )
        {
            weights[ l ].assign( (size_t) terrain.columns * terrain.rows, 0 );
            m_report.AddWarning( SourceName, subject, "the weights of the layer " + source.name + " cannot be read as " + CORE::UInt32ToString( terrain.columns ) + " by " + CORE::UInt32ToString( terrain.rows ) + " texels: the layer is not painted" );
        }
    }
    if ( definition.layers.empty() )
    {
        PLUGINGLUE::OGRE::CTerrainDefinition::SLayer layer;
        layer.name = "default";
        SLayerTextures textures;
        if ( !MakeFlatTextures( GUCEF_NULL, textures ) )
            return false;
        layer.albedoSpecular = textures.albedoSpecular;
        layer.normalHeight = textures.normalHeight;
        layer.repeat = spacing * 8.0f;
        references.push_back( layer.albedoSpecular );
        references.push_back( layer.normalHeight );
        definition.layers.push_back( layer );
        weights.push_back( GUCEF::vector< UInt8 >() );
        alpha.push_back( false );
        m_report.AddWarning( SourceName, subject, "the terrain has no layers: it gets one flat grey layer" );
    }

    // the pages
    const UInt32 side = quads + 1;
    const size_t usedLayers = definition.layers.size();
    GUCEF::vector< Float64 > dropped( usedLayers, 0.0 );
    GUCEF::vector< UInt32 > droppedPages( usedLayers, 0 );
    Float64 painted = 0.0;
    for ( UInt32 pz=0; pz<pagesZ; ++pz )
    {
        for ( UInt32 px=0; px<pagesX; ++px )
        {
            // the vertices of the page as indices of the terrain, once
            GUCEF::vector< UInt32 > cells( (size_t) side * side );
            for ( UInt32 k=0; k<side; ++k )
                for ( UInt32 i=0; i<side; ++i )
                    cells[ (size_t) k * side + i ] = grid.Index( px * quads + i, pz * quads + k );

            GUCEF::vector< Float64 > sums( usedLayers, 0.0 );
            for ( size_t l=0; l<layerCount; ++l )
            {
                Float64 sum = 0.0;
                const GUCEF::vector< UInt8 >& w = weights[ l ];
                for ( size_t c=0; c<cells.size(); ++c )
                    sum += w[ cells[ c ] ];
                sums[ l ] = sum;
                painted += sum;
            }
            GUCEF::vector< UInt32 > kept, left;
            SelectLayers( sums, m_maxLayers, kept, left );
            for ( size_t d=0; d<left.size(); ++d )
            {
                dropped[ left[ d ] ] += sums[ left[ d ] ];
                ++droppedPages[ left[ d ] ];
            }

            PLUGINGLUE::OGRE::CTerrainDefinition::SPage page;
            page.x = px;
            page.z = pz;
            page.layers = kept;
            const size_t n = kept.size();
            GUCEF::vector< GUCEF::vector< UInt8 > > images( n > 1 ? n - 1 : 0, GUCEF::vector< UInt8 >( cells.size() ) );
            if ( n > 1 )
            {
                GUCEF::vector< UInt8 > values( n );
                GUCEF::vector< UInt8 > blend( n - 1 );
                GUCEF::vector< UInt8 > flags( n );
                for ( size_t k=0; k<n; ++k )
                    flags[ k ] = alpha[ kept[ k ] ] ? 1 : 0;
                for ( size_t c=0; c<cells.size(); ++c )
                {
                    for ( size_t k=0; k<n; ++k )
                        values[ k ] = weights[ kept[ k ] ][ cells[ c ] ];
                    ConvertWeights( &values[ 0 ], &flags[ 0 ], (UInt32) n, &blend[ 0 ] );
                    for ( size_t k=0; k+1<n; ++k )
                        images[ k ][ c ] = blend[ k ];
                }
            }
            for ( size_t k=1; k<n; ++k )
            {
                const CORE::CString name = m_names.MakeFileName( base + ".p" + CORE::UInt32ToString( px ) + "_" + CORE::UInt32ToString( pz ) + "_l" + CORE::UInt32ToString( kept[ k ] ), "png", "blend" );
                const IMAGE::CPixelMap picture( &images[ k - 1 ][ 0 ], side, side, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 );
                const CORE::CString path = m_textures.ToVfsPath( name );
                VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
                if ( !ASSETCONVERTER::CTextureBaker::SavePng( path, picture ) )
                {
                    m_report.AddError( SourceName, name, "the blend image cannot be written to " + path );
                    return false;
                }
                if ( GUCEF_NULL != addReference )
                    addReference( context, name, CORE::CString::StringVector() );
                page.blend.push_back( name );
                references.push_back( name );
                files.push_back( name );
            }
            definition.pages.push_back( page );
        }
    }

    // what is approximated
    CORE::CString::StringVector approximations;
    {
        CORE::CString names;
        CORE::CString shares;
        UInt32 pagesAffected = 0;
        for ( size_t l=0; l<usedLayers; ++l )
        {
            if ( 0 == droppedPages[ l ] )
                continue;
            names += ( names.IsNULLOrEmpty() ? "" : ", " ) + definition.layers[ l ].name;
            const Float64 share = painted > 0.0 ? dropped[ l ] / painted * 100.0 : 0.0;
            shares += ( shares.IsNULLOrEmpty() ? "" : ", " ) + definition.layers[ l ].name + " " + CORE::DoubleToString( floor( share * 10.0 + 0.5 ) / 10.0 ) + "%";
            pagesAffected = pagesAffected > droppedPages[ l ] ? pagesAffected : droppedPages[ l ];
        }
        if ( !names.IsNULLOrEmpty() )
            approximations.push_back( "the layers " + names + " are left out of pages (at most " + CORE::UInt32ToString( pagesAffected ) + " page(s) per layer) beyond the limit of " +
                                      CORE::UInt32ToString( m_maxLayers ) + " layers per page; the remaining weights are renormalised (share of the painted weight of the terrain: " + shares + ")" );
    }
    if ( heightBlend )
        approximations.push_back( "layers with a height blend are blended by weight: the height of their textures does not take part" );
    if ( rotated )
        approximations.push_back( "the rotation of layer textures is not applied" );
    if ( anisotropic )
        approximations.push_back( "a layer repeats with another length along the rows than along the columns: the length along the columns is used for both" );
    if ( !terrain.holes.sources.empty() || !terrain.holes.bakedPath.IsNULLOrEmpty() )
    {
        UInt32 holes = 0;
        IMAGE::TPixelMapPtr picture;
        const CORE::CString path = !terrain.holes.bakedPath.IsNULLOrEmpty() ? terrain.holes.bakedPath : terrain.holes.sources[ 0 ];
        if ( ASSETCONVERTER::CTextureBaker::LoadPicture( path, picture ) && !picture.IsNULL() && picture->GetNumberOfChannelsPerPixel() > 0 )
        {
            const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
            const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
            const size_t count = (size_t) picture->GetWidthInPixels() * picture->GetHeightInPixels();
            for ( size_t t=0; t<count; ++t )
                if ( texels[ t * channels ] >= 128 )
                    ++holes;
        }
        approximations.push_back( CORE::UInt32ToString( holes ) + " hole vertices are drawn: the Ogre terrain has no holes" );
    }
    for ( size_t a=0; a<approximations.size(); ++a )
    {
        m_report.AddApproximation( SourceName, subject, approximations[ a ] );
        definition.approximations.push_back( approximations[ a ] );
    }

    // the definition
    definitionName = m_names.MakeFileName( base, PLUGINGLUE::OGRE::CTerrainDefinition::FileExtension, "terrain" );
    CORE::CString problem;
    CORE::CDataNode document;
    if ( !definition.Validate( problem ) || !definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        m_report.AddError( SourceName, definitionName, "the terrain definition cannot be made: " + problem );
        definitionName.Clear();
        return false;
    }
    if ( !foliageFile.IsNULLOrEmpty() )
        references.push_back( foliageFile );
    CORE::CDynamicBuffer bytes;
    ASSETCONVERTER::CCanonicalJson::ToJson( document, bytes );
    if ( !addFile( context, definitionName, bytes, references ) )
    {
        definitionName.Clear();
        return false;
    }
    files.push_back( definitionName );
    m_report.AddInfo( SourceName, subject, "terrain " + CORE::UInt32ToString( terrain.columns ) + " by " + CORE::UInt32ToString( terrain.rows ) + " vertices, " + CORE::UInt32ToString( quads ) + " quads per page, " +
                      CORE::UInt32ToString( pagesX ) + " by " + CORE::UInt32ToString( pagesZ ) + " page(s), " + CORE::UInt32ToString( (UInt32) definition.layers.size() ) + " layer(s)" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
