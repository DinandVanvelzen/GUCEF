/*
 *  imgcompresspluginSQUISH: Image compressor "squish": BC1, BC3, BC4 and BC5 with libsquish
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

#include "squish.h"

#include "imgcompresspluginSQUISH_CSquishImageCompressor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINSQUISH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Encodes the blocks of a row one by one */
class CSquishRowEncoder : public IMAGE::CBlockRowEncoder
{
    public:

    CSquishRowEncoder( int flags, UInt32 blockSize, IMAGE::TColourSpace colourSpace )
        : IMAGE::CBlockRowEncoder()
        , m_flags( flags )
        , m_blockSize( blockSize )
    {GUCEF_TRACE;

        const bool isSrgb = IMAGE::COLOURSPACE_SRGB == colourSpace;
        m_metric[ 0 ] = isSrgb ? 0.2126f : 1.0f;
        m_metric[ 1 ] = isSrgb ? 0.7152f : 1.0f;
        m_metric[ 2 ] = isSrgb ? 0.0722f : 1.0f;
    }

    virtual ~CSquishRowEncoder()
    {GUCEF_TRACE;

    }

    virtual UInt32 GetBlockWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 4; }

    virtual UInt32 GetBlockSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_blockSize; }

    virtual bool EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt8* source = static_cast< const UInt8* >( pixels );
        UInt8 texels[ 64 ];
        for ( UInt32 i=0; i<blockCount; ++i )
        {
            for ( UInt32 y=0; y<4; ++y )
                memcpy( texels + y * 16, source + ( (size_t) y * blockCount + i ) * 16, 16 );
            squish::Compress( texels, blocks + (size_t) i * m_blockSize, m_flags, m_metric );
        }
        return true;
    }

    private:

    int m_flags;
    UInt32 m_blockSize;
    float m_metric[ 3 ];
};

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSquishImageCompressor::CSquishImageCompressor( void )
    : IMAGE::CBlockImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSquishImageCompressor::~CSquishImageCompressor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CSquishImageCompressor::GetName( void ) const
{GUCEF_TRACE;

    return "squish";
}

/*-------------------------------------------------------------------------*/

CSquishImageCompressor::TFormatVector
CSquishImageCompressor::GetFormats( void ) const
{GUCEF_TRACE;

    TFormatVector formats;
    formats.push_back( "BC1" );
    formats.push_back( "BC3" );
    formats.push_back( "BC4" );
    formats.push_back( "BC5" );
    return formats;
}

/*-------------------------------------------------------------------------*/

IMAGE::CBlockRowEncoder*
CSquishImageCompressor::CreateRowEncoder( const CORE::CString& format      ,
                                          Float32 quality                  ,
                                          IMAGE::TColourSpace colourSpace  ) const
{GUCEF_TRACE;

    int flags = squish::kColourIterativeClusterFit;
    if ( quality < 1.0f / 3.0f )
        flags = squish::kColourRangeFit;
    else if ( quality < 2.0f / 3.0f )
        flags = squish::kColourClusterFit;

    if ( "BC1" == format )
        return GUCEF_NEW CSquishRowEncoder( flags | squish::kDxt1, 8, colourSpace );
    if ( "BC3" == format )
        return GUCEF_NEW CSquishRowEncoder( flags | squish::kDxt5, 16, colourSpace );
    if ( "BC4" == format )
        return GUCEF_NEW CSquishRowEncoder( flags | squish::kBc4, 8, colourSpace );
    if ( "BC5" == format )
        return GUCEF_NEW CSquishRowEncoder( flags | squish::kBc5, 16, colourSpace );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINSQUISH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
