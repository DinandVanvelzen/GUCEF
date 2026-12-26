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

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#if !GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
  #include "pluginglueOGRE_CTerrainMeshBuilder.h"
  #define GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
  #endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#include "assetcookerOGRECOMMON_CCookedAssetNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H
  #include "assetcookerOGRENEXT_CMaterialGraphChecker.h"
  #define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H
  #endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H ? */
#else
  #ifndef GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H
  #include "assetcookerOGRE_CMaterialGraphChecker.h"
  #define GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H
  #endif /* GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

#include "assetcookerOGRE_CTerrainCooker.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#include "assetcookerOGRECOMMON_CDataObjectCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = GUCEF_ASSETCOOKER_OGRELINE_TARGET_NAME;

/** The extension of a material that holds the height of a terrain layer: heightTexture, heightChannel, heightConstant */
static const char* const TerrainLayerExtensionName = "GUCEF_terrain_layer";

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

    /** The quad of the terrain at cooked quad (i, j) as an index of a picture of (columns - 1) by (rows - 1) quads */
    UInt32 CellIndex( UInt32 i, UInt32 j ) const
    {
        const UInt32 cx = nx - 1;
        const UInt32 cz = nz - 1;
        if ( i >= cx ) i = cx - 1;
        if ( j >= cz ) j = cz - 1;
        UInt32 c, r;
        if ( !transposed )
        {
            c = flipX ? columns - 2 - i : i;
            r = flipZ ? rows - 2 - j : j;
        }
        else
        {
            r = flipX ? rows - 2 - i : i;
            c = flipZ ? columns - 2 - j : j;
        }
        return r * ( columns - 1 ) + c;
    }
};

struct CTerrainCooker::SLayerTextures
{
    CORE::CString albedoSpecular;
    CORE::CString normalHeight;
    CORE::CString surface;
};

/** A grass type as the runtime finds it: its foliage definition and its name in it */
struct CTerrainCooker::SGrassLink
{
    CORE::CString foliage;
    CORE::CString grassType;
};

/** A cooked grass map: the grass type, the mode and one entry per page (the picture of the page, "layer:<i>" or empty) */
struct CTerrainCooker::SGrassMapEntry
{
    SGrassLink link;
    CORE::CString mode;
    CORE::CString::StringVector pages;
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

/** The smallest texel value that is a hole at 'threshold' (0..1): the texel byte is a hole when it is at least threshold * 255 */
static UInt8
HoleMinimum( Float32 threshold )
{GUCEF_TRACE;

    return PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition::GetHoleMinimum( threshold );
}

/*-------------------------------------------------------------------------*/

static UInt8
TexelByte( Float32 value )
{GUCEF_TRACE;

    if ( !( value > 0.0f ) )
        return 0;
    if ( value >= 255.0f )
        return 255;
    return (UInt8) ( value + 0.5f );
}

/*-------------------------------------------------------------------------*/

/** The material of a terrain layer: by index, else by name; NULL when it has none */
static const ASSETCONVERTER::CAssetMaterial*
FindLayerMaterial( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( layer.material >= 0 && (size_t) layer.material < scene.m_materials.size() )
        return &scene.m_materials[ (size_t) layer.material ];
    if ( !layer.materialName.IsNULLOrEmpty() )
        for ( size_t m=0; m<scene.m_materials.size(); ++m )
            if ( scene.m_materials[ m ].m_name == layer.materialName )
                return &scene.m_materials[ m ];
    return GUCEF_NULL;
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

CTerrainCooker::CTerrainCooker( OGRECOMMON::COutputNames& names                         ,
                                ASSETCONVERTER::CTextureCooker& textures                    ,
                                const CORE::CString& resourcePath           ,
                                ASSETCONVERTER::CConversionReport& report   )
    : m_names( names )
    , m_textures( textures )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_maxLayers( DefaultMaxLayers )
    , m_textureArraySize( 0 )
    , m_writeSlices( true )
    , m_compositeTexelsPerQuad( 2 )
    , m_formatVersion( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition::FormatVersion )
    , m_pictures()
    , m_graphCodec( OGRECOMMON::CDataObjectCook::DefaultCodec )
    , m_collections()
    , m_hasCollections( false )
    , m_base()
    , m_reported()
    , m_addReference( GUCEF_NULL )
    , m_context( GUCEF_NULL )
{GUCEF_TRACE;

    m_offset[ 0 ] = m_offset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetGraphCodec( const CORE::CString& codec )
{GUCEF_TRACE;

    m_graphCodec = codec;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetParameterCollections( const GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection >& collections )
{GUCEF_TRACE;

    m_collections = collections;
    m_hasCollections = true;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetMaxLayers( UInt32 maxLayers )
{GUCEF_TRACE;

    m_maxLayers = maxLayers;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetTextureArraySize( UInt32 texels )
{GUCEF_TRACE;

    m_textureArraySize = texels;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetWriteSlices( bool writeSlices )
{GUCEF_TRACE;

    m_writeSlices = writeSlices;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetCompositeTexelsPerQuad( UInt32 texelsPerQuad )
{GUCEF_TRACE;

    m_compositeTexelsPerQuad = texelsPerQuad;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetFormatVersion( UInt32 version )
{GUCEF_TRACE;

    m_formatVersion = 1 == version ? 1 : PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition::FormatVersion;
}

/*-------------------------------------------------------------------------*/

const CTerrainCooker::SCachedPicture&
CTerrainCooker::GetCookedPicture( const CORE::CString& resourceName, bool colour )
{GUCEF_TRACE;

    const CORE::CString key = ( colour ? "c:" : "g:" ) + resourceName;
    TPictureMap::iterator found = m_pictures.find( key );
    if ( found != m_pictures.end() )
        return found->second;
    SCachedPicture& entry = m_pictures[ key ];
    IMAGE::TPixelMapPtr picture;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( m_textures.ToVfsPath( resourceName ), picture, entry.problem ) || picture.IsNULL() )
    {
        if ( entry.problem.IsNULLOrEmpty() )
            entry.problem = "the picture cannot be read";
        return entry;
    }
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    if ( DATATYPE_UINT8 != picture->GetPixelComponentDataType() || channels < 1 || channels > 4 || 0 == picture->GetWidthInPixels() || 0 == picture->GetHeightInPixels() )
    {
        entry.problem = "the picture is not an 8 bit picture of 1 to 4 channels";
        return entry;
    }
    entry.width = picture->GetWidthInPixels();
    entry.height = picture->GetHeightInPixels();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    const size_t count = (size_t) entry.width * entry.height;
    if ( colour )
    {
        entry.bytes.resize( count * 4 );
        for ( size_t i=0; i<count; ++i )
        {
            const UInt8* in = texels + i * channels;
            UInt8* out = &entry.bytes[ i * 4 ];
            if ( channels >= 3 )
            {
                out[ 0 ] = in[ 0 ]; out[ 1 ] = in[ 1 ]; out[ 2 ] = in[ 2 ];
                out[ 3 ] = 4 == channels ? in[ 3 ] : 255;
            }
            else
            {
                out[ 0 ] = out[ 1 ] = out[ 2 ] = in[ 0 ];
                out[ 3 ] = 2 == channels ? in[ 1 ] : 255;
            }
        }
    }
    else
    {
        entry.bytes.resize( count );
        for ( size_t i=0; i<count; ++i )
            entry.bytes[ i ] = texels[ i * channels ];
    }
    entry.ok = true;
    return entry;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::ReadCookedColour( void* user, const CORE::CString& resourceName, const CORE::CString& /*resourceGroup*/,
                                  GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem )
{GUCEF_TRACE;

    const SCachedPicture& picture = static_cast< CTerrainCooker* >( user )->GetCookedPicture( resourceName, true );
    if ( !picture.ok )
    {
        problem = "the cooked picture " + resourceName + ": " + picture.problem;
        return false;
    }
    rgba = picture.bytes;
    width = picture.width;
    height = picture.height;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::ReadCookedGrey( void* user, const CORE::CString& resourceName, const CORE::CString& /*resourceGroup*/,
                                GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    const SCachedPicture& picture = static_cast< CTerrainCooker* >( user )->GetCookedPicture( resourceName, false );
    if ( !picture.ok )
    {
        problem = "the cooked picture " + resourceName + ": " + picture.problem;
        return false;
    }
    if ( picture.width != picture.height )
    {
        problem = "the cooked picture " + resourceName + " is not a square";
        return false;
    }
    bytes = picture.bytes;
    size = picture.width;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookSlices( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition& definition, const CORE::CString& subject, TReferenceCallback addReference, void* context,
                            CORE::CString::StringVector& references, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    typedef PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition::CLayer TLayer;
    typedef GUCEF::map< CORE::CString, CORE::CString > TNameMap;
    // a table with aggregate initialisation; the fill is that of the runtime for a layer without the picture
    struct SKind
    {
        const CORE::CString& ( TLayer::* getPicture )( void ) const;
        void ( TLayer::* setSlice )( const CORE::CString& value );
        const char* name;
        ASSETCONVERTER::TTextureUsage usage;
        IMAGE::TColourSpace colourSpace;
        IMAGE::TImageContent content;
        UInt8 fill[ 4 ];
    };
    static const SKind kinds[ 3 ] =
    {
        { &TLayer::GetAlbedoSpecular, &TLayer::SetAlbedoSpecularSlice, "albedo" , ASSETCONVERTER::TEXTUREUSAGE_COLOUR, IMAGE::COLOURSPACE_SRGB  , IMAGE::IMAGECONTENT_COLOUR   , { 255, 255, 255, 0 }   },
        { &TLayer::GetNormalHeight  , &TLayer::SetNormalHeightSlice  , "normal" , ASSETCONVERTER::TEXTUREUSAGE_NORMAL, IMAGE::COLOURSPACE_LINEAR, IMAGE::IMAGECONTENT_NORMALMAP, { 128, 128, 255, 255 } },
        { &TLayer::GetSurface       , &TLayer::SetSurfaceSlice       , "surface", ASSETCONVERTER::TEXTUREUSAGE_COLOUR, IMAGE::COLOURSPACE_LINEAR, IMAGE::IMAGECONTENT_DATA     , { 0, 255, 255, 255 }   }
    };
    const ASSETCONVERTER::CCookProfile& profile = m_textures.GetProfile();
    CORE::CString written;
    for ( UInt32 k=0; k<3; ++k )
    {
        const SKind& kind = kinds[ k ];
        ASSETCONVERTER::CTextureEncodeSettings settings;
        // the runtime reads four channels, of the surface three
        if ( !m_textures.CanCompress( kind.usage, ASSETCONVERTER::CTextureCooker::READER_ALL_CHANNELS, 2 != k, settings.m_format, m_report ) )
            continue;
        settings.m_container = ASSETCONVERTER::CTextureEncoder::GetContainer( settings.m_format, profile.m_container );
        settings.m_quality = profile.m_textureQuality;
        settings.m_colourSpace = kind.colourSpace;
        settings.m_content = kind.content;

        GUCEF::vector< IMAGE::TPixelMapPtr > pictures( definition.layers.size() );
        UInt32 largest = 0;
        for ( size_t l=0; l<definition.layers.size(); ++l )
        {
            const CORE::CString& name = ( definition.layers[ l ].*( kind.getPicture ) )();
            CORE::CString problem;
            if ( !name.IsNULLOrEmpty() && ASSETCONVERTER::CTextureBaker::LoadPicture( m_textures.ToVfsPath( name ), pictures[ l ], problem ) && !pictures[ l ].IsNULL() )
                largest = std::max( largest, std::max( pictures[ l ]->GetWidthInPixels(), pictures[ l ]->GetHeightInPixels() ) );
        }
        if ( 0 == largest )
            continue;
        UInt32 side = m_textureArraySize > 0 ? m_textureArraySize : NextPowerOfTwo( largest );
        while ( profile.m_maxTextureSize > 0 && side > profile.m_maxTextureSize )
            side /= 2;
        if ( side < 4 || 0 != side % 4 )
            continue;

        TNameMap slices;
        for ( size_t l=0; l<definition.layers.size(); ++l )
        {
            TLayer& layer = definition.layers[ l ];
            // the roughness of the surface, in green, gets the relief that the normals of the layer lose when they are made smaller
            const bool hasRelief = 2 == k && !pictures[ l ].IsNULL() && !layer.GetNormalHeight().IsNULLOrEmpty();
            const CORE::CString source = pictures[ l ].IsNULL() ? CORE::CString::Empty : ( layer.*( kind.getPicture ) )() + ( hasRelief ? "|" + layer.GetNormalHeight() : CORE::CString::Empty );
            TNameMap::const_iterator known = slices.find( source );
            if ( known != slices.end() )
            {
                ( layer.*( kind.setSlice ) )( (*known).second );
                continue;
            }
            IMAGE::TPixelMapPtr slice;
            CORE::CString problem;
            CORE::CDynamicBuffer bytes;
            bool isMade = true;
            if ( pictures[ l ].IsNULL() )
            {
                slice = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
                UInt8* texels = static_cast< UInt8* >( slice->GetDataPtr() );
                for ( size_t t=0; t<(size_t) side * side * 4; ++t )
                    texels[ t ] = kind.fill[ t % 4 ];
            }
            else
            if ( hasRelief )
            {
                IMAGE::TPixelMapPtr normals;
                IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
                Float32 gain = 0.0f;
                isMade = ASSETCONVERTER::CTextureBaker::LoadPicture( m_textures.ToVfsPath( layer.GetNormalHeight() ), normals, problem ) && !normals.IsNULL() &&
                         ASSETCONVERTER::CTextureEncoder::MakeRoughnessLevels( *pictures[ l ], 1, *normals, 1.0f, side, side, settings, levels, gain, problem ) &&
                         ASSETCONVERTER::CTextureEncoder::EncodeLevels( levels, settings, bytes, problem );
            }
            else
            {
                IMAGE::TPixelMapPtr rgba( GUCEF_NEW IMAGE::CPixelMap( *pictures[ l ] ) );
                isMade = rgba->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
                slice = rgba;
                if ( isMade && ( side != rgba->GetWidthInPixels() || side != rgba->GetHeightInPixels() ) )
                    isMade = ASSETCONVERTER::CTextureEncoder::Resize( *rgba, side, side, settings, slice );
                if ( !isMade )
                    problem = "the picture cannot be resampled";
            }
            isMade = isMade && ( hasRelief || ASSETCONVERTER::CTextureEncoder::Encode( *slice, settings, bytes, problem ) );
            const CORE::CString name = m_names.MakeFileName( m_base + "_l" + CORE::UInt32ToString( (UInt32) l ) + "_" + kind.name + "_slice", settings.m_container, "slice" );
            const CORE::CString path = m_textures.ToVfsPath( name );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
            if ( !isMade || !vfs.StoreAsFile( path, bytes, 0, true ) )
            {
                m_report.AddError( SourceName, name, "the compressed slice of the layer " + layer.GetName() + " cannot be written to " + path + ( problem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + problem ) );
                return false;
            }
            if ( GUCEF_NULL != addReference )
                addReference( context, name, CORE::CString::StringVector() );
            slices[ source ] = name;
            ( layer.*( kind.setSlice ) )( name );
            references.push_back( name );
            files.push_back( name );
        }
        written += ( written.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + kind.name + " " + settings.m_format + " of " + CORE::UInt32ToString( side ) + " texels";
    }
    if ( !written.IsNULLOrEmpty() )
        m_report.AddInfo( SourceName, subject, "the pictures of the layers are written as compressed slices of texture arrays too: " + written );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookComposites( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition& definition, const CORE::CString& subject, TReferenceCallback addReference, void* context,
                                CORE::CString::StringVector& references, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT

    definition.compositeTexelsPerQuad = 0;
    return true;

    #else

    m_pictures.clear();
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainMeshBuilder builder;
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainMeshBuilder::SOptions options;
    options.compositeTexelsPerQuad = m_compositeTexelsPerQuad;
    options.colourReader = &CTerrainCooker::ReadCookedColour;
    options.greyReader = &CTerrainCooker::ReadCookedGrey;
    options.readerUser = this;
    builder.SetOptions( options );
    UInt32 written = 0;
    for ( size_t p=0; p<definition.pages.size(); ++p )
    {
        PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition::CPage& page = definition.pages[ p ];
        GUCEF::vector< UInt8 > rgba;
        UInt32 size = 0;
        CORE::CString problem;
        if ( !builder.ComposePage( definition, (UInt32) p, CORE::CString::Empty, rgba, size, problem ) )
        {
            m_report.AddWarning( SourceName, subject, "the composite picture of the page " + CORE::UInt32ToString( page.GetX() ) + "," + CORE::UInt32ToString( page.GetZ() ) + " cannot be made: the runtime blends it (" + problem + ")" );
            continue;
        }
        const IMAGE::CPixelMap picture( &rgba[ 0 ], size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
        const CORE::CString name = m_names.MakeFileName( m_base + ".p" + CORE::UInt32ToString( page.GetX() ) + "_" + CORE::UInt32ToString( page.GetZ() ) + "_composite", "png", "composite" );
        const CORE::CString path = m_textures.ToVfsPath( name );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
        if ( !ASSETCONVERTER::CTextureBaker::SavePng( path, picture ) )
        {
            m_report.AddError( SourceName, name, "the composite picture cannot be written to " + path );
            m_pictures.clear();
            return false;
        }
        if ( GUCEF_NULL != addReference )
            addReference( context, name, CORE::CString::StringVector() );
        page.SetComposite( name );
        references.push_back( name );
        files.push_back( name );
        ++written;
    }
    definition.compositeTexelsPerQuad = written > 0 ? m_compositeTexelsPerQuad : 0;
    m_pictures.clear();
    return true;

    #endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::SetSettings( const CORE::CDataNode& settings )
{GUCEF_TRACE;

    SetMaxLayers( settings.GetAttributeValueOrChildValueByName( "terrainMaxLayers" ).AsUInt32( DefaultMaxLayers ) );
    SetTextureArraySize( settings.GetAttributeValueOrChildValueByName( "terrainTextureArraySize" ).AsUInt32( 0 ) );
    SetWriteSlices( settings.GetAttributeValueOrChildValueByName( "terrainLayerSlices" ).AsBool( true ) );
    SetCompositeTexelsPerQuad( settings.GetAttributeValueOrChildValueByName( "terrainCompositeTexelsPerQuad" ).AsUInt32( 2 ) );
    SetFormatVersion( settings.GetAttributeValueOrChildValueByName( "terrainFormatVersion" ).AsUInt32( 2 ) );
    SetGraphCodec( settings.GetAttributeValueOrChildValueByName( OGRECOMMON::CDataObjectCook::CodecSetting ).AsString( OGRECOMMON::CDataObjectCook::DefaultCodec ) );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookScene( const ASSETCONVERTER::CAssetScene& scene                                 ,
                           const CORE::CDataNode& sidecar                                           ,
                           const CORE::CString& foliageFile                                         ,
                           const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes      ,
                           OGRECOMMON::CIScenePropertySink& properties                              ,
                           CORE::CString::StringVector& definitions                                 ,
                           TFileCallback addFile                                                    ,
                           TReferenceCallback addReference                                          ,
                           void* context                                                            )
{GUCEF_TRACE;

    GUCEF::vector< ASSETCONVERTER::CAssetTerrain > terrains;
    GUCEF::vector< Int32 > terrainNodes;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadTerrains( sidecar, terrains, terrainNodes ) )
        m_report.AddWarning( SourceName, m_names.GetAssetStem(), "a terrain of the sidecar cannot be read" );
    if ( terrains.empty() && !scene.m_terrains.empty() )
    {
        terrains = scene.m_terrains;
        terrainNodes.assign( terrains.size(), -1 );
    }
    if ( terrains.empty() )
        return true;
    if ( scene.m_parameterCollections.empty() )
    {
        GUCEF::vector< ASSETCONVERTER::CAssetParameterCollection > collections;
        if ( ASSETCONVERTER::CConversionSidecar::ReadParameterCollections( sidecar, collections ) )
            SetParameterCollections( collections );
    }
    bool isDone = true;
    for ( size_t t=0; t<terrains.size(); ++t )
    {
        Int32 node = terrainNodes[ t ];
        if ( node < 0 || (size_t) node >= scene.m_nodes.size() )
        {
            node = -1;
            for ( size_t n=0; n<scene.m_nodes.size() && node < 0; ++n )
                if ( scene.m_nodes[ n ].terrain == (Int32) t )
                    node = (Int32) n;
        }
        CORE::CString definitionName;
        CORE::CString::StringVector files;
        if ( !Cook( terrains[ t ], scene, foliageFile, grassTypes, definitionName, files, addFile, addReference, context ) )
        {
            isDone = false;
            continue;
        }
        definitions.push_back( definitionName );
        if ( node < 0 )
        {
            m_report.AddWarning( SourceName, terrains[ t ].name, "the node of the terrain is not in the intermediate: the scene does not name its definition" );
            continue;
        }
        properties.SetNodeProperty( (UInt32) node, "str", "terrain", definitionName );
        if ( 0.0f != m_offset[ 0 ] )
            properties.SetNodeProperty( (UInt32) node, "float", "terrainOffsetX", CORE::FloatToString( m_offset[ 0 ] ) );
        if ( 0.0f != m_offset[ 1 ] )
            properties.SetNodeProperty( (UInt32) node, "float", "terrainOffsetZ", CORE::FloatToString( m_offset[ 1 ] ) );
    }
    return isDone;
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
    // the largest sums stay, the earlier layer among equal sums
    while ( maxLayers > 0 && used.size() > maxLayers )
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

void
CTerrainCooker::ComputeSquareGrid( UInt32 columns, UInt32 rows, Float32 spacingX, Float32 spacingZ, UInt32& outColumns, UInt32& outRows, Float32& spacing )
{GUCEF_TRACE;

    spacing = spacingX < spacingZ ? spacingX : spacingZ;
    if ( !( spacing > 0.0f ) )
    {
        outColumns = columns;
        outRows = rows;
        return;
    }
    const Float64 extentX = (Float64) ( columns > 1 ? columns - 1 : 0 ) * spacingX;
    const Float64 extentZ = (Float64) ( rows > 1 ? rows - 1 : 0 ) * spacingZ;
    outColumns = (UInt32) floor( extentX / spacing + 0.5 ) + 1;
    outRows = (UInt32) floor( extentZ / spacing + 0.5 ) + 1;
}

/*-------------------------------------------------------------------------*/

void
CTerrainCooker::ResampleToSquare( const GUCEF::vector< Float32 >& source, UInt32 width, UInt32 height, Float32 spacingX, Float32 spacingZ,
                                  UInt32 outWidth, UInt32 outHeight, Float32 spacing, bool cells, bool nearest, GUCEF::vector< Float32 >& out )
{GUCEF_TRACE;

    out.assign( (size_t) outWidth * outHeight, 0.0f );
    if ( 0 == width || 0 == height || source.size() < (size_t) width * height || !( spacingX > 0.0f ) || !( spacingZ > 0.0f ) )
        return;
    const Float32 centre = cells ? 0.5f : 0.0f;
    for ( UInt32 k=0; k<outHeight; ++k )
    {
        // the position in source texels, texel centres at whole numbers
        Float32 fz = ( (Float32) k + centre ) * spacing / spacingZ - centre;
        if ( fz < 0.0f ) fz = 0.0f;
        if ( fz > (Float32) ( height - 1 ) ) fz = (Float32) ( height - 1 );
        for ( UInt32 i=0; i<outWidth; ++i )
        {
            Float32 fx = ( (Float32) i + centre ) * spacing / spacingX - centre;
            if ( fx < 0.0f ) fx = 0.0f;
            if ( fx > (Float32) ( width - 1 ) ) fx = (Float32) ( width - 1 );
            Float32 value = 0.0f;
            if ( nearest )
            {
                const UInt32 x = (UInt32) ( fx + 0.5f ) < width ? (UInt32) ( fx + 0.5f ) : width - 1;
                const UInt32 z = (UInt32) ( fz + 0.5f ) < height ? (UInt32) ( fz + 0.5f ) : height - 1;
                value = source[ (size_t) z * width + x ];
            }
            else
            {
                const UInt32 x0 = (UInt32) fx;
                const UInt32 z0 = (UInt32) fz;
                const UInt32 x1 = x0 + 1 < width ? x0 + 1 : x0;
                const UInt32 z1 = z0 + 1 < height ? z0 + 1 : z0;
                const Float32 tx = fx - (Float32) x0;
                const Float32 tz = fz - (Float32) z0;
                const Float32 a = source[ (size_t) z0 * width + x0 ] * ( 1.0f - tx ) + source[ (size_t) z0 * width + x1 ] * tx;
                const Float32 b = source[ (size_t) z1 * width + x0 ] * ( 1.0f - tx ) + source[ (size_t) z1 * width + x1 ] * tx;
                value = a * ( 1.0f - tz ) + b * tz;
            }
            out[ (size_t) k * outWidth + i ] = value;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CutPageHoles( const GUCEF::vector< UInt8 >& holes, UInt32 width, UInt32 height, bool perQuad, UInt32 pageQuads,
                              UInt32 pageX, UInt32 pageZ, GUCEF::vector< UInt8 >& out, UInt8 minimum )
{GUCEF_TRACE;

    const UInt32 side = perQuad ? pageQuads : pageQuads + 1;
    out.assign( (size_t) side * side, 0 );
    bool any = false;
    for ( UInt32 k=0; k<side; ++k )
    {
        const UInt64 z = (UInt64) pageZ * pageQuads + k;
        if ( z >= height )
            break;
        for ( UInt32 i=0; i<side; ++i )
        {
            const UInt64 x = (UInt64) pageX * pageQuads + i;
            if ( x >= width )
                break;
            const size_t index = (size_t) ( z * width + x );
            if ( index < holes.size() && 0 != holes[ index ] )
            {
                out[ (size_t) k * side + i ] = holes[ index ];
                any = any || holes[ index ] >= minimum;
            }
        }
    }
    return any;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CutPageWeights( const GUCEF::vector< UInt8 >& weights, UInt32 width, UInt32 height, UInt32 pageQuads,
                                UInt32 pageX, UInt32 pageZ, GUCEF::vector< UInt8 >& out )
{GUCEF_TRACE;

    const UInt32 side = pageQuads + 1;
    out.assign( (size_t) side * side, 0 );
    bool any = false;
    for ( UInt32 k=0; k<side; ++k )
    {
        const UInt64 z = (UInt64) pageZ * pageQuads + k;
        if ( z >= height )
            break;
        for ( UInt32 i=0; i<side; ++i )
        {
            const UInt64 x = (UInt64) pageX * pageQuads + i;
            if ( x >= width )
                break;
            const size_t index = (size_t) ( z * width + x );
            if ( index < weights.size() && 0 != weights[ index ] )
            {
                out[ (size_t) k * side + i ] = weights[ index ];
                any = true;
            }
        }
    }
    return any;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::LoadGridPicture( const CORE::CString& path, const SGrid& grid, bool cells, GUCEF::vector< Float32 >& values, CORE::CString& problem )
{GUCEF_TRACE;

    const UInt32 width = cells ? grid.columns - 1 : grid.columns;
    const UInt32 height = cells ? grid.rows - 1 : grid.rows;
    const UInt32 outX = cells ? grid.nx - 1 : grid.nx;
    const UInt32 outZ = cells ? grid.nz - 1 : grid.nz;
    values.assign( (size_t) outX * outZ, 0.0f );
    IMAGE::TPixelMapPtr picture;
    if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( path, picture, problem ) || picture.IsNULL() )
        return false;
    if ( picture->GetWidthInPixels() != width || picture->GetHeightInPixels() != height )
    {
        problem = "the picture " + path + " is " + CORE::UInt32ToString( picture->GetWidthInPixels() ) + " by " + CORE::UInt32ToString( picture->GetHeightInPixels() ) +
                  " texels instead of " + CORE::UInt32ToString( width ) + " by " + CORE::UInt32ToString( height );
        return false;
    }
    const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    if ( channels < 1 || GUCEF_NULL == texels || DATATYPE_UINT8 != picture->GetPixelComponentDataType() )
    {
        problem = "the picture " + path + " has no 8 bit channels";
        return false;
    }
    for ( UInt32 j=0; j<outZ; ++j )
        for ( UInt32 i=0; i<outX; ++i )
            values[ (size_t) j * outX + i ] = (Float32) texels[ (size_t) ( cells ? grid.CellIndex( i, j ) : grid.Index( i, j ) ) * channels ];
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTerrainCooker::WriteFlatTexture( const CORE::CString& stem, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    const CORE::CString name = OGRECOMMON::COutputNames::ToResourceName( "textures/" + stem + ".png", m_resourcePath );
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
            colour[ c ] = material->m_baseColorFactor[ c ];
        roughness = material->m_roughnessFactor;
    }
    textures.albedoSpecular = WriteFlatTexture( "terrain_flat_" + Hex( MATH::NormalizedToByte( colour[ 0 ] ) ) + Hex( MATH::NormalizedToByte( colour[ 1 ] ) ) + Hex( MATH::NormalizedToByte( colour[ 2 ] ) ) + Hex( MATH::NormalizedToByte( 1.0f - roughness ) ),
                                                MATH::NormalizedToByte( colour[ 0 ] ), MATH::NormalizedToByte( colour[ 1 ] ), MATH::NormalizedToByte( colour[ 2 ] ), MATH::NormalizedToByte( 1.0f - roughness ) );
    textures.normalHeight = WriteFlatTexture( "terrain_flat_normal", 128, 128, 255, 255 );
    return !textures.albedoSpecular.IsNULLOrEmpty() && !textures.normalHeight.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::ResolveTexture( const ASSETCONVERTER::CAssetTexture& texture, const CORE::CString& layerName, const CORE::CString& slot, CORE::CString& path )
{GUCEF_TRACE;

    path.Clear();
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CTerrainCooker: the " << slot << " texture " << texture.m_name << " of layer " << layerName << ": baked \"" << texture.m_bakedPath <<
               "\", " << texture.m_sources.size() << " sources, " << texture.m_operations.size() << " operations, texel operations " << ( texture.HasTexelOperations() ? "yes" : "no" ) );
    if ( !texture.m_bakedPath.IsNULLOrEmpty() )
    {
        path = texture.m_bakedPath;
        return true;
    }
    if ( texture.m_missing || texture.m_sources.empty() || texture.m_sources[ 0 ].IsNULLOrEmpty() )
        return false;
    if ( !texture.HasTexelOperations() )
    {
        path = texture.m_sources[ 0 ];
        return true;
    }

    // the operations change texels: run them into a plain picture beside the cooked files
    ASSETCONVERTER::CTextureBaker::TPixelMapVector pictures;
    CORE::CString problem;
    for ( size_t i=0; i<texture.m_sources.size(); ++i )
    {
        IMAGE::TPixelMapPtr picture;
        if ( !ASSETCONVERTER::CTextureBaker::LoadPicture( texture.m_sources[ i ], picture, problem ) || picture.IsNULL() )
        {
            m_report.AddWarning( SourceName, layerName, "the " + slot + " texture " + texture.m_name + " cannot be read: " + problem );
            return false;
        }
        pictures.push_back( picture );
    }
    IMAGE::TPixelMapPtr result;
    if ( !ASSETCONVERTER::CTextureBaker::ApplyOperations( texture, pictures, result, problem ) || result.IsNULL() )
    {
        m_report.AddWarning( SourceName, layerName, "the operations of the " + slot + " texture " + texture.m_name + " cannot be applied: " + problem );
        return false;
    }
    const CORE::CString name = m_names.MakeFileName( m_base + "_" + layerName + "_" + slot + "_src", "png", "src" );
    const CORE::CString vfsPath = m_textures.ToVfsPath( name );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
    if ( !ASSETCONVERTER::CTextureBaker::SavePng( vfsPath, *result ) )
    {
        m_report.AddWarning( SourceName, layerName, "the " + slot + " texture " + texture.m_name + " cannot be written to " + vfsPath );
        return false;
    }
    path = vfsPath;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::ResolveReference( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& layerName,
                                  const CORE::CString& slot, CORE::CString& path )
{GUCEF_TRACE;

    if ( !reference.IsUsed() || reference.textureIndex < 0 || (size_t) reference.textureIndex >= scene.m_textures.size() )
        return false;
    return ResolveTexture( scene.m_textures[ reference.textureIndex ], layerName, slot, path );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::WriteGreyPicture( const CORE::CString& name, const GUCEF::vector< UInt8 >& texels, UInt32 width, UInt32 height, TReferenceCallback addReference, void* context )
{GUCEF_TRACE;

    const IMAGE::CPixelMap picture( &texels[ 0 ], width, height, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 );
    const CORE::CString path = m_textures.ToVfsPath( name );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !ASSETCONVERTER::CTextureBaker::SavePng( path, picture ) )
    {
        m_report.AddError( SourceName, name, "the picture cannot be written to " + path );
        return false;
    }
    if ( GUCEF_NULL != addReference )
        addReference( context, name, CORE::CString::StringVector() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookSurface( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMaterial& material, SLayerTextures& textures )
{GUCEF_TRACE;

    textures.surface.Clear();
    CORE::CString metallicRoughness, occlusion;
    const bool hasMetallicRoughness = ResolveReference( scene, material.m_metallicRoughnessTexture, layer.name, "metallicRoughness", metallicRoughness );
    const bool hasOcclusion = ResolveReference( scene, material.m_occlusionTexture, layer.name, "occlusion", occlusion );
    if ( !hasMetallicRoughness && !hasOcclusion )
    {
        if ( !( fabsf( material.m_metallicFactor ) > 1.0e-4f ) )
            return true;        // a dielectric without textures: the runtime defaults serve
        textures.surface = WriteFlatTexture( "terrain_flat_surface_" + Hex( MATH::NormalizedToByte( material.m_metallicFactor ) ) + Hex( MATH::NormalizedToByte( material.m_roughnessFactor ) ),
                                             MATH::NormalizedToByte( material.m_metallicFactor ), MATH::NormalizedToByte( material.m_roughnessFactor ), 255, 255 );
        return !textures.surface.IsNULLOrEmpty();
    }

    // R metallic (glTF B), G roughness (glTF G), B occlusion (R of the occlusion texture)
    ASSETCONVERTER::CAssetTexture derived;
    derived.m_name = layer.name + " surface";
    derived.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
    Int32 sources[ 4 ] = { -1, -1, -1, -1 };
    UInt32 channels[ 4 ] = { 2, 1, 0, 3 };
    if ( hasMetallicRoughness )
    {
        derived.m_sources.push_back( metallicRoughness );
        sources[ 0 ] = sources[ 1 ] = 0;
    }
    if ( hasOcclusion )
    {
        if ( hasMetallicRoughness && occlusion == metallicRoughness )
            sources[ 2 ] = 0;
        else
        {
            sources[ 2 ] = (Int32) derived.m_sources.size();
            derived.m_sources.push_back( occlusion );
        }
    }
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    if ( hasMetallicRoughness )
    {
        if ( !NearOne( material.m_metallicFactor ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x1, material.m_metallicFactor, 0.0f ) );
        if ( !NearOne( material.m_roughnessFactor ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, material.m_roughnessFactor, 0.0f ) );
    }
    else
    {
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x1, 0.0f, material.m_metallicFactor ) );
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x2, 0.0f, material.m_roughnessFactor ) );
    }
    if ( hasOcclusion )
    {
        const Float32 strength = material.m_occlusionTexture.scale;
        if ( !NearOne( strength ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, strength, 1.0f - strength ) );
    }
    else
    {
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, 0.0f, 1.0f ) );
    }
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
    if ( !m_textures.CookDerived( derived, textures.surface, m_report ) )
    {
        textures.surface.Clear();
        m_report.AddWarning( SourceName, layer.name, "the surface texture of the terrain layer cannot be made: the layer is drawn without metallic, roughness and occlusion" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookLayerTextures( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, SLayerTextures& textures )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial* material = GUCEF_NULL;
    if ( layer.material >= 0 && (size_t) layer.material < scene.m_materials.size() )
        material = &scene.m_materials[ layer.material ];
    else
    if ( !layer.materialName.IsNULLOrEmpty() )
        for ( size_t m=0; m<scene.m_materials.size() && GUCEF_NULL == material; ++m )
            if ( scene.m_materials[ m ].m_name == layer.materialName )
                material = &scene.m_materials[ m ];

    CORE::CString baseSource;
    if ( GUCEF_NULL == material )
    {
        m_report.AddWarning( SourceName, layer.name, "the terrain layer has no material: it gets a flat grey surface" );
        return MakeFlatTextures( GUCEF_NULL, textures );
    }
    if ( !ResolveReference( scene, material->m_baseColorTexture, layer.name, "baseColor", baseSource ) )
    {
        m_report.AddWarning( SourceName, layer.name, "the material " + material->m_name + " of the terrain layer has no usable base colour texture: the layer gets a flat colour" );
        if ( !MakeFlatTextures( material, textures ) || !CookSurface( layer, scene, *material, textures ) )
            return false;
        if ( !textures.surface.IsNULLOrEmpty() && m_reported.insert( textures.surface ).second && GUCEF_NULL != m_addReference )
            m_addReference( m_context, textures.surface, CORE::CString::StringVector() );
        return true;
    }

    // albedo in RGB, specular (1 - roughness) in A
    ASSETCONVERTER::CAssetTexture derived;
    derived.m_name = layer.name + " albedo specular";
    derived.m_usage = ASSETCONVERTER::TEXTUREUSAGE_COLOUR;
    derived.m_sources.push_back( baseSource );
    Int32 sources[ 4 ] = { 0, 0, 0, -1 };
    UInt32 channels[ 4 ] = { 0, 1, 2, 3 };
    CORE::CString roughnessSource;
    const bool hasRoughness = ResolveReference( scene, material->m_metallicRoughnessTexture, layer.name, "metallicRoughness", roughnessSource );
    if ( hasRoughness )
    {
        if ( roughnessSource == baseSource )
            sources[ 3 ] = 0;
        else
        {
            derived.m_sources.push_back( roughnessSource );
            sources[ 3 ] = 1;
        }
        channels[ 3 ] = 1;
    }
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( sources, channels ) );
    if ( hasRoughness )
    {
        if ( !NearOne( material->m_roughnessFactor ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x8, material->m_roughnessFactor, 0.0f ) );
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Invert( 0x8 ) );
    }
    else
    {
        derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x8, 0.0f, 1.0f - material->m_roughnessFactor ) );
    }
    for ( UInt32 c=0; c<3; ++c )
        if ( !NearOne( material->m_baseColorFactor[ c ] ) )
            derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 1u << c, (Float32) pow( (Float64) material->m_baseColorFactor[ c ], 1.0 / 2.2 ), 0.0f ) );
    derived.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_SRGB ) );
    if ( !m_textures.CookDerived( derived, textures.albedoSpecular, m_report ) )
    {
        m_report.AddWarning( SourceName, layer.name, "the albedo texture of the terrain layer cannot be made: the layer gets a flat colour" );
        if ( !MakeFlatTextures( material, textures ) || !CookSurface( layer, scene, *material, textures ) )
            return false;
        if ( !textures.surface.IsNULLOrEmpty() && m_reported.insert( textures.surface ).second && GUCEF_NULL != m_addReference )
            m_addReference( m_context, textures.surface, CORE::CString::StringVector() );
        return true;
    }

    // the normal in RGB (scaled by the normal scale), the height of the layer in A (1 without one)
    CORE::CString normalSource, heightSource;
    const bool hasNormal = ResolveReference( scene, material->m_normalTexture, layer.name, "normal", normalSource );
    bool hasHeight = ( !layer.height.m_sources.empty() || !layer.height.m_bakedPath.IsNULLOrEmpty() ) &&
                     ResolveTexture( layer.height, layer.name, "height", heightSource );
    UInt32 heightChannel = 0;
    bool hasHeightConstant = false;
    Float32 heightConstant = 1.0f;
    const CORE::CDataNode* terrainLayer = hasHeight ? GUCEF_NULL : material->m_extensions.FindChild( TerrainLayerExtensionName );
    if ( GUCEF_NULL != terrainLayer )
    {
        // the extension of the material: a channel of a texture of the scene, else a constant
        const Int32 heightTexture = terrainLayer->GetAttributeValueOrChildValueByName( "heightTexture" ).AsInt32( -1 );
        if ( heightTexture >= 0 && ResolveReference( scene, ASSETCONVERTER::CAssetTextureReference( heightTexture ), layer.name, "height", heightSource ) )
        {
            hasHeight = true;
            heightChannel = terrainLayer->GetAttributeValueOrChildValueByName( "heightChannel" ).AsUInt32( 0 );
            if ( heightChannel > 3 )
                heightChannel = 0;
        }
        else
        if ( terrainLayer->IsAttribute( "heightConstant" ) || GUCEF_NULL != terrainLayer->FindChild( "heightConstant" ) )
        {
            hasHeightConstant = true;
            heightConstant = terrainLayer->GetAttributeValueOrChildValueByName( "heightConstant" ).AsFloat32( 1.0f );
        }
    }
    if ( hasHeightConstant && !hasNormal )
    {
        // no normal texture: a flat normal with the constant height
        textures.normalHeight = WriteFlatTexture( "terrain_flat_normal_h" + Hex( MATH::NormalizedToByte( heightConstant ) ), 128, 128, 255, MATH::NormalizedToByte( heightConstant ) );
    }
    else
    if ( hasNormal || hasHeight || hasHeightConstant )
    {
        ASSETCONVERTER::CAssetTexture normal;
        normal.m_name = layer.name + " normal height";
        normal.m_usage = ASSETCONVERTER::TEXTUREUSAGE_NORMAL;
        Int32 normalSources[ 4 ] = { -1, -1, -1, -1 };
        const UInt32 normalChannels[ 4 ] = { 0, 1, 2, heightChannel };
        if ( hasNormal )
        {
            normal.m_sources.push_back( normalSource );
            normalSources[ 0 ] = normalSources[ 1 ] = normalSources[ 2 ] = 0;
        }
        if ( hasHeight )
        {
            normalSources[ 3 ] = (Int32) normal.m_sources.size();
            normal.m_sources.push_back( heightSource );
        }
        normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::Pack( normalSources, normalChannels ) );
        if ( hasNormal )
        {
            const Float32 scale = material->m_normalTexture.scale;
            if ( !NearOne( scale ) )
                normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::NormalScale( scale ) );
        }
        else
        {
            normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x3, 0.0f, 128.0f / 255.0f ) );
            normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x4, 0.0f, 1.0f ) );
        }
        if ( hasHeightConstant )
            normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ScaleBias( 0x8, 0.0f, heightConstant ) );
        normal.m_operations.push_back( ASSETCONVERTER::CTextureOperation::ColourSpaceTag( IMAGE::COLOURSPACE_LINEAR ) );
        if ( !m_textures.CookDerived( normal, textures.normalHeight, m_report ) )
            textures.normalHeight.Clear();
    }
    if ( textures.normalHeight.IsNULLOrEmpty() )
        textures.normalHeight = WriteFlatTexture( "terrain_flat_normal", 128, 128, 255, 255 );

    if ( !CookSurface( layer, scene, *material, textures ) )
        return false;

    if ( m_reported.insert( textures.albedoSpecular ).second && GUCEF_NULL != m_addReference )
        m_addReference( m_context, textures.albedoSpecular, CORE::CString::StringVector() );
    if ( m_reported.insert( textures.normalHeight ).second && GUCEF_NULL != m_addReference )
        m_addReference( m_context, textures.normalHeight, CORE::CString::StringVector() );
    if ( !textures.surface.IsNULLOrEmpty() && m_reported.insert( textures.surface ).second && GUCEF_NULL != m_addReference )
        m_addReference( m_context, textures.surface, CORE::CString::StringVector() );
    return !textures.normalHeight.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::MakeGrassLink( const CORE::CString& objectPath, const CORE::CString& vfsPath, const CORE::CString& foliageFile,
                               const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes, SGrassLink& link ) const
{GUCEF_TRACE;

    if ( !vfsPath.IsNULLOrEmpty() )
    {
        // a grass type asset of the pack: the foliage definition of that asset
        const CORE::CString foliage = OGRECOMMON::CCookedAssetNames::DataFileOf( m_resourcePath, vfsPath, SFX::CFoliageDefinition::FileExtension, m_graphCodec );
        if ( !foliage.IsNULLOrEmpty() )
        {
            link.foliage = foliage;
            link.grassType = LastPart( objectPath );
            return !link.grassType.IsNULLOrEmpty();
        }
    }
    const Int32 grass = foliageFile.IsNULLOrEmpty() ? -1 : FindGrassType( grassTypes, objectPath );
    if ( grass < 0 )
        return false;
    link.foliage = foliageFile;
    link.grassType = grassTypes[ grass ].name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::AddUniqueLink( GUCEF::vector< SGrassLink >& links, const SGrassLink& link )
{GUCEF_TRACE;

    for ( size_t i=0; i<links.size(); ++i )
        if ( links[ i ].foliage == link.foliage && links[ i ].grassType == link.grassType )
            return false;
    links.push_back( link );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCooker::CookGrassMaps( const ASSETCONVERTER::CAssetTerrain& terrain, const CORE::CString& subject, const SGrid& grid, bool resampled,
                               Float32 spacingX, Float32 spacingZ, UInt32 nx, UInt32 nz, Float32 spacing, UInt32 quads, UInt32 pagesX, UInt32 pagesZ,
                               const GUCEF::vector< GUCEF::vector< UInt32 > >& pageLayers, const CORE::CString& foliageFile,
                               const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes, GUCEF::vector< SGrassMapEntry >& entries,
                               CORE::CString::StringVector& references, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    for ( size_t m=0; m<terrain.grassMaps.size(); ++m )
    {
        const ASSETCONVERTER::CAssetTerrainGrassMap& map = terrain.grassMaps[ m ];
        const CORE::CString mapName = ( map.input.IsNULLOrEmpty() ? LastPart( map.grassType ) : map.input ) + " " + CORE::UInt32ToString( (UInt32) m );
        if ( !map.IsValid() )
        {
            m_report.AddWarning( SourceName, subject, "the grass map " + mapName + " has neither a layer nor a density picture: not cooked" );
            continue;
        }
        SGrassMapEntry entry;
        if ( !MakeGrassLink( map.grassType, map.grassTypeVfsPath, foliageFile, grassTypes, entry.link ) )
        {
            m_report.AddWarning( SourceName, subject, "the grass type " + map.grassType + " of the grass map " + mapName +
                                 " is neither an asset of the pack nor a grass type of the foliage of the asset: the grass map is not cooked" );
            continue;
        }
        entry.mode = "weight";
        entry.pages.assign( (size_t) pagesX * pagesZ, CORE::CString::Empty );
        bool any = false;
        if ( map.layer >= 0 )
        {
            if ( (size_t) map.layer >= terrain.layers.size() )
            {
                m_report.AddWarning( SourceName, subject, "the grass map " + mapName + " names the layer " + CORE::Int32ToString( map.layer ) + ", which the terrain does not have: not cooked" );
                continue;
            }
            const CORE::CString reference = "layer:" + CORE::Int32ToString( map.layer );
            for ( size_t p=0; p<pageLayers.size() && p<entry.pages.size(); ++p )
            {
                const GUCEF::vector< UInt32 >& used = pageLayers[ p ];
                for ( size_t k=0; k<used.size(); ++k )
                    if ( used[ k ] == (UInt32) map.layer )
                    {
                        entry.pages[ p ] = reference;
                        any = true;
                        break;
                    }
            }
        }
        else
        {
            CORE::CString path, problem;
            GUCEF::vector< Float32 > values, out;
            if ( !ResolveTexture( map.density, mapName, "grass", path ) || !LoadGridPicture( path, grid, false, values, problem ) )
            {
                m_report.AddWarning( SourceName, subject, "the density of the grass map " + mapName + " cannot be read as " + CORE::UInt32ToString( terrain.columns ) + " by " +
                                     CORE::UInt32ToString( terrain.rows ) + " texels: the grass map is not cooked (" + problem + ")" );
                continue;
            }
            if ( resampled )
                ResampleToSquare( values, grid.nx, grid.nz, spacingX, spacingZ, nx, nz, spacing, false, false, out );
            else
                out.swap( values );
            GUCEF::vector< UInt8 > weights( out.size() );
            for ( size_t k=0; k<out.size(); ++k )
                weights[ k ] = TexelByte( out[ k ] );
            out.clear();
            GUCEF::vector< UInt8 > page;
            for ( UInt32 pz=0; pz<pagesZ; ++pz )
            {
                for ( UInt32 px=0; px<pagesX; ++px )
                {
                    if ( !CutPageWeights( weights, nx, nz, quads, px, pz, page ) )
                        continue;
                    const CORE::CString name = m_names.MakeFileName( m_base + ".p" + CORE::UInt32ToString( px ) + "_" + CORE::UInt32ToString( pz ) + "_grass" + CORE::UInt32ToString( (UInt32) m ), "png", "grass" );
                    if ( !WriteGreyPicture( name, page, quads + 1, quads + 1, m_addReference, m_context ) )
                        return false;
                    entry.pages[ (size_t) pz * pagesX + px ] = name;
                    references.push_back( name );
                    files.push_back( name );
                    any = true;
                }
            }
        }
        if ( !any )
        {
            m_report.AddInfo( SourceName, subject, "the grass map " + mapName + " has no weight on the terrain: no grass" );
            continue;
        }
        references.push_back( entry.link.foliage );
        entries.push_back( entry );
    }
    return true;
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

    typedef PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CTerrainDefinition TDefinition;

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
    const Float32 spacingX = grid.transposed ? terrain.spacing[ 1 ] : terrain.spacing[ 0 ];
    const Float32 spacingZ = grid.transposed ? terrain.spacing[ 0 ] : terrain.spacing[ 1 ];
    if ( !( spacingX > 0.0f ) || !( spacingZ > 0.0f ) )
    {
        m_report.AddError( SourceName, subject, "the spacing of the terrain is not positive: not cooked" );
        return false;
    }
    const Float32 extentX = (Float32) ( grid.nx - 1 ) * spacingX;
    const Float32 extentZ = (Float32) ( grid.nz - 1 ) * spacingZ;
    if ( grid.flipX || grid.flipZ )
    {
        if ( grid.flipX )
            m_offset[ 0 ] = -extentX;
        if ( grid.flipZ )
            m_offset[ 1 ] = -extentZ;
        m_report.AddInfo( SourceName, subject, "the terrain is read mirrored or transposed into the layout of the runtime (columns along +X, rows along +Z)" );
    }

    // the grid of equal spacing that is cooked
    const bool resampled = fabsf( spacingX - spacingZ ) > 0.001f * ( spacingX < spacingZ ? spacingX : spacingZ );
    UInt32 nx = grid.nx, nz = grid.nz;
    Float32 spacing = spacingX;
    if ( resampled )
    {
        ComputeSquareGrid( grid.nx, grid.nz, spacingX, spacingZ, nx, nz, spacing );
        m_report.AddInfo( SourceName, subject, "the spacing along x (" + CORE::FloatToString( spacingX ) + ") and z (" + CORE::FloatToString( spacingZ ) +
                          ") differs: the terrain is resampled to " + CORE::UInt32ToString( nx ) + " by " + CORE::UInt32ToString( nz ) + " vertices of spacing " + CORE::FloatToString( spacing ) );
    }

    GUCEF::vector< UInt16 > heights;
    {
        GUCEF::vector< UInt16 > samples;
        if ( !ASSETCONVERTER::CAssetTerrain::ReadHeights( terrain.heightFile, terrain.columns, terrain.rows, samples ) )
        {
            m_report.AddError( SourceName, subject, "the heights " + terrain.heightFile + " cannot be read as " + CORE::UInt32ToString( terrain.columns ) + " by " + CORE::UInt32ToString( terrain.rows ) + " samples" );
            return false;
        }
        heights.resize( (size_t) nx * nz );
        if ( !resampled )
        {
            for ( UInt32 j=0; j<nz; ++j )
                for ( UInt32 i=0; i<nx; ++i )
                    heights[ (size_t) j * nx + i ] = samples[ grid.Index( i, j ) ];
        }
        else
        {
            GUCEF::vector< Float32 > values( (size_t) grid.nx * grid.nz ), out;
            for ( UInt32 j=0; j<grid.nz; ++j )
                for ( UInt32 i=0; i<grid.nx; ++i )
                    values[ (size_t) j * grid.nx + i ] = (Float32) samples[ grid.Index( i, j ) ];
            samples.clear();
            ResampleToSquare( values, grid.nx, grid.nz, spacingX, spacingZ, nx, nz, spacing, false, false, out );
            for ( size_t k=0; k<out.size(); ++k )
                heights[ k ] = (UInt16) ( out[ k ] <= 0.0f ? 0 : ( out[ k ] >= 65535.0f ? 65535 : (UInt32) ( out[ k ] + 0.5f ) ) );
        }
    }

    UInt32 quads = 0, pagesX = 0, pagesZ = 0;
    ComputePages( nx, nz, quads, pagesX, pagesZ );
    const UInt32 paddedX = pagesX * quads + 1;
    const UInt32 paddedZ = pagesZ * quads + 1;

    TDefinition definition;
    m_base = m_names.GetAssetStem() + "." + subject;
    const CORE::CString& base = m_base;

    // the heights of the padded grid
    {
        CORE::CDynamicBuffer bytes;
        bytes.SetBufferSize( (UInt32) ( (size_t) paddedX * paddedZ * 2 ), true );
        UInt8* out = static_cast< UInt8* >( bytes.GetBufferPtr() );
        size_t at = 0;
        for ( UInt32 j=0; j<paddedZ; ++j )
            for ( UInt32 i=0; i<paddedX; ++i )
            {
                const UInt16 sample = heights[ (size_t) ( j < nz ? j : nz - 1 ) * nx + ( i < nx ? i : nx - 1 ) ];
                out[ at++ ] = (UInt8) ( sample & 0xFF );
                out[ at++ ] = (UInt8) ( sample >> 8 );
            }
        bytes.SetDataSize( (UInt32) at );
        definition.heightFile = m_names.MakeFileName( base, "r16", "heights" );
        if ( !addFile( context, definition.heightFile, bytes, CORE::CString::StringVector() ) )
            return false;
        files.push_back( definition.heightFile );
    }
    heights.clear();
    if ( paddedX > nx || paddedZ > nz )
        m_report.AddInfo( SourceName, subject, "the terrain extends " + CORE::UInt32ToString( ( paddedX - nx ) > ( paddedZ - nz ) ? paddedX - nx : paddedZ - nz ) +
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
    definition.castShadows = terrain.castShadows;
    definition.maxPixelError = terrain.maxPixelError > 0.0f ? terrain.maxPixelError : 0.0f;
    definition.compositeMapDistance = terrain.baseMapDistance > 0.0f ? terrain.baseMapDistance : 0.0f;
    definition.textureArraySize = m_textureArraySize;
    definition.lod0ScreenSize = terrain.lod0ScreenSize > 0.0f ? terrain.lod0ScreenSize : 0.0f;
    definition.lod0Distribution = terrain.lod0Distribution > 0.0f ? terrain.lod0Distribution : 0.0f;
    definition.lodDistribution = terrain.lodDistribution > 0.0f ? terrain.lodDistribution : 0.0f;

    // the layers: textures, grass types and the weights (in the cooked layout, nx by nz)
    CORE::CString::StringVector references;
    references.push_back( definition.heightFile );
    const size_t layerCount = terrain.layers.size();
    const CMaterialGraphChecker graphChecker;
    OGRECOMMON::CMaterialGraphCook graphs( scene, m_names, m_textures, m_report, SourceName, graphChecker );
    graphs.SetCodec( m_graphCodec );
    graphs.SetFileSink( addFile, context );
    if ( m_hasCollections && scene.m_parameterCollections.empty() )
        graphs.SetParameterCollections( m_collections );
    GUCEF::vector< GUCEF::vector< UInt8 > > weights( layerCount );
    GUCEF::vector< bool > alpha( layerCount, false );
    GUCEF::vector< GUCEF::vector< SGrassLink > > layerLinks( layerCount );
    for ( size_t l=0; l<layerCount; ++l )
    {
        const ASSETCONVERTER::CAssetTerrainLayer& source = terrain.layers[ l ];
        TDefinition::CLayer layer;
        layer.SetName( source.name );
        SLayerTextures textures;
        if ( !CookLayerTextures( source, scene, textures ) )
        {
            m_report.AddError( SourceName, subject, "the textures of the terrain layer " + source.name + " cannot be made: not cooked" );
            return false;
        }
        layer.SetAlbedoSpecular( textures.albedoSpecular );
        layer.SetNormalHeight( textures.normalHeight );
        layer.SetSurface( textures.surface );
        references.push_back( layer.GetAlbedoSpecular() );
        references.push_back( layer.GetNormalHeight() );
        if ( !layer.GetSurface().IsNULLOrEmpty() )
            references.push_back( layer.GetSurface() );

        // the surface from the material graph of the layer: the graph, its textures and its collections
        const ASSETCONVERTER::CAssetMaterial* graphMaterial = FindLayerMaterial( source, scene );
        if ( GUCEF_NULL != graphMaterial && OGRECOMMON::CMaterialGraphCook::IsTerrainLayer( *graphMaterial ) )
        {
            OGRECOMMON::CMaterialGraphCook::SCookedGraph cooked;
            if ( graphs.CookTerrainLayer( base + "." + source.name, *graphMaterial, cooked ) )
            {
                layer.SetMaterialGraph( cooked.resource );
                references.push_back( cooked.resource );
                for ( size_t f=0; f<cooked.files.size(); ++f )
                    if ( cooked.files[ f ] != cooked.resource )
                        references.push_back( cooked.files[ f ] );
                for ( size_t t=0; t<cooked.textures.size(); ++t )
                {
                    for ( size_t f=0; f<cooked.textures[ t ].files.size(); ++f )
                    {
                        const CORE::CString& file = cooked.textures[ t ].files[ f ];
                        references.push_back( file );
                        if ( m_reported.insert( file ).second && GUCEF_NULL != m_addReference )
                            m_addReference( m_context, file, CORE::CString::StringVector() );
                    }
                }
            }
        }
        Float32 repeat = grid.transposed ? source.repeatLength[ 1 ] : source.repeatLength[ 0 ];
        Float32 repeatOther = grid.transposed ? source.repeatLength[ 0 ] : source.repeatLength[ 1 ];
        if ( !( repeat > 0.0f ) )
            repeat = spacing * 8.0f;
        if ( !( repeatOther > 0.0f ) || fabsf( repeatOther - repeat ) <= 0.001f * repeat )
            repeatOther = 0.0f;
        layer.SetRepeat( repeat );
        layer.SetRepeatZ( repeatOther );
        layer.SetOffset( 0, grid.transposed ? source.offset[ 1 ] : source.offset[ 0 ] );
        layer.SetOffset( 1, grid.transposed ? source.offset[ 0 ] : source.offset[ 1 ] );
        // swapping the axes mirrors the plane: the rotation turns the other way
        layer.SetRotation( grid.transposed ? -source.rotation : source.rotation );
        // an alpha layer: its painted weight is its opacity, lerped over the other layers by the runtime
        alpha[ l ] = source.noWeightBlend || ASSETCONVERTER::TERRAINBLEND_ALPHA == source.blendMode;
        if ( alpha[ l ] )
        {
            layer.SetBlend( TDefinition::BlendAlpha );
        }
        else
        {
            switch ( source.blendMode )
            {
                case ASSETCONVERTER::TERRAINBLEND_HEIGHT: layer.SetBlend( TDefinition::BlendHeight ); break;
                case ASSETCONVERTER::TERRAINBLEND_HEIGHTTRANSITION: layer.SetBlend( TDefinition::BlendHeightTransition ); break;
                default: layer.SetBlend( TDefinition::BlendWeight ); break;
            }
        }
        layer.SetHeightTransition( source.heightTransition >= 0.0f ? source.heightTransition : 0.0f );

        const CORE::CDataNode* grassList = source.extras.FindChild( "grassTypes" );
        if ( GUCEF_NULL != grassList )
        {
            for ( const CORE::CDataNode* entry = grassList->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                const CORE::CString reference = entry->GetAttributeValueOrChildValueByName( "grassType" ).AsString();
                const CORE::CString vfsPath = entry->GetAttributeValueOrChildValueByName( "vfsPath" ).AsString();
                const Int32 grass = foliageFile.IsNULLOrEmpty() ? -1 : FindGrassType( grassTypes, reference );
                if ( grass >= 0 )
                    layer.GetGrassTypes().push_back( grassTypes[ grass ].name );
                SGrassLink link;
                const bool linked = MakeGrassLink( reference, vfsPath, foliageFile, grassTypes, link );
                if ( linked )
                    AddUniqueLink( layerLinks[ l ], link );
                if ( grass < 0 && !linked )
                    m_report.AddWarning( SourceName, subject, "the grass type " + reference + " of the layer " + source.name + " is not a grass type of the foliage of the asset: not linked" );
            }
        }
        definition.layers.push_back( layer );

        // the weights: a layer without a weights picture is painted nowhere
        weights[ l ].assign( (size_t) nx * nz, 0 );
        const CORE::CString path = !source.weights.m_bakedPath.IsNULLOrEmpty() ? source.weights.m_bakedPath : ( source.weights.m_sources.empty() ? CORE::CString::Empty : source.weights.m_sources[ 0 ] );
        if ( !path.IsNULLOrEmpty() )
        {
            GUCEF::vector< Float32 > values, out;
            CORE::CString problem;
            if ( !LoadGridPicture( path, grid, false, values, problem ) )
            {
                m_report.AddWarning( SourceName, subject, "the weights of the layer " + source.name + " cannot be read as " + CORE::UInt32ToString( terrain.columns ) + " by " +
                                     CORE::UInt32ToString( terrain.rows ) + " texels: the layer is not painted (" + problem + ")" );
            }
            else
            {
                if ( resampled )
                    ResampleToSquare( values, grid.nx, grid.nz, spacingX, spacingZ, nx, nz, spacing, false, false, out );
                else
                    out.swap( values );
                for ( size_t k=0; k<out.size(); ++k )
                    weights[ l ][ k ] = TexelByte( out[ k ] );
            }
        }
    }
    if ( definition.layers.empty() )
    {
        TDefinition::CLayer layer;
        layer.SetName( "default" );
        SLayerTextures textures;
        if ( !MakeFlatTextures( GUCEF_NULL, textures ) )
            return false;
        layer.SetAlbedoSpecular( textures.albedoSpecular );
        layer.SetNormalHeight( textures.normalHeight );
        layer.SetRepeat( spacing * 8.0f );
        references.push_back( layer.GetAlbedoSpecular() );
        references.push_back( layer.GetNormalHeight() );
        definition.layers.push_back( layer );
        weights.push_back( GUCEF::vector< UInt8 >( (size_t) nx * nz, 0 ) );
        alpha.push_back( false );
        m_report.AddWarning( SourceName, subject, "the terrain has no layers: it gets one flat grey layer" );
    }

    // the holes in the cooked layout: (nx - 1) by (nz - 1) per quad, nx by nz per vertex
    GUCEF::vector< UInt8 > holes;
    UInt32 holesWidth = 0, holesHeight = 0;
    UInt32 holeCount = 0;
    Float32 holeThreshold = terrain.holeThreshold;
    if ( !( holeThreshold > 0.0f ) || holeThreshold > 1.0f )
    {
        m_report.AddWarning( SourceName, subject, "the hole threshold " + CORE::FloatToString( holeThreshold ) + " is not in the range above 0 up to 1: 0.5 is used" );
        holeThreshold = 0.5f;
    }
    const UInt8 holeMinimum = HoleMinimum( holeThreshold );
    if ( !terrain.holes.m_sources.empty() || !terrain.holes.m_bakedPath.IsNULLOrEmpty() )
    {
        CORE::CString path, problem;
        GUCEF::vector< Float32 > values, out;
        const bool cells = terrain.holesPerQuad;
        if ( !ResolveTexture( terrain.holes, subject, "holes", path ) || !LoadGridPicture( path, grid, cells, values, problem ) )
        {
            m_report.AddWarning( SourceName, subject, "the holes of the terrain cannot be read: the terrain has no holes (" + problem + ")" );
        }
        else
        {
            const UInt32 sourceWidth = cells ? grid.nx - 1 : grid.nx;
            const UInt32 sourceHeight = cells ? grid.nz - 1 : grid.nz;
            holesWidth = cells ? nx - 1 : nx;
            holesHeight = cells ? nz - 1 : nz;
            if ( resampled )
                ResampleToSquare( values, sourceWidth, sourceHeight, spacingX, spacingZ, holesWidth, holesHeight, spacing, cells, true, out );
            else
                out.swap( values );
            holes.resize( out.size() );
            for ( size_t k=0; k<out.size(); ++k )
            {
                holes[ k ] = TexelByte( out[ k ] );
                if ( holes[ k ] >= holeMinimum )
                    ++holeCount;
            }
        }
    }
    definition.holesPerQuad = terrain.holesPerQuad;
    definition.holeThreshold = holeThreshold;

    // the pages
    const UInt32 side = quads + 1;
    const size_t usedLayers = definition.layers.size();
    GUCEF::vector< Float64 > dropped( usedLayers, 0.0 );
    GUCEF::vector< UInt32 > droppedPages( usedLayers, 0 );
    Float64 painted = 0.0;
    GUCEF::vector< GUCEF::vector< UInt32 > > pageLayers;
    for ( UInt32 pz=0; pz<pagesZ; ++pz )
    {
        for ( UInt32 px=0; px<pagesX; ++px )
        {
            // the vertices of the page as indices of the cooked grid, once
            GUCEF::vector< UInt32 > cells( (size_t) side * side );
            for ( UInt32 k=0; k<side; ++k )
            {
                const UInt32 j = pz * quads + k < nz ? pz * quads + k : nz - 1;
                for ( UInt32 i=0; i<side; ++i )
                    cells[ (size_t) k * side + i ] = j * nx + ( px * quads + i < nx ? px * quads + i : nx - 1 );
            }

            GUCEF::vector< Float64 > sums( usedLayers, 0.0 );
            for ( size_t l=0; l<usedLayers; ++l )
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

            TDefinition::CPage page;
            page.SetX( px );
            page.SetZ( pz );
            page.SetLayers( kept );
            pageLayers.push_back( kept );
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
            const CORE::CString pageStem = base + ".p" + CORE::UInt32ToString( px ) + "_" + CORE::UInt32ToString( pz );
            for ( size_t k=1; k<n; ++k )
            {
                const CORE::CString name = m_names.MakeFileName( pageStem + "_l" + CORE::UInt32ToString( kept[ k ] ), "png", "blend" );
                if ( !WriteGreyPicture( name, images[ k - 1 ], side, side, addReference, context ) )
                    return false;
                page.GetBlend().push_back( name );
                references.push_back( name );
                files.push_back( name );
            }
            if ( !holes.empty() )
            {
                GUCEF::vector< UInt8 > pageHoles;
                if ( CutPageHoles( holes, holesWidth, holesHeight, terrain.holesPerQuad, quads, px, pz, pageHoles, holeMinimum ) )
                {
                    const UInt32 holeSide = terrain.holesPerQuad ? quads : side;
                    const CORE::CString name = m_names.MakeFileName( pageStem + "_holes", "png", "holes" );
                    if ( !WriteGreyPicture( name, pageHoles, holeSide, holeSide, addReference, context ) )
                        return false;
                    page.SetHoles( name );
                    references.push_back( name );
                    files.push_back( name );
                }
            }
            definition.pages.push_back( page );
        }
    }
    weights.clear();
    holes.clear();

    // the grass maps: a picture per page, or the weights of a layer
    GUCEF::vector< SGrassMapEntry > grassEntries;
    for ( size_t m=0; m<terrain.grassMaps.size(); ++m )
    {
        const ASSETCONVERTER::CAssetTerrainGrassMap& map = terrain.grassMaps[ m ];
        SGrassLink link;
        if ( map.layer >= 0 && (size_t) map.layer < layerLinks.size() && MakeGrassLink( map.grassType, map.grassTypeVfsPath, foliageFile, grassTypes, link ) )
            AddUniqueLink( layerLinks[ map.layer ], link );
    }
    if ( !CookGrassMaps( terrain, subject, grid, resampled, spacingX, spacingZ, nx, nz, spacing, quads, pagesX, pagesZ, pageLayers, foliageFile, grassTypes, grassEntries, references, files ) )
        return false;

    // the grass of the layers and the grass maps are members of the definition
    for ( size_t l=0; l<layerLinks.size() && l<definition.layers.size(); ++l )
    {
        for ( size_t k=0; k<layerLinks[ l ].size(); ++k )
        {
            TDefinition::CGrassLink link;
            link.SetFoliage( layerLinks[ l ][ k ].foliage );
            link.SetGrassType( layerLinks[ l ][ k ].grassType );
            definition.layers[ l ].GetGrass().push_back( link );
        }
    }
    for ( size_t e=0; e<grassEntries.size(); ++e )
    {
        TDefinition::CGrassMap map;
        map.GetGrass().SetFoliage( grassEntries[ e ].link.foliage );
        map.GetGrass().SetGrassType( grassEntries[ e ].link.grassType );
        map.SetMode( grassEntries[ e ].mode );
        map.SetPages( grassEntries[ e ].pages );
        definition.grassMaps.push_back( map );
    }

    // the detail layers: a density picture each, in the cooked layout, covering the grid
    for ( size_t d=0; d<terrain.details.size(); ++d )
    {
        const ASSETCONVERTER::CAssetTerrainDetailLayer& source = terrain.details[ d ];
        const CORE::CString detailName = source.name.IsNULLOrEmpty() ? "detail " + CORE::UInt32ToString( (UInt32) d ) : source.name;
        CORE::CString grassName = source.grassTypeName;
        if ( source.grassType >= 0 && (size_t) source.grassType < scene.m_grassTypes.size() )
            grassName = scene.m_grassTypes[ source.grassType ].name;
        const Int32 grass = foliageFile.IsNULLOrEmpty() || grassName.IsNULLOrEmpty() ? -1 : FindGrassType( grassTypes, grassName );
        if ( grass < 0 )
        {
            m_report.AddWarning( SourceName, subject, "the grass type \"" + grassName + "\" of the detail layer " + detailName + " is not a grass type of the foliage of the asset: the detail layer is not cooked" );
            continue;
        }
        const UInt32 resolution = source.resolution;
        CORE::CString path, problem;
        IMAGE::TPixelMapPtr picture;
        if ( 0 == resolution || !ResolveTexture( source.density, detailName, "density", path ) ||
             !ASSETCONVERTER::CTextureBaker::LoadPicture( path, picture, problem ) || picture.IsNULL() ||
             picture->GetWidthInPixels() != resolution || picture->GetHeightInPixels() != resolution ||
             DATATYPE_UINT8 != picture->GetPixelComponentDataType() || picture->GetNumberOfChannelsPerPixel() < 1 )
        {
            m_report.AddWarning( SourceName, subject, "the density of the detail layer " + detailName + " cannot be read as " + CORE::UInt32ToString( resolution ) + " square texels: the detail layer is not cooked " + problem );
            continue;
        }
        // the cells of the picture read like the quads of a grid of resolution + 1 vertices
        SGrid cellsGrid = grid;
        cellsGrid.columns = cellsGrid.rows = cellsGrid.nx = cellsGrid.nz = resolution + 1;
        const UInt32 channels = picture->GetNumberOfChannelsPerPixel();
        const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
        GUCEF::vector< UInt8 > density( (size_t) resolution * resolution );
        for ( UInt32 j=0; j<resolution; ++j )
            for ( UInt32 i=0; i<resolution; ++i )
                density[ (size_t) j * resolution + i ] = texels[ (size_t) cellsGrid.CellIndex( i, j ) * channels ];
        TDefinition::CDetail detail;
        detail.SetName( detailName );
        detail.SetGrassType( grassTypes[ grass ].name );
        detail.SetResolution( resolution );
        detail.SetMode( ASSETCONVERTER::CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE == source.mode ? TDefinition::DensityCoverage : TDefinition::DensityInstanceCount );
        detail.SetDensityScale( source.densityScale >= 0.0f ? source.densityScale : 0.0f );
        detail.SetExtent( 0, extentX );
        detail.SetExtent( 1, extentZ );
        detail.SetVisibleTo( source.cullEnd > 0.0f ? source.cullEnd : 0.0f );
        detail.SetDensity( m_names.MakeFileName( base + "_detail_" + CORE::UInt32ToString( (UInt32) d ), "png", "detail" ) );
        if ( !WriteGreyPicture( detail.GetDensity(), density, resolution, resolution, addReference, context ) )
            return false;
        references.push_back( detail.GetDensity() );
        files.push_back( detail.GetDensity() );
        definition.details.push_back( detail );
    }

    // the compressed slices of the layers
    if ( m_formatVersion >= 2 && m_writeSlices && !CookSlices( definition, subject, addReference, context, references, files ) )
        return false;

    // the composite pictures of the pages for the mesh terrain
    if ( m_formatVersion >= 2 && m_compositeTexelsPerQuad > 0 && !CookComposites( definition, subject, addReference, context, references, files ) )
        return false;

    // what is approximated
    CORE::CString::StringVector approximations;
    if ( 1 == m_formatVersion )
    {
        CORE::CString::StringVector features;
        definition.GetVersion2Features( features );
        for ( size_t f=0; f<features.size(); ++f )
            approximations.push_back( "the cook setting terrainFormatVersion 1 writes a version 1 document, which cannot hold " + features[ f ] + ": left out" );
        definition.formatVersion = 1;
    }
    {
        CORE::CString names;
        CORE::CString shares;
        UInt32 pagesAffected = 0;
        for ( size_t l=0; l<usedLayers; ++l )
        {
            if ( 0 == droppedPages[ l ] )
                continue;
            names += ( names.IsNULLOrEmpty() ? "" : ", " ) + definition.layers[ l ].GetName();
            const Float64 share = painted > 0.0 ? dropped[ l ] / painted * 100.0 : 0.0;
            shares += ( shares.IsNULLOrEmpty() ? "" : ", " ) + definition.layers[ l ].GetName() + " " + CORE::DoubleToString( floor( share * 10.0 + 0.5 ) / 10.0 ) + "%";
            pagesAffected = pagesAffected > droppedPages[ l ] ? pagesAffected : droppedPages[ l ];
        }
        if ( !names.IsNULLOrEmpty() )
            approximations.push_back( "the layers " + names + " are left out of pages (at most " + CORE::UInt32ToString( pagesAffected ) + " page(s) per layer) beyond the limit of " +
                                      CORE::UInt32ToString( m_maxLayers ) + " layers per page (cook setting terrainMaxLayers); the remaining weights are renormalised (share of the painted weight of the terrain: " + shares + ")" );
    }
    if ( holeCount > 0 )
        m_report.AddInfo( SourceName, subject, CORE::UInt32ToString( holeCount ) + ( terrain.holesPerQuad ? " hole quads" : " hole vertices" ) + " are cut out of the terrain" );
    for ( size_t a=0; a<approximations.size(); ++a )
    {
        m_report.AddApproximation( SourceName, subject, approximations[ a ] );
        definition.approximations.push_back( approximations[ a ] );
    }

    // the definition
    definitionName = m_names.MakeFileName( base, CORE::CString( TDefinition::FileExtension ) + "." + TDefinition::DefaultCodec, "terrain" );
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

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
