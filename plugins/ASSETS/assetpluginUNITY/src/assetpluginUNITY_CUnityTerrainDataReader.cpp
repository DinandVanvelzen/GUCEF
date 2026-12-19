/*
 *  assetpluginUNITY: the reader of a TerrainData asset of Unity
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMESHDECODER_H
#include "assetpluginUNITY_CUnityMeshDecoder.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMESHDECODER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMESHDECODER_H ? */

#include "assetpluginUNITY_CUnityTerrainDataReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Int32 ClassTerrainData = 156;
const Int32 ClassTexture2D = 28;

const Int32 TextureFormatAlpha8 = 1;
const Int32 TextureFormatRgb24 = 3;
const Int32 TextureFormatRgba32 = 4;
const Int32 TextureFormatArgb32 = 5;
const Int32 TextureFormatBgra32 = 14;
const Int32 TextureFormatR8 = 63;

/** The members of a detail prototype that have a place of their own in CUnityTerrainData::SDetailPrototype */
const char* const KnownDetailPrototypeMembers[] = {
    "prototype", "prototypeTexture", "minWidth", "maxWidth", "minHeight", "maxHeight", "noiseSeed", "noiseSpread",
    "holeTestRadius", "healthyColor", "dryColor", "renderMode", "usePrototypeMesh", "useInstancing", "serializedVersion"
};

/** The members of a tree prototype that have a place of their own in CUnityTerrainData::STreePrototype */
const char* const KnownTreePrototypeMembers[] = { "prefab", "bendFactor", "navMeshLod", "serializedVersion" };

bool
IsKnownMember( const CORE::CString& name, const char* const* known, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( name == known[ i ] )
            return true;
    return false;
}

/** Copies the attributes and children of 'mapping' that are not in the list of known members into 'extras' */
void
CopyUnknownMembers( const CORE::CDataNode& mapping, const char* const* known, UInt32 count, CORE::CDataNode& extras )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<mapping.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = mapping.GetAttribute( a );
        if ( GUCEF_NULL != attribute && !IsKnownMember( attribute->first, known, count ) )
            extras.SetAttribute( attribute->first, attribute->second.AsString() );
    }
    CORE::CDataNode::const_iterator i = mapping.ConstBegin();
    while ( i != mapping.ConstEnd() )
    {
        if ( !IsKnownMember( (*i)->GetName(), known, count ) )
            extras.AddChild( *(*i) );
        ++i;
    }
}

/** The colour of a mapping member of r, g, b and a; the members that are not there keep their value */
void
ReadColour( const CORE::CDataNode& mapping, const CORE::CString& key, Float32 colour[ 4 ] )
{GUCEF_TRACE;

    CUnityYamlReader::GetComponents( mapping, key, "rgba", colour );
}

/** The packed colour of a TreeInstance: the member "rgba" of the colour mapping, or a plain number */
UInt32
ReadPackedColour( const CORE::CDataNode& mapping, const CORE::CString& key, UInt32 defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* colour = mapping.FindChild( key );
    if ( GUCEF_NULL != colour )
        return (UInt32) CUnityYamlReader::GetInt64( *colour, "rgba", (Int64) defaultValue );
    return (UInt32) CUnityYamlReader::GetInt64( mapping, key, (Int64) defaultValue );
}

/** The alpha textures of the splat database, read once: the pixels of each, empty when it cannot be read */
class CAlphaTexture
{
    public:

    CAlphaTexture( void ) : width( 0 ), height( 0 ) {}

    UInt32 width;
    UInt32 height;
    GUCEF::vector< UInt8 > rgba;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnityTerrainDataReader::ReadTexturePixels( const CORE::CDataNode& textureBody, UInt32& width, UInt32& height, GUCEF::vector< UInt8 >& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    width = height = 0;
    rgba.clear();
    problem.Clear();

    const CORE::CDataNode* stream = textureBody.FindChild( "m_StreamData" );
    if ( GUCEF_NULL != stream && !CUnityYamlReader::GetString( *stream, "path" ).IsNULLOrEmpty() )
    {
        problem = "streamed texture data is not in the asset";
        return false;
    }

    const Int64 w = CUnityYamlReader::GetInt64( textureBody, "m_Width", 0 );
    const Int64 h = CUnityYamlReader::GetInt64( textureBody, "m_Height", 0 );
    const Int32 format = CUnityYamlReader::GetInt32( textureBody, "m_TextureFormat", 0 );
    if ( w <= 0 || h <= 0 || w > 65536 || h > 65536 )
    {
        problem = "the texture has no usable size";
        return false;
    }
    UInt32 bytesPerPixel = 0;
    switch ( format )
    {
        case TextureFormatAlpha8:
        case TextureFormatR8:
            bytesPerPixel = 1;
            break;
        case TextureFormatRgb24:
            bytesPerPixel = 3;
            break;
        case TextureFormatRgba32:
        case TextureFormatArgb32:
        case TextureFormatBgra32:
            bytesPerPixel = 4;
            break;
        default:
            problem = "texture format " + CORE::Int32ToString( format ) + " is not supported";
            return false;
    }

    // a text file has the bytes in "_typelessdata" and their number in "image data", a binary file has the bytes in "image data"
    GUCEF::vector< UInt8 > data;
    const CORE::CString hex = CUnityYamlReader::HasScalar( textureBody, "_typelessdata" ) ? CUnityYamlReader::GetString( textureBody, "_typelessdata" ) : CUnityYamlReader::GetString( textureBody, "image data" );
    if ( !CUnityMeshDecoder::DecodeHex( hex, data ) )
    {
        problem = "the image data is not hexadecimal";
        return false;
    }
    const UInt64 needed = (UInt64) w * (UInt64) h * bytesPerPixel;
    if ( data.size() < needed )
    {
        problem = "the image data holds " + CORE::UInt64ToString( (UInt64) data.size() ) + " bytes, the picture needs " + CORE::UInt64ToString( needed );
        return false;
    }

    width = (UInt32) w;
    height = (UInt32) h;
    rgba.resize( (size_t) ( (UInt64) w * h * 4 ) );
    const size_t pixelCount = (size_t) ( (UInt64) w * h );
    for ( size_t p=0; p<pixelCount; ++p )
    {
        const UInt8* in = &data[ p * bytesPerPixel ];
        UInt8* out = &rgba[ p * 4 ];
        switch ( format )
        {
            case TextureFormatAlpha8:
                out[ 0 ] = out[ 1 ] = out[ 2 ] = 255;
                out[ 3 ] = in[ 0 ];
                break;
            case TextureFormatR8:
                out[ 0 ] = in[ 0 ];
                out[ 1 ] = out[ 2 ] = 0;
                out[ 3 ] = 255;
                break;
            case TextureFormatRgb24:
                out[ 0 ] = in[ 0 ];
                out[ 1 ] = in[ 1 ];
                out[ 2 ] = in[ 2 ];
                out[ 3 ] = 255;
                break;
            case TextureFormatRgba32:
                out[ 0 ] = in[ 0 ];
                out[ 1 ] = in[ 1 ];
                out[ 2 ] = in[ 2 ];
                out[ 3 ] = in[ 3 ];
                break;
            case TextureFormatArgb32:
                out[ 0 ] = in[ 1 ];
                out[ 1 ] = in[ 2 ];
                out[ 2 ] = in[ 3 ];
                out[ 3 ] = in[ 0 ];
                break;
            case TextureFormatBgra32:
                out[ 0 ] = in[ 2 ];
                out[ 1 ] = in[ 1 ];
                out[ 2 ] = in[ 0 ];
                out[ 3 ] = in[ 3 ];
                break;
            default:
                break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityTerrainDataReader::AssembleDetailDensity( const CORE::CDataNode& detailDatabase, UInt32 prototypeCount, UInt32& resolution,
                                                GUCEF::vector< GUCEF::vector< UInt8 > >& density, CORE::CString& problem )
{GUCEF_TRACE;

    resolution = 0;
    density.clear();
    density.resize( prototypeCount );
    problem.Clear();

    const Int32 patchCount = CUnityYamlReader::GetInt32( detailDatabase, "m_PatchCount", 0 );
    const Int32 samples = CUnityYamlReader::GetInt32( detailDatabase, "m_PatchSamples", 0 );
    if ( patchCount <= 0 || samples <= 0 )
        return true;
    if ( (UInt64) patchCount * samples > 65536 )
    {
        problem = "the detail resolution " + CORE::Int32ToString( patchCount ) + " x " + CORE::Int32ToString( samples ) + " is too large";
        return false;
    }
    resolution = (UInt32) ( patchCount * samples );
    const UInt32 cellsPerBlock = (UInt32) ( samples * samples );

    CUnityYamlReader::TNodeList patches;
    CUnityYamlReader::GetItems( detailDatabase.FindChild( "m_Patches" ), patches );
    for ( size_t k=0; k<patches.size() && k<(size_t) patchCount * patchCount; ++k )
    {
        GUCEF::vector< UInt8 > layerIndices, counts;
        CUnityYamlReader::GetByteArray( *patches[ k ], "layerIndices", layerIndices );
        CUnityYamlReader::GetByteArray( *patches[ k ], "numberOfObjects", counts );
        if ( layerIndices.empty() && counts.empty() )
            continue;
        if ( (UInt64) layerIndices.size() * cellsPerBlock != counts.size() )
        {
            problem = "patch " + CORE::UInt64ToString( (UInt64) k ) + " has " + CORE::UInt64ToString( (UInt64) layerIndices.size() ) + " layers and " +
                      CORE::UInt64ToString( (UInt64) counts.size() ) + " counts, " + CORE::UInt32ToString( cellsPerBlock ) + " counts per layer are needed";
            density.clear();
            density.resize( prototypeCount );
            return false;
        }
        const UInt32 patchColumn = (UInt32) ( k % patchCount );
        const UInt32 patchRow = (UInt32) ( k / patchCount );
        for ( size_t b=0; b<layerIndices.size(); ++b )
        {
            const UInt32 prototype = layerIndices[ b ];
            if ( prototype >= prototypeCount )
                continue;
            GUCEF::vector< UInt8 >& map = density[ prototype ];
            if ( map.empty() )
                map.assign( (size_t) resolution * resolution, 0 );
            for ( UInt32 cell=0; cell<cellsPerBlock; ++cell )
            {
                const UInt32 x = patchColumn * samples + cell % samples;
                const UInt32 z = patchRow * samples + cell / samples;
                map[ (size_t) z * resolution + x ] = counts[ b * cellsPerBlock + cell ];
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityTerrainDataReader::ResampleCornerAligned( const UInt8* source, UInt32 from, UInt32 to, GUCEF::vector< UInt8 >& out )
{GUCEF_TRACE;

    out.clear();
    if ( GUCEF_NULL == source || 0 == from || 0 == to )
        return;
    out.resize( (size_t) to * to );
    if ( 1 == from || 1 == to )
    {
        for ( size_t i=0; i<out.size(); ++i )
            out[ i ] = source[ 0 ];
        return;
    }

    // the corner texels stay where they are: output texel i sits at i * (from-1) / (to-1) of the source
    const Float64 step = (Float64) ( from - 1 ) / (Float64) ( to - 1 );
    for ( UInt32 z=0; z<to; ++z )
    {
        const Float64 sz = z * step;
        const UInt32 z0 = (UInt32) sz < from - 1 ? (UInt32) sz : from - 1;
        const UInt32 z1 = z0 + 1 < from ? z0 + 1 : z0;
        const Float64 tz = sz - z0;
        for ( UInt32 x=0; x<to; ++x )
        {
            const Float64 sx = x * step;
            const UInt32 x0 = (UInt32) sx < from - 1 ? (UInt32) sx : from - 1;
            const UInt32 x1 = x0 + 1 < from ? x0 + 1 : x0;
            const Float64 tx = sx - x0;
            const Float64 top = source[ (size_t) z0 * from + x0 ] * ( 1.0 - tx ) + source[ (size_t) z0 * from + x1 ] * tx;
            const Float64 bottom = source[ (size_t) z1 * from + x0 ] * ( 1.0 - tx ) + source[ (size_t) z1 * from + x1 ] * tx;
            const Float64 value = top * ( 1.0 - tz ) + bottom * tz;
            out[ (size_t) z * to + x ] = (UInt8) ( value + 0.5 );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityTerrainDataReader::Read( const CUnityYamlFile& file, Int64 fileId, CUnityTerrainData& out, CORE::CString::StringVector& notes, CORE::CString& problem )
{GUCEF_TRACE;

    out = CUnityTerrainData();
    problem.Clear();

    const CUnityYamlDocument* document = file.FindDocument( fileId );
    if ( GUCEF_NULL == document || ClassTerrainData != document->classId )
    {
        problem = "object " + CORE::Int64ToString( fileId ) + " is not a TerrainData";
        return false;
    }
    const CORE::CDataNode& body = document->body;
    out.name = CUnityYamlReader::GetString( body, "m_Name" );

    // the heights: m_Resolution, or m_Width and m_Height before 2019.3
    const CORE::CDataNode* heightmap = body.FindChild( "m_Heightmap" );
    if ( GUCEF_NULL == heightmap )
    {
        problem = "the TerrainData has no heightmap";
        return false;
    }
    Int64 resolution = CUnityYamlReader::GetInt64( *heightmap, "m_Resolution", 0 );
    if ( resolution <= 0 )
    {
        const Int64 width = CUnityYamlReader::GetInt64( *heightmap, "m_Width", 0 );
        const Int64 height = CUnityYamlReader::GetInt64( *heightmap, "m_Height", 0 );
        if ( width != height )
        {
            problem = "the heightmap of " + CORE::Int64ToString( width ) + " by " + CORE::Int64ToString( height ) + " heights is not square";
            return false;
        }
        resolution = width;
    }
    if ( resolution < 2 || resolution > 65536 )
    {
        problem = "the heightmap resolution " + CORE::Int64ToString( resolution ) + " is not usable";
        return false;
    }
    out.resolution = (UInt32) resolution;
    out.scale[ 0 ] = out.scale[ 1 ] = out.scale[ 2 ] = 0.0f;
    if ( !CUnityYamlReader::GetComponents( *heightmap, "m_Scale", "xyz", out.scale ) || out.scale[ 1 ] <= 0.0f || out.scale[ 0 ] <= 0.0f || out.scale[ 2 ] <= 0.0f )
    {
        problem = "the heightmap has no usable m_Scale";
        return false;
    }
    GUCEF::vector< Int16 > heights;
    if ( !CUnityYamlReader::GetInt16Array( *heightmap, "m_Heights", heights ) )
    {
        problem = "the heights cannot be read";
        return false;
    }
    if ( heights.size() != (size_t) resolution * (size_t) resolution )
    {
        problem = "the heightmap holds " + CORE::UInt64ToString( (UInt64) heights.size() ) + " heights, " + CORE::Int64ToString( resolution ) + " squared are needed";
        return false;
    }
    out.heights.resize( heights.size() );
    UInt32 negatives = 0;
    for ( size_t i=0; i<heights.size(); ++i )
    {
        if ( heights[ i ] < 0 )
        {
            ++negatives;
            out.heights[ i ] = 0;
        }
        else
            out.heights[ i ] = (UInt16) heights[ i ];
    }
    heights.clear();
    if ( negatives > 0 )
        notes.push_back( CORE::UInt32ToString( negatives ) + " negative heights were set to 0" );

    // the holes, one byte per quad: absent before 2019.3 and when nothing is cut out
    GUCEF::vector< UInt8 > holes;
    if ( CUnityYamlReader::GetByteArray( *heightmap, "m_Holes", holes ) && !holes.empty() )
    {
        const size_t quads = (size_t) ( resolution - 1 ) * (size_t) ( resolution - 1 );
        if ( holes.size() == quads )
            out.holes = holes;
        else
            notes.push_back( "the holes hold " + CORE::UInt64ToString( (UInt64) holes.size() ) + " entries, " + CORE::UInt64ToString( (UInt64) quads ) + " are needed: they are left out" );
    }

    // the layers
    const CORE::CDataNode* splats = body.FindChild( "m_SplatDatabase" );
    if ( GUCEF_NULL != splats )
    {
        CUnityYamlReader::TNodeList items;
        CUnityYamlReader::GetItems( splats->FindChild( "m_TerrainLayers" ), items );
        for ( size_t i=0; i<items.size(); ++i )
        {
            CUnityTerrainData::SLayer layer;
            layer.terrainLayer.Read( items[ i ] );
            out.layers.push_back( layer );
        }
        if ( out.layers.empty() )
        {
            CUnityYamlReader::GetItems( splats->FindChild( "m_Splats" ), items );
            for ( size_t i=0; i<items.size(); ++i )
            {
                CUnityTerrainData::SLayer layer;
                layer.isLegacySplat = true;
                layer.legacySplat = *items[ i ];
                out.layers.push_back( layer );
            }
        }
        out.alphamapResolution = (UInt32) CUnityYamlReader::GetInt32( *splats, "m_AlphamapResolution", 0 );

        // the alpha textures: Texture2D objects of the same file
        CUnityYamlReader::GetItems( splats->FindChild( "m_AlphaTextures" ), items );
        GUCEF::vector< CAlphaTexture > textures( items.size() );
        UInt32 size = 0;
        for ( size_t t=0; t<items.size(); ++t )
        {
            CUnityReference reference;
            reference.Read( items[ t ] );
            const CUnityYamlDocument* textureDocument = reference.IsLocal() ? file.FindDocument( reference.fileId ) : GUCEF_NULL;
            if ( GUCEF_NULL == textureDocument || ClassTexture2D != textureDocument->classId )
            {
                notes.push_back( "alpha texture " + CORE::UInt64ToString( (UInt64) t ) + " is not a texture of the file" );
                continue;
            }
            CORE::CString textureProblem;
            CAlphaTexture& texture = textures[ t ];
            if ( !ReadTexturePixels( textureDocument->body, texture.width, texture.height, texture.rgba, textureProblem ) )
            {
                notes.push_back( "alpha texture " + CORE::UInt64ToString( (UInt64) t ) + " cannot be read: " + textureProblem );
                texture.rgba.clear();
                continue;
            }
            if ( texture.width != texture.height || ( 0 != size && texture.width != size ) )
            {
                notes.push_back( "alpha texture " + CORE::UInt64ToString( (UInt64) t ) + " of " + CORE::UInt32ToString( texture.width ) + " by " +
                                 CORE::UInt32ToString( texture.height ) + " texels does not match the others: it is left out" );
                texture.rgba.clear();
                continue;
            }
            size = texture.width;
        }
        if ( size > 0 )
            out.alphamapResolution = size;

        out.weights.resize( out.layers.size() );
        for ( size_t l=0; l<out.layers.size(); ++l )
        {
            const size_t textureIndex = l / 4;
            if ( textureIndex >= textures.size() || textures[ textureIndex ].rgba.empty() )
            {
                notes.push_back( "layer " + CORE::UInt64ToString( (UInt64) l ) + " has no alpha texture" );
                continue;
            }
            const GUCEF::vector< UInt8 >& rgba = textures[ textureIndex ].rgba;
            const size_t channel = l % 4;
            const size_t texels = rgba.size() / 4;
            out.weights[ l ].resize( texels );
            for ( size_t p=0; p<texels; ++p )
                out.weights[ l ][ p ] = rgba[ p * 4 + channel ];
        }
    }

    // the details and the trees
    const CORE::CDataNode* details = body.FindChild( "m_DetailDatabase" );
    if ( GUCEF_NULL != details )
    {
        out.detailScatterMode = CUnityYamlReader::GetInt32( *details, "m_DetailScatterMode", 0 );
        CUnityYamlReader::TNodeList items;
        CUnityYamlReader::GetItems( details->FindChild( "m_DetailPrototypes" ), items );
        for ( size_t i=0; i<items.size(); ++i )
        {
            const CORE::CDataNode& item = *items[ i ];
            CUnityTerrainData::SDetailPrototype prototype;
            prototype.prototype = CUnityReference::Get( item, "prototype" );
            prototype.texture = CUnityReference::Get( item, "prototypeTexture" );
            prototype.usePrototypeMesh = CUnityYamlReader::GetBool( item, "usePrototypeMesh", !prototype.prototype.IsNull() );
            prototype.renderMode = CUnityYamlReader::GetInt32( item, "renderMode", 0 );
            prototype.minWidth = CUnityYamlReader::GetFloat( item, "minWidth", 1.0f );
            prototype.maxWidth = CUnityYamlReader::GetFloat( item, "maxWidth", 1.0f );
            prototype.minHeight = CUnityYamlReader::GetFloat( item, "minHeight", 1.0f );
            prototype.maxHeight = CUnityYamlReader::GetFloat( item, "maxHeight", 1.0f );
            prototype.noiseSeed = CUnityYamlReader::GetInt32( item, "noiseSeed", 0 );
            prototype.noiseSpread = CUnityYamlReader::GetFloat( item, "noiseSpread", 0.0f );
            prototype.holeTestRadius = CUnityYamlReader::GetFloat( item, "holeTestRadius", 0.0f );
            prototype.useInstancing = CUnityYamlReader::GetBool( item, "useInstancing", false );
            ReadColour( item, "healthyColor", prototype.healthyColour );
            ReadColour( item, "dryColor", prototype.dryColour );
            CopyUnknownMembers( item, KnownDetailPrototypeMembers, sizeof( KnownDetailPrototypeMembers ) / sizeof( KnownDetailPrototypeMembers[ 0 ] ), prototype.extras );
            out.detailPrototypes.push_back( prototype );
        }

        CORE::CString densityProblem;
        if ( !AssembleDetailDensity( *details, (UInt32) out.detailPrototypes.size(), out.detailResolution, out.detailDensity, densityProblem ) )
            notes.push_back( "the density of the details is left out: " + densityProblem );

        ReadColour( *details, "WavingGrassTint", out.wavingGrassTint );
        out.wavingGrassStrength = CUnityYamlReader::GetFloat( *details, "m_WavingGrassStrength", 0.0f );
        out.wavingGrassAmount = CUnityYamlReader::GetFloat( *details, "m_WavingGrassAmount", 0.0f );
        out.wavingGrassSpeed = CUnityYamlReader::GetFloat( *details, "m_WavingGrassSpeed", 0.0f );

        CUnityYamlReader::GetItems( details->FindChild( "m_TreePrototypes" ), items );
        for ( size_t i=0; i<items.size(); ++i )
        {
            const CORE::CDataNode& item = *items[ i ];
            CUnityTerrainData::STreePrototype prototype;
            prototype.prefab = CUnityReference::Get( item, "prefab" );
            prototype.bendFactor = CUnityYamlReader::GetFloat( item, "bendFactor", 0.0f );
            prototype.navMeshLod = CUnityYamlReader::GetInt32( item, "navMeshLod", 0 );
            CopyUnknownMembers( item, KnownTreePrototypeMembers, sizeof( KnownTreePrototypeMembers ) / sizeof( KnownTreePrototypeMembers[ 0 ] ), prototype.extras );
            out.treePrototypes.push_back( prototype );
        }

        CUnityYamlReader::GetItems( details->FindChild( "m_TreeInstances" ), items );
        out.trees.reserve( items.size() );
        for ( size_t i=0; i<items.size(); ++i )
        {
            const CORE::CDataNode& item = *items[ i ];
            CUnityTerrainData::STreeInstance tree;
            CUnityYamlReader::GetComponents( item, "position", "xyz", tree.position );
            tree.widthScale = CUnityYamlReader::GetFloat( item, "widthScale", 1.0f );
            tree.heightScale = CUnityYamlReader::GetFloat( item, "heightScale", 1.0f );
            tree.rotation = CUnityYamlReader::GetFloat( item, "rotation", 0.0f );
            tree.colour = ReadPackedColour( item, "color", tree.colour );
            tree.lightmapColour = ReadPackedColour( item, "lightmapColor", tree.lightmapColour );
            tree.prototype = CUnityYamlReader::GetInt32( item, "index", 0 );
            out.trees.push_back( tree );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
