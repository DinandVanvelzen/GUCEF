/*
 *  AssetWorkbenchLib: a photo of the stage, taken synchronously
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#include "AssetWorkbenchLib_CStageCaptureScope.h"
#define ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#define ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#include "AssetWorkbenchLib_CPhotoTilePlan.h"
#define ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#include "AssetWorkbenchLib_CPhotoboothCapture.h"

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

const UInt32 BloomReach = 128;      /**< render pixels that the bloom of a stage spreads light over: its widest level is a sixty-fourth of the picture */

/** Draws the capture target of the stage when the frame starts */
class CCaptureFrameListener : public CIStageFrameCallback
{
    public:

    explicit CCaptureFrameListener( CIWorkbenchStage& stage ) : m_stage( stage ), m_rendered( false ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_rendered = m_stage.RenderCaptureTarget();
    }

    bool WasRendered( void ) const { return m_rendered; }

    private:

    CIWorkbenchStage& m_stage;
    bool m_rendered;
};

/** The background of the photo of these settings; a background picture is read and fitted now */
bool
SetUpBackground( const CPhotoboothSettings& settings, CPhotoBackgroundCompositor& background, CORE::CString& problem )
{
    if ( CPhotoboothSettings::BACKGROUNDMODE_COLOUR == settings.backgroundMode )
    {
        if ( settings.transparent )
            background.SetTransparent();
        else
            background.SetColour( settings.backgroundColour );
        return true;
    }
    CORE::CString reason;
    IMAGE::TPixelMapPtr image;
    if ( !CWorkbenchImageReader::ReadPixelMapOfPath( settings.backgroundImage, image, reason ) ||
         !background.SetImage( *image, settings.width, settings.height, settings.imageFit, settings.backgroundColour, reason ) )
    {
        problem = "The background picture " + settings.backgroundImage + " cannot be used: " + reason;
        return false;
    }
    return true;
}

/** Where the origin of the content node falls in the photo, through the capture camera with the extents of the whole picture */
void
FindPivot( CIWorkbenchStage& stage, const CIStageCaptureTarget& target, const CPhotoboothSettings& settings, Float32 fullRight, Float32 fullTop, CPhotoboothResult& result )
{
    CStageCameraState camera;
    target.GetCameraState( camera );
    MATH::CTTransform3D< Float32 > contentToWorld;
    stage.GetContentToWorld( contentToWorld );
    const MATH::CTVector3D< Float32 > inView = camera.GetOrientation().Inverse().Rotate( contentToWorld.position - camera.GetPosition() );
    Float32 x = inView.x;
    Float32 y = inView.y;
    if ( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC != settings.projection )
    {
        const Float32 depth = -inView.z;
        if ( depth <= 1e-6f )
            return;
        const Float32 scale = camera.GetNearClip() / depth;
        x *= scale;
        y *= scale;
    }
    result.pivotX = ( x / fullRight + 1.0f ) * 0.5f * (Float32) settings.width;
    result.pivotY = ( 1.0f - y / fullTop ) * 0.5f * (Float32) settings.height;
    result.hasPivot = true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothCapture::CPhotoboothCapture( CIWorkbenchStage& stage, GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend )
    : m_stage( stage )
    , m_window( window )
    , m_backend( backend )
    , m_scope( GUCEF_NULL )
    , m_fullRight( 1.0f )
    , m_fullTop( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothCapture::~CPhotoboothCapture()
{GUCEF_TRACE;

    EndRendering();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::RenderPass( Float32 red, Float32 green, Float32 blue, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    CIStageCaptureTarget* target = m_stage.GetExistingCaptureTarget();
    if ( GUCEF_NULL == target )
        return false;
    target->SetClearColour( red, green, blue );
    CCaptureFrameListener listener( m_stage );
    if ( !m_backend.DrawFrame( m_window, listener ) || !listener.WasRendered() )
        return false;
    return m_stage.ReadCaptureTarget( pixels );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::Begin( CPhotoboothShot& shot )
{GUCEF_TRACE;

    EndRendering();
    const CPhotoboothSettings& settings = shot.settings;
    CPhotoboothResult& result = shot.result;
    result.Clear();
    CORE::CString reason;
    if ( !settings.IsValid( reason ) )
    {
        result.problem = "The settings of the photo are not valid: " + reason;
        return false;
    }
    if ( !m_stage.IsInitialized() )
    {
        result.problem = "The stage " + m_stage.GetName() + " is not initialized";
        return false;
    }
    const UInt32 renderTile = m_backend.ProbeMaxRenderTile( settings.maxRenderTile );
    if ( 0 == renderTile )
    {
        result.problem = "The render system makes no render texture for photos";
        return false;
    }
    // the bloom of a pixel comes from its wide surroundings: the tiles overlap by its reach, else they do not meet. A small render tile, which would be mostly overlap, keeps the band of the filters
    const UInt32 bloomGuard = m_stage.IsBloomEnabled() && renderTile >= 4 * BloomReach ? BloomReach / ( settings.supersample > 0 ? settings.supersample : 1 ) : 0;
    if ( !shot.plan.Plan( settings.width, settings.height, settings.supersample, renderTile, bloomGuard > CPhotoTilePlan::DefaultGuard ? bloomGuard : (UInt32) CPhotoTilePlan::DefaultGuard, reason ) )
    {
        result.problem = "The photo cannot be cut into render tiles: " + reason;
        return false;
    }
    UInt32 textureWidth = 0, textureHeight = 0;
    shot.plan.GetLargestRenderSize( textureWidth, textureHeight );
    CIStageCaptureTarget* target = m_stage.GetCaptureTarget( textureWidth, textureHeight );
    if ( GUCEF_NULL == target )
    {
        result.problem = "The capture texture of " + CORE::UInt32ToString( textureWidth ) + " x " + CORE::UInt32ToString( textureHeight ) + " pixels cannot be made";
        return false;
    }

    if ( !SetUpBackground( settings, shot.background, result.problem ) )
        return false;
    result.cookTarget = m_backend.GetCookTarget();
    result.renderer = m_backend.GetActiveRendererName();
    result.matted = settings.NeedsMatte();
    if ( shot.animation.IsNULL() )
    {
        result.picture = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, settings.width, settings.height, shot.background.HasAlpha() ? IMAGE::PSF_RGBA : IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
        if ( result.matted )
            result.coverage = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, settings.width, settings.height, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, DATATYPE_UINT8 ) );
        result.tiles = shot.plan.GetTileCount();
    }
    else
    {
        // the frames have pictures of their own (CPhotoboothShot::MakeFrameShot())
        shot.animation->SetHasAlpha( shot.background.HasAlpha() );
        result.tiles = shot.plan.GetTileCount() * shot.animation->GetMotion().GetPictureCount();
    }
    result.renderTileSize = renderTile;

    // the scene stays as it is for all tiles and passes; it is given back when the last tile has been read
    GUCEF_DELETE m_scope;       // the scene of a capture that was not ended is given back first
    m_scope = GUCEF_NEW CStageCaptureScope( m_stage );
    target->CopyMainCamera( settings.projection );
    target->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( settings.includeOverlays ) );
    CStageCameraState camera;
    target->GetCameraState( camera );
    m_fullRight = 1.0f;
    m_fullTop = 1.0f;
    shot.plan.GetFullExtents( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == settings.projection, camera.GetFieldOfViewDegrees(),
                              camera.GetNearClip(), camera.GetOrthoHeight(), m_fullRight, m_fullTop );
    FindPivot( m_stage, *target, settings, m_fullRight, m_fullTop, result );
    result.lightRig = m_stage.GetLightRig();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::RenderTile( CPhotoboothShot& shot, UInt32 tileIndex, IMAGE::TPixelMapPtr& overBlack, IMAGE::TPixelMapPtr& overWhite )
{GUCEF_TRACE;

    overBlack.Unlink();
    overWhite.Unlink();
    CIStageCaptureTarget* target = m_stage.GetExistingCaptureTarget();
    if ( !IsRendering() || GUCEF_NULL == target || tileIndex >= shot.plan.GetTileCount() )
    {
        shot.result.problem = "There is no render tile " + CORE::UInt32ToString( tileIndex ) + " to draw";
        return false;
    }
    const CPhotoTilePlan::STile& tile = shot.plan.GetTile( tileIndex );
    Float32 left = 0.0f, right = 0.0f, top = 0.0f, bottom = 0.0f;
    shot.plan.GetTileExtents( tile, m_fullRight, m_fullTop, left, right, top, bottom );
    if ( !target->SetTileRect( tile.GetRenderWidth(), tile.GetRenderHeight() ) )
    {
        shot.result.problem = "The viewport of render tile " + CORE::UInt32ToString( tileIndex ) + " cannot be set";
        return false;
    }
    target->SetPictureExtents( -m_fullRight, m_fullRight, m_fullTop, -m_fullTop );
    target->SetFrustumExtents( left, right, top, bottom );

    const UInt64 start = (UInt64) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() );
    bool ok = false;
    if ( shot.result.matted )
        ok = RenderPass( 0.0f, 0.0f, 0.0f, overBlack ) && RenderPass( 1.0f, 1.0f, 1.0f, overWhite );
    else
        ok = RenderPass( shot.settings.backgroundColour[ 0 ], shot.settings.backgroundColour[ 1 ], shot.settings.backgroundColour[ 2 ], overBlack );
    shot.result.renderMs += (UInt32) ( (UInt64) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() ) - start );
    if ( !ok )
        shot.result.problem = "Render tile " + CORE::UInt32ToString( tileIndex ) + " cannot be drawn or read back";
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothCapture::EndRendering( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_scope )
        return;
    CIStageCaptureTarget* target = m_stage.GetExistingCaptureTarget();
    if ( GUCEF_NULL != target )
        target->ResetFrustumExtents();
    GUCEF_DELETE m_scope;
    m_scope = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::IsRendering( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scope;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::Run( const CPhotoboothSettings& settings, CPhotoboothResult& result )
{GUCEF_TRACE;

    CPhotoboothShot shot;
    shot.settings = settings;
    bool ok = Begin( shot );
    for ( UInt32 t=0; ok && t<shot.plan.GetTileCount(); ++t )
    {
        IMAGE::TPixelMapPtr overBlack, overWhite;
        ok = RenderTile( shot, t, overBlack, overWhite );
        if ( !ok )
            break;
        const UInt64 processStart = (UInt64) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() );
        UInt32 glow = 0;
        ok = shot.ProcessTile( t, *overBlack, overWhite.GetPointerAlways(), glow, shot.result.problem );
        shot.result.glowPixels += glow;
        shot.result.processMs += (UInt32) ( (UInt64) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() ) - processStart );
    }
    EndRendering();
    ok = ok && shot.FinishPicture();
    result = shot.result;
    if ( !ok )
    {
        result.success = false;
        result.picture.Unlink();
        result.coverage.Unlink();
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothCapture::WritePng( const IMAGE::CPixelMap& picture, const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CORE::CDynamicBuffer png;
    if ( !IMAGE::CPngImageCodec::EncodePixelMap( picture, png, problem ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.StoreAsFileAtomically( vfsPath, png, false ) )
    {
        problem = "The PNG cannot be stored at " + vfsPath + " (no writeable mount, or the file is there already)";
        return false;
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
