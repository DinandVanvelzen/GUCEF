/*
 *  assetpluginUNREAL: Converts a RuntimeVirtualTextureVolume actor and its RuntimeVirtualTexture asset into a runtime virtual texture volume of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#include <algorithm>

#include "assetpluginUNREAL_CUnrealRuntimeVirtualTextureConverter.h"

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

static const char* const SourceName = "unreal";

/** The properties of a RuntimeVirtualTexture asset that are kept as extras of the volume, not mapped */
static const char* const KeptProperties[] =
{
    "TileCount", "TileSize", "TileBorderSize", "bContinuousUpdate", "bSinglePhysicalSpace", "bPrivateSpace", "bAdaptive",
    "bCompressTextures", "LODGroup", "RemoveLowMips", "StreamLowMips"
};

/** The text behind the last "::" of an enumerator ("ERuntimeVirtualTextureMaterialType::WorldHeight" gives "WorldHeight") */
static CORE::CString
StripEnum( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString separator( "::" );
    Int32 last = -1;
    Int32 at = text.HasSubstr( separator, 0, true );
    while ( at >= 0 )
    {
        last = at;
        at = text.HasSubstr( separator, at + 1, true );
    }
    return last < 0 ? text : text.SubstrToIndex( (UInt32) last + separator.Length(), false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealRuntimeVirtualTextureConverter::SAsset::SAsset( void )
    : name()
    , materialType( "BaseColor_Normal_Specular" )
    , isMaterialTypeSaved( false )
    , settings( "settings" )
    , tileCount( 256 )
    , tileSize( 256 )
    , tileBorderSize( 4 )
    , sizeTexels( 65536 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealRuntimeVirtualTextureConverter::ReadAsset( const CUnrealObjectPathResolver& resolver, const CORE::CString& objectPath, SAsset& asset, CORE::CString& problem )
{GUCEF_TRACE;

    asset = SAsset();
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, false ) )
    {
        problem = "the RuntimeVirtualTexture " + objectPath + " is not in the pack";
        return false;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        problem = "the package " + vfsPath + " of the RuntimeVirtualTexture cannot be read: " + package.GetError();
        return false;
    }
    const Int32 dot = objectPath.HasChar( '.' );
    const CORE::CString objectName = dot >= 0 ? objectPath.SubstrFromRange( (UInt32) dot + 1, objectPath.Length() ) : CORE::CString::Empty;
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    Int32 found = -1;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( "RuntimeVirtualTexture" != package.GetClassName( exports[ e ] ) )
            continue;
        if ( exports[ e ].objectName == objectName )
        {
            found = (Int32) e;
            break;
        }
        if ( found < 0 )
            found = (Int32) e;
    }
    if ( found < 0 )
    {
        problem = "the package " + vfsPath + " holds no RuntimeVirtualTexture";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, found );
    if ( GUCEF_NULL == root )
    {
        problem = "the properties of the RuntimeVirtualTexture " + exports[ (size_t) found ].objectName + " cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );
    asset.name = exports[ (size_t) found ].objectName;
    asset.isMaterialTypeSaved = values.Has( "MaterialType" );
    if ( asset.isMaterialTypeSaved )
        asset.materialType = StripEnum( values.GetString( "MaterialType" ) );
    for ( UInt32 k=0; k<sizeof( KeptProperties ) / sizeof( KeptProperties[ 0 ] ); ++k )
        if ( values.Has( KeptProperties[ k ] ) )
            asset.settings.SetAttribute( KeptProperties[ k ], StripEnum( values.GetString( KeptProperties[ k ] ) ) );

    // the effective layout: a saved TileCount is log2 of the count; the encodings of a saved TileSize and TileBorderSize are not verified
    if ( values.Has( "TileCount" ) )
    {
        const Int32 log2Count = values.GetInt32( "TileCount", 8 );
        asset.tileCount = log2Count >= 0 && log2Count <= 20 ? ( (Int32) 1 << log2Count ) : 0;
    }
    if ( values.Has( "TileSize" ) )
        asset.tileSize = 0;
    if ( values.Has( "TileBorderSize" ) )
        asset.tileBorderSize = 0;
    asset.sizeTexels = asset.tileCount > 0 && asset.tileSize > 0 ? (Int64) asset.tileCount * (Int64) asset.tileSize : 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRuntimeVirtualTextureConverter::MapMaterialType( const CORE::CString& materialType, ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::EKind& kind, CORE::CString& refusal )
{GUCEF_TRACE;

    if ( "WorldHeight" == materialType )
    {
        kind = ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT;
        return true;
    }
    if ( "BaseColor" == materialType || "BaseColor_Normal_Roughness" == materialType || "BaseColor_Normal_Specular" == materialType || "BaseColor_Normal_Specular_YCoCg" == materialType )
    {
        kind = ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_SURFACE;
        return true;
    }
    if ( "BaseColor_Normal_Specular_Mask_YCoCg" == materialType )
        refusal = "the material type " + materialType + " has a mask channel, which the surface clipmap of the runtime does not have";
    else
    if ( "Displacement" == materialType )
        refusal = "the material type " + materialType + " is a displacement texture, which the runtime does not have (it has the world height and the surface)";
    else
        refusal = "the material type " + materialType + " is not one the converter knows (WorldHeight, BaseColor, BaseColor_Normal_Roughness, BaseColor_Normal_Specular, BaseColor_Normal_Specular_YCoCg)";
    return false;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealRuntimeVirtualTextureConverter::AddToScene( const CUnrealObjectProperties& component, const CUnrealObjectPathResolver& resolver, UInt32 actorNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( actorNode >= scene.m_nodes.size() )
        return -1;
    const CORE::CString subject = scene.m_nodes[ actorNode ].name;
    const CORE::CString texturePath = component.GetString( "VirtualTexture" );
    if ( texturePath.IsNULLOrEmpty() || "None" == texturePath )
    {
        report.AddSkipped( SourceName, subject, "Class RuntimeVirtualTextureVolume: the volume is not converted: its component names no RuntimeVirtualTexture" );
        return -1;
    }
    SAsset asset;
    CORE::CString problem;
    if ( !ReadAsset( resolver, texturePath, asset, problem ) )
    {
        report.AddSkipped( SourceName, subject, "Class RuntimeVirtualTextureVolume: the volume is not converted: " + problem );
        return -1;
    }
    ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume volume;
    if ( !MapMaterialType( asset.materialType, volume.m_kind, problem ) )
    {
        report.AddSkipped( SourceName, subject, "Class RuntimeVirtualTextureVolume: the volume " + asset.name + " is not converted: " + problem );
        return -1;
    }

    // the node at the centre of the unit cube of the actor; the scale of the actor makes the box its size
    const UInt32 node = scene.AddNode( subject + ".rvt", (Int32) actorNode );
    static const Float64 centre[ 3 ] = { 0.5, 0.5, 0.5 };
    static const Float64 identity[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };
    static const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
    CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ node ], centre, identity, one );
    volume.m_name = asset.name;
    volume.m_node = (Int32) node;
    volume.m_extras.SetAttribute( "materialType", asset.materialType );
    volume.m_extras.SetAttribute( "virtualTexture", texturePath );
    if ( !asset.isMaterialTypeSaved )
        volume.m_extras.SetAttribute( "materialTypeIsDefault", true );
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = asset.settings.AttributeBegin(); a != asset.settings.AttributeEnd(); ++a )
        volume.m_extras.SetAttribute( (*a).first, (*a).second );
    volume.m_isCompressed = asset.settings.GetAttributeValueOrChildValueByName( "bCompressTextures" ).AsBool( true );
    scene.m_runtimeVirtualTextureVolumes.push_back( volume );

    report.AddInfo( SourceName, subject, "runtime virtual texture volume " + asset.name + ": " + ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::GetKindName( volume.m_kind ) + " from the material type " + asset.materialType +
                    ( asset.isMaterialTypeSaved ? CORE::CString::Empty : CORE::CString( " (not saved: the default of the engine)" ) ) );
    if ( asset.sizeTexels > 0 )
    {
        volume.m_extras.SetAttribute( "sizeTexels", asset.sizeTexels );
        volume.m_extras.SetAttribute( "tileCountEffective", asset.tileCount );
        volume.m_extras.SetAttribute( "tileSizeEffective", asset.tileSize );
        volume.m_extras.SetAttribute( "tileBorderSizeEffective", asset.tileBorderSize );
    }
    if ( volume.HasSurface() )
    {
        const CORE::CString layout = asset.sizeTexels > 0 ? CORE::CString( "the virtual texture is " ) + CORE::Int64ToString( asset.sizeTexels ) + " texels along its longest axis (" + CORE::Int32ToString( asset.tileCount ) + " tiles of " + CORE::Int32ToString( asset.tileSize ) + " texels)" :
                                                          CORE::CString( "the tile layout is not known (the saved TileSize or TileBorderSize has an encoding that no real asset verifies)" );
        report.AddApproximation( SourceName, subject, "the virtual texture " + asset.name + " has tiles in the engine (" + layout + "); the runtime has a camera centred clipmap whose levels, resolution and first level width are budgets of the runtime that the asset has no counterpart for: they stay the defaults of the runtime and the tile settings are kept as extras of the volume" );
    }
    return (Int32) scene.m_runtimeVirtualTextureVolumes.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealRuntimeVirtualTextureConverter::LinkTerrains( const CUnrealLandscapeConverter::TTerrainLinkVector& terrains, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    UInt32 linked = 0;
    for ( size_t v=0; v<scene.m_runtimeVirtualTextureVolumes.size(); ++v )
    {
        ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume& volume = scene.m_runtimeVirtualTextureVolumes[ v ];
        if ( !volume.HasWorldHeight() || volume.m_terrainNode >= 0 )
            continue;
        const CORE::CString subject = volume.m_node >= 0 && (size_t) volume.m_node < scene.m_nodes.size() ? scene.m_nodes[ (size_t) volume.m_node ].name : volume.m_name;
        const CORE::CString texturePath = volume.m_extras.GetAttributeValueOrChildValueByName( "virtualTexture" ).AsString();

        // the terrains whose landscape lists the texture: those of the placement of the volume first
        GUCEF::vector< size_t > inRange, elsewhere;
        for ( size_t t=0; t<terrains.size(); ++t )
        {
            if ( texturePath.IsNULLOrEmpty() || std::find( terrains[ t ].virtualTextures.begin(), terrains[ t ].virtualTextures.end(), texturePath ) == terrains[ t ].virtualTextures.end() )
                continue;
            if ( v >= terrains[ t ].firstVolume && v < terrains[ t ].endVolume )
                inRange.push_back( t );
            else
                elsewhere.push_back( t );
        }
        const GUCEF::vector< size_t >& candidates = inRange.empty() ? elsewhere : inRange;
        if ( candidates.empty() )
        {
            report.AddWarning( SourceName, subject, "the world height of the virtual texture " + volume.m_name + " has no terrain node: no landscape lists the virtual texture in its RuntimeVirtualTextures, so the runtime leaves the world height out" );
            continue;
        }
        volume.m_terrainNode = (Int32) terrains[ candidates[ 0 ] ].node;
        ++linked;
        report.AddInfo( SourceName, subject, "the world height of the virtual texture " + volume.m_name + " is the height of the terrain " + terrains[ candidates[ 0 ] ].name );
        if ( candidates.size() > 1 )
        {
            CORE::CString others;
            for ( size_t c=1; c<candidates.size(); ++c )
                others += CORE::CString( c > 1 ? ", " : "" ) + terrains[ candidates[ c ] ].name;
            report.AddWarning( SourceName, subject, "the virtual texture " + volume.m_name + " is listed by " + CORE::UInt64ToString( candidates.size() ) + " landscapes: a volume holds one terrain, so the world height is that of " +
                               terrains[ candidates[ 0 ] ].name + " and the terrains " + others + " are not part of it" );
        }
    }
    return linked;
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
