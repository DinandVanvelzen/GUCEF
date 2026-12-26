/*
 *  pluginglueOGRE: The terrain as meshes: tiles of the height grid with levels of detail, skirts, holes and composite page textures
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


#include <math.h>
#include <algorithm>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreCamera.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreMeshManager.h"
#include "OgreMaterialManager.h"
#include "OgreTextureManager.h"
#include "OgreHardwareBufferManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreImage.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#include "pluginglueOGRE_CGupTerrainSurface.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINSURFACE_H ? */

#include "pluginglueOGRE_CTerrainMeshBuilder.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

namespace {

/** Takes back what a Build() that does not finish has made */
struct SBuildCleanup
{
    CTerrainMeshBuilder& builder;
    bool finished;

    explicit SBuildCleanup( CTerrainMeshBuilder& target ) : builder( target ), finished( false ) {}
    ~SBuildCleanup() { if ( !finished ) builder.Destroy(); }

    private:
    SBuildCleanup& operator=( const SBuildCleanup& src );
};

UInt32
FloorPowerOfTwo( UInt32 value )
{
    UInt32 result = 1;
    while ( result * 2 <= value && result * 2 > result )
        result *= 2;
    return result;
}

bool
ReadOgreColour( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& rgba, UInt32& width, UInt32& height, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::Image image;
        image.load( name.STL_String(), group.STL_String() );
        width = (UInt32) image.getWidth();
        height = (UInt32) image.getHeight();
        if ( 0 == width || 0 == height )
        {
            problem = "the picture " + name + " has no pixels";
            return false;
        }
        rgba.resize( (size_t) width * height * 4 );
        for ( UInt32 y=0; y<height; ++y )
            for ( UInt32 x=0; x<width; ++x )
            {
                const Ogre::ColourValue c = image.getColourAt( x, y, 0 );
                UInt8* p = &rgba[ ( (size_t) y * width + x ) * 4 ];
                p[ 0 ] = (UInt8) ( c.r <= 0.0f ? 0 : ( c.r >= 1.0f ? 255 : (int) ( c.r * 255.0f + 0.5f ) ) );
                p[ 1 ] = (UInt8) ( c.g <= 0.0f ? 0 : ( c.g >= 1.0f ? 255 : (int) ( c.g * 255.0f + 0.5f ) ) );
                p[ 2 ] = (UInt8) ( c.b <= 0.0f ? 0 : ( c.b >= 1.0f ? 255 : (int) ( c.b * 255.0f + 0.5f ) ) );
                p[ 3 ] = (UInt8) ( c.a <= 0.0f ? 0 : ( c.a >= 1.0f ? 255 : (int) ( c.a * 255.0f + 0.5f ) ) );
            }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the picture " + name + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

bool
ReadOgreGrey( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > rgba;
    UInt32 width = 0, height = 0;
    if ( !ReadOgreColour( user, name, group, rgba, width, height, problem ) )
        return false;
    if ( width != height )
    {
        problem = "the picture " + name + " is not a square";
        return false;
    }
    size = width;
    bytes.resize( (size_t) width * height );
    for ( size_t i=0; i<bytes.size(); ++i )
        bytes[ i ] = rgba[ i * 4 ];
    return true;
}

/** A picture with the pixels of one layer sampled bilinear and wrapping */
struct SLayerPicture
{
    GUCEF::vector< UInt8 > rgba;
    UInt32 width;
    UInt32 height;
    SLayerPicture( void ) : rgba(), width( 0 ), height( 0 ) {}

    void Sample( Float32 u, Float32 v, Float32 out[ 4 ] ) const
    {
        const Float32 fx = ( u - floorf( u ) ) * (Float32) width - 0.5f;
        const Float32 fy = ( v - floorf( v ) ) * (Float32) height - 0.5f;
        Int32 x0 = (Int32) floorf( fx );
        Int32 y0 = (Int32) floorf( fy );
        const Float32 tx = fx - (Float32) x0;
        const Float32 ty = fy - (Float32) y0;
        const Int32 w = (Int32) width;
        const Int32 h = (Int32) height;
        const Int32 x1 = ( ( x0 + 1 ) % w + w ) % w;
        const Int32 y1 = ( ( y0 + 1 ) % h + h ) % h;
        x0 = ( x0 % w + w ) % w;
        y0 = ( y0 % h + h ) % h;
        for ( UInt32 c=0; c<4; ++c )
        {
            const Float32 a = (Float32) rgba[ ( (size_t) y0 * width + x0 ) * 4 + c ] * ( 1.0f - tx ) + (Float32) rgba[ ( (size_t) y0 * width + x1 ) * 4 + c ] * tx;
            const Float32 b = (Float32) rgba[ ( (size_t) y1 * width + x0 ) * 4 + c ] * ( 1.0f - tx ) + (Float32) rgba[ ( (size_t) y1 * width + x1 ) * 4 + c ] * tx;
            out[ c ] = ( a * ( 1.0f - ty ) + b * ty ) / 255.0f;
        }
    }
};

/** The value of a (side x side) picture of vertex values at a place measured in vertices, bilinear */
Float32
SampleVertexGrid( const GUCEF::vector< UInt8 >& grid, UInt32 side, Float32 u, Float32 v )
{
    const Float32 limit = (Float32) ( side - 1 );
    u = u < 0.0f ? 0.0f : ( u > limit ? limit : u );
    v = v < 0.0f ? 0.0f : ( v > limit ? limit : v );
    UInt32 i0 = (UInt32) u;
    UInt32 j0 = (UInt32) v;
    if ( i0 >= side - 1 ) i0 = side - 2;
    if ( j0 >= side - 1 ) j0 = side - 2;
    const Float32 tx = u - (Float32) i0;
    const Float32 tz = v - (Float32) j0;
    const Float32 a = (Float32) grid[ (size_t) j0 * side + i0 ] * ( 1.0f - tx ) + (Float32) grid[ (size_t) j0 * side + i0 + 1 ] * tx;
    const Float32 b = (Float32) grid[ (size_t) ( j0 + 1 ) * side + i0 ] * ( 1.0f - tx ) + (Float32) grid[ (size_t) ( j0 + 1 ) * side + i0 + 1 ] * tx;
    return ( a * ( 1.0f - tz ) + b * tz ) / 255.0f;
}

}

/*-------------------------------------------------------------------------*/

struct CTerrainMeshBuilder::STile
{
    Ogre::Entity* entity;
    Ogre::SceneNode* node;
    Float32 centre[ 3 ];                        /**< in the local space of the terrain */
    Float32 radius;
    UInt32 lod;
    GUCEF::vector< UInt32 > gridTriangles;      /**< per level */
    GUCEF::vector< UInt32 > skirtTriangles;

    STile( void ) : entity( GUCEF_NULL ), node( GUCEF_NULL ), radius( 0.0f ), lod( 0 ), gridTriangles(), skirtTriangles()
    {
        centre[ 0 ] = centre[ 1 ] = centre[ 2 ] = 0.0f;
    }
};

/*-------------------------------------------------------------------------*/

CTerrainMeshBuilder::SOptions::SOptions( void )
    : tileQuads( 16 )
    , lodCount( 4 )
    , lod0ScreenSize( 0.5f )
    , lod0Distribution( 1.25f )
    , lodDistribution( 3.0f )
    , skirtDepth( 2.0f )
    , compositeTexelsPerQuad( 2 )
    , lighting( true )
    , colourReader( GUCEF_NULL )
    , greyReader( GUCEF_NULL )
    , readerUser( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainMeshBuilder::CTerrainMeshBuilder( void )
    : m_options()
    , m_scene( GUCEF_NULL )
    , m_root( GUCEF_NULL )
    , m_group()
    , m_name()
    , m_tiles()
    , m_meshes()
    , m_textures()
    , m_materials()
    , m_composites()
    , m_compositeSizes()
    , m_lodCount( 0 )
{GUCEF_TRACE;

    m_lodValues[ 0 ] = m_options.lod0ScreenSize;
    m_lodValues[ 1 ] = m_options.lod0Distribution;
    m_lodValues[ 2 ] = m_options.lodDistribution;
}

/*-------------------------------------------------------------------------*/

CTerrainMeshBuilder::~CTerrainMeshBuilder()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::SetOptions( const SOptions& options )
{GUCEF_TRACE;

    m_options = options;
    m_options.tileQuads = FloorPowerOfTwo( m_options.tileQuads < 2 ? 2 : m_options.tileQuads );
    if ( m_options.compositeTexelsPerQuad < 1 )
        m_options.compositeTexelsPerQuad = 1;
}

/*-------------------------------------------------------------------------*/

const CTerrainMeshBuilder::SOptions&
CTerrainMeshBuilder::GetOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::BuildTileIndices( UInt32 tileQuads, UInt32 lodStep, const UInt8* holes, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    indices.clear();
    if ( tileQuads < 1 )
        return;
    UInt32 step = lodStep < 1 ? 1 : FloorPowerOfTwo( lodStep > tileQuads ? tileQuads : lodStep );
    while ( 0 != tileQuads % step )
        step /= 2;
    const UInt32 side = tileQuads + 1;
    for ( UInt32 j=0; j<tileQuads; j+=step )
    {
        for ( UInt32 i=0; i<tileQuads; i+=step )
        {
            const UInt32 a = j * side + i;
            const UInt32 b = a + step;
            const UInt32 c = ( j + step ) * side + i;
            const UInt32 d = c + step;
            if ( GUCEF_NULL != holes && 0 != holes[ a ] && 0 != holes[ b ] && 0 != holes[ c ] && 0 != holes[ d ] )
                continue;
            indices.push_back( a ); indices.push_back( c ); indices.push_back( b );
            indices.push_back( b ); indices.push_back( c ); indices.push_back( d );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::BuildTileIndicesPerQuad( UInt32 tileQuads, UInt32 lodStep, const UInt8* quadHoles, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    indices.clear();
    if ( tileQuads < 1 )
        return;
    UInt32 step = lodStep < 1 ? 1 : FloorPowerOfTwo( lodStep > tileQuads ? tileQuads : lodStep );
    while ( 0 != tileQuads % step )
        step /= 2;
    const UInt32 side = tileQuads + 1;
    for ( UInt32 j=0; j<tileQuads; j+=step )
    {
        for ( UInt32 i=0; i<tileQuads; i+=step )
        {
            if ( GUCEF_NULL != quadHoles )
            {
                bool all = true;
                for ( UInt32 q=0; q<step && all; ++q )
                    for ( UInt32 p=0; p<step && all; ++p )
                        all = 0 != quadHoles[ ( j + q ) * tileQuads + i + p ];
                if ( all )
                    continue;
            }
            const UInt32 a = j * side + i;
            const UInt32 b = a + step;
            const UInt32 c = ( j + step ) * side + i;
            const UInt32 d = c + step;
            indices.push_back( a ); indices.push_back( c ); indices.push_back( b );
            indices.push_back( b ); indices.push_back( c ); indices.push_back( d );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::BuildSkirtIndices( UInt32 tileQuads, UInt32 lodStep, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    indices.clear();
    if ( tileQuads < 1 )
        return;
    UInt32 step = lodStep < 1 ? 1 : FloorPowerOfTwo( lodStep > tileQuads ? tileQuads : lodStep );
    while ( 0 != tileQuads % step )
        step /= 2;
    const UInt32 side = tileQuads + 1;
    const UInt32 skirtBase = side * side;
    for ( UInt32 border=0; border<4; ++border )
    {
        for ( UInt32 k=0; k<tileQuads; k+=step )
        {
            UInt32 g0, g1;
            switch ( border )
            {
                case 0: g0 = k;                          g1 = k + step;                          break;   // j = 0
                case 1: g0 = tileQuads * side + k;       g1 = tileQuads * side + k + step;       break;   // j = tileQuads
                case 2: g0 = k * side;                   g1 = ( k + step ) * side;               break;   // i = 0
                default: g0 = k * side + tileQuads;      g1 = ( k + step ) * side + tileQuads;   break;   // i = tileQuads
            }
            const UInt32 s0 = skirtBase + border * side + k;
            const UInt32 s1 = skirtBase + border * side + k + step;
            if ( 0 == border || 3 == border )
            {
                indices.push_back( g0 ); indices.push_back( g1 ); indices.push_back( s0 );
                indices.push_back( g1 ); indices.push_back( s1 ); indices.push_back( s0 );
            }
            else
            {
                indices.push_back( g1 ); indices.push_back( g0 ); indices.push_back( s0 );
                indices.push_back( g1 ); indices.push_back( s0 ); indices.push_back( s1 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::BuildTileVertices( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples, UInt32 pageX, UInt32 pageZ,
                                        UInt32 tileX, UInt32 tileZ, UInt32 tileQuads, Float32 skirtDepth, GUCEF::vector< Float32 >& vertices )
{GUCEF_TRACE;

    const UInt32 side = tileQuads + 1;
    vertices.clear();
    vertices.reserve( ( (size_t) side * side + 4 * side ) * 8 );
    const Int32 originColumn = (Int32) ( pageX * definition.pageQuads + tileX * tileQuads );
    const Int32 originRow = (Int32) ( pageZ * definition.pageQuads + tileZ * tileQuads );
    const Int32 columns = (Int32) definition.columns;
    const Int32 rows = (Int32) definition.rows;
    struct SHeight
    {
        const CTerrainDefinition& d; const GUCEF::vector< UInt16 >& s;
        Float32 operator()( Int32 c, Int32 r ) const
        {
            c = c < 0 ? 0 : ( c >= (Int32) d.columns ? (Int32) d.columns - 1 : c );
            r = r < 0 ? 0 : ( r >= (Int32) d.rows ? (Int32) d.rows - 1 : r );
            const size_t index = (size_t) r * d.columns + (size_t) c;
            return d.heightBias + d.heightScale * ( index < s.size() ? (Float32) s[ index ] : 0.0f );
        }
    } height = { definition, samples };
    (void) columns; (void) rows;
    const Float32 pageLength = (Float32) definition.pageQuads;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        const UInt32 count = 0 == pass ? side * side : 4 * side;
        for ( UInt32 n=0; n<count; ++n )
        {
            UInt32 i, j;
            Float32 drop = 0.0f;
            if ( 0 == pass )
            {
                i = n % side;
                j = n / side;
            }
            else
            {
                const UInt32 border = n / side;
                const UInt32 k = n % side;
                drop = skirtDepth;
                switch ( border )
                {
                    case 0: i = k; j = 0; break;
                    case 1: i = k; j = tileQuads; break;
                    case 2: i = 0; j = k; break;
                    default: i = tileQuads; j = k; break;
                }
            }
            const Int32 c = originColumn + (Int32) i;
            const Int32 r = originRow + (Int32) j;
            const Float32 dx = ( height( c + 1, r ) - height( c - 1, r ) ) / ( ( c > 0 && c + 1 < (Int32) definition.columns ? 2.0f : 1.0f ) * definition.spacing );
            const Float32 dz = ( height( c, r + 1 ) - height( c, r - 1 ) ) / ( ( r > 0 && r + 1 < (Int32) definition.rows ? 2.0f : 1.0f ) * definition.spacing );
            const Float32 length = sqrtf( dx * dx + 1.0f + dz * dz );
            vertices.push_back( (Float32) c * definition.spacing );
            vertices.push_back( height( c, r ) - drop );
            vertices.push_back( (Float32) r * definition.spacing );
            vertices.push_back( -dx / length );
            vertices.push_back( 1.0f / length );
            vertices.push_back( -dz / length );
            vertices.push_back( ( (Float32) ( c - (Int32) ( pageX * definition.pageQuads ) ) ) / pageLength );
            vertices.push_back( ( (Float32) ( r - (Int32) ( pageZ * definition.pageQuads ) ) ) / pageLength );
        }
    }
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainMeshBuilder::TileLodError( const Float32* heights, UInt32 tileQuads, UInt32 lodStep )
{GUCEF_TRACE;

    if ( GUCEF_NULL == heights || tileQuads < 1 || lodStep <= 1 )
        return 0.0f;
    UInt32 step = FloorPowerOfTwo( lodStep > tileQuads ? tileQuads : lodStep );
    while ( 0 != tileQuads % step )
        step /= 2;
    const UInt32 side = tileQuads + 1;
    Float32 worst = 0.0f;
    for ( UInt32 j=0; j<tileQuads; j+=step )
        for ( UInt32 i=0; i<tileQuads; i+=step )
        {
            const Float32 h00 = heights[ j * side + i ];
            const Float32 h10 = heights[ j * side + i + step ];
            const Float32 h01 = heights[ ( j + step ) * side + i ];
            const Float32 h11 = heights[ ( j + step ) * side + i + step ];
            for ( UInt32 q=0; q<=step; ++q )
                for ( UInt32 p=0; p<=step; ++p )
                {
                    const Float32 tx = (Float32) p / (Float32) step;
                    const Float32 tz = (Float32) q / (Float32) step;
                    const Float32 patch = ( h00 * ( 1.0f - tx ) + h10 * tx ) * ( 1.0f - tz ) + ( h01 * ( 1.0f - tx ) + h11 * tx ) * tz;
                    const Float32 error = fabsf( heights[ ( j + q ) * side + i + p ] - patch );
                    if ( error > worst )
                        worst = error;
                }
        }
    return worst;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainMeshBuilder::GetScreenSize( Float32 radius, Float32 distance, Float32 projectionScale )
{GUCEF_TRACE;

    if ( !( distance > 0.0f ) )
        return 1.0e30f;
    return radius * projectionScale / distance;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainMeshBuilder::SelectTileLod( Float32 screenSize, UInt32 lodCount, Float32 lod0ScreenSize, Float32 lod0Distribution, Float32 lodDistribution )
{GUCEF_TRACE;

    if ( lodCount < 2 || !( lod0ScreenSize > 0.0f ) || !( lod0Distribution > 0.0f ) || !( lodDistribution > 0.0f ) )
        return 0;
    UInt32 lod = 0;
    Float32 divisor = lod0Distribution;
    for ( UInt32 k=1; k<lodCount; ++k )
    {
        if ( screenSize < lod0ScreenSize / divisor )
            lod = k;
        else
            break;
        divisor *= lodDistribution;
    }
    return lod;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainMeshBuilder::ComposePage( const CTerrainDefinition& definition, UInt32 pageIndex, const CORE::CString& resourceGroup,
                                  GUCEF::vector< UInt8 >& rgba, UInt32& size, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( pageIndex >= definition.pages.size() )
    {
        problem = "the page " + CORE::UInt32ToString( pageIndex ) + " does not exist";
        return false;
    }
    const CTerrainDefinition::CPage& page = definition.pages[ pageIndex ];
    const UInt32 layerCount = (UInt32) page.GetLayers().size();
    const UInt32 quads = definition.pageQuads;
    const UInt32 side = quads + 1;
    size = quads * m_options.compositeTexelsPerQuad;
    const TColourReader colours = GUCEF_NULL != m_options.colourReader ? m_options.colourReader : &ReadOgreColour;
    const TGreyReader greys = GUCEF_NULL != m_options.greyReader ? m_options.greyReader : &ReadOgreGrey;

    GUCEF::vector< SLayerPicture > albedos( layerCount );
    GUCEF::vector< SLayerPicture > heights( layerCount );
    GUCEF::vector< bool > hasHeight( layerCount, false );
    for ( UInt32 l=0; l<layerCount; ++l )
    {
        const CTerrainDefinition::CLayer& layer = definition.layers[ page.GetLayers()[ l ] ];
        if ( !colours( m_options.readerUser, layer.GetAlbedoSpecular(), resourceGroup, albedos[ l ].rgba, albedos[ l ].width, albedos[ l ].height, problem ) )
            return false;
        if ( !layer.GetNormalHeight().IsNULLOrEmpty() )
        {
            CORE::CString ignored;
            hasHeight[ l ] = colours( m_options.readerUser, layer.GetNormalHeight(), resourceGroup, heights[ l ].rgba, heights[ l ].width, heights[ l ].height, ignored );
        }
    }
    GUCEF::vector< GUCEF::vector< UInt8 > > blends( layerCount );
    for ( UInt32 l=1; l<layerCount && l <= page.GetBlend().size(); ++l )
    {
        UInt32 blendSize = 0;
        if ( !greys( m_options.readerUser, page.GetBlend()[ l - 1 ], resourceGroup, blends[ l ], blendSize, problem ) )
            return false;
        if ( blendSize != side )
        {
            problem = "the blend image " + page.GetBlend()[ l - 1 ] + " is not " + CORE::UInt32ToString( side ) + " pixels square";
            return false;
        }
    }

    GUCEF::vector< UInt32 > modes( layerCount );
    GUCEF::vector< Float32 > transitions( layerCount );
    GUCEF::vector< Float32 > uvParams( layerCount * 4 ), rotations( layerCount * 4 );
    for ( UInt32 l=0; l<layerCount; ++l )
    {
        const CTerrainDefinition::CLayer& layer = definition.layers[ page.GetLayers()[ l ] ];
        modes[ l ] = CGupTerrainSurface::GetBlendMode( layer.GetBlend() );
        transitions[ l ] = layer.GetHeightTransition();
        CGupTerrainSurface::GetLayerParameters( layer, &uvParams[ l * 4 ], &rotations[ l * 4 ] );
    }

    rgba.assign( (size_t) size * size * 4, 255 );
    GUCEF::vector< Float32 > blend( layerCount, 0.0f ), layerHeights( layerCount, 0.0f ), weights( layerCount, 0.0f );
    GUCEF::vector< Float32 > colourOf( layerCount * 4 );
    const Float32 originX = (Float32) ( page.GetX() * quads ) * definition.spacing;
    const Float32 originZ = (Float32) ( page.GetZ() * quads ) * definition.spacing;
    const Float32 pageLength = (Float32) quads * definition.spacing;
    for ( UInt32 j=0; j<size; ++j )
    {
        for ( UInt32 i=0; i<size; ++i )
        {
            const Float32 fu = ( (Float32) i + 0.5f ) / (Float32) size;
            const Float32 fv = ( (Float32) j + 0.5f ) / (Float32) size;
            const Float32 x = originX + fu * pageLength;
            const Float32 z = originZ + fv * pageLength;
            for ( UInt32 l=0; l<layerCount; ++l )
            {
                blend[ l ] = l > 0 && !blends[ l ].empty() ? SampleVertexGrid( blends[ l ], side, fu * (Float32) quads, fv * (Float32) quads ) : 0.0f;
                const Float32* uv = &uvParams[ l * 4 ];
                const Float32* rot = &rotations[ l * 4 ];
                const Float32 px = x + uv[ 2 ];
                const Float32 pz = z + uv[ 3 ];
                const Float32 u = ( rot[ 0 ] * px - rot[ 1 ] * pz ) * uv[ 0 ];
                const Float32 v = ( rot[ 1 ] * px + rot[ 0 ] * pz ) * uv[ 1 ];
                albedos[ l ].Sample( u, v, &colourOf[ l * 4 ] );
                Float32 h[ 4 ] = { 0, 0, 0, 0 };
                if ( hasHeight[ l ] )
                    heights[ l ].Sample( u, v, h );
                layerHeights[ l ] = h[ 3 ];
            }
            CGupTerrainSurface::GetLayerWeights( layerCount, &blend[ 0 ], &modes[ 0 ], &layerHeights[ 0 ], &transitions[ 0 ], &weights[ 0 ] );
            Float32 colour[ 3 ] = { 0, 0, 0 };
            for ( UInt32 l=0; l<layerCount; ++l )
                for ( UInt32 c=0; c<3; ++c )
                    colour[ c ] += weights[ l ] * colourOf[ l * 4 + c ];
            UInt8* p = &rgba[ ( (size_t) j * size + i ) * 4 ];
            for ( UInt32 c=0; c<3; ++c )
                p[ c ] = (UInt8) ( colour[ c ] <= 0.0f ? 0 : ( colour[ c ] >= 1.0f ? 255 : (int) ( colour[ c ] * 255.0f + 0.5f ) ) );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainMeshBuilder::Build( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples, const CORE::CString& resourceGroup,
                            Ogre::SceneManager& scene, Ogre::SceneNode& parent, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene )
    {
        problem = "the terrain meshes are built already";
        return false;
    }
    if ( !definition.Validate( problem ) )
        return false;
    const size_t needed = (size_t) ( definition.pagesX * definition.pageQuads + 1 ) * ( definition.pagesZ * definition.pageQuads + 1 );
    if ( (size_t) definition.columns * definition.rows < needed || samples.size() < (size_t) definition.columns * definition.rows )
    {
        problem = "the heights of the terrain " + definition.name + " do not cover its pages";
        return false;
    }
    UInt32 tileQuads = m_options.tileQuads;
    if ( tileQuads > definition.pageQuads )
        tileQuads = definition.pageQuads;
    while ( 0 != definition.pageQuads % tileQuads )
        tileQuads /= 2;
    UInt32 lodCount = m_options.lodCount < 1 ? 1 : m_options.lodCount;
    UInt32 maxLods = 1;
    for ( UInt32 q=tileQuads; q>1; q/=2 )
        ++maxLods;
    if ( lodCount > maxLods )
        lodCount = maxLods;

    m_scene = &scene;
    m_group = resourceGroup;
    m_name = definition.name;
    m_lodCount = lodCount;
    m_lodValues[ 0 ] = definition.lod0ScreenSize > 0.0f ? definition.lod0ScreenSize : m_options.lod0ScreenSize;
    m_lodValues[ 1 ] = definition.lod0Distribution > 0.0f ? definition.lod0Distribution : m_options.lod0Distribution;
    m_lodValues[ 2 ] = definition.lodDistribution > 0.0f ? definition.lodDistribution : m_options.lodDistribution;
    m_root = parent.createChildSceneNode();
    const UInt32 tilesPerSide = definition.pageQuads / tileQuads;
    const UInt32 side = tileQuads + 1;

    SBuildCleanup cleanup( *this );
    try
    {
        for ( size_t pi=0; pi<definition.pages.size(); ++pi )
        {
            const CTerrainDefinition::CPage& page = definition.pages[ pi ];
            GUCEF::vector< UInt8 > composite;
            UInt32 compositeSize = 0;
            if ( !page.GetComposite().IsNULLOrEmpty() )
            {
                // the composite picture of the cooked page
                const TColourReader colours = GUCEF_NULL != m_options.colourReader ? m_options.colourReader : &ReadOgreColour;
                UInt32 width = 0, height = 0;
                if ( !colours( m_options.readerUser, page.GetComposite(), resourceGroup, composite, width, height, problem ) )
                    return false;
                const UInt32 expected = definition.pageQuads * definition.compositeTexelsPerQuad;
                if ( width != height || width != expected || composite.size() < (size_t) width * height * 4 )
                {
                    problem = "the composite picture " + page.GetComposite() + " of the page " + CORE::UInt32ToString( page.GetX() ) + "," + CORE::UInt32ToString( page.GetZ() ) + " is " +
                              CORE::UInt32ToString( width ) + " by " + CORE::UInt32ToString( height ) + " texels, not " + CORE::UInt32ToString( expected ) + " square";
                    return false;
                }
                compositeSize = width;
            }
            else
            if ( !ComposePage( definition, (UInt32) pi, resourceGroup, composite, compositeSize, problem ) )
                return false;
            m_composites.push_back( composite );
            m_compositeSizes.push_back( compositeSize );
            const CORE::CString pageName = definition.name + "/mesh/p" + CORE::UInt32ToString( page.GetX() ) + "_" + CORE::UInt32ToString( page.GetZ() );

            Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( ( pageName + "/composite" ).STL_String(), resourceGroup.STL_String(),
                                                                                           Ogre::TEX_TYPE_2D, compositeSize, compositeSize, 0, Ogre::PF_BYTE_RGBA );
            texture->getBuffer()->blitFromMemory( Ogre::PixelBox( compositeSize, compositeSize, 1, Ogre::PF_BYTE_RGBA, &composite[ 0 ] ) );
            m_textures.push_back( pageName + "/composite" );
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( ( pageName + "/material" ).STL_String(), resourceGroup.STL_String() );
            Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( m_options.lighting );
            pass->setVertexColourTracking( Ogre::TVC_NONE );
            Ogre::TextureUnitState* unit = pass->createTextureUnitState( ( pageName + "/composite" ).STL_String() );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
            m_materials.push_back( pageName + "/material" );

            // the holes of the page
            GUCEF::vector< UInt8 > holes;
            if ( !page.GetHoles().IsNULLOrEmpty() )
            {
                UInt32 holeSize = 0;
                const TGreyReader greys = GUCEF_NULL != m_options.greyReader ? m_options.greyReader : &ReadOgreGrey;
                if ( !greys( m_options.readerUser, page.GetHoles(), resourceGroup, holes, holeSize, problem ) )
                    return false;
                if ( holeSize != ( definition.holesPerQuad ? definition.pageQuads : definition.pageQuads + 1 ) )
                {
                    problem = "the hole picture " + page.GetHoles() + " has the wrong size";
                    return false;
                }
                const UInt8 holeMinimum = definition.GetHoleMinimum();
                for ( size_t h=0; h<holes.size(); ++h )
                    holes[ h ] = holes[ h ] >= holeMinimum ? 1 : 0;
            }

            for ( UInt32 tz=0; tz<tilesPerSide; ++tz )
            {
                for ( UInt32 tx=0; tx<tilesPerSide; ++tx )
                {
                    STile* tile = GUCEF_NEW STile();
                    m_tiles.push_back( tile );
                    GUCEF::vector< Float32 > vertices;
                    BuildTileVertices( definition, samples, page.GetX(), page.GetZ(), tx, tz, tileQuads, m_options.skirtDepth, vertices );
                    const UInt32 vertexCount = (UInt32) ( vertices.size() / 8 );
                    Float32 low[ 3 ] = { 1e30f, 1e30f, 1e30f }, high[ 3 ] = { -1e30f, -1e30f, -1e30f };
                    for ( UInt32 v=0; v<vertexCount; ++v )
                        for ( UInt32 a=0; a<3; ++a )
                        {
                            if ( vertices[ v * 8 + a ] < low[ a ] ) low[ a ] = vertices[ v * 8 + a ];
                            if ( vertices[ v * 8 + a ] > high[ a ] ) high[ a ] = vertices[ v * 8 + a ];
                        }
                    for ( UInt32 a=0; a<3; ++a )
                        tile->centre[ a ] = 0.5f * ( low[ a ] + high[ a ] );
                    const Float32 ex = high[ 0 ] - low[ 0 ], ey = high[ 1 ] - low[ 1 ], ez = high[ 2 ] - low[ 2 ];
                    tile->radius = 0.5f * sqrtf( ex * ex + ey * ey + ez * ez );

                    // the hole mask of the tile
                    GUCEF::vector< UInt8 > tileHoles;
                    const bool perQuad = definition.holesPerQuad;
                    if ( !holes.empty() )
                    {
                        const UInt32 holeSide = perQuad ? definition.pageQuads : definition.pageQuads + 1;
                        const UInt32 count = perQuad ? tileQuads : side;
                        tileHoles.resize( (size_t) count * count );
                        for ( UInt32 j=0; j<count; ++j )
                            for ( UInt32 i=0; i<count; ++i )
                                tileHoles[ (size_t) j * count + i ] = holes[ (size_t) ( tz * tileQuads + j ) * holeSide + tx * tileQuads + i ];
                    }

                    const CORE::CString tileName = pageName + "/t" + CORE::UInt32ToString( tx ) + "_" + CORE::UInt32ToString( tz );
                    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( tileName.STL_String(), resourceGroup.STL_String() );
                    m_meshes.push_back( tileName );
                    mesh->sharedVertexData = OGRE_NEW Ogre::VertexData();
                    Ogre::VertexData* data = mesh->sharedVertexData;
                    data->vertexCount = vertexCount;
                    size_t offset = 0;
                    data->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION ); offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
                    data->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL ); offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
                    data->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 ); offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT2 );
                    Ogre::HardwareVertexBufferSharedPtr buffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( offset, vertexCount, Ogre::HBU_GPU_ONLY );
                    buffer->writeData( 0, buffer->getSizeInBytes(), &vertices[ 0 ], true );
                    data->vertexBufferBinding->setBinding( 0, buffer );

                    for ( UInt32 lod=0; lod<lodCount; ++lod )
                    {
                        GUCEF::vector< UInt32 > grid, skirt;
                        const UInt32 step = 1u << lod;
                        if ( perQuad )
                            BuildTileIndicesPerQuad( tileQuads, step, tileHoles.empty() ? GUCEF_NULL : &tileHoles[ 0 ], grid );
                        else
                            BuildTileIndices( tileQuads, step, tileHoles.empty() ? GUCEF_NULL : &tileHoles[ 0 ], grid );
                        BuildSkirtIndices( tileQuads, step, skirt );
                        tile->gridTriangles.push_back( (UInt32) ( grid.size() / 3 ) );
                        tile->skirtTriangles.push_back( (UInt32) ( skirt.size() / 3 ) );
                        grid.insert( grid.end(), skirt.begin(), skirt.end() );
                        if ( grid.empty() )
                        {
                            grid.push_back( 0 ); grid.push_back( 0 ); grid.push_back( 0 );
                        }
                        Ogre::SubMesh* sub = mesh->createSubMesh();
                        sub->useSharedVertices = true;
                        sub->operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
                        sub->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_32BIT, grid.size(), Ogre::HBU_GPU_ONLY );
                        sub->indexData->indexBuffer->writeData( 0, sub->indexData->indexBuffer->getSizeInBytes(), &grid[ 0 ], true );
                        sub->indexData->indexCount = grid.size();
                        sub->indexData->indexStart = 0;
                        sub->setMaterialName( ( pageName + "/material" ).STL_String(), resourceGroup.STL_String() );
                    }
                    mesh->_setBounds( Ogre::AxisAlignedBox( low[ 0 ], low[ 1 ], low[ 2 ], high[ 0 ], high[ 1 ], high[ 2 ] ), false );
                    mesh->_setBoundingSphereRadius( tile->radius );

                    tile->entity = scene.createEntity( tileName.STL_String(), mesh );
                    tile->node = m_root->createChildSceneNode();
                    tile->node->attachObject( tile->entity );
                    for ( UInt32 lod=0; lod<lodCount; ++lod )
                        tile->entity->getSubEntity( lod )->setVisible( 0 == lod );
                }
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the terrain " + definition.name + " cannot be built as meshes: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
    cleanup.finished = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        for ( size_t t=0; t<m_tiles.size(); ++t )
        {
            if ( GUCEF_NULL != m_tiles[ t ]->entity )
            {
                if ( GUCEF_NULL != m_tiles[ t ]->node )
                    m_tiles[ t ]->node->detachObject( m_tiles[ t ]->entity );
                m_scene->destroyEntity( m_tiles[ t ]->entity );
            }
            if ( GUCEF_NULL != m_tiles[ t ]->node )
                m_scene->destroySceneNode( m_tiles[ t ]->node );
        }
        if ( GUCEF_NULL != m_root )
            m_scene->destroySceneNode( m_root );
        for ( size_t m=0; m<m_meshes.size(); ++m )
            Ogre::MeshManager::getSingleton().remove( m_meshes[ m ].STL_String(), m_group.STL_String() );
        for ( size_t m=0; m<m_materials.size(); ++m )
            Ogre::MaterialManager::getSingleton().remove( m_materials[ m ].STL_String(), m_group.STL_String() );
        for ( size_t t=0; t<m_textures.size(); ++t )
            Ogre::TextureManager::getSingleton().remove( m_textures[ t ].STL_String(), m_group.STL_String() );
    }
    for ( size_t t=0; t<m_tiles.size(); ++t )
        GUCEF_DELETE m_tiles[ t ];
    m_tiles.clear();
    m_meshes.clear();
    m_materials.clear();
    m_textures.clear();
    m_composites.clear();
    m_compositeSizes.clear();
    m_scene = GUCEF_NULL;
    m_root = GUCEF_NULL;
    m_lodCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CTerrainMeshBuilder::Update( const Ogre::Camera& camera )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_scene )
        return;
    const Ogre::Vector3 position = camera.getDerivedPosition();
    const Float32 projection = (Float32) camera.getProjectionMatrix()[ 1 ][ 1 ];
    const Ogre::Vector3 rootPosition = m_root->_getDerivedPosition();
    for ( size_t t=0; t<m_tiles.size(); ++t )
    {
        STile& tile = *m_tiles[ t ];
        const Float32 dx = rootPosition.x + tile.centre[ 0 ] - position.x;
        const Float32 dy = rootPosition.y + tile.centre[ 1 ] - position.y;
        const Float32 dz = rootPosition.z + tile.centre[ 2 ] - position.z;
        const Float32 distance = sqrtf( dx * dx + dy * dy + dz * dz );
        const UInt32 lod = SelectTileLod( GetScreenSize( tile.radius, distance, projection ), m_lodCount, m_lodValues[ 0 ], m_lodValues[ 1 ], m_lodValues[ 2 ] );
        if ( lod != tile.lod )
        {
            tile.entity->getSubEntity( tile.lod )->setVisible( false );
            tile.entity->getSubEntity( lod )->setVisible( true );
            tile.lod = lod;
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainMeshBuilder::GetPageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_composites.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainMeshBuilder::GetTileCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_tiles.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainMeshBuilder::GetTileLod( UInt32 tile ) const
{GUCEF_TRACE;

    return tile < m_tiles.size() ? m_tiles[ tile ]->lod : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainMeshBuilder::GetTileLodCount( void ) const
{GUCEF_TRACE;

    return m_lodCount;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
CTerrainMeshBuilder::GetTileEntity( UInt32 tile ) const
{GUCEF_TRACE;

    return tile < m_tiles.size() ? m_tiles[ tile ]->entity : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainMeshBuilder::GetTileTriangleCounts( UInt32 tile, UInt32 lod, UInt32& gridTriangles, UInt32& skirtTriangles ) const
{GUCEF_TRACE;

    if ( tile >= m_tiles.size() || lod >= m_tiles[ tile ]->gridTriangles.size() )
        return false;
    gridTriangles = m_tiles[ tile ]->gridTriangles[ lod ];
    skirtTriangles = m_tiles[ tile ]->skirtTriangles[ lod ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainMeshBuilder::GetPageComposite( UInt32 page, GUCEF::vector< UInt8 >& rgba, UInt32& size ) const
{GUCEF_TRACE;

    if ( page >= m_composites.size() )
        return false;
    rgba = m_composites[ page ];
    size = m_compositeSizes[ page ];
    return true;
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
