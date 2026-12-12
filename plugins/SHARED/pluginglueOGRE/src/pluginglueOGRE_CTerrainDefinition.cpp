/*
 *  pluginglueOGRE: The definition of a terrain: heights, layers and pages, the data of a ".gupterrain" file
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
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CTerrainDefinition::FormatName = "gupterrain";
const UInt32 CTerrainDefinition::FormatVersion;
const char* const CTerrainDefinition::FileExtension = "gupterrain";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataStoreCodecType = "json";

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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTerrainDefinition::SLayer::SLayer( void )
    : name()
    , albedoSpecular()
    , normalHeight()
    , repeat( 1.0f )
    , grassTypes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainDefinition::SPage::SPage( void )
    : x( 0 )
    , z( 0 )
    , layers()
    , blend()
{GUCEF_TRACE;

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
        if ( layers[ l ].albedoSpecular.IsNULLOrEmpty() || layers[ l ].normalHeight.IsNULLOrEmpty() )
        {
            problem = "the layer " + CORE::UInt32ToString( (UInt32) l ) + " has no textures";
            return false;
        }
        if ( !IsFiniteNumber( layers[ l ].repeat ) || layers[ l ].repeat <= 0.0f )
        {
            problem = "the layer " + CORE::UInt32ToString( (UInt32) l ) + " has no positive repeat length";
            return false;
        }
    }
    if ( (UInt64) pages.size() != (UInt64) pagesX * pagesZ )
    {
        problem = "the terrain has " + CORE::UInt32ToString( (UInt32) pages.size() ) + " pages, " + CORE::UInt32ToString( pagesX ) + " by " + CORE::UInt32ToString( pagesZ ) + " are needed";
        return false;
    }
    GUCEF::vector< bool > seen( pages.size(), false );
    for ( size_t p=0; p<pages.size(); ++p )
    {
        const SPage& page = pages[ p ];
        const CORE::CString where = "page " + CORE::UInt32ToString( page.x ) + "," + CORE::UInt32ToString( page.z );
        if ( page.x >= pagesX || page.z >= pagesZ )
        {
            problem = where + " lies outside the page grid";
            return false;
        }
        const size_t slot = (size_t) page.z * pagesX + page.x;
        if ( seen[ slot ] )
        {
            problem = where + " occurs twice";
            return false;
        }
        seen[ slot ] = true;
        if ( page.layers.empty() )
        {
            problem = where + " has no layers";
            return false;
        }
        for ( size_t i=0; i<page.layers.size(); ++i )
        {
            if ( page.layers[ i ] >= layers.size() )
            {
                problem = where + " names the layer " + CORE::UInt32ToString( page.layers[ i ] ) + ", which does not exist";
                return false;
            }
        }
        if ( page.blend.size() + 1 != page.layers.size() )
        {
            problem = where + " has " + CORE::UInt32ToString( (UInt32) page.layers.size() ) + " layers and " + CORE::UInt32ToString( (UInt32) page.blend.size() ) + " blend images";
            return false;
        }
        for ( size_t i=0; i<page.blend.size(); ++i )
        {
            if ( page.blend[ i ].IsNULLOrEmpty() )
            {
                problem = where + " has a blend image without a name";
                return false;
            }
        }
    }
    return true;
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

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )              ||
         !domRootNode.SetAttribute( "name", name )                          ||
         !domRootNode.SetAttribute( "spacing", spacing )                    ||
         !domRootNode.SetAttribute( "pageQuads", pageQuads )                ||
         !domRootNode.SetAttribute( "pagesX", pagesX )                      ||
         !domRootNode.SetAttribute( "pagesZ", pagesZ )                      )
        return false;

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
             !node->SetAttribute( "name", layers[ l ].name )                    ||
             !node->SetAttribute( "albedoSpecular", layers[ l ].albedoSpecular ) ||
             !node->SetAttribute( "normalHeight", layers[ l ].normalHeight )    ||
             !node->SetAttribute( "repeat", layers[ l ].repeat )                )
            return false;
        if ( !layers[ l ].grassTypes.empty() && !node->SetValuesOfChildByName( "grassTypes", layers[ l ].grassTypes ) )
            return false;
    }

    CORE::CDataNode* pageList = domRootNode.AddChild( "pages", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == pageList )
        return false;
    for ( size_t p=0; p<pages.size(); ++p )
    {
        const SPage& page = pages[ p ];
        CORE::CDataNode* node = pageList->AddChild( "page", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "x", page.x ) || !node->SetAttribute( "z", page.z ) )
            return false;
        CORE::CDataNode* indices = node->AddChild( "layers", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == indices )
            return false;
        for ( size_t i=0; i<page.layers.size(); ++i )
            indices->AddValueAsChild( CORE::CVariant( page.layers[ i ] ) );
        if ( !node->SetValuesOfChildByName( "blend", page.blend ) )
            return false;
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
    parsed.name = ReadString( domRootNode, "name" );
    parsed.foliageFile = ReadString( domRootNode, "foliage" );
    parsed.spacing = domRootNode.GetAttributeValueOrChildValueByName( "spacing" ).AsFloat32( parsed.spacing );
    parsed.pageQuads = domRootNode.GetAttributeValueOrChildValueByName( "pageQuads" ).AsUInt32( 0 );
    parsed.pagesX = domRootNode.GetAttributeValueOrChildValueByName( "pagesX" ).AsUInt32( 0 );
    parsed.pagesZ = domRootNode.GetAttributeValueOrChildValueByName( "pagesZ" ).AsUInt32( 0 );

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
            SLayer layer;
            layer.name = ReadString( *node, "name" );
            layer.albedoSpecular = ReadString( *node, "albedoSpecular" );
            layer.normalHeight = ReadString( *node, "normalHeight" );
            layer.repeat = node->GetAttributeValueOrChildValueByName( "repeat" ).AsFloat32( layer.repeat );
            node->GetValuesOfChildByName( "grassTypes", layer.grassTypes );
            parsed.layers.push_back( layer );
        }
    }

    const CORE::CDataNode* pageList = domRootNode.FindChild( "pages" );
    if ( GUCEF_NULL != pageList )
    {
        for ( const CORE::CDataNode* node = pageList->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
        {
            SPage page;
            page.x = node->GetAttributeValueOrChildValueByName( "x" ).AsUInt32( 0 );
            page.z = node->GetAttributeValueOrChildValueByName( "z" ).AsUInt32( 0 );
            const CORE::CDataNode* indices = node->FindChild( "layers" );
            if ( GUCEF_NULL != indices )
                for ( const CORE::CDataNode* index = indices->GetFirstChild(); GUCEF_NULL != index; index = index->GetNext() )
                    page.layers.push_back( index->GetValue().AsUInt32( 0 ) );
            node->GetValuesOfChildByName( "blend", page.blend );
            parsed.pages.push_back( page );
        }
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

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::OGRE::CTerrainDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainDefinition::Load( const CORE::CString& vfsPath, CTerrainDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        problem = "the file " + vfsPath + " cannot be read as " + DataStoreCodecType;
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
CTerrainDefinition::Load( CORE::CIOAccess& access, CTerrainDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( DataStoreCodecType, codec, false ) || codec.IsNULL() )
    {
        problem = CORE::CString( "there is no data store codec of type " ) + DataStoreCodecType;
        return false;
    }
    CORE::CDataNode tree;
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        problem = CORE::CString( "the content cannot be read as " ) + DataStoreCodecType;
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
