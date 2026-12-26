/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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
#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "common/TestTerrainReference.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace GUCEF_OGRELINE_TEST_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 PageQuads = 32;
const UInt32 Pages = 2;
const UInt32 LayerCount = 4;
const UInt32 PictureTexels = 4;
const Float32 HeightRange = 24.0f;
const Float32 Pi = 3.14159265f;

/** The colours of the layers for the display */
const UInt8 LayerColours[ LayerCount ][ 3 ] = { { 220, 30, 30 }, { 30, 200, 30 }, { 30, 30, 220 }, { 230, 230, 230 } };
/** What both lines show of them in white light without reflections: the linear colours */
const UInt8 SeenColours[ LayerCount ][ 3 ] = { { 182, 3, 3 }, { 3, 149, 3 }, { 3, 3, 182 }, { 202, 202, 202 } };
const char LayerKinds[ LayerCount + 1 ] = "RGBW";

/** What the terrain of Ogre 1.x shows */
const char* const Picture[ CTerrainReference::PictureSize ] =
{
    "GGGGGGGGGGGGGGGG????????RRRRRRR..........R??GGGGGGGGGGGG??WWWWWW",
    "GGGGGGGGGGGGGGG?????????RRRRRRR.........RR??GGGGGGGGGGG??WWWWWWW",
    "GGGGGGGGGGGGGG????WWWW???RRRRRRR.......RRR??GGGGGGGGGG??WWWWWWWW",
    "GGGGGGGGGGGGGG???WWWWWW???RRRRRRRR...RRRRR??GGGGGGGGG??WWWWWWWWW",
    "GGGGGGGGGGGGG???WWWWWWWW??RRRRRRRRRRRRRRRR??GGGGGGGG??WWWWWWWWWW",
    "GGGGGGGGGGGG???WWWWWWWWWW??RRRRRRRRRRRRRRR??GGGGGGG??WWWWWWWWWWW",
    "GGGGGGGGGGGG???WWWWWWWWWWW??RRRRRRRRRRRRRR??GGGGGGG?WWWWWWWWWWWW",
    "GGGGGGGGGGG???WWWWWWWWWWWWW?RRRRWW????RRRR??GGGGGG??WWWWWWWWWWWW",
    "GGGGGGGGG????WWWWWWWWWWWWWWW?RWWWWW?????RR??GGGGG??WWWWWWWWWWWWW",
    "?GGGGGGG?????WWWWWWWWWWWWWWWWWWWWWWW????????GGGG??WWWWWWWWWWWWWW",
    "?GGGGGG?????WWWWWWWWWWWWWWWWWWWWWWWWW????????GG??WWWWWWWWWWWWWWW",
    "??GGGG?RR???WWWWWWWWWWWWWWW???WWWWWWW???????????WWWWWWWW???WWWWW",
    "??????RR???WWWWWWWWWWWWWWW?G???WWWWWWW?????????WWWWWWW?????WWWWW",
    "W????R????WWWWWWWWWWWWWW?GGGG???WWWWWWW???????WWWWWWW??????WWWWW",
    "WW???????WWWWWWWWWWWWW??GGGGGG???WWWWWWW????WWWWWWWW????????WWWW",
    "WW?????WWWWWWWWWWWWW???GGGGGGGG???WWWWWWWWWWWWWWWWW???RRRR??WWWW",
    "WWWWWWWWWWWWWWWWWWW???GGGGGGGGG???WWWWWWWWWWWWWWWW???RRRRR??WWWW",
    "WWWWWWWWWWWWWWWWWW????GGGGGGGGGGG??WWWWWWWWWWWWW????RRRRRRR?WWWW",
    "WWWWWWWWWWWWWWWWWW???GGGGGGGGGGGG???WWWWWWWWWWW????RRRRRRRR??WWW",
    "WWWWWWWWWWWWWWWWW????GGGGGGGGGGGGG???WWWWWWW??????RRRRRRRRR???WW",
    "WWWWWWWWWWWWWWWW???R?GGGGGGGGGGGGGG?????????????RRRRRRRRRRRR????",
    "WWWWWWWWWWWWWWWW??RRGGGGGGGGGGGGGGGG????????????RRRRRRRRRRRR????",
    "WWWWWWWWWWWWWWW??RR?GGGGGGGGGGGGGGGGGGGGG??????RRRRRRRRRRRRR????",
    "?WWWWWWWWWWWWW???RR?GGGGGGGGGGGGGGGGGGGGGGGGG??RRRRRRRRRRRR?????",
    "???WWWWWWWWWWW??RRR?GGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRRRRRR?????B",
    "R???WWWWWWWWW??RRRRGGGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRRRRR?????BB",
    "RR????WWWWWW???RRR?GGGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRRRR?????BBB",
    "RRR???????????RRRR?GGGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRRR?????BBBB",
    "RRRR?????????RRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRR?????BBBBB",
    "RRRR???????RRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRRRR????BBBBBB",
    "RRRRRR???RRRRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGG??RRRRRR?????BBBBBB",
    "RRRRRRRRRRRRRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGG??RRRRR?????BBBBBBB",
    "RRRRRRRRRRRRRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGG?RRRRR?????BBBBBBBB",
    "RRRRRRRRRRRRRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGG?RRRR?????BBBBBBBBB",
    "RRRRRRRRRRRRRRRRRR?GGGGGGGGGGGGGGGGGGGGGGGGGGRRRRR????BBBBBBBBBB",
    "RRRRRRRRRRRRRRRRRR??GGGGGGGGGGGGGGGGGGGGGGG.RRRRR????BBBBBBBBBBB",
    "RRRRRRRRRRRRRRRRRR??GGGGGGGGGGGGGGGGGGGGGGG..RRRR???BBBBBBBBBBBB",
    "RRRRRRRRRRRRRRRRRR??GGGGGGGGGGGGGGGGGGGGGGG...RR???BBB..BBBBBBBB",
    "RRRRRRRRRRRRRRRRR???GGGGGGGGGGGGGGGGGGGGGG................BBBBBB",
    "RRRRRRRRRRRRRRRRR???GGGGGGGGGGGGGGGGGGGGGG.................BBBBB",
    "RRRRRRRRRRRRRRRRR???GGGGGGGGGGGGGGGGGGGGGG.................BBBBB",
    "RRRRRRRRRRRRRRRRR???GGGGGGGGGGGGGGGGGGGGGG.................BBBBB",
    "RRRRRRRRRRRRRRRR????GGGGGGGGGGGGGGGGGGGGGG................BBBBBB",
    "???????????RRR???????GGGGGGGGGGGGGGGGGGGG?................BBBBBB",
    "??????????????????????GGGGGGGGGGGGGGGGGG???...............BBBBBB",
    "GGGGGGG?????????????????????????????GG?????..............BBBBBBB",
    "GGGGGGGGGGGG???????????????????????????????...........BBBBBBBBBB",
    "GGGGGGGGGGGGGGG???????RRRRRRRRRRRR????????BB..........BBBBBBBBBB",
    "GGGGGGGGGGGGGGGG?????RRRRRRRRRRRRRRR????BBBBBBB.BBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG????RRRRRRRRRRRRRRR?????BBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG???RRRRRRRRRRRRRRR?????BBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG???RRRRRRRRRRRR?R?????BBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG??RRRRRRRRRRRR???????BBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG??RRRRRRRRRRR???????BBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG??RRRRRRRRRR???????BBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGGG??RRRRRRRRR???????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRRRRRRR???????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRRRRRR??????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRRRRR??????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRRRR??????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRRR??????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGGG??RRRR??????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGG???RR???????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB",
    "GGGGGGGGGGGGGG???R???????BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB"
};

typedef GUCEF::vector< UInt8 > TByteVector;

void
AddWord( TByteVector& bytes, UInt32 value )
{GUCEF_TRACE;

    for ( UInt32 b=0; b<4; ++b )
        bytes.push_back( (UInt8) ( value >> ( 8 * b ) ) );
}

bool
WriteBytes( const CORE::CString& directory, const char* name, const TByteVector& bytes )
{GUCEF_TRACE;

    CORE::CString path = directory;
    CORE::AppendToPath( path, name );
    CORE::CFileAccess file( path, "wb" );
    return file.Opened() && 1 == file.Write( &bytes[ 0 ], (UInt32) bytes.size(), 1 );
}

/** A square picture of 'texels', four bytes each, as a DDS file without compression */
bool
WritePicture( const CORE::CString& directory, const char* name, UInt32 size, const TByteVector& texels )
{GUCEF_TRACE;

    TByteVector bytes;
    AddWord( bytes, 0x20534444 );
    const UInt32 header[ 31 ] = { 124, 0x100F, size, size, size * 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0x41, 0, 32, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000, 0x1000, 0, 0, 0, 0 };
    for ( UInt32 h=0; h<31; ++h )
        AddWord( bytes, header[ h ] );
    bytes.insert( bytes.end(), texels.begin(), texels.end() );
    return WriteBytes( directory, name, bytes );
}

bool
WriteColour( const CORE::CString& directory, const char* name, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    TByteVector texels;
    for ( UInt32 t=0; t<PictureTexels*PictureTexels; ++t )
    {
        texels.push_back( r );
        texels.push_back( g );
        texels.push_back( b );
        texels.push_back( a );
    }
    return WritePicture( directory, name, PictureTexels, texels );
}

/** The weight of a layer at a vertex of the terrain, 0 to 1 */
Float32
GetWeight( UInt32 layer, UInt32 column, UInt32 row )
{GUCEF_TRACE;

    const Float32 x = (Float32) column / (Float32) ( Pages * PageQuads ), z = (Float32) row / (Float32) ( Pages * PageQuads );
    Float32 weight = 0.0f;
    if ( 1 == layer )
        weight = ( sinf( x * Pi * 3.0f ) * cosf( z * Pi * 2.0f ) ) * 4.0f + 0.5f;
    else
    if ( 2 == layer )
        weight = ( x + z - 1.35f ) * 8.0f + 0.5f;
    else
        weight = ( 0.12f - fabsf( z - 0.3f - 0.1f * sinf( x * Pi * 4.0f ) ) ) * 16.0f;
    return weight < 0.0f ? 0.0f : ( weight > 1.0f ? 1.0f : weight );
}

CORE::CString
GetPageName( const char* start, UInt32 layer, UInt32 pageX, UInt32 pageZ )
{GUCEF_TRACE;

    return CORE::CString( start ) + CORE::ToString( layer ) + "_" + CORE::ToString( pageX ) + "_" + CORE::ToString( pageZ ) + ".dds";
}

}

/*-------------------------------------------------------------------------*/

const Float32 CTerrainReference::Eye[ 3 ] = { 32.0f, 72.0f, 58.0f };
const Float32 CTerrainReference::Target[ 3 ] = { 32.0f, 4.0f, 34.0f };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CTerrainReference::GetHeight( UInt32 column, UInt32 row )
{GUCEF_TRACE;

    const Float32 x = (Float32) column, z = (Float32) row;
    return HeightRange * ( 0.5f + 0.3f * sinf( x * 0.13f ) * cosf( z * 0.11f ) + 0.15f * sinf( x * 0.31f + z * 0.23f ) );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainReference::WriteFiles( const CORE::CString& directory )
{GUCEF_TRACE;

    const UInt32 side = Pages * PageQuads + 1;
    TByteVector heights;
    for ( UInt32 z=0; z<side; ++z )
        for ( UInt32 x=0; x<side; ++x )
        {
            const UInt32 value = (UInt32) ( GetHeight( x, z ) / HeightRange * 65535.0f + 0.5f );
            heights.push_back( (UInt8) value );
            heights.push_back( (UInt8) ( value >> 8 ) );
        }
    bool isDone = WriteBytes( directory, "reference.r16", heights );
    for ( UInt32 l=0; l<LayerCount; ++l )
        isDone = WriteColour( directory, ( "reference_colour" + CORE::ToString( l ) + ".dds" ).C_String(), LayerColours[ l ][ 0 ], LayerColours[ l ][ 1 ], LayerColours[ l ][ 2 ], 0 ) && isDone;
    isDone = WriteColour( directory, "reference_low.dds", 128, 128, 255, 80 ) && isDone;
    isDone = WriteColour( directory, "reference_high.dds", 128, 128, 255, 220 ) && isDone;
    for ( UInt32 l=1; l<LayerCount; ++l )
        for ( UInt32 p=0; p<Pages*Pages; ++p )
        {
            TByteVector texels;
            for ( UInt32 z=0; z<=PageQuads; ++z )
                for ( UInt32 x=0; x<=PageQuads; ++x )
                {
                    texels.insert( texels.end(), 3, (UInt8) ( GetWeight( l, ( p % Pages ) * PageQuads + x, ( p / Pages ) * PageQuads + z ) * 255.0f + 0.5f ) );
                    texels.push_back( 255 );
                }
            isDone = WritePicture( directory, GetPageName( "reference_weight", l, p % Pages, p / Pages ).C_String(), PageQuads + 1, texels ) && isDone;
        }
    TByteVector holes;
    for ( UInt32 z=0; z<PageQuads; ++z )
        for ( UInt32 x=0; x<PageQuads; ++x )
        {
            const Float32 dx = (Float32) x - 13.5f, dz = (Float32) z - 11.5f;
            holes.insert( holes.end(), 3, (UInt8) ( dx * dx + dz * dz < 36.0f ? 255 : 0 ) );
            holes.push_back( 255 );
        }
    return WritePicture( directory, "reference_holes.dds", PageQuads, holes ) && isDone;
}

/*-------------------------------------------------------------------------*/

void
CTerrainReference::GetDefinition( TDefinition& definition )
{GUCEF_TRACE;

    definition = TDefinition();
    definition.name = "reference";
    definition.heightFile = "reference.r16";
    definition.pageQuads = PageQuads;
    definition.pagesX = definition.pagesZ = Pages;
    definition.columns = definition.rows = Pages * PageQuads + 1;
    definition.spacing = 1.0f;
    definition.heightScale = HeightRange / 65535.0f;
    definition.heightBias = 0.0f;
    definition.holesPerQuad = true;
    definition.maxPixelError = 0.01f;
    definition.compositeMapDistance = 100000.0f;
    definition.castShadows = false;
    const char* const blends[ LayerCount ] = { TDefinition::BlendWeight, TDefinition::BlendHeight, TDefinition::BlendWeight, TDefinition::BlendAlpha };
    for ( UInt32 l=0; l<LayerCount; ++l )
    {
        TDefinition::CLayer layer;
        layer.SetName( "layer" + CORE::ToString( l ) );
        layer.SetAlbedoSpecular( "reference_colour" + CORE::ToString( l ) + ".dds" );
        layer.SetNormalHeight( 1 == l ? "reference_high.dds" : "reference_low.dds" );
        layer.SetRepeat( 4.0f );
        layer.SetBlend( blends[ l ] );
        definition.layers.push_back( layer );
    }
    for ( UInt32 p=0; p<Pages*Pages; ++p )
    {
        TDefinition::CPage page;
        page.SetX( p % Pages );
        page.SetZ( p / Pages );
        // the pages have the layers in the order of their own
        for ( UInt32 l=0; l<LayerCount; ++l )
        {
            page.GetLayers().push_back( l );
            if ( l > 0 )
                page.GetBlend().push_back( GetPageName( "reference_weight", l, page.GetX(), page.GetZ() ) );
        }
        if ( 3 == p )
            page.SetHoles( "reference_holes.dds" );
        definition.pages.push_back( page );
    }
}

/*-------------------------------------------------------------------------*/

char
CTerrainReference::GetKind( const Int32 colour[ 3 ] )
{GUCEF_TRACE;

    const Int32 largest = 40;
    char kind = '?';
    if ( colour[ 0 ] + colour[ 1 ] + colour[ 2 ] < 20 )
        kind = '.';
    for ( UInt32 l=0; l<LayerCount; ++l )
    {
        bool isNear = true;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 difference = colour[ c ] - SeenColours[ l ][ c ];
            isNear = isNear && difference < largest && difference > -largest;
        }
        if ( isNear )
            kind = LayerKinds[ l ];
    }
    return kind;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainReference::Compare( const CORE::CString& kinds, Float32& mixed )
{GUCEF_TRACE;

    mixed = 1.0f;
    if ( kinds.Length() != PictureSize * PictureSize )
        return 1.0f;
    UInt32 left = 0, different = 0;
    for ( UInt32 p=0; p<PictureSize*PictureSize; ++p )
    {
        const char expected = Picture[ p / PictureSize ][ p % PictureSize ], found = kinds.C_String()[ p ];
        if ( '?' == expected || '?' == found )
            ++left;
        else
        if ( expected != found )
            ++different;
    }
    mixed = (Float32) left / (Float32) ( PictureSize * PictureSize );
    return (Float32) different / (Float32) ( PictureSize * PictureSize );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTerrainReference::GetRows( const CORE::CString& kinds )
{GUCEF_TRACE;

    CORE::CString rows;
    for ( UInt32 y=0; y<PictureSize; ++y )
        rows += "\n" + kinds.SubstrFromRange( y * PictureSize, ( y + 1 ) * PictureSize );
    return rows;
}

/*-------------------------------------------------------------------------*/

} // namespace GUCEF_OGRELINE_TEST_NAMESPACE

/*-------------------------------------------------------------------------*/
