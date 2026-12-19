/*
 *  AssetWorkbenchLib: one photo as it goes from the renderer thread through the tasks to its files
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H
#include "AssetWorkbenchLib_CPhotoTileProcessor.h"
#define ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPROCESSOR_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#include "AssetWorkbenchLib_CPhotoOutputWriter.h"
#define ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H
#endif /* ASSETWORKBENCHLIB_CPHOTOOUTPUTWRITER_H ? */

#include "AssetWorkbenchLib_CPhotoboothShot.h"

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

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

UInt64
NowMs( void )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    return 0 == resolution ? 0 : MT::PrecisionTickCount() * 1000 / resolution;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothShot::CPhotoboothShot( void )
    : settings()
    , modelPath()
    , plan()
    , background()
    , result()
    , thumbnailSize( 0 )
    , animation()
    , m_isFrame( false )
    , m_frame( 0 )
    , m_direction( 0 )
    , m_tilesComposed( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothShot::~CPhotoboothShot()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TPhotoboothShotPtr
CPhotoboothShot::MakeFrameShot( UInt32 frame, UInt32 direction ) const
{GUCEF_TRACE;

    if ( animation.IsNULL() || m_isFrame )
        return TPhotoboothShotPtr();
    TPhotoboothShotPtr shot( GUCEF_NEW CPhotoboothShot() );
    shot->settings = settings;
    shot->modelPath = modelPath;
    shot->plan = plan;
    shot->background = background;
    shot->animation = animation;
    shot->m_isFrame = true;
    shot->m_frame = frame;
    shot->m_direction = direction;
    shot->result.matted = result.matted;
    shot->result.picture = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, settings.width, settings.height, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
    return shot;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothShot::ProcessTile( UInt32 tileIndex, const IMAGE::CPixelMap& overBlack, const IMAGE::CPixelMap* overWhite, UInt32& glowPixels, CORE::CString& problem )
{GUCEF_TRACE;

    glowPixels = 0;
    if ( tileIndex >= plan.GetTileCount() || result.picture.IsNULL() )
    {
        problem = "There is no render tile " + CORE::UInt32ToString( tileIndex );
        return false;
    }
    const CPhotoTilePlan::STile& tile = plan.GetTile( tileIndex );
    IMAGE::TPixelMapPtr outputTile;
    if ( !CPhotoTileProcessor::Process( overBlack, overWhite, tile, settings.supersample, settings.keepGlow, outputTile, glowPixels ) ||
         !background.Composite( *outputTile, *result.picture, tile.outputLeft, tile.outputTop, result.coverage.GetPointerAlways() ) )
    {
        problem = "Render tile " + CORE::UInt32ToString( tileIndex ) + " cannot be processed";
        return false;
    }
    if ( m_isFrame && m_tilesComposed.FetchAdd( 1 ) + 1 == plan.GetTileCount() )
    {
        // all tiles are in the picture: what is kept of it are the sizes that are written
        const bool added = animation->AddPicture( m_frame, m_direction, *result.picture, problem );
        result.picture.Unlink();
        return added;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothShot::FindBounds( void )
{GUCEF_TRACE;

    const UInt32 width = result.picture->GetWidthInPixels();
    const UInt32 height = result.picture->GetHeightInPixels();
    if ( result.coverage.IsNULL() )
    {
        result.boundsWidth = width;
        result.boundsHeight = height;
        return;
    }
    const UInt8* data = static_cast< const UInt8* >( result.coverage->GetDataPtr() );
    UInt32 left = width, top = height, right = 0, bottom = 0;
    for ( UInt32 y=0; y<height; ++y )
    {
        const UInt8* row = data + (size_t) y * width;
        for ( UInt32 x=0; x<width; ++x )
        {
            if ( 0 == row[ x ] )
                continue;
            left = x < left ? x : left;
            right = x + 1 > right ? x + 1 : right;
            top = y < top ? y : top;
            bottom = y + 1;
        }
    }
    if ( right <= left )
        return;     // nothing is covered: an empty box
    result.boundsX = left;
    result.boundsY = top;
    result.boundsWidth = right - left;
    result.boundsHeight = bottom - top;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothShot::FinishPicture( void )
{GUCEF_TRACE;

    if ( result.picture.IsNULL() )
    {
        result.problem = "There is no picture of the photo";
        return false;
    }
    const UInt64 start = NowMs();
    if ( background.HasAlpha() && settings.dilateColour && !IMAGE::CChannelOperations::DilateColour( *result.picture, 0 ) )
    {
        result.problem = "The colour of the transparent pixels cannot be dilated";
        return false;
    }
    FindBounds();
    result.processMs += (UInt32) ( NowMs() - start );
    result.success = true;
    if ( result.glowPixels > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothShot: " << result.glowPixels << " pixels of light without coverage were " << ( settings.keepGlow ? "kept as alpha" : "dropped" ) );
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CPhotoboothShot: A photo of " << settings.width << " x " << settings.height << " at supersample " << settings.supersample
               << " in " << result.tiles << " tiles of at most " << result.renderTileSize << " pixels, " << ( result.matted ? "matted" : "over the background colour" )
               << ( CPhotoBackgroundCompositor::MODE_IMAGE == background.GetMode() ? " over a background picture" : "" )
               << ", rendered in " << result.renderMs << " ms, processed in " << result.processMs << " ms" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothShot::FinishAnimation( void )
{GUCEF_TRACE;

    if ( !animation->IsComplete() || !animation->MakeWholeFrame( 0, 0, 0, settings.dilateColour, result.picture ) )
    {
        result.problem = "The animated photo lacks frames";
        return false;
    }
    animation->GetCoveredBox( 0, result.boundsX, result.boundsY, result.boundsWidth, result.boundsHeight );
    result.hasPivot = animation->GetPivot( 0, result.pivotX, result.pivotY );
    result.success = true;
    const CPhotoboothMotion& motion = animation->GetMotion();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPhotoboothShot: An animated photo of " << motion.frames << " frames in " << motion.directions << " directions, " << settings.width << " x "
               << settings.height << " at supersample " << settings.supersample << ", in " << animation->GetSizeCount() << " sizes, rendered in " << result.renderMs
               << " ms, processed in " << result.processMs << " ms" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothShot::MakeThumbnail( void )
{GUCEF_TRACE;

    if ( result.picture.IsNULL() )
        return;
    result.width = result.picture->GetWidthInPixels();
    result.height = result.picture->GetHeightInPixels();
    // the small copy is made here, on the thread of the task, while the picture is still there
    if ( 0 == thumbnailSize || 0 == result.width || 0 == result.height )
        return;
    UInt32 width = thumbnailSize;
    UInt32 height = thumbnailSize;
    if ( result.width >= result.height )
        height = result.height * thumbnailSize / result.width;
    else
        width = result.width * thumbnailSize / result.height;
    if ( !IMAGE::CPixelMapResampler::Resample( *result.picture, width > 0 ? width : 1, height > 0 ? height : 1, IMAGE::RESAMPLEFILTER_BOX,
                                               IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, result.thumbnail ) )
        result.thumbnail.Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothShot::Finish( CPhotoboothControl* control, MT::CMutex* writeLock )
{GUCEF_TRACE;

    if ( animation.IsNULL() ? !FinishPicture() : !FinishAnimation() )
        return false;
    MakeThumbnail();
    if ( GUCEF_NULL != writeLock )
        writeLock->Lock();
    bool written = false;
    try
    {
        CPhotoOutputWriter writer;
        CORE::CString problem;
        if ( !writer.Open( settings.outputFolder, problem ) )
        {
            result.success = false;
            result.problem = problem;
        }
        else
        if ( animation.IsNULL() )
            written = writer.Write( settings, modelPath, result, control );
        else
            written = writer.Write( settings, modelPath, *animation, result, control );
    }
    catch ( ... )
    {
        result.success = false;
        result.problem = "The files of the photo cannot be written";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPhotoboothShot: " << result.problem );
    }
    if ( GUCEF_NULL != writeLock )
        writeLock->Unlock();
    return written;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
