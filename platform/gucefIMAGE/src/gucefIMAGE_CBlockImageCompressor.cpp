/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefIMAGE_CBlockImageCompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Copies a row of blocks out of a picture, repeating the last column and row of the picture beyond its edges */
void
CopyBlockRow( const UInt8* pixels, UInt32 width, UInt32 height, UInt32 firstRow, UInt32 rowWidth, UInt32 rowHeight, UInt8* output )
{GUCEF_TRACE;

    const size_t outputPitch = (size_t) rowWidth * 4;
    for ( UInt32 y=0; y<rowHeight; ++y )
    {
        const UInt32 sourceY = firstRow + y < height ? firstRow + y : height - 1;
        const UInt8* source = pixels + (size_t) sourceY * width * 4;
        UInt8* destination = output + y * outputPitch;
        memcpy( destination, source, (size_t) width * 4 );
        const UInt8* lastPixel = source + ( (size_t) width - 1 ) * 4;
        for ( UInt32 x=width; x<rowWidth; ++x )
            memcpy( destination + (size_t) x * 4, lastPixel, 4 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CompressRows( const CPixelMap& rgba, CBlockRowEncoder& encoder, const CORE::CString& format, CORE::CDynamicBuffer& blocks, CIUpscaleProgress* progress )
{GUCEF_TRACE;

    const UInt32 width = rgba.GetWidthInPixels();
    const UInt32 height = rgba.GetHeightInPixels();
    const UInt32 blockWidth = encoder.GetBlockWidth();
    const UInt32 blockHeight = encoder.GetBlockHeight();
    const UInt32 blocksAcross = (UInt32) ( ( (UInt64) width + blockWidth - 1 ) / blockWidth );
    const UInt32 blocksDown = (UInt32) ( ( (UInt64) height + blockHeight - 1 ) / blockHeight );
    const UInt64 rowSize = (UInt64) blocksAcross * encoder.GetBlockSize();
    const UInt64 paddedRowSize = (UInt64) blocksAcross * blockWidth * blockHeight * 4;
    if ( rowSize * blocksDown > GUCEFCORE_UINT32MAX || paddedRowSize > GUCEFCORE_UINT32MAX )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlockImageCompressor: A picture of " << width << " x " << height << " pixels is too large to compress to " << format );
        return false;
    }

    if ( !blocks.SetBufferSize( (UInt32) ( rowSize * blocksDown ), false ) )
        return false;
    blocks.SetDataSize( (UInt32) ( rowSize * blocksDown ) );
    UInt8* output = static_cast< UInt8* >( blocks.GetBufferPtr() );
    const UInt8* pixels = static_cast< const UInt8* >( rgba.GetDataPtr() );

    CORE::CDynamicBuffer paddedRow;
    for ( UInt32 row=0; row<blocksDown; ++row )
    {
        const UInt32 firstRow = row * blockHeight;
        const UInt8* rowPixels = pixels + (size_t) firstRow * width * 4;
        if ( 0 != width % blockWidth || height - firstRow < blockHeight )
        {
            if ( 0 == paddedRow.GetDataSize() )
            {
                if ( !paddedRow.SetBufferSize( (UInt32) paddedRowSize ) )
                    return false;
                paddedRow.SetDataSize( (UInt32) paddedRowSize );
            }
            UInt8* padded = static_cast< UInt8* >( paddedRow.GetBufferPtr() );
            CopyBlockRow( pixels, width, height, firstRow, blocksAcross * blockWidth, blockHeight, padded );
            rowPixels = padded;
        }

        if ( !encoder.EncodeRow( rowPixels, blocksAcross, output + (size_t) row * rowSize ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlockImageCompressor: The encoder failed to compress a picture of " << width << " x " << height << " pixels to " << format );
            return false;
        }
        if ( GUCEF_NULL != progress && !progress->OnUpscaleProgress( (Float32) ( row + 1 ) / (Float32) blocksDown ) )
            return false;
    }
    return true;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlockImageCompressor::CBlockImageCompressor( void )
    : CImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlockImageCompressor::~CBlockImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlockImageCompressor::Compress( const CPixelMap& level           ,
                                 const CORE::CString& format      ,
                                 Float32 quality                  ,
                                 TColourSpace colourSpace         ,
                                 CORE::CDynamicBuffer& blocks     ,
                                 CIUpscaleProgress* progress      )
{GUCEF_TRACE;

    blocks.Clear();

    bool isKnownFormat = false;
    const TFormatVector formats = GetFormats();
    for ( UInt32 i=0; i<(UInt32)formats.size() && !isKnownFormat; ++i )
        isKnownFormat = formats[ i ] == format;
    if ( !isKnownFormat || 0 == level.GetPixelCount() || GUCEF_NULL == level.GetDataPtr() )
        return false;

    // RGBA with 8 bits per channel, the picture of the caller stays as it is
    const CPixelMap* rgba = &level;
    TPixelMapPtr converted;
    if ( PSF_RGBA != level.GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != level.GetPixelComponentDataType() )
    {
        converted = TPixelMapPtr( GUCEF_NEW CPixelMap( level ) );
        if ( !converted->ConvertFormatTo( PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
            return false;
        rgba = converted.GetPointerAlways();
    }

    // written so that a quality that is not a number becomes 0
    const Float32 clampedQuality = quality > 0.0f ? ( quality < 1.0f ? quality : 1.0f ) : 0.0f;
    CBlockRowEncoder* encoder = CreateRowEncoder( format, clampedQuality, colourSpace );
    if ( GUCEF_NULL == encoder )
        return false;
    const bool success = CompressRows( *rgba, *encoder, format, blocks, progress );
    GUCEF_DELETE encoder;
    if ( !success )
        blocks.Clear();
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
