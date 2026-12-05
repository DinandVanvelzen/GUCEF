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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#include "gucefIMAGE_CTextureContainerSource.h"
#define GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#endif /* GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H ? */

#include "gucefIMAGE_CMipLevelFileSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CMipLevelFileSet::IndexFileNameSuffix = ".mips.json";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** More levels than a side of 32 bits can have: an index that claims more is not valid */
const UInt32 MaxLevels = 33;

/*-------------------------------------------------------------------------*/

/** A name of a file next to the index: not empty, no path */
bool
IsPlainFileName( const CString& name )
{GUCEF_TRACE;

    return !name.IsNULLOrEmpty() && name != "." && name != ".." &&
           name.HasChar( '/' ) < 0 && name.HasChar( '\\' ) < 0;
}

/*-------------------------------------------------------------------------*/

/** The meta-data value of the key, 'fallback' without one */
CString
GetMetaDataText( const CImage& image, const CString& key, const CString& fallback )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( image.GetMetaData().TryGetValue( key, value ) && !value.AsString().IsNULLOrEmpty() )
        return value.AsString();
    return fallback;
}

/*-------------------------------------------------------------------------*/

struct SIndexLevel
{
    bool present;
    CString file;
    UInt32 width;
    UInt32 height;

    SIndexLevel( void ) : present( false ), file(), width( 0 ), height( 0 ) {}
};
typedef GUCEF::vector< SIndexLevel > TIndexLevelVector;

/*-------------------------------------------------------------------------*/

/** The levels of the index in their order, false with the reason in 'problem' */
bool
ReadIndexLevels( const CORE::CDataNode& index, TIndexLevelVector& levels, CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* list = index.FindChild( "levels" );
    if ( GUCEF_NULL == list )
    {
        problem = "the index has no list of levels";
        return false;
    }
    const UInt32 count = list->GetNrOfDirectChildNodes();
    if ( 0 == count || count > MaxLevels )
    {
        problem = "the index lists " + CORE::UInt32ToString( count ) + " levels, which is not a valid number";
        return false;
    }
    levels.clear();
    levels.resize( count );
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        const CORE::CDataNode* entry = *i;
        const UInt32 level = entry->GetAttributeValueOrChildValueByName( "level" ).AsUInt32( GUCEF_UINT32MAX, true );
        if ( level >= count || levels[ level ].present )
        {
            problem = "the levels of the index are not numbered from 0 without gaps";
            return false;
        }
        SIndexLevel& target = levels[ level ];
        target.present = true;
        target.file = entry->GetAttributeValueOrChildValueByName( "file" ).AsString();
        target.width = entry->GetAttributeValueOrChildValueByName( "width" ).AsUInt32( 0, true );
        target.height = entry->GetAttributeValueOrChildValueByName( "height" ).AsUInt32( 0, true );
        if ( !IsPlainFileName( target.file ) || 0 == target.width || 0 == target.height )
        {
            problem = "level " + CORE::UInt32ToString( level ) + " of the index has no valid file name or size";
            return false;
        }
        ++i;
    }
    const UInt32 mipLevels = index.GetAttributeValueOrChildValueByName( "mipLevels" ).AsUInt32( count - 1, true );
    if ( mipLevels != count - 1 )
    {
        problem = "the index states " + CORE::UInt32ToString( mipLevels ) + " mipmap levels and lists " + CORE::UInt32ToString( count - 1 );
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

CString
CMipLevelFileSet::GetLevelFileName( const CString& baseName, UInt32 level )
{GUCEF_TRACE;

    if ( 0 == level )
        return baseName + ".png";
    return baseName + "_mip" + CORE::UInt32ToString( level ) + ".png";
}

/*-------------------------------------------------------------------------*/

CString
CMipLevelFileSet::GetIndexFileName( const CString& baseName )
{GUCEF_TRACE;

    return baseName + IndexFileNameSuffix;
}

/*-------------------------------------------------------------------------*/

bool
CMipLevelFileSet::Encode( const CImage& image           ,
                          const CString& baseName       ,
                          TNamedBufferVector& files     ,
                          CORE::CDataNode& index        )
{GUCEF_TRACE;

    files.clear();
    index.Clear();

    if ( !IsPlainFileName( baseName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: \"" << baseName << "\" is not a base name: it has to be a file name without a path" );
        return false;
    }
    if ( !image.HasFrames() || image.GetFrame( 0 ).empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The image has no picture" );
        return false;
    }
    const CImage::TMipMapList& levels = image.GetFrame( 0 );
    if ( levels.size() > MaxLevels )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The image has " << (UInt32) levels.size() << " mipmap levels, more than a picture can have" );
        return false;
    }
    if ( image.GetFrameCount() > 1 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The set holds one picture: the first of the " << image.GetFrameCount() << " frames is used" );
    }

    // every level has to be there and be writable before anything is produced
    bool hasAlpha = false;
    for ( size_t i=0; i<levels.size(); ++i )
    {
        CString problem = "it has no pixels";
        if ( levels[ i ].IsNULL() || !CPngImageCodec::IsPixelMapSupported( *levels[ i ], problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: Level " << (UInt32) i << " cannot be written as PNG: " << problem );
            return false;
        }
        hasAlpha = hasAlpha || levels[ i ]->GetHasAlpha();
    }

    TNamedBufferVector result;
    result.resize( levels.size() - 1 );
    for ( size_t i=1; i<levels.size(); ++i )
    {
        SNamedBuffer& file = result[ i - 1 ];
        file.name = GetLevelFileName( baseName, (UInt32) i );
        CString problem;
        if ( !CPngImageCodec::EncodePixelMap( *levels[ i ], file.data, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: Level " << (UInt32) i << " cannot be written as PNG: " << problem );
            return false;
        }
    }

    index.SetNodeType( GUCEF_DATATYPE_OBJECT );
    index.SetAttribute( "mipLevels", (UInt32) ( levels.size() - 1 ) );
    index.SetAttribute( CTextureContainerSource::ColourSpaceKey,
                        GetMetaDataText( image, CTextureContainerSource::ColourSpaceKey, ToString( COLOURSPACE_SRGB ) ) );
    index.SetAttribute( CTextureContainerSource::AlphaModeKey,
                        hasAlpha ? GetMetaDataText( image, CTextureContainerSource::AlphaModeKey, CTextureContainerSource::AlphaModeStraight )
                                 : CTextureContainerSource::AlphaModeOpaque );
    CORE::CDataNode* list = index.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != list && i<levels.size(); ++i )
    {
        CORE::CDataNode* entry = list->AddChild( "level", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entry )
        {
            list = GUCEF_NULL;
            break;
        }
        entry->SetAttribute( "level", (UInt32) i );
        entry->SetAttribute( "file", GetLevelFileName( baseName, (UInt32) i ) );
        entry->SetAttribute( "width", (UInt32) levels[ i ]->GetWidthInPixels() );
        entry->SetAttribute( "height", (UInt32) levels[ i ]->GetHeightInPixels() );
    }
    if ( GUCEF_NULL == list )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The index cannot be built" );
        index.Clear();
        return false;
    }
    files = result;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMipLevelFileSet::Decode( const CORE::CDataNode& index        ,
                          CIMipLevelFileProvider& provider    ,
                          CImage& image                       )
{GUCEF_TRACE;

    TIndexLevelVector entries;
    CString problem;
    if ( !ReadIndexLevels( index, entries, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: " << problem );
        return false;
    }

    CImageCodecCapabilities::SImageCodecInfo png;
    if ( !CImageCodecCapabilities::TryGetCodec( CPngImageCodec::CodecTypeName, png ) || !png.canDecode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: There is no PNG decoder, load an image codec plugin that reads PNG" );
        return false;
    }

    CImage::TMipMapList levels;
    for ( size_t i=0; i<entries.size(); ++i )
    {
        const SIndexLevel& entry = entries[ i ];
        CORE::CDynamicBuffer bytes;
        if ( !provider.GetFile( entry.file, bytes ) || 0 == bytes.GetDataSize() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The file \"" << entry.file << "\" of level " << (UInt32) i << " is not there" );
            return false;
        }
        CORE::CDynamicBufferAccess access( &bytes, false );
        CImage decoded;
        TPixelMapPtr pixels;
        if ( !decoded.Load( access, CPngImageCodec::CodecTypeName, true, false ) || !decoded.TryGetPixelMap( 0, 0, pixels ) || pixels.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The file \"" << entry.file << "\" cannot be read as PNG" );
            return false;
        }
        if ( pixels->GetWidthInPixels() != entry.width || pixels->GetHeightInPixels() != entry.height )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MipLevelFileSet: The file \"" << entry.file << "\" holds a picture of " << pixels->GetWidthInPixels() << " x " <<
                             pixels->GetHeightInPixels() << ", the index says " << entry.width << " x " << entry.height );
            return false;
        }
        levels.push_back( pixels );
    }

    image.Clear();
    image.AddFrame( levels );
    image.GetMetaData().Set( CTextureContainerSource::ColourSpaceKey,
                             CORE::CVariant( index.GetAttributeValueOrChildValueByName( CTextureContainerSource::ColourSpaceKey ).AsString( ToString( COLOURSPACE_SRGB ), true ) ) );
    image.GetMetaData().Set( CTextureContainerSource::AlphaModeKey,
                             CORE::CVariant( index.GetAttributeValueOrChildValueByName( CTextureContainerSource::AlphaModeKey ).AsString( CTextureContainerSource::AlphaModeStraight, true ) ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
