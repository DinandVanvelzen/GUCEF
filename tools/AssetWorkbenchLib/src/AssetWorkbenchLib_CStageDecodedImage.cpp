/*
 *  AssetWorkbenchLib: the facts and the pixels or blocks of a decoded picture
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

#include "AssetWorkbenchLib_CStageDecodedImage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageDecodedImage::CStageDecodedImage( void )
    : m_formatName()
    , m_width( 0 )
    , m_height( 0 )
    , m_depth( 1 )
    , m_faceCount( 1 )
    , m_mipLevelCount( 1 )
    , m_memoryBytes( 0 )
    , m_colourSpace()
    , m_compressed( false )
    , m_hasAlpha( false )
    , m_isCube( false )
    , m_frames()
    , m_blockFormat( STAGEBLOCKFORMAT_NONE )
    , m_blockWidth( 0 )
    , m_blockHeight( 0 )
    , m_blocks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::Clear( void )
{GUCEF_TRACE;

    *this = CStageDecodedImage();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageDecodedImage::GetFormatName( void ) const
{GUCEF_TRACE;

    return m_formatName;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetFormatName( const CORE::CString& name )
{GUCEF_TRACE;

    m_formatName = name;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_width = width;
    m_height = height;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetDepth( void ) const
{GUCEF_TRACE;

    return m_depth;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetDepth( UInt32 depth )
{GUCEF_TRACE;

    m_depth = depth;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetFaceCount( void ) const
{GUCEF_TRACE;

    return m_faceCount;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetFaceCount( UInt32 faces )
{GUCEF_TRACE;

    m_faceCount = faces;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetMipLevelCount( void ) const
{GUCEF_TRACE;

    return m_mipLevelCount;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetMipLevelCount( UInt32 mipLevels )
{GUCEF_TRACE;

    m_mipLevelCount = mipLevels;
}

/*-------------------------------------------------------------------------*/

UInt64
CStageDecodedImage::GetMemoryBytes( void ) const
{GUCEF_TRACE;

    return m_memoryBytes;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetMemoryBytes( UInt64 bytes )
{GUCEF_TRACE;

    m_memoryBytes = bytes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStageDecodedImage::GetColourSpace( void ) const
{GUCEF_TRACE;

    return m_colourSpace;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetColourSpace( const CORE::CString& colourSpace )
{GUCEF_TRACE;

    m_colourSpace = colourSpace;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::IsCompressed( void ) const
{GUCEF_TRACE;

    return m_compressed;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetCompressed( bool compressed )
{GUCEF_TRACE;

    m_compressed = compressed;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::HasAlpha( void ) const
{GUCEF_TRACE;

    return m_hasAlpha;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetHasAlpha( bool hasAlpha )
{GUCEF_TRACE;

    m_hasAlpha = hasAlpha;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::IsCube( void ) const
{GUCEF_TRACE;

    return m_isCube;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetCube( bool isCube )
{GUCEF_TRACE;

    m_isCube = isCube;
}

/*-------------------------------------------------------------------------*/

const IMAGE::CImage::TFrameList&
CStageDecodedImage::GetFrames( void ) const
{GUCEF_TRACE;

    return m_frames;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetFrames( const IMAGE::CImage::TFrameList& frames )
{GUCEF_TRACE;

    m_frames = frames;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::HasFrames( void ) const
{GUCEF_TRACE;

    return !m_frames.empty();
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::MakeImage( IMAGE::CImage& image ) const
{GUCEF_TRACE;

    if ( m_frames.empty() )
        return false;
    image.Assign( m_frames );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStageDecodedImage::SetBlocks( EStageBlockFormat format, UInt32 width, UInt32 height, const void* blocks, UInt32 byteCount )
{GUCEF_TRACE;

    m_blockFormat = format;
    m_blockWidth = width;
    m_blockHeight = height;
    m_blocks.clear();
    if ( GUCEF_NULL != blocks && byteCount > 0 )
    {
        m_blocks.resize( byteCount );
        memcpy( &m_blocks[ 0 ], blocks, byteCount );
    }
}

/*-------------------------------------------------------------------------*/

EStageBlockFormat
CStageDecodedImage::GetBlockFormat( void ) const
{GUCEF_TRACE;

    return m_blockFormat;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetBlockWidth( void ) const
{GUCEF_TRACE;

    return m_blockWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CStageDecodedImage::GetBlockHeight( void ) const
{GUCEF_TRACE;

    return m_blockHeight;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt8 >&
CStageDecodedImage::GetBlocks( void ) const
{GUCEF_TRACE;

    return m_blocks;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::operator==( const CStageDecodedImage& other ) const
{GUCEF_TRACE;

    return m_formatName == other.m_formatName && m_width == other.m_width && m_height == other.m_height && m_depth == other.m_depth &&
           m_faceCount == other.m_faceCount && m_mipLevelCount == other.m_mipLevelCount && m_memoryBytes == other.m_memoryBytes &&
           m_colourSpace == other.m_colourSpace && m_compressed == other.m_compressed && m_hasAlpha == other.m_hasAlpha &&
           m_isCube == other.m_isCube && m_frames == other.m_frames && m_blockFormat == other.m_blockFormat &&
           m_blockWidth == other.m_blockWidth && m_blockHeight == other.m_blockHeight && m_blocks == other.m_blocks;
}

/*-------------------------------------------------------------------------*/

bool
CStageDecodedImage::operator!=( const CStageDecodedImage& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
