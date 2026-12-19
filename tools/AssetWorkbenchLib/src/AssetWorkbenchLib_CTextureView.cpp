/*
 *  AssetWorkbenchLib: the texture view: a picture of any format Ogre or gucefIMAGE reads, as an image for the image view and the facts for the inspector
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

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CBLOCKDECODER_H
#include "AssetWorkbenchLib_CBlockDecoder.h"
#define ASSETWORKBENCHLIB_CBLOCKDECODER_H
#endif /* ASSETWORKBENCHLIB_CBLOCKDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#include "AssetWorkbenchLib_CTextureView.h"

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

CTextureView::SInfo::SInfo( void )
    : path()
    , formatName()
    , width( 0 )
    , height( 0 )
    , depth( 1 )
    , mipLevels( 0 )
    , faces( 1 )
    , memoryBytes( 0 )
    , isCompressed( false )
    , hasAlpha( false )
    , isCube( false )
    , displayable( false )
    , note()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureView::CTextureView( void )
    : m_info()
    , m_image()
    , m_loaded( false )
    , m_hasImage( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTextureView::~CTextureView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextureView::Unload( void )
{GUCEF_TRACE;

    m_image.Assign( IMAGE::CImage::TFrameList() );
    m_info = SInfo();
    m_loaded = false;
    m_hasImage = false;
}

/*-------------------------------------------------------------------------*/

void
CTextureView::Adopt( const CTextureView& loaded )
{GUCEF_TRACE;

    Unload();
    m_info = loaded.m_info;
    IMAGE::CImage::TFrameList frames;
    for ( UInt32 i=0; i<loaded.m_image.GetFrameCount(); ++i )
        frames.push_back( loaded.m_image.GetFrame( i ) );
    m_image.Assign( frames );
    m_loaded = loaded.m_loaded;
    m_hasImage = loaded.m_hasImage;
}

/*-------------------------------------------------------------------------*/

bool
CTextureView::IsLoaded( void ) const
{GUCEF_TRACE;

    return m_loaded;
}

/*-------------------------------------------------------------------------*/

IMAGE::CImage*
CTextureView::GetImage( void )
{GUCEF_TRACE;

    return m_hasImage ? &m_image : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CTextureView::SInfo&
CTextureView::GetInfo( void ) const
{GUCEF_TRACE;

    return m_info;
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
CTextureView::GetFirstPixelMap( void ) const
{GUCEF_TRACE;

    if ( !m_hasImage || 0 == m_image.GetFrameCount() || 0 == m_image.GetMipmapLevels( 0 ) )
        return IMAGE::TPixelMapPtr();
    return m_image.GetPixelMap( 0, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CTextureView::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    return Load( CWorkbenchGlobal::GetDefaultImageDecoder(), vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CTextureView::Load( CIStageImageDecoder& decoder, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    Unload();
    m_info.path = vfsPath;

    CStageDecodedImage decoded;
    CORE::CString problem;
    if ( !decoder.Read( vfsPath, decoded, problem ) )
    {
        m_info.note = problem;
        return false;
    }
    return Convert( decoded, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTextureView::SetDecoded( const CStageDecodedImage& decoded, const CORE::CString& problem, const CORE::CString& name )
{GUCEF_TRACE;

    Unload();
    m_info.path = name;
    return Convert( decoded, problem );
}

/*-------------------------------------------------------------------------*/

bool
CTextureView::Convert( const CStageDecodedImage& decoded, const CORE::CString& problem )
{GUCEF_TRACE;

    m_info.formatName = decoded.GetFormatName();
    m_info.width = decoded.GetWidth();
    m_info.height = decoded.GetHeight();
    m_info.depth = decoded.GetDepth();
    m_info.mipLevels = decoded.GetMipLevelCount();
    m_info.faces = decoded.GetFaceCount();
    m_info.isCube = decoded.IsCube();
    m_info.memoryBytes = decoded.GetMemoryBytes();
    m_info.isCompressed = decoded.IsCompressed();
    m_info.hasAlpha = decoded.HasAlpha();
    m_loaded = true;

    if ( decoded.MakeImage( m_image ) )
    {
        m_hasImage = true;
        m_info.displayable = true;
        return true;
    }

    // the facts are known, the pixels are not: the decoder says why, or the block format is one that is not decoded
    if ( !problem.IsNULLOrEmpty() )
    {
        m_info.note = problem;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTextureView: " << m_info.path << ": " << m_info.note );
        return true;
    }
    if ( m_info.isCompressed )
    {
        if ( !CBlockDecoder::CanDecode( decoded.GetBlockFormat() ) )
        {
            m_info.note = "The format " + m_info.formatName + " is not decoded for display";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CTextureView: " << m_info.path << ": " << m_info.note );
            return true;
        }

        // blocks of the first level only, as a decoder that does not decode them hands them over
        if ( !decoded.GetBlocks().empty() )
        {
            IMAGE::TPixelMapPtr map;
            CORE::CString blockProblem;
            if ( CWorkbenchImageReader::DecodeBlocks( decoded, map, blockProblem ) )
            {
                IMAGE::CImage::TMipMapList levels;
                levels.push_back( map );
                IMAGE::CImage::TFrameList frames;
                frames.push_back( levels );
                m_image.Assign( frames );
                m_hasImage = true;
                m_info.displayable = true;
            }
            else if ( !blockProblem.IsNULLOrEmpty() )
            {
                m_info.note = blockProblem;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTextureView: " << m_info.path << ": " << m_info.note );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextureView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    // a source picture is an Image, GPU-ready data a Texture: only a texture has the mip levels, faces and compression to show
    const bool isTexture = ASSETCONVERTER::ASSETKIND_TEXTURE == CAssetTypeResolver::GetKind( m_info.path );
    root.SetName( isTexture ? "Texture" : "Image" );
    root.SetAttribute( "Name", m_info.path );
    CORE::CDataNode* image = root.AddChild( "Picture" );
    image->SetAttribute( "Format", m_info.formatName );
    image->SetAttribute( "Width", CORE::UInt32ToString( m_info.width ) );
    image->SetAttribute( "Height", CORE::UInt32ToString( m_info.height ) );
    if ( m_info.depth > 1 )
        image->SetAttribute( "Depth", CORE::UInt32ToString( m_info.depth ) );
    if ( isTexture )
    {
        image->SetAttribute( "MipLevels", CORE::UInt32ToString( m_info.mipLevels ) );
        image->SetAttribute( "Faces", CORE::UInt32ToString( m_info.faces ) );
    }
    image->SetAttribute( "Memory", CMeshInspector::FormatByteCount( m_info.memoryBytes ) );
    if ( isTexture )
    {
        image->SetAttribute( "Compressed", m_info.isCompressed ? "yes" : "no" );
    }
    image->SetAttribute( "Alpha", m_info.hasAlpha ? "yes" : "no" );
    if ( isTexture )
        image->SetAttribute( "Cube", m_info.isCube ? "yes" : "no" );
    if ( !m_info.note.IsNULLOrEmpty() )
        image->SetAttribute( "Note", m_info.note );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
