/*
 *  AssetWorkbenchStageOGRE: the picture decoder of the Ogre 1.x stage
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

#include <Ogre.h>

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

#include "AssetWorkbenchStageOGRE_COgreStageImageDecoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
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

/** The neutral name of the block format of an Ogre pixel format: NONE for formats that are no compressed formats */
EStageBlockFormat
ToBlockFormat( Ogre::PixelFormat format )
{
    switch ( format )
    {
        case Ogre::PF_DXT1:         return STAGEBLOCKFORMAT_BC1;
        case Ogre::PF_DXT2:
        case Ogre::PF_DXT3:         return STAGEBLOCKFORMAT_BC2;
        case Ogre::PF_DXT4:
        case Ogre::PF_DXT5:         return STAGEBLOCKFORMAT_BC3;
        case Ogre::PF_BC4_UNORM:    return STAGEBLOCKFORMAT_BC4_UNORM;
        case Ogre::PF_BC4_SNORM:    return STAGEBLOCKFORMAT_BC4_SNORM;
        case Ogre::PF_BC5_UNORM:    return STAGEBLOCKFORMAT_BC5_UNORM;
        case Ogre::PF_BC5_SNORM:    return STAGEBLOCKFORMAT_BC5_SNORM;
        case Ogre::PF_BC7_UNORM:    return STAGEBLOCKFORMAT_BC7;
        case Ogre::PF_ETC1_RGB8:    return STAGEBLOCKFORMAT_ETC1;
        case Ogre::PF_ETC2_RGB8:    return STAGEBLOCKFORMAT_ETC2_RGB;
        case Ogre::PF_ETC2_RGB8A1:  return STAGEBLOCKFORMAT_ETC2_RGB_A1;
        case Ogre::PF_ETC2_RGBA8:   return STAGEBLOCKFORMAT_ETC2_RGBA;
        case Ogre::PF_ASTC_RGBA_4X4_LDR:  return CBlockDecoder::GetAstcFormat( 4, 4 );
        case Ogre::PF_ASTC_RGBA_5X4_LDR:  return CBlockDecoder::GetAstcFormat( 5, 4 );
        case Ogre::PF_ASTC_RGBA_5X5_LDR:  return CBlockDecoder::GetAstcFormat( 5, 5 );
        case Ogre::PF_ASTC_RGBA_6X5_LDR:  return CBlockDecoder::GetAstcFormat( 6, 5 );
        case Ogre::PF_ASTC_RGBA_6X6_LDR:  return CBlockDecoder::GetAstcFormat( 6, 6 );
        case Ogre::PF_ASTC_RGBA_8X5_LDR:  return CBlockDecoder::GetAstcFormat( 8, 5 );
        case Ogre::PF_ASTC_RGBA_8X6_LDR:  return CBlockDecoder::GetAstcFormat( 8, 6 );
        case Ogre::PF_ASTC_RGBA_8X8_LDR:  return CBlockDecoder::GetAstcFormat( 8, 8 );
        case Ogre::PF_ASTC_RGBA_10X5_LDR:  return CBlockDecoder::GetAstcFormat( 10, 5 );
        case Ogre::PF_ASTC_RGBA_10X6_LDR:  return CBlockDecoder::GetAstcFormat( 10, 6 );
        case Ogre::PF_ASTC_RGBA_10X8_LDR:  return CBlockDecoder::GetAstcFormat( 10, 8 );
        case Ogre::PF_ASTC_RGBA_10X10_LDR:  return CBlockDecoder::GetAstcFormat( 10, 10 );
        case Ogre::PF_ASTC_RGBA_12X10_LDR:  return CBlockDecoder::GetAstcFormat( 12, 10 );
        case Ogre::PF_ASTC_RGBA_12X12_LDR:  return CBlockDecoder::GetAstcFormat( 12, 12 );
        default:                    return Ogre::PixelUtil::isCompressed( format ) ? STAGEBLOCKFORMAT_OTHER : STAGEBLOCKFORMAT_NONE;
    }
}

/** The facts of an Ogre image */
void
SetFacts( const Ogre::Image& ogreImage, CStageDecodedImage& image )
{
    const Ogre::PixelFormat format = ogreImage.getFormat();
    const EStageBlockFormat blockFormat = ToBlockFormat( format );
    image.SetFormatName( CORE::CString( Ogre::PixelUtil::getFormatName( format ) ) );
    image.SetSize( (UInt32) ogreImage.getWidth(), (UInt32) ogreImage.getHeight() );
    image.SetDepth( (UInt32) ogreImage.getDepth() );
    image.SetMipLevelCount( (UInt32) ogreImage.getNumMipmaps() + 1 );
    image.SetFaceCount( (UInt32) ogreImage.getNumFaces() );
    image.SetCube( ogreImage.hasFlag( Ogre::IF_CUBEMAP ) );
    image.SetMemoryBytes( (UInt64) ogreImage.getSize() );
    image.SetCompressed( Ogre::PixelUtil::isCompressed( format ) );
    image.SetHasAlpha( Ogre::PixelUtil::hasAlpha( format ) );
    if ( STAGEBLOCKFORMAT_NONE != blockFormat )
        image.SetBlocks( blockFormat, (UInt32) ogreImage.getWidth(), (UInt32) ogreImage.getHeight(), GUCEF_NULL, 0 );
}

/**
 *  The pictures of an Ogre image: every mip level of every face, or of the first face only with the slices of a 3D picture as
 *  frames. 'problem' says why there are none for a picture that has facts only; false then. True with an empty 'problem' when
 *  the block decoder refused the data
 */
bool
ConvertAllPictures( const Ogre::Image& ogreImage, CStageDecodedImage& image, CORE::CString& problem )
{
    try
    {
        IMAGE::CImage::TFrameList frames;
        const bool slices = !image.IsCube() && image.GetDepth() > 1;
        const UInt32 frameCount = slices ? image.GetDepth() : image.GetFaceCount();
        for ( UInt32 f=0; f<frameCount; ++f )
        {
            IMAGE::CImage::TMipMapList levels;
            const UInt32 levelCount = slices ? 1 : image.GetMipLevelCount();
            for ( UInt32 m=0; m<levelCount; ++m )
            {
                Ogre::PixelBox source = ogreImage.getPixelBox( slices ? 0 : f, m );
                if ( slices )
                    source = source.getSubVolume( Ogre::Box( 0, 0, f, source.getWidth(), source.getHeight(), f+1 ) );
                IMAGE::TPixelMapPtr map;
                if ( !COgreStageImageDecoder::ConvertPixelBox( source, map, problem ) )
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

/** The first picture of an Ogre image: level 0 of the first face, of the first slice for a 3D picture */
bool
ConvertFirstPicture( const Ogre::Image& ogreImage, CStageDecodedImage& image, CORE::CString& problem )
{
    try
    {
        Ogre::PixelBox box = ogreImage.getPixelBox( 0, 0 );
        if ( box.getDepth() > 1 )
            box = box.getSubVolume( Ogre::Box( 0, 0, 0, box.getWidth(), box.getHeight(), 1 ) );
        IMAGE::TPixelMapPtr map;
        if ( !COgreStageImageDecoder::ConvertPixelBox( box, map, problem ) )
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageImageDecoder::COgreStageImageDecoder( void )
    : CIStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageImageDecoder::~COgreStageImageDecoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageImageDecoder&
COgreStageImageDecoder::GetDefault( void )
{GUCEF_TRACE;

    static COgreStageImageDecoder defaultDecoder;
    return defaultDecoder;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageImageDecoder::ConvertPixelBox( const Ogre::PixelBox& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const UInt32 width = (UInt32) source.getWidth();
    const UInt32 height = (UInt32) source.getHeight();
    if ( !FitsPixelMap( width, height, problem ) )
        return false;
    const bool compressed = Ogre::PixelUtil::isCompressed( source.format );
    const EStageBlockFormat blockFormat = ToBlockFormat( source.format );
    if ( compressed && !CBlockDecoder::CanDecode( blockFormat ) )
    {
        problem = "The format " + CORE::CString( Ogre::PixelUtil::getFormatName( source.format ) ) + " is not decoded";
        return false;
    }
    try
    {
        IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        if ( compressed )
        {
            if ( !CBlockDecoder::Decode( blockFormat, source.data, width, height, static_cast< UInt8* >( map->GetDataPtr() ) ) )
                return false;
        }
        else
        {
            Ogre::PixelBox target( width, height, 1, Ogre::PF_BYTE_RGBA, map->GetDataPtr() );
            Ogre::PixelUtil::bulkPixelConversion( source, target );
        }
        rgba = map;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "The pixels cannot be converted: " + CORE::CString( e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageImageDecoder::Read( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    return Decode( vfsPath, false, image, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageImageDecoder::ReadFirstPicture( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    return Decode( vfsPath, true, image, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageImageDecoder::Decode( const CORE::CString& vfsPath, bool firstPictureOnly, CStageDecodedImage& image, CORE::CString& problem )
{GUCEF_TRACE;

    image.Clear();
    problem.Clear();
    CORE::CDynamicBuffer data;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, vfsPath, "rb" ) || 0 == data.GetDataSize() )
    {
        problem = "The file cannot be read";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageImageDecoder: " << vfsPath << " cannot be read" );
        return false;
    }

    const CORE::CString extension = CAssetTypeResolver::GetExtension( vfsPath );
    Ogre::Image ogreImage;
    bool loaded = false;
    try
    {
        Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( data.GetBufferPtr(), data.GetDataSize(), false, true ) );
        ogreImage.load( stream, extension.STL_String() );
        loaded = true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COgreStageImageDecoder: Ogre has no decoder for " << vfsPath << " (" << e.getDescription() << "), trying the image codecs of gucefIMAGE" );
    }

    if ( loaded )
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
        ConvertAllPictures( ogreImage, image, problem );
        return true;
    }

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
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageImageDecoder: No image codec of Ogre or gucefIMAGE reads " << vfsPath );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
