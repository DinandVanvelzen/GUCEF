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

#ifndef ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H
#define ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H
#include "AssetWorkbenchLib_EStageBlockFormat.h"
#define ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H
#endif /* ASSETWORKBENCHLIB_ESTAGEBLOCKFORMAT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an image decoder of a backend makes of a file: the facts the texture view shows (format name, size, faces, mip levels,
 *  memory, colour space) and either pictures (8 bit RGBA pixel maps with every mip level of every face or slice, as
 *  IMAGE::CImage takes them) or the raw blocks of a block compressed format.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CStageDecodedImage
{
    public:

    /** No facts, no pictures and no blocks */
    CStageDecodedImage( void );

    void Clear( void );

    /** The pixel format as the decoder names it ("PF_R8G8B8A8", "PF_DXT1") */
    const CORE::CString& GetFormatName( void ) const;
    void SetFormatName( const CORE::CString& name );

    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;
    void SetSize( UInt32 width, UInt32 height );

    UInt32 GetDepth( void ) const;
    void SetDepth( UInt32 depth );

    /** 6 for a cube map */
    UInt32 GetFaceCount( void ) const;
    void SetFaceCount( UInt32 faces );

    UInt32 GetMipLevelCount( void ) const;
    void SetMipLevelCount( UInt32 mipLevels );

    /** What the data of the file takes, all levels and faces */
    UInt64 GetMemoryBytes( void ) const;
    void SetMemoryBytes( UInt64 bytes );

    const CORE::CString& GetColourSpace( void ) const;
    void SetColourSpace( const CORE::CString& colourSpace );

    bool IsCompressed( void ) const;
    void SetCompressed( bool compressed );

    bool HasAlpha( void ) const;
    void SetHasAlpha( bool hasAlpha );

    bool IsCube( void ) const;
    void SetCube( bool isCube );

    /** The pictures, a list of mip levels per face or slice */
    const IMAGE::CImage::TFrameList& GetFrames( void ) const;
    void SetFrames( const IMAGE::CImage::TFrameList& frames );

    bool HasFrames( void ) const;

    /** Gives the pictures to an image; false without pictures */
    bool MakeImage( IMAGE::CImage& image ) const;

    /** The raw blocks of the first level of the first face; the format, the size of the level and the bytes are copied */
    void SetBlocks( EStageBlockFormat format, UInt32 width, UInt32 height, const void* blocks, UInt32 byteCount );

    EStageBlockFormat GetBlockFormat( void ) const;
    UInt32 GetBlockWidth( void ) const;
    UInt32 GetBlockHeight( void ) const;
    const GUCEF::vector< UInt8 >& GetBlocks( void ) const;

    bool operator==( const CStageDecodedImage& other ) const;
    bool operator!=( const CStageDecodedImage& other ) const;

    private:

    CORE::CString m_formatName;
    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_depth;
    UInt32 m_faceCount;
    UInt32 m_mipLevelCount;
    UInt64 m_memoryBytes;
    CORE::CString m_colourSpace;
    bool m_compressed;
    bool m_hasAlpha;
    bool m_isCube;
    IMAGE::CImage::TFrameList m_frames;
    EStageBlockFormat m_blockFormat;
    UInt32 m_blockWidth;
    UInt32 m_blockHeight;
    GUCEF::vector< UInt8 > m_blocks;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSTAGEDECODEDIMAGE_H ? */
