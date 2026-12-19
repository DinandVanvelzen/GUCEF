/*
 *  AssetWorkbenchLib: a picture of the VFS, read through the image decoder of a stage backend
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_CBLOCKDECODER_H
#include "AssetWorkbenchLib_CBlockDecoder.h"
#define ASSETWORKBENCHLIB_CBLOCKDECODER_H
#endif /* ASSETWORKBENCHLIB_CBLOCKDECODER_H ? */

#include "AssetWorkbenchLib_CWorkbenchImageReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The mounts this process made to read a file of the disk are numbered */
MT::CTAtomic< UInt32 > g_mountCounter;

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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ReadPixelMap( const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    return ReadPixelMap( CWorkbenchGlobal::GetDefaultImageDecoder(), vfsPath, rgba, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ReadPixelMap( CIStageImageDecoder& decoder, const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    rgba.Unlink();
    CStageDecodedImage decoded;
    if ( !decoder.ReadFirstPicture( vfsPath, decoded, problem ) )
        return false;
    return GetFirstPixelMap( decoded, rgba, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ReadPixelMapOfBuffer( CORE::CDynamicBuffer& data, const CORE::CString& extension, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    rgba.Unlink();
    problem.Clear();
    IMAGE::CImage image;
    CORE::CDynamicBufferAccess access( data );
    if ( !image.Load( access, extension ) || 0 == image.GetFrameCount() || 0 == image.GetMipmapLevels( 0 ) )
    {
        problem = "No codec reads this picture";
        return false;
    }
    return ConvertToRgba8( *image.GetPixelMap( 0, 0 ), rgba, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::GetFirstPixelMap( const CStageDecodedImage& decoded, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    rgba.Unlink();
    problem.Clear();
    if ( decoded.HasFrames() )
    {
        const IMAGE::CImage::TFrameList& frames = decoded.GetFrames();
        if ( !frames[ 0 ].empty() && !frames[ 0 ][ 0 ].IsNULL() )
        {
            const IMAGE::TPixelMapPtr& first = frames[ 0 ][ 0 ];
            if ( IMAGE::PSF_RGBA == first->GetPixelStorageFormat() && DATATYPE_UINT8 == first->GetPixelComponentDataType() )
            {
                rgba = first;
                return true;
            }
            return ConvertToRgba8( *first, rgba, problem );
        }
    }
    return DecodeBlocks( decoded, rgba, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::DecodeBlocks( const CStageDecodedImage& decoded, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    rgba.Unlink();
    problem.Clear();
    const EStageBlockFormat format = decoded.GetBlockFormat();
    if ( decoded.IsCompressed() && !CBlockDecoder::CanDecode( format ) )
    {
        problem = "The format " + decoded.GetFormatName() + " is not decoded";
        return false;
    }
    const UInt32 width = decoded.GetBlockWidth();
    const UInt32 height = decoded.GetBlockHeight();
    if ( !CBlockDecoder::CanDecode( format ) || decoded.GetBlocks().size() < CBlockDecoder::GetBlocksSize( format, width, height ) )
    {
        problem = "The compressed data of the picture cannot be decoded";
        return false;
    }
    if ( !FitsPixelMap( width, height, problem ) )
        return false;
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    if ( !CBlockDecoder::Decode( format, &decoded.GetBlocks()[ 0 ], width, height, static_cast< UInt8* >( map->GetDataPtr() ) ) )
    {
        problem = "The compressed data of the picture cannot be decoded";
        return false;
    }
    rgba = map;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ConvertToRgba8( const IMAGE::CPixelMap& source, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const UInt32 width = source.GetWidthInPixels();
    const UInt32 height = source.GetHeightInPixels();
    if ( !FitsPixelMap( width, height, problem ) )
        return false;
    const bool alpha = IMAGE::CPixelMapChannelAccess::GetAlphaChannelIndex( source.GetPixelStorageFormat() ) >= 0;
    IMAGE::TPixelMapPtr swizzled;
    if ( IMAGE::CPixelMapChannelAccess::IsHueBased( source.GetPixelStorageFormat() ) ||
         !IMAGE::CChannelOperations::Swizzle( source, CORE::CString( alpha ? "RGBA" : "RGB1" ), swizzled ) )
    {
        problem = "The pixel format of the picture is not one of colour or grey values";
        return false;
    }
    if ( DATATYPE_UINT8 == swizzled->GetPixelComponentDataType() )
    {
        rgba = swizzled;
        return true;
    }
    IMAGE::CPixelMapChannelAccess::TFloatVector values;
    if ( !IMAGE::CPixelMapChannelAccess::Read( *swizzled, values ) || values.size() != (size_t) width * height * 4 )
    {
        problem = "The values of the picture cannot be read";
        return false;
    }
    IMAGE::TPixelMapPtr bytes( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* target = static_cast< UInt8* >( bytes->GetDataPtr() );
    for ( size_t i=0; i<values.size(); ++i )
    {
        const Float32 value = values[ i ] > 0.0f ? ( values[ i ] < 1.0f ? values[ i ] : 1.0f ) : 0.0f;
        target[ i ] = (UInt8) ( value * 255.0f + 0.5f );
    }
    rgba = bytes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ReadPixelMapOfPath( const CORE::CString& path, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    return ReadPixelMapOfPath( CWorkbenchGlobal::GetDefaultImageDecoder(), path, rgba, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ReadPixelMapOfPath( CIStageImageDecoder& decoder, const CORE::CString& path, IMAGE::TPixelMapPtr& rgba, CORE::CString& problem )
{GUCEF_TRACE;

    rgba.Unlink();
    problem.Clear();
    CORE::CString vfsPath;
    if ( ResolveVfsPath( path, vfsPath ) )
        return ReadPixelMap( decoder, vfsPath, rgba, problem );

    const CORE::CString file = CAssetMounter::NormalizeDiskPath( path );
    if ( !CORE::FileExists( file ) )
    {
        problem = "There is no such file in the virtual file system or on the disk";
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString number = CORE::UInt32ToString( g_mountCounter.FetchAdd( 1 ) + 1 );
    const CORE::CString mountName = "AssetWorkbench/PictureFolder/" + number;
    const CORE::CString mountPoint = "assetworkbench-picture-folder/" + number;
    if ( !vfs.AddRoot( CORE::StripFilename( file ), mountName, false, false, mountPoint ) )
    {
        problem = "The folder of the file cannot be mounted: " + vfs.GetLastMountFailureReason();
        return false;
    }
    const bool read = ReadPixelMap( decoder, mountPoint + "/" + CORE::ExtractFilename( file ), rgba, problem );
    vfs.UnmountArchiveByName( mountName );
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchImageReader::ResolveVfsPath( const CORE::CString& path, CORE::CString& vfsPath )
{GUCEF_TRACE;

    vfsPath.Clear();
    if ( path.IsNULLOrEmpty() )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( path ) )
    {
        vfsPath = path;
        return true;
    }
    CORE::CString mapped;
    if ( !vfs.TryGetVfsPathForFileSystemPath( path, mapped, true ) )
        return false;
    // the mapping is a directory form of the path: the file is that without the separator at its end
    while ( !mapped.IsNULLOrEmpty() && '/' == mapped[ mapped.Length()-1 ] )
        mapped = mapped.CutChars( 1, false );
    if ( !vfs.FileExists( mapped ) )
        return false;
    vfsPath = mapped;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
