/*
 *  AssetWorkbenchLib: the files of an animated photo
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#include "gucefIMAGE_CGupImgImageCodec.h"
#define GUCEF_IMAGE_CGUPIMGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CGUPIMGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H
#include "AssetWorkbenchLib_CPhotoContactSheet.h"
#define ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H
#endif /* ASSETWORKBENCHLIB_CPHOTOCONTACTSHEET_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOFILENAMER_H
#include "AssetWorkbenchLib_CPhotoFileNamer.h"
#define ASSETWORKBENCHLIB_CPHOTOFILENAMER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOFILENAMER_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#ifndef ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H
#include "AssetWorkbenchLib_CSpriteSheetPacker.h"
#define ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H
#endif /* ASSETWORKBENCHLIB_CSPRITESHEETPACKER_H ? */

#include "AssetWorkbenchLib_CPhotoAnimationWriter.h"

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

void
AddPivot( CORE::CDataNode& node, Float32 x, Float32 y )
{
    CORE::CDataNode* pivot = node.AddChild( "pivot", GUCEF_DATATYPE_OBJECT );
    pivot->SetAttribute( "x", x );
    pivot->SetAttribute( "y", y );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoAnimationWriter::CPhotoAnimationWriter( CPhotoOutputWriter& writer, const CPhotoboothSettings& settings, const CORE::CString& modelPath, const CPhotoboothAnimation& animation )
    : m_writer( writer )
    , m_settings( settings )
    , m_modelPath( modelPath )
    , m_animation( animation )
    , m_prefix()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoAnimationWriter::~CPhotoAnimationWriter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoAnimationWriter::GetExpectedFileCount( const CPhotoboothSettings& settings )
{GUCEF_TRACE;

    CPhotoboothSheetSettings::TSizeVector sizes;
    settings.sheet.GetSizes( settings.width, settings.height, sizes );
    const UInt32 perSize = ( settings.sheet.gupimg ? settings.motion.directions : 0 ) + ( settings.sheet.atlas ? 1 : 0 ) + ( settings.sidecar ? 1 : 0 );
    return (UInt32) sizes.size() * perSize + ( settings.sheet.contactSheet ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoAnimationWriter::GetSizeSuffix( UInt32 sizeIndex ) const
{GUCEF_TRACE;

    const CPhotoboothAnimation::TSize& size = m_animation.GetSize( sizeIndex );
    return CPhotoFileNamer::MakeSizeSuffix( size.width, size.height );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::Store( UInt32 sizeIndex, const CORE::CString& suffix, const CORE::CDynamicBuffer& data, CPhotoboothResult& result )
{GUCEF_TRACE;

    const CORE::CString fullSuffix = GetSizeSuffix( sizeIndex ) + suffix;
    if ( !m_writer.StoreShotFile( m_prefix, fullSuffix, data, result ) )
        return false;
    if ( result.mainFile.IsNULLOrEmpty() )
        result.mainFile = result.baseName + fullSuffix;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::EncodeClip( const CPhotoboothAnimation& animation, UInt32 sizeIndex, UInt32 direction, bool dilate, CORE::CDynamicBuffer& data, CORE::CString& problem )
{GUCEF_TRACE;

    const CPhotoboothMotion& motion = animation.GetMotion();
    IMAGE::CImage image;
    for ( UInt32 f=0; f<motion.frames; ++f )
    {
        IMAGE::TPixelMapPtr picture;
        if ( !animation.MakeWholeFrame( sizeIndex, f, direction, dilate, picture ) )
        {
            problem = "Frame " + CORE::UInt32ToString( f ) + " of direction " + CORE::UInt32ToString( direction ) + " is missing";
            return false;
        }
        image.AddFrame( picture, motion.GetFrameDurationInMs( f ) );
    }
    image.SetLoopCount( motion.loop ? 0 : 1 );
    image.GetMetaData().Set( "colourSpace", CORE::CVariant( CORE::CString( "srgb" ) ) );
    image.GetMetaData().Set( "alphaMode", CORE::CVariant( CORE::CString( animation.HasAlpha() ? "straight" : "opaque" ) ) );
    data.Clear( true );
    bool encoded = false;
    {
        CORE::CDynamicBufferAccess access( data );
        IMAGE::CGupImgImageCodec codec;
        encoded = codec.Encode( image, access );
    }
    if ( !encoded || 0 == data.GetDataSize() )
    {
        problem = "The gupimg file of direction " + CORE::UInt32ToString( direction ) + " cannot be made";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::WriteClips( UInt32 sizeIndex, CPhotoboothResult& result )
{GUCEF_TRACE;

    for ( UInt32 d=0; d<m_animation.GetMotion().directions; ++d )
    {
        CORE::CDynamicBuffer data;
        if ( !EncodeClip( m_animation, sizeIndex, d, m_settings.dilateColour, data, result.problem ) ||
             !Store( sizeIndex, CPhotoFileNamer::MakeDirectionSuffix( d ), data, result ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::WriteSheets( UInt32 sizeIndex, CSpriteSheetPacker& packer, CPhotoboothResult& result )
{GUCEF_TRACE;

    const CPhotoboothMotion& motion = m_animation.GetMotion();
    const CPhotoboothAnimation::TSize& size = m_animation.GetSize( sizeIndex );
    for ( UInt32 d=0; d<motion.directions; ++d )
    {
        for ( UInt32 f=0; f<motion.frames; ++f )
        {
            const CPhotoboothAnimation::SFrame& frame = m_animation.GetFrame( sizeIndex, f, d );
            if ( !packer.AddFrame( frame.picture, frame.trimX, frame.trimY, size.width, size.height ) )
            {
                result.problem = "Frame " + CORE::UInt32ToString( f ) + " of direction " + CORE::UInt32ToString( d ) + " cannot be put on a sheet";
                return false;
            }
        }
    }
    if ( !packer.Pack( result.problem ) )
        return false;
    for ( UInt32 s=0; s<packer.GetSheetCount(); ++s )
    {
        IMAGE::TPixelMapPtr picture;
        CORE::CDynamicBuffer data;
        if ( !packer.MakeSheet( s, m_settings.dilateColour, picture ) )
        {
            result.problem = "Sheet " + CORE::UInt32ToString( s ) + " cannot be drawn";
            return false;
        }
        if ( !IMAGE::CPngImageCodec::EncodePixelMap( *picture, data, result.problem ) || !Store( sizeIndex, CPhotoFileNamer::MakeSheetSuffix( s ), data, result ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::WriteContactSheet( CPhotoboothResult& result )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture;
    CORE::CDynamicBuffer data;
    return CPhotoContactSheet::Make( m_animation, 0, picture, result.problem ) &&
           IMAGE::CPngImageCodec::EncodePixelMap( *picture, data, result.problem ) &&
           Store( 0, CPhotoFileNamer::ContactSuffix, data, result );
}

/*-------------------------------------------------------------------------*/

void
CPhotoAnimationWriter::AddFrameEntries( UInt32 sizeIndex, const CSpriteSheetPacker& packer, const CORE::CString& base, CORE::CDataNode& frames ) const
{GUCEF_TRACE;

    const CPhotoboothMotion& motion = m_animation.GetMotion();
    const CPhotoboothAnimation::TSize& size = m_animation.GetSize( sizeIndex );
    const bool atlas = m_settings.sheet.atlas;
    Float32 pivotX = 0.0f, pivotY = 0.0f;
    const bool hasPivot = m_animation.GetPivot( sizeIndex, pivotX, pivotY );
    for ( UInt32 d=0; d<motion.directions; ++d )
    {
        for ( UInt32 f=0; f<motion.frames; ++f )
        {
            // without sheets a frame is a whole one of the clip of its direction
            CSpriteSheetPacker::SPlacement place;
            place.width = size.width;
            place.height = size.height;
            if ( atlas )
                place = packer.GetPlacement( d * motion.frames + f );
            CORE::CDataNode* frame = frames.AddChild( "frame", GUCEF_DATATYPE_OBJECT );
            frame->SetAttribute( "file", base + ( atlas ? CPhotoFileNamer::MakeSheetSuffix( place.sheet ) : CPhotoFileNamer::MakeDirectionSuffix( d ) ) );
            frame->SetAttribute( "x", place.x );
            frame->SetAttribute( "y", place.y );
            frame->SetAttribute( "width", place.width );
            frame->SetAttribute( "height", place.height );
            if ( hasPivot )
                AddPivot( *frame, pivotX - (Float32) place.trimX, pivotY - (Float32) place.trimY );
            frame->SetAttribute( "clip", motion.GetOutputName() );
            frame->SetAttribute( "direction", d );
            frame->SetAttribute( "frame", f );
            frame->SetAttribute( "durationMs", motion.GetFrameDurationInMs( f ) );
            frame->SetAttribute( "loop", motion.loop );
            if ( atlas )
                frame->SetAttribute( "sheet", place.sheet );
            frame->SetAttribute( "trimX", place.trimX );
            frame->SetAttribute( "trimY", place.trimY );
            frame->SetAttribute( "sourceWidth", size.width );
            frame->SetAttribute( "sourceHeight", size.height );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoAnimationWriter::MakeSidecar( UInt32 sizeIndex, const CSpriteSheetPacker& packer, const CPhotoboothResult& result, CORE::CDataNode& sidecar ) const
{GUCEF_TRACE;

    const CPhotoboothMotion& motion = m_animation.GetMotion();
    const CPhotoboothSheetSettings& sheet = m_settings.sheet;
    const CPhotoboothAnimation::TSize& size = m_animation.GetSize( sizeIndex );
    const CORE::CString base = result.baseName + GetSizeSuffix( sizeIndex );
    const bool alpha = m_animation.HasAlpha();

    CPhotoOutputWriter::MakeSidecarHead( m_settings, m_modelPath, result, sidecar );
    CORE::CDataNode* image = sidecar.AddChild( "image", GUCEF_DATATYPE_OBJECT );
    image->SetAttribute( "file", base + ( sheet.atlas ? CPhotoFileNamer::MakeSheetSuffix( 0 ) : ( sheet.gupimg ? CPhotoFileNamer::MakeDirectionSuffix( 0 ) : CPhotoFileNamer::ContactSuffix ) ) );
    image->SetAttribute( "width", size.width );
    image->SetAttribute( "height", size.height );
    image->SetAttribute( "colourSpace", CORE::CString( "srgb" ) );
    image->SetAttribute( "alphaMode", CORE::CString( alpha ? "straight" : "opaque" ) );
    image->SetAttribute( "channels", CORE::CString( "rgba" ) );
    Float32 pivotX = 0.0f, pivotY = 0.0f;
    if ( m_animation.GetPivot( sizeIndex, pivotX, pivotY ) )
        AddPivot( sidecar, pivotX, pivotY );
    UInt32 x = 0, y = 0, width = 0, height = 0;
    m_animation.GetCoveredBox( sizeIndex, x, y, width, height );
    CORE::CDataNode* bounds = sidecar.AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
    bounds->SetAttribute( "x", x );
    bounds->SetAttribute( "y", y );
    bounds->SetAttribute( "width", width );
    bounds->SetAttribute( "height", height );

    CORE::CDataNode* animation = sidecar.AddChild( "animation", GUCEF_DATATYPE_OBJECT );
    animation->SetAttribute( "name", motion.GetOutputName() );
    animation->SetAttribute( "kind", CORE::CString( CPhotoboothMotion::GetKindName( motion.kind ) ) );
    if ( CPhotoboothMotion::KIND_CLIP == motion.kind )
        animation->SetAttribute( "clip", motion.clip );
    animation->SetAttribute( "frames", motion.frames );
    animation->SetAttribute( "directions", motion.directions );
    animation->SetAttribute( "loop", motion.loop );
    animation->SetAttribute( "durationMs", motion.GetTotalDurationInMs() );
    if ( 0 == motion.frameDurationMs )
        animation->SetAttribute( "framesPerSecond", motion.framesPerSecond );

    if ( sheet.gupimg )
    {
        CORE::CDataNode* clips = sidecar.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 d=0; d<motion.directions; ++d )
        {
            CORE::CDataNode* clip = clips->AddChild( "clip", GUCEF_DATATYPE_OBJECT );
            clip->SetAttribute( "file", base + CPhotoFileNamer::MakeDirectionSuffix( d ) );
            clip->SetAttribute( "direction", d );
        }
    }
    if ( sheet.atlas )
    {
        CORE::CDataNode* sheets = sidecar.AddChild( "sheets", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 s=0; s<packer.GetSheetCount(); ++s )
        {
            UInt32 sheetWidth = 0, sheetHeight = 0;
            packer.GetSheetSize( s, sheetWidth, sheetHeight );
            CORE::CDataNode* entry = sheets->AddChild( "sheet", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "file", base + CPhotoFileNamer::MakeSheetSuffix( s ) );
            entry->SetAttribute( "width", sheetWidth );
            entry->SetAttribute( "height", sheetHeight );
        }
    }
    if ( sheet.contactSheet && 0 == sizeIndex )
        sidecar.SetAttribute( "contactSheet", base + CPhotoFileNamer::ContactSuffix );
    if ( sheet.atlas || sheet.gupimg )
        AddFrameEntries( sizeIndex, packer, base, *sidecar.AddChild( "frames", GUCEF_DATATYPE_ARRAY ) );

    CORE::CDataNode* statistics = sidecar.AddChild( "statistics", GUCEF_DATATYPE_OBJECT );
    statistics->SetAttribute( "tiles", result.tiles );
    statistics->SetAttribute( "renderMs", result.renderMs );
    statistics->SetAttribute( "processMs", result.processMs );
    statistics->SetAttribute( "glowPixelsDropped", m_settings.keepGlow ? (UInt32) 0 : result.glowPixels );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoAnimationWriter::Write( CPhotoboothResult& result )
{GUCEF_TRACE;

    const CPhotoboothSheetSettings& sheet = m_settings.sheet;
    if ( !m_animation.IsComplete() )
    {
        result.problem = "The animated photo lacks frames";
        return false;
    }
    m_prefix = CPhotoFileNamer::MakeAnimationPrefix( m_modelPath, result.lightRig.name, m_animation.GetMotion().GetOutputName() );
    const UInt32 sizes = m_animation.GetSizeCount();
    GUCEF::vector< CORE::CDynamicBuffer > sidecars;
    for ( UInt32 i=0; i<sizes; ++i )
    {
        // only the first size has the contact sheet: without another file the other sizes have nothing to write
        if ( i > 0 && !sheet.gupimg && !sheet.atlas )
            break;
        CSpriteSheetPacker packer( sheet.gutter, sheet.powerOfTwo, sheet.maxSide );
        if ( ( sheet.gupimg && !WriteClips( i, result ) ) || ( sheet.atlas && !WriteSheets( i, packer, result ) ) ||
             ( sheet.contactSheet && 0 == i && !WriteContactSheet( result ) ) )
            return false;
        if ( !m_settings.sidecar )
            continue;
        CORE::CDataNode sidecar;
        MakeSidecar( i, packer, result, sidecar );
        CORE::CDynamicBuffer data;
        if ( !CPhotoOutputWriter::EncodeJson( sidecar, data ) )
        {
            result.problem = "The sidecar of the photo cannot be written as JSON: is there a codec for it";
            return false;
        }
        sidecars.push_back( data );
    }
    // the sidecars come last: what they name is there
    for ( size_t i=0; i<sidecars.size(); ++i )
    {
        if ( !Store( (UInt32) i, CPhotoFileNamer::SidecarSuffix, sidecars[ i ], result ) )
            return false;
        if ( 0 == i )
            result.sidecarFile = result.files.back().name;
    }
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
