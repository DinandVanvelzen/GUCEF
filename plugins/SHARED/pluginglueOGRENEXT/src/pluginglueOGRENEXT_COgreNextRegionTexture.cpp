/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <string.h>
#include "OgreBitwise.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRegionTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTREGIONTEXTURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

namespace {

/** A line of the list of formats: a table set up with aggregate initialisation, in the order of COgreNextRegionTexture::EFormat */
struct SFormat
{
    Ogre::PixelFormatGpu format;
    UInt32 bytesPerPixel;
};

const SFormat Formats[ COgreNextRegionTexture::FORMAT_COUNT ] =
{
    { Ogre::PFG_R8_UNORM,           1 },
    { Ogre::PFG_RG8_UNORM,          2 },
    { Ogre::PFG_RGBA8_UNORM,        4 },
    { Ogre::PFG_RGBA8_UNORM_SRGB,   4 },
    { Ogre::PFG_RG16_FLOAT,         4 },
    { Ogre::PFG_RGBA16_FLOAT,       8 }
};

// the most rectangles that one staging texture takes
const UInt32 MaxRegions = 256;

/** A run of squares that is in the staging texture */
class CRegion
{
    public:

    Ogre::TextureBox source;
    Ogre::TextureBox target;
};

}

/*-------------------------------------------------------------------------*/

COgreNextRegionTexture::COgreNextRegionTexture( void )
    : CIOgreNextUpload()
    , m_name()
    , m_texture( GUCEF_NULL )
    , m_format( FORMAT_RGBA8 )
    , m_width( 0 )
    , m_height( 0 )
    , m_sliceCount( 0 )
    , m_columns( 0 )
    , m_rows( 0 )
    , m_pixels()
    , m_changed()
    , m_pendingSize( 0 )
    , m_cursor( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextRegionTexture::~COgreNextRegionTexture()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetBytesPerPixel( EFormat format )
{GUCEF_TRACE;

    return Formats[ format ].bytesPerPixel;
}

/*-------------------------------------------------------------------------*/

UInt16
COgreNextRegionTexture::ToHalf( Float32 value )
{GUCEF_TRACE;

    return Ogre::Bitwise::floatToHalf( value );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRegionTexture::Create( const CORE::CString& name, UInt32 width, UInt32 height, UInt32 sliceCount, EFormat format, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( 0 == width || 0 == height || 0 == sliceCount || format >= FORMAT_COUNT )
    {
        problem = "the texture " + name + " has no size";
        return false;
    }
    Ogre::TextureGpuManager* manager = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    try
    {
        Ogre::TextureGpu* texture = manager->createTexture( name.C_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2DArray );
        m_texture = texture;
        texture->setResolution( width, height, sliceCount );
        texture->setPixelFormat( Formats[ format ].format );
        texture->setNumMipmaps( 1 );
        texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        Destroy();
        return false;
    }
    m_name = name;
    m_format = format;
    m_width = width;
    m_height = height;
    m_sliceCount = sliceCount;
    m_columns = ( width + TileSize - 1 ) / TileSize;
    m_rows = ( height + TileSize - 1 ) / TileSize;
    m_pixels.assign( (size_t) GetBytesPerRow() * height * sliceCount, 0 );
    m_changed.assign( (size_t) m_columns * m_rows * sliceCount, 1 );
    m_pendingSize = m_pixels.size();
    m_cursor = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRegionTexture::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_texture )
        m_texture->getTextureManager()->destroyTexture( m_texture );
    m_texture = GUCEF_NULL;
    m_width = m_height = m_sliceCount = m_columns = m_rows = 0;
    m_pixels.clear();
    m_changed.clear();
    m_pendingSize = 0;
    m_cursor = 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRegionTexture::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_texture;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetSliceCount( void ) const
{GUCEF_TRACE;

    return m_sliceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetBytesPerPixel( void ) const
{GUCEF_TRACE;

    return Formats[ m_format ].bytesPerPixel;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetBytesPerRow( void ) const
{GUCEF_TRACE;

    return m_width * Formats[ m_format ].bytesPerPixel;
}

/*-------------------------------------------------------------------------*/

UInt8*
COgreNextRegionTexture::GetPixels( UInt32 slice )
{GUCEF_TRACE;

    return slice < m_sliceCount ? &m_pixels[ (size_t) GetBytesPerRow() * m_height * slice ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const UInt8*
COgreNextRegionTexture::GetPixels( UInt32 slice ) const
{GUCEF_TRACE;

    return slice < m_sliceCount ? &m_pixels[ (size_t) GetBytesPerRow() * m_height * slice ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextRegionTexture::GetTileBytes( UInt32 column, UInt32 row ) const
{GUCEF_TRACE;

    const UInt32 width = ( column + 1 ) * TileSize <= m_width ? TileSize : m_width - column * TileSize;
    const UInt32 height = ( row + 1 ) * TileSize <= m_height ? TileSize : m_height - row * TileSize;
    return width * height * GetBytesPerPixel();
}

/*-------------------------------------------------------------------------*/

void
COgreNextRegionTexture::MarkChanged( UInt32 slice, Int32 x, Int32 y, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    const Int64 left = x < 0 ? 0 : x;
    const Int64 top = y < 0 ? 0 : y;
    const Int64 right = (Int64) x + width < (Int64) m_width ? (Int64) x + width : (Int64) m_width;
    const Int64 bottom = (Int64) y + height < (Int64) m_height ? (Int64) y + height : (Int64) m_height;
    if ( slice >= m_sliceCount || left >= right || top >= bottom )
        return;
    for ( UInt32 row=(UInt32) top / TileSize; row<=(UInt32) ( bottom - 1 ) / TileSize; ++row )
        for ( UInt32 column=(UInt32) left / TileSize; column<=(UInt32) ( right - 1 ) / TileSize; ++column )
        {
            UInt8& isChanged = m_changed[ ( (size_t) slice * m_rows + row ) * m_columns + column ];
            if ( 0 == isChanged )
                m_pendingSize += GetTileBytes( column, row );
            isChanged = 1;
        }
}

/*-------------------------------------------------------------------------*/

void
COgreNextRegionTexture::Write( UInt32 slice, Int32 x, Int32 y, UInt32 width, UInt32 height, const void* pixels, UInt32 bytesPerRow )
{GUCEF_TRACE;

    const Int64 left = x < 0 ? 0 : x;
    const Int64 top = y < 0 ? 0 : y;
    const Int64 right = (Int64) x + width < (Int64) m_width ? (Int64) x + width : (Int64) m_width;
    const Int64 bottom = (Int64) y + height < (Int64) m_height ? (Int64) y + height : (Int64) m_height;
    if ( slice >= m_sliceCount || left >= right || top >= bottom )
        return;
    const size_t bytesPerPixel = GetBytesPerPixel();
    const size_t sourceRow = 0 != bytesPerRow ? bytesPerRow : width * bytesPerPixel;
    UInt8* target = GetPixels( slice );
    for ( Int64 line=top; line<bottom; ++line )
        memcpy( target + (size_t) line * GetBytesPerRow() + (size_t) left * bytesPerPixel,
                static_cast< const UInt8* >( pixels ) + (size_t) ( line - y ) * sourceRow + (size_t) ( left - x ) * bytesPerPixel, (size_t) ( right - left ) * bytesPerPixel );
    MarkChanged( slice, x, y, width, height );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRegionTexture::Fill( const void* pixel )
{GUCEF_TRACE;

    const size_t bytesPerPixel = GetBytesPerPixel();
    for ( size_t i=0; i<m_pixels.size(); i+=bytesPerPixel )
        memcpy( &m_pixels[ i ], pixel, bytesPerPixel );
    for ( UInt32 s=0; s<m_sliceCount; ++s )
        MarkChanged( s, 0, 0, m_width, m_height );
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextRegionTexture::GetPendingSize( void ) const
{GUCEF_TRACE;

    return m_pendingSize;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRegionTexture::FindRun( size_t& tile, UInt32& count, UInt32 maxCount ) const
{GUCEF_TRACE;

    while ( tile < m_changed.size() && 0 == m_changed[ tile ] )
        ++tile;
    if ( tile >= m_changed.size() )
        return false;
    const size_t endOfRow = ( tile / m_columns + 1 ) * m_columns;
    count = 1;
    while ( count < maxCount && tile + count < endOfRow && 0 != m_changed[ tile + count ] )
        ++count;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
COgreNextRegionTexture::UploadPieces( UInt64 maxBytes, bool atLeastOne )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_texture || 0 == m_pendingSize )
        return 0;
    const UInt32 bytesPerPixel = GetBytesPerPixel();
    const UInt32 tileBytes = TileSize * TileSize * bytesPerPixel;
    const UInt64 wanted = maxBytes < m_pendingSize ? maxBytes : m_pendingSize;
    UInt64 tilesLeft = wanted / tileBytes;
    if ( maxBytes >= m_pendingSize )
        tilesLeft = m_changed.size();
    if ( 0 == tilesLeft )
    {
        if ( !atLeastOne )
            return 0;
        tilesLeft = 1;
    }

    // one staging texture for the frame: as many rows of squares as the bytes fill, and one for what does not fit in the last
    const UInt64 rowBytes = (UInt64) tileBytes * m_columns;
    UInt64 stagingRows = wanted / rowBytes + 1;
    if ( stagingRows > (UInt64) m_rows * m_sliceCount )
        stagingRows = (UInt64) m_rows * m_sliceCount;
    const UInt32 slices = (UInt32) ( ( stagingRows + m_rows - 1 ) / m_rows );
    const UInt32 stagingHeight = slices > 1 ? m_rows * TileSize : (UInt32) stagingRows * TileSize;

    UInt64 sent = 0;
    CRegion regions[ MaxRegions ];
    UInt32 regionCount = 0;
    Ogre::TextureGpuManager* manager = m_texture->getTextureManager();
    Ogre::StagingTexture* staging = manager->getStagingTexture( m_columns * TileSize, stagingHeight, 1u, slices, Formats[ m_format ].format );
    staging->startMapRegion();
    size_t tile = m_cursor;
    bool isWrapped = false;
    while ( tilesLeft > 0 && regionCount < MaxRegions && m_pendingSize > 0 )
    {
        UInt32 count = 0;
        if ( !FindRun( tile, count, tilesLeft < m_columns ? (UInt32) tilesLeft : m_columns ) )
        {
            if ( isWrapped )
                break;
            isWrapped = true;
            tile = 0;
            continue;
        }
        const UInt32 slice = (UInt32) ( tile / ( (size_t) m_columns * m_rows ) );
        const UInt32 row = (UInt32) ( tile / m_columns ) % m_rows;
        const UInt32 column = (UInt32) ( tile % m_columns );
        const UInt32 x = column * TileSize;
        const UInt32 y = row * TileSize;
        const UInt32 width = x + count * TileSize <= m_width ? count * TileSize : m_width - x;
        const UInt32 height = y + TileSize <= m_height ? (UInt32) TileSize : m_height - y;
        const Ogre::TextureBox box = staging->mapRegion( width, height, 1u, 1u, Formats[ m_format ].format );
        if ( GUCEF_NULL == box.data )
            break;      // the staging texture is full: the rest is for the next time
        const UInt8* source = GetPixels( slice ) + (size_t) y * GetBytesPerRow() + (size_t) x * bytesPerPixel;
        for ( UInt32 line=0; line<height; ++line )
            memcpy( box.atFromOffsettedOrigin( 0, line, 0 ), source + (size_t) line * GetBytesPerRow(), (size_t) width * bytesPerPixel );

        CRegion& region = regions[ regionCount++ ];
        region.source = box;
        region.target = m_texture->getEmptyBox( 0 );
        region.target.x = x;
        region.target.y = y;
        region.target.width = width;
        region.target.height = height;
        region.target.sliceStart = slice;
        region.target.numSlices = 1;
        for ( UInt32 t=0; t<count; ++t )
        {
            m_changed[ tile + t ] = 0;
            m_pendingSize -= GetTileBytes( column + t, row );
        }
        sent += (UInt64) width * height * bytesPerPixel;
        tilesLeft -= count;
        tile += count;
    }
    m_cursor = tile < m_changed.size() ? tile : 0;
    staging->stopMapRegion();
    for ( UInt32 r=0; r<regionCount; ++r )
        staging->upload( regions[ r ].source, m_texture, 0, GUCEF_NULL, &regions[ r ].target, true );
    manager->removeStagingTexture( staging );
    return sent;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextRegionTexture::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
