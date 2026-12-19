/*
 *  AssetWorkbenchLib: the files of a photo of the photobooth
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CDDSIMAGECODEC_H
#include "gucefIMAGE_CDdsImageCodec.h"
#define GUCEF_IMAGE_CDDSIMAGECODEC_H
#endif /* GUCEF_IMAGE_CDDSIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CKTX2IMAGECODEC_H
#include "gucefIMAGE_CKtx2ImageCodec.h"
#define GUCEF_IMAGE_CKTX2IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX2IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CMIPLEVELFILESET_H
#include "gucefIMAGE_CMipLevelFileSet.h"
#define GUCEF_IMAGE_CMIPLEVELFILESET_H
#endif /* GUCEF_IMAGE_CMIPLEVELFILESET_H ? */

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

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOFILENAMER_H
#include "AssetWorkbenchLib_CPhotoFileNamer.h"
#define ASSETWORKBENCHLIB_CPHOTOFILENAMER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOFILENAMER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#include "AssetWorkbenchLib_CPhotoboothControl.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H ? */

#include "AssetWorkbenchLib_CPhotoOutputWriter.h"

#ifndef ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H
#include "AssetWorkbenchLib_CPhotoAnimationWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOANIMATIONWRITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPhotoOutputWriter::DefaultFolderName = "AssetWorkbench Photobooth";
const UInt32 CPhotoOutputWriter::MaxNameAttempts;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ColourSpaceSrgb = "srgb";
const char* const AlphaModeStraight = "straight";
const char* const AlphaModeOpaque = "opaque";

/** The mounts this process made for output folders are numbered */
MT::CTAtomic< UInt32 > g_mountCounter;

bool
IsAbsoluteDiskPath( const CORE::CString& path )
{
    const char* text = path.C_String();
    return '/' == text[ 0 ] || ( '\0' != text[ 0 ] && ':' == text[ 1 ] );
}

/** The image of one frame with these levels and the meta-data that the containers state */
void
MakeImage( const IMAGE::CImage::TMipMapList& levels, bool alpha, IMAGE::CImage& image )
{
    image.Assign( levels );
    image.GetMetaData().Set( "colourSpace", CORE::CVariant( CORE::CString( ColourSpaceSrgb ) ) );
    image.GetMetaData().Set( "alphaMode", CORE::CVariant( CORE::CString( alpha ? AlphaModeStraight : AlphaModeOpaque ) ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoOutputWriter::CPhotoOutputWriter( void )
    : m_vfsFolder()
    , m_nativeFolder()
    , m_mountName()
    , m_control( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoOutputWriter::~CPhotoOutputWriter()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::GetDefaultFolder( CORE::CString& nativeFolder )
{GUCEF_TRACE;

    CORE::CString pictures;
    if ( !CORE::TryResolveSpecialDir( CORE::SPECIALDIR_MY_PICTURES_DIR, pictures ) || pictures.IsNULLOrEmpty() )
        return false;
    nativeFolder = CORE::CombinePath( pictures, DefaultFolderName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoOutputWriter::Close( void )
{GUCEF_TRACE;

    if ( !m_mountName.IsNULLOrEmpty() )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_mountName );
    m_mountName.Clear();
    m_vfsFolder.Clear();
    m_nativeFolder.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::IsOpen( void ) const
{GUCEF_TRACE;

    return !m_vfsFolder.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoOutputWriter::GetVfsFolder( void ) const
{GUCEF_TRACE;

    return m_vfsFolder;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoOutputWriter::GetNativeFolder( void ) const
{GUCEF_TRACE;

    return m_nativeFolder;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoOutputWriter::GetFilePath( const CORE::CString& fileName ) const
{GUCEF_TRACE;

    CORE::CString path = m_vfsFolder;
    path += "/";
    path += fileName;
    return path;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::TryWriteable( CORE::CString& problem ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( m_vfsFolder ) && !vfs.CreateDir( m_vfsFolder ) )
    {
        problem = "The output folder " + m_nativeFolder + " cannot be made";
        return false;
    }
    const CORE::CString probe = GetFilePath( ".photobooth-write-test-" + CORE::UInt64ToString( MT::PrecisionTickCount() ) );
    CORE::CDynamicBuffer data;
    data.CopyFrom( 1, "p" );
    if ( !vfs.StoreAsFileAtomically( probe, data, false ) )
    {
        problem = "The output folder " + m_nativeFolder + " cannot be written";
        return false;
    }
    vfs.DeleteFile( probe, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::Open( const CORE::CString& nativeFolder, CORE::CString& problem )
{GUCEF_TRACE;

    Close();
    problem.Clear();
    CORE::CString folder = nativeFolder;
    if ( folder.IsNULLOrEmpty() && !GetDefaultFolder( folder ) )
    {
        problem = "The system has no folder of pictures: an output folder has to be chosen";
        return false;
    }
    folder = CAssetMounter::NormalizeDiskPath( folder );
    if ( !IsAbsoluteDiskPath( folder ) )
    {
        problem = "The output folder " + folder + " is not a full path";
        return false;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString mapped, native;
    if ( vfs.TryGetVfsPathForFileSystemPath( folder, mapped, true ) )
    {
        while ( !mapped.IsNULLOrEmpty() && '/' == mapped[ mapped.Length()-1 ] )
            mapped = mapped.CutChars( 1, false );
        // a writeable mount that is the folder itself: the mapping of the VFS is by the start of paths
        if ( !mapped.IsNULLOrEmpty() && vfs.GetNativePath( mapped + "/", native, true ) && CAssetMounter::NormalizeDiskPath( native ) == folder )
        {
            m_vfsFolder = mapped;
            m_nativeFolder = folder;
            if ( TryWriteable( problem ) )
                return true;
            // a mount that does not take the files, a read only volume root for example: the folder gets a mount of its own
            Close();
            problem.Clear();
        }
    }

    // no mount takes the folder: it gets one of its own, which needs the folder to be there
    if ( !CORE::DirExists( folder ) && !CORE::CreateDirs( folder ) )
    {
        problem = "The output folder " + folder + " cannot be made";
        return false;
    }
    const CORE::CString number = CORE::UInt32ToString( g_mountCounter.FetchAdd( 1 ) + 1 );
    const CORE::CString mountName = "AssetWorkbench/PhotoOutput/" + number;
    const CORE::CString mountPoint = "assetworkbench-photo-output/" + number;
    if ( !vfs.AddRoot( folder, mountName, true, false, mountPoint ) )
    {
        problem = "The output folder " + folder + " cannot be mounted: " + vfs.GetLastMountFailureReason();
        return false;
    }
    m_mountName = mountName;
    m_vfsFolder = mountPoint;
    m_nativeFolder = folder;
    if ( TryWriteable( problem ) )
        return true;
    Close();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::Store( const CORE::CString& fileName, const CORE::CDynamicBuffer& data, CPhotoboothResult& result )
{GUCEF_TRACE;

    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( GetFilePath( fileName ), data, false ) )
    {
        result.problem = "The file " + fileName + " cannot be written into " + m_nativeFolder + " (or it is there already)";
        return false;
    }
    result.AddFile( fileName, data.GetDataSize() );
    if ( GUCEF_NULL != m_control )
        m_control->NoteFileWritten();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::StoreFirst( const CORE::CString& prefix, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result )
{GUCEF_TRACE;

    // from here on the shot is written completely: a cancel is honoured only before this
    if ( GUCEF_NULL != m_control && !m_control->TryBeginWriting() )
    {
        result.problem = "Cancelled: no file was written";
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    UInt64 number = CPhotoFileNamer::GetNextNumberInFolder( m_vfsFolder, prefix );
    for ( UInt32 attempt=0; attempt<MaxNameAttempts; ++attempt, ++number )
    {
        const CORE::CString base = CPhotoFileNamer::MakeBaseName( prefix, number );
        const CORE::CString path = GetFilePath( base + suffix );
        if ( vfs.StoreAsFileAtomically( path, data, false ) )
        {
            result.baseName = base;
            result.AddFile( base + suffix, data.GetDataSize() );
            if ( GUCEF_NULL != m_control )
                m_control->NoteFileWritten();
            return true;
        }
        if ( !vfs.FileExists( path ) && !vfs.DirExists( path ) )
        {
            result.problem = "The file " + base + suffix + " cannot be written into " + m_nativeFolder;
            return false;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoOutputWriter: The name " << base << suffix << " is taken, trying the next number" );
    }
    result.problem = "No free file name was found in " + m_nativeFolder + " after " + CORE::UInt32ToString( MaxNameAttempts ) + " attempts";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::StoreShotFile( const CORE::CString& prefix, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result )
{GUCEF_TRACE;

    if ( result.baseName.IsNULLOrEmpty() )
        return StoreFirst( prefix, suffix, data, result );
    return Store( result.baseName + suffix, data, result );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::MakeLevels( const CPhotoboothSettings& settings, const CPhotoboothResult& result, IMAGE::CImage::TMipMapList& levels, CORE::CString& problem )
{GUCEF_TRACE;

    levels.clear();
    levels.push_back( result.picture );
    if ( !settings.mipsEnabled || !( settings.mipPngPerLevel || settings.mipGupImg || settings.mipDds || settings.mipKtx2 ) )
        return true;
    IMAGE::CMipChainGenerator::TPixelMapPtrVector chain;
    if ( !IMAGE::CMipChainGenerator::Generate( *result.picture, settings.mipChain, chain ) || chain.empty() )
    {
        problem = "The mip levels of the photo cannot be made";
        return false;
    }
    const bool dilate = settings.dilateColour && result.picture->GetHasAlpha();
    for ( size_t i=1; i<chain.size(); ++i )
    {
        if ( dilate && !IMAGE::CChannelOperations::DilateColour( *chain[ i ], 0 ) )
        {
            problem = "The colour of the transparent pixels of mip level " + CORE::UInt32ToString( (UInt32) i ) + " cannot be dilated";
            return false;
        }
        levels.push_back( chain[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::EncodeJson( const CORE::CDataNode& tree, CORE::CDynamicBuffer& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    json.Clear( true );
    CORE::CDynamicBufferAccess access( json );
    return codec->StoreDataTree( &tree, &access ) && json.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

void
CPhotoOutputWriter::MakeSidecarHead( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothResult& result, CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    sidecar.SetNodeType( GUCEF_DATATYPE_OBJECT );
    sidecar.SetAttribute( "photobooth", (UInt32) 1 );
    sidecar.SetAttribute( "model", modelPath );
    sidecar.SetAttribute( "cookTarget", result.cookTarget );
    sidecar.SetAttribute( "renderer", result.renderer );
    CPhotoboothSettings used( settings );
    used.lightRigName = result.lightRig.name;
    used.hasInlineLightRig = false;     // the rig is in the sidecar beside the settings
    used.SaveConfig( *sidecar.AddChild( "settings", GUCEF_DATATYPE_OBJECT ) );
    CORE::CDataNode* rig = sidecar.AddChild( "lightRig", GUCEF_DATATYPE_OBJECT );
    result.lightRig.SaveConfig( *rig->AddChild( CStageLightRig::RigNodeName, GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

void
CPhotoOutputWriter::MakeSidecar( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothResult& result, CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    const CORE::CString& base = result.baseName;
    const UInt32 width = result.picture->GetWidthInPixels();
    const UInt32 height = result.picture->GetHeightInPixels();
    const bool alpha = result.picture->GetHasAlpha();
    const bool mips = settings.mipsEnabled;
    CORE::CString mainFile = result.mainFile;

    MakeSidecarHead( settings, modelPath, result, sidecar );

    CORE::CDataNode* image = sidecar.AddChild( "image", GUCEF_DATATYPE_OBJECT );
    image->SetAttribute( "file", mainFile );
    image->SetAttribute( "width", width );
    image->SetAttribute( "height", height );
    image->SetAttribute( "colourSpace", CORE::CString( ColourSpaceSrgb ) );
    image->SetAttribute( "alphaMode", CORE::CString( alpha ? AlphaModeStraight : AlphaModeOpaque ) );
    image->SetAttribute( "channels", CORE::CString( alpha ? "rgba" : "rgb" ) );

    if ( settings.separateMask )
        sidecar.SetAttribute( "mask", base + CPhotoFileNamer::MaskSuffix );
    if ( result.hasPivot )
    {
        CORE::CDataNode* pivot = sidecar.AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
        pivot->SetAttribute( "x", result.pivotX );
        pivot->SetAttribute( "y", result.pivotY );
    }
    CORE::CDataNode* bounds = sidecar.AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
    bounds->SetAttribute( "x", result.boundsX );
    bounds->SetAttribute( "y", result.boundsY );
    bounds->SetAttribute( "width", result.boundsWidth );
    bounds->SetAttribute( "height", result.boundsHeight );

    if ( mips && ( settings.mipPngPerLevel || settings.mipGupImg || settings.mipDds || settings.mipKtx2 ) )
    {
        CORE::CDataNode* files = sidecar.AddChild( "mips", GUCEF_DATATYPE_OBJECT );
        if ( settings.mipPngPerLevel )
            files->SetAttribute( "index", IMAGE::CMipLevelFileSet::GetIndexFileName( base ) );
        if ( settings.mipGupImg )
            files->SetAttribute( "gupimg", base + CPhotoFileNamer::GupImgSuffix );
        if ( settings.mipDds )
            files->SetAttribute( "dds", base + CPhotoFileNamer::DdsSuffix );
        if ( settings.mipKtx2 )
            files->SetAttribute( "ktx2", base + CPhotoFileNamer::Ktx2Suffix );
    }

    CORE::CDataNode* frames = sidecar.AddChild( "frames", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* frame = frames->AddChild( "frame", GUCEF_DATATYPE_OBJECT );
    frame->SetAttribute( "file", mainFile );
    frame->SetAttribute( "x", (UInt32) 0 );
    frame->SetAttribute( "y", (UInt32) 0 );
    frame->SetAttribute( "width", width );
    frame->SetAttribute( "height", height );
    if ( result.hasPivot )
    {
        CORE::CDataNode* pivot = frame->AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
        pivot->SetAttribute( "x", result.pivotX );
        pivot->SetAttribute( "y", result.pivotY );
    }

    CORE::CDataNode* statistics = sidecar.AddChild( "statistics", GUCEF_DATATYPE_OBJECT );
    statistics->SetAttribute( "tiles", result.tiles );
    statistics->SetAttribute( "renderMs", result.renderMs );
    statistics->SetAttribute( "processMs", result.processMs );
    statistics->SetAttribute( "glowPixelsDropped", settings.keepGlow ? (UInt32) 0 : result.glowPixels );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::WriteShot( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result )
{GUCEF_TRACE;

    // a PNG per level has the picture as its level 0
    const bool mips = settings.mipsEnabled;
    const bool writePng = settings.png || ( mips && settings.mipPngPerLevel );
    if ( !writePng && !settings.separateMask && !( mips && ( settings.mipGupImg || settings.mipDds || settings.mipKtx2 ) ) )
    {
        result.problem = "The settings ask for no picture file";
        return false;
    }
    if ( settings.separateMask && result.coverage.IsNULL() )
    {
        result.problem = "The photo has no coverage for the mask: it was not taken with a separate mask";
        return false;
    }
    IMAGE::CImage::TMipMapList levels;
    if ( !MakeLevels( settings, result, levels, result.problem ) )
        return false;
    const bool alpha = result.picture->GetHasAlpha();
    const CORE::CString prefix = CPhotoFileNamer::MakePrefix( modelPath, result.lightRig.name );

    CORE::CDynamicBuffer data;
    if ( writePng )
    {
        if ( !IMAGE::CPngImageCodec::EncodePixelMap( *result.picture, data, result.problem ) || !StoreFirst( prefix, CPhotoFileNamer::MainSuffix, data, result ) )
            return false;
        result.mainFile = result.baseName + CPhotoFileNamer::MainSuffix;
    }

    // every other file has the base name that the first one took; the first one takes it when there is no PNG
    if ( settings.separateMask )
    {
        if ( !IMAGE::CPngImageCodec::EncodePixelMap( *result.coverage, data, result.problem ) )
            return false;
        if ( result.baseName.IsNULLOrEmpty() )
        {
            if ( !StoreFirst( prefix, CPhotoFileNamer::MaskSuffix, data, result ) )
                return false;
            result.mainFile = result.baseName + CPhotoFileNamer::MaskSuffix;
        }
        else
        if ( !Store( result.baseName + CPhotoFileNamer::MaskSuffix, data, result ) )
            return false;
    }

    if ( mips && settings.mipPngPerLevel )
    {
        IMAGE::CImage image;
        MakeImage( levels, alpha, image );
        IMAGE::CMipLevelFileSet::TNamedBufferVector files;
        CORE::CDataNode index;
        if ( !IMAGE::CMipLevelFileSet::Encode( image, result.baseName, files, index ) )
        {
            result.problem = "The PNG files of the mip levels cannot be made";
            return false;
        }
        for ( size_t i=0; i<files.size(); ++i )
            if ( !Store( files[ i ].name, files[ i ].data, result ) )
                return false;
        if ( !EncodeJson( index, data ) )
        {
            result.problem = "The index of the mip levels cannot be written as JSON: is there a codec for it";
            return false;
        }
        if ( !Store( IMAGE::CMipLevelFileSet::GetIndexFileName( result.baseName ), data, result ) )
            return false;
    }

    const CORE::CString suffixes[ 3 ] = { CPhotoFileNamer::GupImgSuffix, CPhotoFileNamer::DdsSuffix, CPhotoFileNamer::Ktx2Suffix };
    const bool wanted[ 3 ] = { mips && settings.mipGupImg, mips && settings.mipDds, mips && settings.mipKtx2 };
    for ( UInt32 container=0; container<3; ++container )
    {
        if ( !wanted[ container ] )
            continue;
        // the containers hold RGBA: gupimg stores what it gets, so an opaque photo is given its alpha here
        IMAGE::CImage::TMipMapList stored = levels;
        if ( 0 == container && !alpha )
        {
            for ( size_t i=0; i<stored.size(); ++i )
            {
                IMAGE::TPixelMapPtr rgba;
                if ( !IMAGE::CChannelOperations::Swizzle( *levels[ i ], CORE::CString( "RGB1" ), rgba ) )
                {
                    result.problem = "The mip levels cannot be given an alpha channel";
                    return false;
                }
                stored[ i ] = rgba;
            }
        }
        IMAGE::CImage image;
        MakeImage( stored, alpha, image );
        data.Clear( true );
        bool encoded = false;
        {
            CORE::CDynamicBufferAccess access( data );
            CORE::CValueList params;
            params.Set( "colourSpace", CORE::CString( ColourSpaceSrgb ) );
            if ( 0 == container )
            {
                IMAGE::CGupImgImageCodec codec;
                encoded = codec.Encode( image, access );
            }
            else
            if ( 1 == container )
            {
                params.Set( "alphaMode", CORE::CString( alpha ? AlphaModeStraight : AlphaModeOpaque ) );
                params.Set( IMAGE::CDdsImageCodec::HeaderParamName, settings.ddsLegacyHeader ? IMAGE::CDdsImageCodec::HeaderLegacy : IMAGE::CDdsImageCodec::HeaderDx10 );
                IMAGE::CDdsImageCodec codec;
                encoded = codec.Encode( image, access, params );
            }
            else
            {
                params.Set( "alphaMode", CORE::CString( AlphaModeStraight ) );
                IMAGE::CKtx2ImageCodec codec;
                encoded = codec.Encode( image, access, params );
            }
        }
        if ( !encoded || 0 == data.GetDataSize() )
        {
            result.problem = "The " + suffixes[ container ] + " file of the photo cannot be made";
            return false;
        }
        if ( result.baseName.IsNULLOrEmpty() )
        {
            if ( !StoreFirst( prefix, suffixes[ container ], data, result ) )
                return false;
            result.mainFile = result.baseName + suffixes[ container ];
        }
        else
        if ( !Store( result.baseName + suffixes[ container ], data, result ) )
            return false;
    }

    if ( settings.sidecar )
    {
        CORE::CDataNode sidecar;
        MakeSidecar( settings, modelPath, result, sidecar );
        if ( !EncodeJson( sidecar, data ) )
        {
            result.problem = "The sidecar of the photo cannot be written as JSON: is there a codec for it";
            return false;
        }
        if ( !Store( result.baseName + CPhotoFileNamer::SidecarSuffix, data, result ) )
            return false;
        result.sidecarFile = result.baseName + CPhotoFileNamer::SidecarSuffix;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::Write( const CPhotoboothSettings& settings, const CORE::CString& modelPath, CPhotoboothResult& result, CPhotoboothControl* control )
{GUCEF_TRACE;

    return WriteFiles( settings, modelPath, GUCEF_NULL, result, control );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::Write( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation& animation, CPhotoboothResult& result, CPhotoboothControl* control )
{GUCEF_TRACE;

    return WriteFiles( settings, modelPath, &animation, result, control );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoOutputWriter::WriteFiles( const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation* animation, CPhotoboothResult& result, CPhotoboothControl* control )
{GUCEF_TRACE;

    result.ClearFiles();
    if ( !result.success || result.picture.IsNULL() )
    {
        result.success = false;
        if ( result.problem.IsNULLOrEmpty() )
            result.problem = "There is no photo to write";
        return false;
    }
    if ( !IsOpen() )
    {
        result.success = false;
        result.problem = "The output folder is not open";
        return false;
    }
    result.outputFolder = m_nativeFolder;
    m_control = control;
    const bool written = GUCEF_NULL == animation ? WriteShot( settings, modelPath, result ) : CPhotoAnimationWriter( *this, settings, modelPath, *animation ).Write( result );
    m_control = GUCEF_NULL;
    if ( !written )
    {
        // a shot is there completely or not at all: what was written of it goes again
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        for ( size_t i=0; i<result.files.size(); ++i )
            vfs.DeleteFile( GetFilePath( result.files[ i ].name ), true );
        const CORE::CString problem = result.problem;
        result.ClearFiles();
        result.outputFolder = m_nativeFolder;
        result.success = false;
        result.problem = problem;
        if ( GUCEF_NULL != control && control->IsCancelled() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoOutputWriter: " << problem );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoOutputWriter: " << problem );
        }
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoOutputWriter: " << (UInt32) result.files.size() << " files of " << result.baseName << " written into " << m_nativeFolder );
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
