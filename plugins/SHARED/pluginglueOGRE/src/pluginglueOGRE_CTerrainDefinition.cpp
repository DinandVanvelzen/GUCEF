/*
 *  pluginglueOGRE: The definition of a terrain: heights, layers and pages, the data of a ".gupterrain.<codec>" file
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "pluginglueOGRE_CTerrainDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CTerrainDefinition::FormatName = "gupterrain";
const UInt32 CTerrainDefinition::FormatVersion;
const char* const CTerrainDefinition::FileExtension = "gupterrain";
const char* const CTerrainDefinition::DefaultCodec = "json";
const char* const CTerrainDefinition::BlendWeight = "weight";
const char* const CTerrainDefinition::BlendHeight = "height";
const char* const CTerrainDefinition::BlendHeightTransition = "heightTransition";
const char* const CTerrainDefinition::BlendAlpha = "alpha";
const char* const CTerrainDefinition::GrassModeWeight = "weight";
const char* const CTerrainDefinition::DensityInstanceCount = "instanceCount";
const char* const CTerrainDefinition::DensityCoverage = "coverage";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
ReadString( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

bool
IsFiniteNumber( Float32 value )
{GUCEF_TRACE;

    return value == value && value - value == 0.0f;
}

bool
IsPowerOfTwo( UInt32 value )
{GUCEF_TRACE;

    return 0 != value && 0 == ( value & ( value - 1 ) );
}

bool
IsKnownBlend( const CORE::CString& blend )
{GUCEF_TRACE;

    return blend == CTerrainDefinition::BlendWeight || blend == CTerrainDefinition::BlendHeight || blend == CTerrainDefinition::BlendHeightTransition ||
           blend == CTerrainDefinition::BlendAlpha;
}

bool
IsKnownDensityMode( const CORE::CString& mode )
{GUCEF_TRACE;

    return mode == CTerrainDefinition::DensityInstanceCount || mode == CTerrainDefinition::DensityCoverage;
}

/** Writes two numbers as an array child */
bool
SetPair( CORE::CDataNode& node, const char* name, const Float32 values[ 2 ] )
{GUCEF_TRACE;

    CORE::CDataNode* pair = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == pair )
        return false;
    pair->AddValueAsChild( CORE::CVariant( values[ 0 ] ) );
    pair->AddValueAsChild( CORE::CVariant( values[ 1 ] ) );
    return true;
}

/** Reads two numbers of an array child; leaves 'values' alone when there is none */
void
GetPair( const CORE::CDataNode& node, const char* name, Float32 values[ 2 ] )
{GUCEF_TRACE;

    const CORE::CDataNode* pair = node.FindChild( name );
    if ( GUCEF_NULL == pair )
        return;
    UInt32 i = 0;
    for ( const CORE::CDataNode* value = pair->GetFirstChild(); GUCEF_NULL != value && i < 2; value = value->GetNext(), ++i )
        values[ i ] = value->GetValue().AsFloat32( values[ i ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTerrainDefinition::CLayer::CLayer( void )
    : m_name()
    , m_albedoSpecular()
    , m_normalHeight()
    , m_repeat( 1.0f )
    , m_grassTypes()
    , m_repeatZ( 0.0f )
    , m_rotation( 0.0f )
    , m_surface()
    , m_albedoSpecularSlice()
    , m_normalHeightSlice()
    , m_surfaceSlice()
    , m_blend( CTerrainDefinition::BlendWeight )
    , m_heightTransition( 0.1f )
    , m_grass()
    , m_materialGraph()
{GUCEF_TRACE;

    m_offset[ 0 ] = 0.0f;
    m_offset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CGrassLink::CGrassLink( void )
    : m_foliage()
    , m_grassType()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CGrassMap::CGrassMap( void )
    : m_grass()
    , m_mode( CTerrainDefinition::GrassModeWeight )
    , m_pages()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CPage::CPage( void )
    : m_x( 0 )
    , m_z( 0 )
    , m_layers()
    , m_blend()
    , m_holes()
    , m_composite()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CDetail::CDetail( void )
    : m_name()
    , m_grassType()
    , m_density()
    , m_resolution( 0 )
    , m_mode( CTerrainDefinition::DensityInstanceCount )
    , m_densityScale( 1.0f )
    , m_visibleTo( 0.0f )
{GUCEF_TRACE;

    m_extent[ 0 ] = 0.0f;
    m_extent[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CTerrainDefinition( void )
    : CORE::CIDataNodeSerializable()
    , name()
    , heightFile()
    , foliageFile()
    , columns( 0 )
    , rows( 0 )
    , heightScale( 1.0f )
    , heightBias( 0.0f )
    , spacing( 1.0f )
    , pageQuads( 0 )
    , pagesX( 0 )
    , pagesZ( 0 )
    , layers()
    , pages()
    , approximations()
    , holesPerQuad( false )
    , holeThreshold( 0.5f )
    , castShadows( true )
    , maxPixelError( 0.0f )
    , compositeMapDistance( 0.0f )
    , lod0ScreenSize( 0.0f )
    , lod0Distribution( 0.0f )
    , lodDistribution( 0.0f )
    , compositeTexelsPerQuad( 0 )
    , formatVersion( FormatVersion )
    , textureArraySize( 0 )
    , details()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::CTerrainDefinition( const CTerrainDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , name( src.name )
    , heightFile( src.heightFile )
    , foliageFile( src.foliageFile )
    , columns( src.columns )
    , rows( src.rows )
    , heightScale( src.heightScale )
    , heightBias( src.heightBias )
    , spacing( src.spacing )
    , pageQuads( src.pageQuads )
    , pagesX( src.pagesX )
    , pagesZ( src.pagesZ )
    , layers( src.layers )
    , pages( src.pages )
    , approximations( src.approximations )
    , holesPerQuad( src.holesPerQuad )
    , holeThreshold( src.holeThreshold )
    , castShadows( src.castShadows )
    , maxPixelError( src.maxPixelError )
    , compositeMapDistance( src.compositeMapDistance )
    , lod0ScreenSize( src.lod0ScreenSize )
    , lod0Distribution( src.lod0Distribution )
    , lodDistribution( src.lodDistribution )
    , compositeTexelsPerQuad( src.compositeTexelsPerQuad )
    , formatVersion( src.formatVersion )
    , textureArraySize( src.textureArraySize )
    , details( src.details )
    , grassMaps( src.grassMaps )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::~CTerrainDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition&
CTerrainDefinition::operator=( const CTerrainDefinition& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        name = src.name;
        heightFile = src.heightFile;
        foliageFile = src.foliageFile;
        columns = src.columns;
        rows = src.rows;
        heightScale = src.heightScale;
        heightBias = src.heightBias;
        spacing = src.spacing;
        pageQuads = src.pageQuads;
        pagesX = src.pagesX;
        pagesZ = src.pagesZ;
        layers = src.layers;
        pages = src.pages;
        approximations = src.approximations;
        holesPerQuad = src.holesPerQuad;
        holeThreshold = src.holeThreshold;
        castShadows = src.castShadows;
        maxPixelError = src.maxPixelError;
        compositeMapDistance = src.compositeMapDistance;
        lod0ScreenSize = src.lod0ScreenSize;
        lod0Distribution = src.lod0Distribution;
        lodDistribution = src.lodDistribution;
        compositeTexelsPerQuad = src.compositeTexelsPerQuad;
        formatVersion = src.formatVersion;
        textureArraySize = src.textureArraySize;
        details = src.details;
        grassMaps = src.grassMaps;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( heightFile.IsNULLOrEmpty() )
    {
        problem = "a terrain without a height file";
        return false;
    }
    if ( !IsFiniteNumber( heightScale ) || !IsFiniteNumber( heightBias ) || !IsFiniteNumber( spacing ) || spacing <= 0.0f )
    {
        problem = "the height scale, bias or spacing is not a finite number, or the spacing is not positive";
        return false;
    }
    if ( pageQuads < 2 || !IsPowerOfTwo( pageQuads ) )
    {
        problem = "the page size of " + CORE::UInt32ToString( pageQuads ) + " quads is not a power of two of at least 2";
        return false;
    }
    if ( 0 == pagesX || 0 == pagesZ )
    {
        problem = "a terrain without pages";
        return false;
    }
    if ( (UInt64) columns < (UInt64) pagesX * pageQuads + 1 || (UInt64) rows < (UInt64) pagesZ * pageQuads + 1 )
    {
        problem = "the grid of " + CORE::UInt32ToString( columns ) + " by " + CORE::UInt32ToString( rows ) + " samples is smaller than the pages need";
        return false;
    }
    if ( layers.empty() )
    {
        problem = "a terrain without layers";
        return false;
    }
    for ( size_t l=0; l<layers.size(); ++l )
    {
        if ( layers[ l ].GetAlbedoSpecular().IsNULLOrEmpty() || layers[ l ].GetNormalHeight().IsNULLOrEmpty() )
        {
            problem = "the layer " + CORE::UInt32ToString( (UInt32) l ) + " has no textures";
            return false;
        }
        const CLayer& layer = layers[ l ];
        const CORE::CString where = "the layer " + CORE::UInt32ToString( (UInt32) l );
        if ( !IsFiniteNumber( layer.GetRepeat() ) || layer.GetRepeat() <= 0.0f )
        {
            problem = where + " has no positive repeat length";
            return false;
        }
        if ( !IsFiniteNumber( layer.GetRepeatZ() ) || layer.GetRepeatZ() < 0.0f )
        {
            problem = where + " has a repeat length along z that is negative or not a finite number";
            return false;
        }
        if ( !IsFiniteNumber( layer.GetOffset( 0 ) ) || !IsFiniteNumber( layer.GetOffset( 1 ) ) || !IsFiniteNumber( layer.GetRotation() ) )
        {
            problem = where + " has an offset or a rotation that is not a finite number";
            return false;
        }
        if ( !IsKnownBlend( layer.GetBlend() ) )
        {
            problem = where + " has the unknown blend \"" + layer.GetBlend() + "\"";
            return false;
        }
        if ( !IsFiniteNumber( layer.GetHeightTransition() ) || layer.GetHeightTransition() < 0.0f )
        {
            problem = where + " has a height transition that is negative or not a finite number";
            return false;
        }
    }
    if ( !IsFiniteNumber( maxPixelError ) || maxPixelError < 0.0f || !IsFiniteNumber( compositeMapDistance ) || compositeMapDistance < 0.0f )
    {
        problem = "the maximum pixel error or the composite map distance is negative or not a finite number";
        return false;
    }
    if ( !IsFiniteNumber( lod0ScreenSize ) || lod0ScreenSize < 0.0f || !IsFiniteNumber( lod0Distribution ) || lod0Distribution < 0.0f || !IsFiniteNumber( lodDistribution ) || lodDistribution < 0.0f )
    {
        problem = "a level of detail value of the mesh terrain is negative or not a finite number";
        return false;
    }
    if ( 1 != formatVersion && FormatVersion != formatVersion )
    {
        problem = "the format version " + CORE::UInt32ToString( formatVersion ) + " is not one that can be written";
        return false;
    }
    if ( !IsFiniteNumber( holeThreshold ) || !( holeThreshold > 0.0f ) || holeThreshold > 1.0f )
    {
        problem = "the hole threshold is not in the range above 0 up to 1";
        return false;
    }
    if ( (UInt64) pages.size() != (UInt64) pagesX * pagesZ )
    {
        problem = "the terrain has " + CORE::UInt32ToString( (UInt32) pages.size() ) + " pages, " + CORE::UInt32ToString( pagesX ) + " by " + CORE::UInt32ToString( pagesZ ) + " are needed";
        return false;
    }
    GUCEF::vector< bool > seen( pages.size(), false );
    for ( size_t p=0; p<pages.size(); ++p )
    {
        const CPage& page = pages[ p ];
        const CORE::CString where = "page " + CORE::UInt32ToString( page.GetX() ) + "," + CORE::UInt32ToString( page.GetZ() );
        if ( page.GetX() >= pagesX || page.GetZ() >= pagesZ )
        {
            problem = where + " lies outside the page grid";
            return false;
        }
        const size_t slot = (size_t) page.GetZ() * pagesX + page.GetX();
        if ( seen[ slot ] )
        {
            problem = where + " occurs twice";
            return false;
        }
        seen[ slot ] = true;
        if ( page.GetLayers().empty() )
        {
            problem = where + " has no layers";
            return false;
        }
        for ( size_t i=0; i<page.GetLayers().size(); ++i )
        {
            if ( page.GetLayers()[ i ] >= layers.size() )
            {
                problem = where + " names the layer " + CORE::UInt32ToString( page.GetLayers()[ i ] ) + ", which does not exist";
                return false;
            }
        }
        if ( !page.GetComposite().IsNULLOrEmpty() && 0 == compositeTexelsPerQuad )
        {
            problem = where + " has a composite picture and the terrain has no composite texels per quad";
            return false;
        }
        if ( page.GetBlend().size() + 1 != page.GetLayers().size() )
        {
            problem = where + " has " + CORE::UInt32ToString( (UInt32) page.GetLayers().size() ) + " layers and " + CORE::UInt32ToString( (UInt32) page.GetBlend().size() ) + " blend images";
            return false;
        }
        for ( size_t i=0; i<page.GetBlend().size(); ++i )
        {
            if ( page.GetBlend()[ i ].IsNULLOrEmpty() )
            {
                problem = where + " has a blend image without a name";
                return false;
            }
        }
    }
    if ( !details.empty() && foliageFile.IsNULLOrEmpty() )
    {
        problem = "the terrain has details and no foliage file that holds their grass types";
        return false;
    }
    for ( size_t d=0; d<details.size(); ++d )
    {
        const CDetail& detail = details[ d ];
        const CORE::CString where = "the detail " + CORE::UInt32ToString( (UInt32) d );
        if ( detail.GetGrassType().IsNULLOrEmpty() )
        {
            problem = where + " has no grass type";
            return false;
        }
        if ( detail.GetDensity().IsNULLOrEmpty() || 0 == detail.GetResolution() )
        {
            problem = where + " has no density picture or a resolution of 0";
            return false;
        }
        if ( !IsKnownDensityMode( detail.GetMode() ) )
        {
            problem = where + " has the unknown mode \"" + detail.GetMode() + "\"";
            return false;
        }
        if ( !IsFiniteNumber( detail.GetExtent( 0 ) ) || !IsFiniteNumber( detail.GetExtent( 1 ) ) || detail.GetExtent( 0 ) <= 0.0f || detail.GetExtent( 1 ) <= 0.0f )
        {
            problem = where + " has no positive extent";
            return false;
        }
        if ( !IsFiniteNumber( detail.GetDensityScale() ) || detail.GetDensityScale() < 0.0f || !IsFiniteNumber( detail.GetVisibleTo() ) || detail.GetVisibleTo() < 0.0f )
        {
            problem = where + " has a density scale or a visible distance that is negative or not a finite number";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt8
CTerrainDefinition::GetHoleMinimum( Float32 threshold )
{GUCEF_TRACE;

    const Float32 limit = threshold * 255.0f;
    if ( !( limit > 1.0f ) )
        return 1;
    if ( limit >= 255.0f )
        return 255;
    const UInt32 whole = (UInt32) limit;
    return (UInt8) ( (Float32) whole < limit ? whole + 1 : whole );
}

/*-------------------------------------------------------------------------*/

UInt8
CTerrainDefinition::GetHoleMinimum( void ) const
{GUCEF_TRACE;

    return GetHoleMinimum( holeThreshold );
}

/*-------------------------------------------------------------------------*/

void
CTerrainDefinition::GetVersion2Features( CORE::CString::StringVector& features ) const
{GUCEF_TRACE;

    features.clear();
    UInt32 repeatZ = 0, offsets = 0, rotations = 0, surfaces = 0, slices = 0, blends = 0, graphs = 0, grassLinks = 0;
    for ( size_t l=0; l<layers.size(); ++l )
    {
        const CLayer& layer = layers[ l ];
        repeatZ += layer.GetRepeatZ() > 0.0f ? 1 : 0;
        offsets += ( 0.0f != layer.GetOffset( 0 ) || 0.0f != layer.GetOffset( 1 ) ) ? 1 : 0;
        rotations += 0.0f != layer.GetRotation() ? 1 : 0;
        surfaces += layer.GetSurface().IsNULLOrEmpty() ? 0 : 1;
        slices += layer.GetAlbedoSpecularSlice().IsNULLOrEmpty() && layer.GetNormalHeightSlice().IsNULLOrEmpty() && layer.GetSurfaceSlice().IsNULLOrEmpty() ? 0 : 1;
        blends += ( !layer.GetBlend().IsNULLOrEmpty() && BlendWeight != layer.GetBlend() ) ? 1 : 0;
        graphs += layer.GetMaterialGraph().IsNULLOrEmpty() ? 0 : 1;
        grassLinks += (UInt32) layer.GetGrass().size();
    }
    UInt32 holePages = 0, compositePages = 0;
    for ( size_t p=0; p<pages.size(); ++p )
    {
        holePages += pages[ p ].GetHoles().IsNULLOrEmpty() ? 0 : 1;
        compositePages += pages[ p ].GetComposite().IsNULLOrEmpty() ? 0 : 1;
    }
    if ( repeatZ > 0 )
        features.push_back( "the repeat length along z of " + CORE::UInt32ToString( repeatZ ) + " layer(s)" );
    if ( offsets > 0 )
        features.push_back( "the offset of " + CORE::UInt32ToString( offsets ) + " layer(s)" );
    if ( rotations > 0 )
        features.push_back( "the rotation of " + CORE::UInt32ToString( rotations ) + " layer(s)" );
    if ( surfaces > 0 )
        features.push_back( "the surface texture of " + CORE::UInt32ToString( surfaces ) + " layer(s)" );
    if ( slices > 0 )
        features.push_back( "the compressed slices of " + CORE::UInt32ToString( slices ) + " layer(s)" );
    if ( blends > 0 )
        features.push_back( "the blend mode of " + CORE::UInt32ToString( blends ) + " layer(s) other than " + CORE::CString( BlendWeight ) );
    if ( graphs > 0 )
        features.push_back( "the material graph of " + CORE::UInt32ToString( graphs ) + " layer(s)" );
    if ( grassLinks > 0 )
        features.push_back( "the grass links of the layers" );
    if ( holePages > 0 )
        features.push_back( "the holes of " + CORE::UInt32ToString( holePages ) + " page(s)" );
    if ( holesPerQuad || 0.5f != holeThreshold )
        features.push_back( "the hole settings (per quad, threshold)" );
    if ( !details.empty() )
        features.push_back( "the " + CORE::UInt32ToString( (UInt32) details.size() ) + " detail density map(s)" );
    if ( !grassMaps.empty() )
        features.push_back( "the " + CORE::UInt32ToString( (UInt32) grassMaps.size() ) + " grass map(s)" );
    if ( compositePages > 0 )
        features.push_back( "the composite pictures of " + CORE::UInt32ToString( compositePages ) + " page(s)" );
    if ( !castShadows )
        features.push_back( "the shadow setting" );
    if ( maxPixelError > 0.0f || compositeMapDistance > 0.0f || lod0ScreenSize > 0.0f || lod0Distribution > 0.0f || lodDistribution > 0.0f )
        features.push_back( "the level of detail settings" );
    if ( textureArraySize > 0 )
        features.push_back( "the texture array size" );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Serialize( CORE::CDataNode& domRootNode                          ,
                               const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainDefinition: Cannot write an invalid terrain: " << problem );
        return false;
    }

    const bool full = formatVersion >= 2;
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", formatVersion )              ||
         !domRootNode.SetAttribute( "name", name )                          ||
         !domRootNode.SetAttribute( "spacing", spacing )                    ||
         !domRootNode.SetAttribute( "pageQuads", pageQuads )                ||
         !domRootNode.SetAttribute( "pagesX", pagesX )                      ||
         !domRootNode.SetAttribute( "pagesZ", pagesZ )                      )
        return false;
    if ( full )
    {
        if ( !domRootNode.SetAttribute( "holesPerQuad", holesPerQuad )          ||
             !domRootNode.SetAttribute( "holeThreshold", holeThreshold )        ||
             !domRootNode.SetAttribute( "castShadows", castShadows )            ||
             !domRootNode.SetAttribute( "textureArraySize", textureArraySize )  ||
             !domRootNode.SetAttribute( "compositeTexelsPerQuad", compositeTexelsPerQuad ) )
            return false;

        CORE::CDataNode* lod = domRootNode.AddChild( "lod", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == lod                                                          ||
             !lod->SetAttribute( "maxPixelError", maxPixelError )                       ||
             !lod->SetAttribute( "compositeMapDistance", compositeMapDistance )         ||
             !lod->SetAttribute( "lod0ScreenSize", lod0ScreenSize )                     ||
             !lod->SetAttribute( "lod0Distribution", lod0Distribution )                 ||
             !lod->SetAttribute( "lodDistribution", lodDistribution )                   )
            return false;
    }

    CORE::CDataNode* heights = domRootNode.AddChild( "heights", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == heights                                  ||
         !heights->SetAttribute( "file", heightFile )           ||
         !heights->SetAttribute( "columns", columns )           ||
         !heights->SetAttribute( "rows", rows )                 ||
         !heights->SetAttribute( "scale", heightScale )         ||
         !heights->SetAttribute( "bias", heightBias )           )
        return false;

    if ( !foliageFile.IsNULLOrEmpty() && !domRootNode.SetAttribute( "foliage", foliageFile ) )
        return false;

    CORE::CDataNode* layerList = domRootNode.AddChild( "layers", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == layerList )
        return false;
    for ( size_t l=0; l<layers.size(); ++l )
    {
        CORE::CDataNode* node = layerList->AddChild( "layer", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node                                                 ||
             !node->SetAttribute( "name", layers[ l ].GetName() )                    ||
             !node->SetAttribute( "albedoSpecular", layers[ l ].GetAlbedoSpecular() ) ||
             !node->SetAttribute( "normalHeight", layers[ l ].GetNormalHeight() )    ||
             !node->SetAttribute( "repeat", layers[ l ].GetRepeat() )                )
            return false;
        if ( !layers[ l ].GetGrassTypes().empty() && !node->SetValuesOfChildByName( "grassTypes", layers[ l ].GetGrassTypes() ) )
            return false;
        if ( !full )
            continue;
        if ( !node->SetAttribute( "repeatZ", layers[ l ].GetRepeatZ() )                      ||
             !SetPair( *node, "offset", layers[ l ].GetOffset() )                            ||
             !node->SetAttribute( "rotation", layers[ l ].GetRotation() )                    ||
             !node->SetAttribute( "blend", layers[ l ].GetBlend() )                          ||
             !node->SetAttribute( "heightTransition", layers[ l ].GetHeightTransition() )    )
            return false;
        if ( !layers[ l ].GetSurface().IsNULLOrEmpty() && !node->SetAttribute( "surface", layers[ l ].GetSurface() ) )
            return false;
        if ( ( !layers[ l ].GetAlbedoSpecularSlice().IsNULLOrEmpty() && !node->SetAttribute( "albedoSpecularSlice", layers[ l ].GetAlbedoSpecularSlice() ) ) ||
             ( !layers[ l ].GetNormalHeightSlice().IsNULLOrEmpty() && !node->SetAttribute( "normalHeightSlice", layers[ l ].GetNormalHeightSlice() ) )       ||
             ( !layers[ l ].GetSurfaceSlice().IsNULLOrEmpty() && !node->SetAttribute( "surfaceSlice", layers[ l ].GetSurfaceSlice() ) )                      )
            return false;
        if ( !layers[ l ].GetMaterialGraph().IsNULLOrEmpty() && !node->SetAttribute( "materialGraph", layers[ l ].GetMaterialGraph() ) )
            return false;
        if ( !layers[ l ].GetGrass().empty() )
        {
            CORE::CDataNode* links = node->AddChild( "grass", GUCEF_DATATYPE_ARRAY );
            if ( GUCEF_NULL == links )
                return false;
            for ( size_t k=0; k<layers[ l ].GetGrass().size(); ++k )
            {
                CORE::CDataNode* link = links->AddChild( "link", GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == link || !link->SetAttribute( "foliage", layers[ l ].GetGrass()[ k ].GetFoliage() ) || !link->SetAttribute( "grassType", layers[ l ].GetGrass()[ k ].GetGrassType() ) )
                    return false;
            }
        }
    }

    CORE::CDataNode* pageList = domRootNode.AddChild( "pages", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == pageList )
        return false;
    for ( size_t p=0; p<pages.size(); ++p )
    {
        const CPage& page = pages[ p ];
        CORE::CDataNode* node = pageList->AddChild( "page", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "x", page.GetX() ) || !node->SetAttribute( "z", page.GetZ() ) )
            return false;
        CORE::CDataNode* indices = node->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == indices )
            return false;
        for ( size_t i=0; i<page.GetLayers().size(); ++i )
            indices->AddValueAsChild( CORE::CVariant( page.GetLayers()[ i ] ) );
        if ( !node->SetValuesOfChildByName( "blend", page.GetBlend() ) )
            return false;
        if ( full && !page.GetHoles().IsNULLOrEmpty() && !node->SetAttribute( "holes", page.GetHoles() ) )
            return false;
        if ( full && !page.GetComposite().IsNULLOrEmpty() && !node->SetAttribute( "composite", page.GetComposite() ) )
            return false;
    }

    if ( full && !details.empty() )
    {
        CORE::CDataNode* detailList = domRootNode.AddChild( "details", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == detailList )
            return false;
        for ( size_t d=0; d<details.size(); ++d )
        {
            const CDetail& detail = details[ d ];
            CORE::CDataNode* node = detailList->AddChild( "detail", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node                                             ||
                 !node->SetAttribute( "name", detail.GetName() )                     ||
                 !node->SetAttribute( "grassType", detail.GetGrassType() )           ||
                 !node->SetAttribute( "density", detail.GetDensity() )               ||
                 !node->SetAttribute( "resolution", detail.GetResolution() )         ||
                 !node->SetAttribute( "mode", detail.GetMode() )                     ||
                 !node->SetAttribute( "densityScale", detail.GetDensityScale() )     ||
                 !SetPair( *node, "extent", detail.GetExtent() )                     ||
                 !node->SetAttribute( "visibleTo", detail.GetVisibleTo() )           )
                return false;
        }
    }

    if ( full && !grassMaps.empty() )
    {
        CORE::CDataNode* mapList = domRootNode.AddChild( "grassMaps", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == mapList )
            return false;
        for ( size_t m=0; m<grassMaps.size(); ++m )
        {
            CORE::CDataNode* node = mapList->AddChild( "grassMap", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node                                                 ||
                 !node->SetAttribute( "foliage", grassMaps[ m ].GetGrass().GetFoliage() )     ||
                 !node->SetAttribute( "grassType", grassMaps[ m ].GetGrass().GetGrassType() ) ||
                 !node->SetAttribute( "mode", grassMaps[ m ].GetMode() )                 ||
                 !node->SetValuesOfChildByName( "pages", grassMaps[ m ].GetPages() )    )
                return false;
        }
    }

    if ( !approximations.empty() && !domRootNode.SetValuesOfChildByName( "approximations", approximations ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Deserialize( const CORE::CDataNode& domRootNode                    ,
                                 const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    const CORE::CString format = ReadString( domRootNode, "format" );
    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 );
    if ( format != CORE::CString( FormatName ) || version < 1 || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainDefinition: Not a document of format \"" << FormatName << "\" up to version "
                                                << FormatVersion << ": format \"" << format << "\" version " << version );
        return false;
    }

    CTerrainDefinition parsed;
    parsed.formatVersion = version;
    parsed.name = ReadString( domRootNode, "name" );
    parsed.foliageFile = ReadString( domRootNode, "foliage" );
    parsed.spacing = domRootNode.GetAttributeValueOrChildValueByName( "spacing" ).AsFloat32( parsed.spacing );
    parsed.pageQuads = domRootNode.GetAttributeValueOrChildValueByName( "pageQuads" ).AsUInt32( 0 );
    parsed.pagesX = domRootNode.GetAttributeValueOrChildValueByName( "pagesX" ).AsUInt32( 0 );
    parsed.pagesZ = domRootNode.GetAttributeValueOrChildValueByName( "pagesZ" ).AsUInt32( 0 );
    parsed.holesPerQuad = domRootNode.GetAttributeValueOrChildValueByName( "holesPerQuad" ).AsBool( parsed.holesPerQuad );
    parsed.holeThreshold = domRootNode.GetAttributeValueOrChildValueByName( "holeThreshold" ).AsFloat32( parsed.holeThreshold );
    parsed.castShadows = domRootNode.GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( parsed.castShadows );
    parsed.textureArraySize = domRootNode.GetAttributeValueOrChildValueByName( "textureArraySize" ).AsUInt32( parsed.textureArraySize );
    parsed.compositeTexelsPerQuad = domRootNode.GetAttributeValueOrChildValueByName( "compositeTexelsPerQuad" ).AsUInt32( parsed.compositeTexelsPerQuad );
    const CORE::CDataNode* lod = domRootNode.FindChild( "lod" );
    if ( GUCEF_NULL != lod )
    {
        parsed.maxPixelError = lod->GetAttributeValueOrChildValueByName( "maxPixelError" ).AsFloat32( parsed.maxPixelError );
        parsed.compositeMapDistance = lod->GetAttributeValueOrChildValueByName( "compositeMapDistance" ).AsFloat32( parsed.compositeMapDistance );
        parsed.lod0ScreenSize = lod->GetAttributeValueOrChildValueByName( "lod0ScreenSize" ).AsFloat32( parsed.lod0ScreenSize );
        parsed.lod0Distribution = lod->GetAttributeValueOrChildValueByName( "lod0Distribution" ).AsFloat32( parsed.lod0Distribution );
        parsed.lodDistribution = lod->GetAttributeValueOrChildValueByName( "lodDistribution" ).AsFloat32( parsed.lodDistribution );
    }

    const CORE::CDataNode* heights = domRootNode.FindChild( "heights" );
    if ( GUCEF_NULL == heights )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainDefinition: The document has no \"heights\"" );
        return false;
    }
    parsed.heightFile = ReadString( *heights, "file" );
    parsed.columns = heights->GetAttributeValueOrChildValueByName( "columns" ).AsUInt32( 0 );
    parsed.rows = heights->GetAttributeValueOrChildValueByName( "rows" ).AsUInt32( 0 );
    parsed.heightScale = heights->GetAttributeValueOrChildValueByName( "scale" ).AsFloat32( parsed.heightScale );
    parsed.heightBias = heights->GetAttributeValueOrChildValueByName( "bias" ).AsFloat32( parsed.heightBias );

    const CORE::CDataNode* layerList = domRootNode.FindChild( "layers" );
    if ( GUCEF_NULL != layerList )
    {
        for ( const CORE::CDataNode* node = layerList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            CLayer layer;
            layer.SetName( ReadString( *node, "name" ) );
            layer.SetAlbedoSpecular( ReadString( *node, "albedoSpecular" ) );
            layer.SetNormalHeight( ReadString( *node, "normalHeight" ) );
            layer.SetRepeat( node->GetAttributeValueOrChildValueByName( "repeat" ).AsFloat32( layer.GetRepeat() ) );
            node->GetValuesOfChildByName( "grassTypes", layer.GetGrassTypes() );
            layer.SetRepeatZ( node->GetAttributeValueOrChildValueByName( "repeatZ" ).AsFloat32( layer.GetRepeatZ() ) );
            GetPair( *node, "offset", layer.GetOffset() );
            layer.SetRotation( node->GetAttributeValueOrChildValueByName( "rotation" ).AsFloat32( layer.GetRotation() ) );
            layer.SetSurface( ReadString( *node, "surface" ) );
            layer.SetAlbedoSpecularSlice( ReadString( *node, "albedoSpecularSlice" ) );
            layer.SetNormalHeightSlice( ReadString( *node, "normalHeightSlice" ) );
            layer.SetSurfaceSlice( ReadString( *node, "surfaceSlice" ) );
            layer.SetMaterialGraph( ReadString( *node, "materialGraph" ) );
            const CORE::CDataNode* grassLinks = node->FindChild( "grass" );
            for ( const CORE::CDataNode* link = GUCEF_NULL != grassLinks ? grassLinks->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != link; link = link->GetNext() )
            {
                CGrassLink grassLink;
                grassLink.SetFoliage( ReadString( *link, "foliage" ) );
                grassLink.SetGrassType( ReadString( *link, "grassType" ) );
                if ( !grassLink.GetFoliage().IsNULLOrEmpty() && !grassLink.GetGrassType().IsNULLOrEmpty() )
                    layer.GetGrass().push_back( grassLink );
            }
            const CORE::CString blend = ReadString( *node, "blend" );
            if ( !blend.IsNULLOrEmpty() )
                layer.SetBlend( blend );
            layer.SetHeightTransition( node->GetAttributeValueOrChildValueByName( "heightTransition" ).AsFloat32( layer.GetHeightTransition() ) );
            parsed.layers.push_back( layer );
        }
    }

    const CORE::CDataNode* pageList = domRootNode.FindChild( "pages" );
    if ( GUCEF_NULL != pageList )
    {
        for ( const CORE::CDataNode* node = pageList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            CPage page;
            page.SetX( node->GetAttributeValueOrChildValueByName( "x" ).AsUInt32( 0 ) );
            page.SetZ( node->GetAttributeValueOrChildValueByName( "z" ).AsUInt32( 0 ) );
            const CORE::CDataNode* indices = node->FindChild( "layers" );
            if ( GUCEF_NULL != indices )
                for ( const CORE::CDataNode* index = indices->GetFirstChild(); GUCEF_NULL != index; index = index->GetNext() )
                    page.GetLayers().push_back( index->GetValue().AsUInt32( 0 ) );
            node->GetValuesOfChildByName( "blend", page.GetBlend() );
            page.SetHoles( ReadString( *node, "holes" ) );
            page.SetComposite( ReadString( *node, "composite" ) );
            parsed.pages.push_back( page );
        }
    }

    const CORE::CDataNode* detailList = domRootNode.FindChild( "details" );
    if ( GUCEF_NULL != detailList )
    {
        for ( const CORE::CDataNode* node = detailList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            CDetail detail;
            detail.SetName( ReadString( *node, "name" ) );
            detail.SetGrassType( ReadString( *node, "grassType" ) );
            detail.SetDensity( ReadString( *node, "density" ) );
            detail.SetResolution( node->GetAttributeValueOrChildValueByName( "resolution" ).AsUInt32( 0 ) );
            const CORE::CString mode = ReadString( *node, "mode" );
            if ( !mode.IsNULLOrEmpty() )
                detail.SetMode( mode );
            detail.SetDensityScale( node->GetAttributeValueOrChildValueByName( "densityScale" ).AsFloat32( detail.GetDensityScale() ) );
            GetPair( *node, "extent", detail.GetExtent() );
            detail.SetVisibleTo( node->GetAttributeValueOrChildValueByName( "visibleTo" ).AsFloat32( detail.GetVisibleTo() ) );
            parsed.details.push_back( detail );
        }
    }
    const CORE::CDataNode* grassMapList = domRootNode.FindChild( "grassMaps" );
    for ( const CORE::CDataNode* node = GUCEF_NULL != grassMapList ? grassMapList->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != node; node = node->GetNext() )
    {
        CGrassMap map;
        map.GetGrass().SetFoliage( ReadString( *node, "foliage" ) );
        map.GetGrass().SetGrassType( ReadString( *node, "grassType" ) );
        const CORE::CString mode = ReadString( *node, "mode" );
        if ( !mode.IsNULLOrEmpty() )
            map.SetMode( mode );
        node->GetValuesOfChildByName( "pages", map.GetPages() );
        parsed.grassMaps.push_back( map );
    }
    domRootNode.GetValuesOfChildByName( "approximations", parsed.approximations );

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TerrainDefinition: The document is no valid terrain: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CTerrainDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CTerrainDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTerrainDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CTerrainDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTerrainDefinition::GetCodecOfFileName( const CORE::CString& fileName )
{GUCEF_TRACE;

    const CORE::CString extension = CORE::ExtractFileExtention( fileName );
    if ( extension.IsNULLOrEmpty() || extension.Equals( FileExtension, false ) )
        return DefaultCodec;
    return extension;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Load( const CORE::CString& vfsPath, CTerrainDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codec = GetCodecOfFileName( vfsPath );
    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, codec ) )
    {
        problem = "the file " + vfsPath + " cannot be read as " + codec;
        return false;
    }
    CTerrainDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the file " + vfsPath + " is no valid terrain definition";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Load( CORE::CIOAccess& access, const CORE::CString& fileName, CTerrainDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codecType = GetCodecOfFileName( fileName );
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecType, codec, false ) || codec.IsNULL() )
    {
        problem = "there is no data store codec of type " + codecType;
        return false;
    }
    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        problem = "the content cannot be read as " + codecType;
        return false;
    }
    CTerrainDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the content is no valid terrain definition";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Load( CORE::CIOAccess& access, CTerrainDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    return Load( access, CORE::CString( FileExtension ), out, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Save( const CORE::CString& vfsPath, const CTerrainDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !definition.Validate( problem ) )
        return false;
    CORE::CDataNode tree( FormatName, GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( tree, settings ) )
    {
        problem = "the terrain definition cannot be serialized";
        return false;
    }
    const CORE::CString codec = GetCodecOfFileName( vfsPath );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, tree, codec, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written as " + codec;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
