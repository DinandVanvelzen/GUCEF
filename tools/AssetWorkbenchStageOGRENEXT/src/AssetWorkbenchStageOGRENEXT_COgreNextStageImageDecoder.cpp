/*
 *  AssetWorkbenchStageOGRENEXT: the image decoder of the cook target "ogrenext"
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreException.h>
#include <OgreDataStream.h>
#include <OgreImage2.h>
#include <OgrePixelFormatGpuUtils.h>
#include <OgreTextureBox.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CBLOCKDECODER_H
#include "AssetWorkbenchLib_CBlockDecoder.h"
#define ASSETWORKBENCHLIB_CBLOCKDECODER_H
#endif /* ASSETWORKBENCHLIB_CBLOCKDECODER_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageImageDecoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** More bytes than this a pixel map of RGBA bytes cannot hold */
const UInt64 MaxPixelBytes = 0x7FFFFFFFu;

bool
FitsPixelMap( UInt32 width, UInt32 height, CORE::CString& problem )
{
    if ( width > 0 && height > 0 && (UInt64) width * (UInt64) height * 4 <= MaxPixelBytes )
        return true;
    problem = "A picture of " + CORE::UInt32ToString( width ) + " x " + CORE::UInt32ToString( height ) + " pixels cannot be held";
    return false;
}

/** The neutral name of the block format of a pixel format of OgreNext: NONE for formats that are no compressed formats */
EStageBlockFormat
ToBlockFormat( Ogre::PixelFormatGpu format )
{
    switch ( format )
    {
        case Ogre::PFG_BC1_UNORM:
        case Ogre::PFG_BC1_UNORM_SRGB:  return STAGEBLOCKFORMAT_BC1;
        case Ogre::PFG_BC2_UNORM:
        case Ogre::PFG_BC2_UNORM_SRGB:  return STAGEBLOCKFORMAT_BC2;
        case Ogre::PFG_BC3_UNORM:
        case Ogre::PFG_BC3_UNORM_SRGB:  return STAGEBLOCKFORMAT_BC3;
        case Ogre::PFG_BC4_UNORM:       return STAGEBLOCKFORMAT_BC4_UNORM;
        case Ogre::PFG_BC4_SNORM:       return STAGEBLOCKFORMAT_BC4_SNORM;
        case Ogre::PFG_BC5_UNORM:       return STAGEBLOCKFORMAT_BC5_UNORM;
        case Ogre::PFG_BC5_SNORM:       return STAGEBLOCKFORMAT_BC5_SNORM;
        case Ogre::PFG_BC7_UNORM:
        case Ogre::PFG_BC7_UNORM_SRGB:  return STAGEBLOCKFORMAT_BC7;
        case Ogre::PFG_ETC1_RGB8_UNORM: return STAGEBLOCKFORMAT_ETC1;
        case Ogre::PFG_ETC2_RGB8_UNORM:
        case Ogre::PFG_ETC2_RGB8_UNORM_SRGB:    return STAGEBLOCKFORMAT_ETC2_RGB;
        case Ogre::PFG_ETC2_RGB8A1_UNORM:
        case Ogre::PFG_ETC2_RGB8A1_UNORM_SRGB:  return STAGEBLOCKFORMAT_ETC2_RGB_A1;
        case Ogre::PFG_ETC2_RGBA8_UNORM:
        case Ogre::PFG_ETC2_RGBA8_UNORM_SRGB:   return STAGEBLOCKFORMAT_ETC2_RGBA;
        case Ogre::PFG_ASTC_RGBA_UNORM_4X4_LDR:  return CBlockDecoder::GetAstcFormat( 4, 4 );
        case Ogre::PFG_ASTC_RGBA_UNORM_5X4_LDR:  return CBlockDecoder::GetAstcFormat( 5, 4 );
        case Ogre::PFG_ASTC_RGBA_UNORM_5X5_LDR:  return CBlockDecoder::GetAstcFormat( 5, 5 );
        case Ogre::PFG_ASTC_RGBA_UNORM_6X5_LDR:  return CBlockDecoder::GetAstcFormat( 6, 5 );
        case Ogre::PFG_ASTC_RGBA_UNORM_6X6_LDR:  return CBlockDecoder::GetAstcFormat( 6, 6 );
        case Ogre::PFG_ASTC_RGBA_UNORM_8X5_LDR:  return CBlockDecoder::GetAstcFormat( 8, 5 );
        case Ogre::PFG_ASTC_RGBA_UNORM_8X6_LDR:  return CBlockDecoder::GetAstcFormat( 8, 6 );
        case Ogre::PFG_ASTC_RGBA_UNORM_8X8_LDR:  return CBlockDecoder::GetAstcFormat( 8, 8 );
        case Ogre::PFG_ASTC_RGBA_UNORM_10X5_LDR:  return CBlockDecoder::GetAstcFormat( 10, 5 );
        case Ogre::PFG_ASTC_RGBA_UNORM_10X6_LDR:  return CBlockDecoder::GetAstcFormat( 10, 6 );
        case Ogre::PFG_ASTC_RGBA_UNORM_10X8_LDR:  return CBlockDecoder::GetAstcFormat( 10, 8 );
        case Ogre::PFG_ASTC_RGBA_UNORM_10X10_LDR:  return CBlockDecoder::GetAstcFormat( 10, 10 );
        case Ogre::PFG_ASTC_RGBA_UNORM_12X10_LDR:  return CBlockDecoder::GetAstcFormat( 12, 10 );
        case Ogre::PFG_ASTC_RGBA_UNORM_12X12_LDR:  return CBlockDecoder::GetAstcFormat( 12, 12 );
        default:                        return Ogre::PixelFormatGpuUtils::isCompressed( format ) ? STAGEBLOCKFORMAT_OTHER : STAGEBLOCKFORMAT_NONE;
    }
}

/** The facts of an image of OgreNext, and the blocks of the first level of the first slice of a block format that CBlockDecoder reads */
void
SetFacts( const Ogre::Image2& ogreImage, CStageDecodedImage& image )
{
    const Ogre::PixelFormatGpu format = ogreImage.getPixelFormat();
    const EStageBlockFormat blockFormat = ToBlockFormat( format );
    const bool isCube = Ogre::TextureTypes::TypeCube == ogreImage.getTextureType() || Ogre::TextureTypes::TypeCubeArray == ogreImage.getTextureType();
    image.SetFormatName( CORE::CString( Ogre::PixelFormatGpuUtils::toString( format ) ) );
    image.SetSize( (UInt32) ogreImage.getWidth(), (UInt32) ogreImage.getHeight() );
    image.SetCube( isCube );
    image.SetFaceCount( isCube ? 6 : 1 );
    image.SetDepth( isCube ? 1 : (UInt32) ogreImage.getDepthOrSlices() );
    image.SetMipLevelCount( (UInt32) ogreImage.getNumMipmaps() );
    image.SetMemoryBytes( (UInt64) ogreImage.getSizeBytes() );
    image.SetColourSpace( Ogre::PixelFormatGpuUtils::isSRgb( format ) ? "sRGB" : "linear" );
    image.SetCompressed( Ogre::PixelFormatGpuUtils::isCompressed( format ) );
    image.SetHasAlpha( Ogre::PixelFormatGpuUtils::hasAlpha( format ) );
    if ( STAGEBLOCKFORMAT_NONE != blockFormat )
    {
        UInt32 byteCount = 0;
        const void* blocks = GUCEF_NULL;
        if ( CBlockDecoder::CanDecode( blockFormat ) )
        {
            const Ogre::TextureBox level = ogreImage.getData( 0 );
            const UInt32 blockBytes = CBlockDecoder::GetBlocksSize( blockFormat, level.width, level.height );
            // the blocks of a row follow each other, and so do the rows
            if ( GUCEF_NULL != level.data && blockBytes > 0 && level.bytesPerImage >= blockBytes )
            {
                blocks = level.data;
                byteCount = blockBytes;
            }
        }
        image.SetBlocks( blockFormat, (UInt32) ogreImage.getWidth(), (UInt32) ogreImage.getHeight(), blocks, byteCount );
    }
}

/**
 *  One slice of one mip level of an image of OgreNext as 8 bit RGBA. 'slice' counts the faces of a cube and the slices of an array
 *  or the layers of a 3D picture
 */
bool
ConvertSlice( const Ogre::Image2& ogreImage, UInt32 mipLevel, UInt32 slice, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{
    problem.Clear();
    const Ogre::PixelFormatGpu format = ogreImage.getPixelFormat();
    Ogre::TextureBox source = ogreImage.getData( (Ogre::uint8) mipLevel );
    const UInt32 width = source.width;
    const UInt32 height = source.height;
    if ( !FitsPixelMap( width, height, problem ) )
        return false;
    if ( GUCEF_NULL == source.data )
    {
        problem = "The picture has no data";
        return false;
    }
    const bool compressed = Ogre::PixelFormatGpuUtils::isCompressed( format );
    const EStageBlockFormat blockFormat = ToBlockFormat( format );
    if ( compressed && !CBlockDecoder::CanDecode( blockFormat ) )
    {
        problem = "The format " + CORE::CString( Ogre::PixelFormatGpuUtils::toString( format ) ) + " is not decoded";
        return false;
    }

    // one slice of the level: a cube face and an array slice step by slice, a layer of a 3D picture steps by depth
    const UInt8* sliceData = static_cast< const UInt8* >( source.at( 0, 0, source.getZOrSlice() + slice ) );
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    if ( compressed )
    {
        const UInt32 blockBytes = CBlockDecoder::GetBlocksSize( blockFormat, width, height );
        const UInt32 rows = CBlockDecoder::GetBlockRowCount( blockFormat, height );
        const UInt32 blockRowBytes = blockBytes / rows;
        if ( source.bytesPerRow == blockRowBytes )
        {
            if ( !CBlockDecoder::Decode( blockFormat, sliceData, width, height, static_cast< UInt8* >( map->GetDataPtr() ) ) )
            {
                problem = "The compressed data of the picture cannot be decoded";
                return false;
            }
        }
        else
        {
            // rows with padding: the blocks are made contiguous first
            GUCEF::vector< UInt8 > packed( blockBytes );
            for ( UInt32 r=0; r<rows; ++r )
                memcpy( &packed[ (size_t) r * blockRowBytes ], sliceData + (size_t) r * source.bytesPerRow, blockRowBytes );
            if ( !CBlockDecoder::Decode( blockFormat, &packed[ 0 ], width, height, static_cast< UInt8* >( map->GetDataPtr() ) ) )
            {
                problem = "The compressed data of the picture cannot be decoded";
                return false;
            }
        }
    }
    else
    {
        Ogre::TextureBox one = source;
        one.data = const_cast< UInt8* >( sliceData );
        one.x = 0; one.y = 0; one.z = 0; one.sliceStart = 0;
        one.depth = 1;
        one.numSlices = 1;
        Ogre::TextureBox target( width, height, 1, 1, 4, width * 4, (size_t) width * height * 4 );
        target.data = map->GetDataPtr();
        Ogre::PixelFormatGpuUtils::bulkPixelConversion( one, format, target, Ogre::PFG_RGBA8_UNORM );
    }
    rgba = map;
    return true;
}

/**
 *  The pictures of an image of OgreNext: every mip level of every face of a cube, or of every slice of an array or 3D picture
 *  (the first level only, as a 3D picture has no smaller layers here). False with 'problem' set when a level cannot be made
 */
bool
ConvertAllPictures( const Ogre::Image2& ogreImage, const CStageDecodedImage& facts, CStageDecodedImage& image, CORE::CString& problem )
{
    try
    {
        IMAGE::CImage::TFrameList frames;
        const bool slices = !facts.IsCube() && facts.GetDepth() > 1;
        const UInt32 frameCount = slices ? facts.GetDepth() : facts.GetFaceCount();
        for ( UInt32 f=0; f<frameCount; ++f )
        {
            IMAGE::CImage::TMipMapList levels;
            const bool volume = Ogre::TextureTypes::Type3D == ogreImage.getTextureType();
            const UInt32 levelCount = volume ? 1 : facts.GetMipLevelCount();
            for ( UInt32 m=0; m<levelCount; ++m )
            {
                IMAGE::TPixelMapPtr map;
                if ( !ConvertSlice( ogreImage, m, f, map, problem ) )
                    return false;
                levels.push_back( map );
            }
            frames.push_back( levels );
        }
        image.SetFrames( frames );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "The pixels cannot be converted: " + CORE::CString( e.getDescription() );
        return false;
    }
}

/** The first picture of an image of OgreNext: level 0 of the first face or slice */
bool
ConvertFirstPicture( const Ogre::Image2& ogreImage, CStageDecodedImage& image, CORE::CString& problem )
{
    try
    {
        IMAGE::TPixelMapPtr map;
        if ( !ConvertSlice( ogreImage, 0, 0, map, problem ) )
        {
            if ( problem.IsNULLOrEmpty() )
                problem = "The compressed data of the picture cannot be decoded";
            return false;
        }
        IMAGE::CImage::TMipMapList levels;
        levels.push_back( map );
        IMAGE::CImage::TFrameList frames;
        frames.push_back( levels );
        image.SetFrames( frames );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "The pixels cannot be converted: " + CORE::CString( e.getDescription() );
        return false;
    }
}

/** The decode of a file in memory through the codecs of Image2; false when no codec of OgreNext reads it */
bool
LoadWithImage2( const CORE::CDynamicBuffer& data, const CORE::CString& extension, Ogre::Image2& ogreImage, CORE::CString& reason )
{
    try
    {
        Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< void* >( data.GetConstBufferPtr() ), data.GetDataSize(), false, true ) );
        ogreImage.load( stream, extension.STL_String() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        reason = CORE::CString( e.getDescription() );
        return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageImageDecoder::COgreNextStageImageDecoder( void )
    : CIStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageImageDecoder::~COgreNextStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageImageDecoder::Read( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    return Decode( vfsPath, false, image, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageImageDecoder::ReadFirstPicture( const CORE::CString& vfsPath, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    return Decode( vfsPath, true, image, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageImageDecoder::Decode( const CORE::CString& vfsPath, bool firstPictureOnly, ASSETWORKBENCH::CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    image.Clear();
    problem.Clear();
    CORE::CDynamicBuffer data;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, vfsPath, "rb" ) || 0 == data.GetDataSize() )
    {
        problem = "The file " + vfsPath + " cannot be read";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageImageDecoder: " << vfsPath << " cannot be read" );
        return false;
    }

    const CORE::CString extension = CAssetTypeResolver::GetExtension( vfsPath );
    Ogre::Image2 ogreImage;
    CORE::CString reason;
    if ( LoadWithImage2( data, extension, ogreImage, reason ) )
    {
        SetFacts( ogreImage, image );
        if ( image.IsCompressed() && !CBlockDecoder::CanDecode( image.GetBlockFormat() ) )
        {
            if ( firstPictureOnly )
                problem = "The format " + image.GetFormatName() + " is not decoded";
            return !firstPictureOnly;
        }
        if ( firstPictureOnly )
            return ConvertFirstPicture( ogreImage, image, problem );

        // the file was read and its facts are known: a picture that cannot be made is a reason, not a failure
        CStageDecodedImage facts( image );
        ConvertAllPictures( ogreImage, facts, image, problem );
        return true;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageImageDecoder: OgreNext has no decoder for " << vfsPath << " (" << reason << "), trying the image codecs of gucefIMAGE" );
    image.Clear();

    // the codecs of gucefIMAGE
    IMAGE::CImage decoded;
    CORE::CDynamicBufferAccess access( data );
    if ( decoded.Load( access, extension ) && decoded.GetFrameCount() > 0 && decoded.GetMipmapLevels( 0 ) > 0 )
    {
        IMAGE::CImage::TFrameList frames;
        for ( UInt32 i=0; i<decoded.GetFrameCount(); ++i )
            frames.push_back( decoded.GetFrame( i ) );
        IMAGE::TPixelMapPtr first = decoded.GetPixelMap( 0, 0 );
        image.SetFormatName( "gucefIMAGE" );
        image.SetSize( first->GetWidthInPixels(), first->GetHeightInPixels() );
        image.SetMipLevelCount( decoded.GetMipmapLevels( 0 ) );
        image.SetFaceCount( decoded.GetFrameCount() );
        image.SetMemoryBytes( decoded.GetTotalPixelStorageSize() );
        image.SetHasAlpha( IMAGE::PSF_RGBA == first->GetPixelStorageFormat() || IMAGE::PSF_BGRA == first->GetPixelStorageFormat() );
        image.SetFrames( frames );
        return true;
    }
    problem = "No codec reads this file";
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageImageDecoder: No image codec of OgreNext or gucefIMAGE reads " << vfsPath );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
