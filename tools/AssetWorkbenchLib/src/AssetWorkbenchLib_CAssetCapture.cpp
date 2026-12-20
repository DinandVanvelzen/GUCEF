/*
 *  AssetWorkbenchLib: renders assets from fixed views into contact sheets and thumbnails, with or without a window on the screen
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
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H
#include "AssetWorkbenchLib_CStageCaptureEffectsScope.h"
#define ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPTUREEFFECTSSCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_CMATERIALVIEW_H
#include "AssetWorkbenchLib_CMaterialView.h"
#define ASSETWORKBENCHLIB_CMATERIALVIEW_H
#endif /* ASSETWORKBENCHLIB_CMATERIALVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#include "AssetWorkbenchLib_CTextureView.h"
#define ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#endif /* ASSETWORKBENCHLIB_CTEXTUREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#include "AssetWorkbenchLib_CPhotoboothLimits.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHLIMITS_H ? */

#include "AssetWorkbenchLib_CAssetCapture.h"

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

const UInt8 SheetRed = 20;
const UInt8 SheetGreen = 21;
const UInt8 SheetBlue = 25;

/** Draws the stage when the frame starts, which is where the render systems and the shader generator expect render targets to be drawn */
class CStageFrameListener : public CIStageFrameCallback
{
    public:

    explicit CStageFrameListener( CIWorkbenchStage& stage ) : m_stage( stage ), m_rendered( false ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_rendered = m_stage.Render();
    }

    bool WasRendered( void ) const { return m_rendered; }

    private:

    CIWorkbenchStage& m_stage;
    bool m_rendered;
};

IMAGE::TPixelMapPtr
MakeSheet( UInt32 width, UInt32 height )
{
    IMAGE::TPixelMapPtr sheet( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( sheet->GetDataPtr() );
    for ( size_t i=0; i<(size_t) width*height; ++i )
    {
        data[ i*4 ] = SheetRed;
        data[ i*4+1 ] = SheetGreen;
        data[ i*4+2 ] = SheetBlue;
        data[ i*4+3 ] = 255;
    }
    return sheet;
}

/** Copies a picture into a sheet at a place, row by row */
void
Blit( const IMAGE::TPixelMapPtr& source, IMAGE::TPixelMapPtr& target, UInt32 x, UInt32 y )
{
    const UInt32 width = source->GetWidthInPixels();
    const UInt32 height = source->GetHeightInPixels();
    const UInt32 targetWidth = target->GetWidthInPixels();
    const UInt32 targetHeight = target->GetHeightInPixels();
    for ( UInt32 row=0; row<height && y+row<targetHeight; ++row )
    {
        const UInt32 columns = x+width > targetWidth ? targetWidth - x : width;
        memcpy( static_cast< UInt8* >( target->GetDataPtr() ) + ( (size_t) ( y+row ) * targetWidth + x ) * 4 ,
                static_cast< const UInt8* >( source->GetDataPtr() ) + (size_t) row * width * 4                ,
                (size_t) columns * 4                                                                          );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCapture::SSheetInfo::SSheetInfo( void )
    : kind( ASSETKIND_OTHER )
    , hasBounds( false )
    , meshCount( 0 )
    , statistics()
    , pictureWidth( 0 )
    , pictureHeight( 0 )
{GUCEF_TRACE;

    for ( int i=0; i<3; ++i )
    {
        boundsMin[ i ] = 0.0f;
        boundsMax[ i ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CAssetCapture::CAssetCapture( GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend )
    : m_window( window )
    , m_backend( backend )
    , m_stage( backend.CreateStage( "Capture" ) )
    , m_tileSize( 0 )
    , m_preferCooked( GUCEF_NULL )
    , m_sheetInfo( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::SetPreferCookedFlag( const bool* preferCooked )
{GUCEF_TRACE;

    m_preferCooked = preferCooked;
}

/*-------------------------------------------------------------------------*/

CAssetCapture::~CAssetCapture()
{GUCEF_TRACE;

    // the backend takes its features off the stage first, while the scene of the stage is there: the stage shuts down after that
    if ( GUCEF_NULL != m_stage )
    {
        m_backend.DestroyStage( m_stage );
        m_stage = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::Initialize( UInt32 tileSize )
{GUCEF_TRACE;

    if ( tileSize < 16 )
        tileSize = 16;
    if ( GUCEF_NULL == m_stage )
        return false;
    if ( m_stage->IsInitialized() )
        return m_stage->Resize( tileSize, tileSize );
    if ( !m_stage->Initialize( tileSize, tileSize ) )
        return false;
    m_tileSize = tileSize;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_stage )
        m_stage->Shutdown();
    m_tileSize = 0;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_stage && m_stage->IsInitialized();
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCapture::GetTileSize( void ) const
{GUCEF_TRACE;

    return m_tileSize;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStage&
CAssetCapture::GetStage( void )
{GUCEF_TRACE;

    return *m_stage;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCapture::GetSheetSize( UInt32 tileSize )
{GUCEF_TRACE;

    return 2 * tileSize + 3 * (UInt32) SHEET_MARGIN;
}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::GetTileOrigin( UInt32 tileSize, UInt32 tileIndex, UInt32& x, UInt32& y )
{GUCEF_TRACE;

    x = (UInt32) SHEET_MARGIN + ( tileIndex % 2 ) * ( tileSize + (UInt32) SHEET_MARGIN );
    y = (UInt32) SHEET_MARGIN + ( ( tileIndex / 2 ) % 2 ) * ( tileSize + (UInt32) SHEET_MARGIN );
}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::GetSheetColour( UInt8& red, UInt8& green, UInt8& blue )
{GUCEF_TRACE;

    red = SheetRed;
    green = SheetGreen;
    blue = SheetBlue;
}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::MakeOpaque( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    if ( pixels.IsNULL() )
        return;
    const IMAGE::TPixelStorageFormat format = pixels->GetPixelStorageFormat();
    if ( ( IMAGE::PSF_RGBA != format && IMAGE::PSF_BGRA != format ) || DATATYPE_UINT8 != pixels->GetPixelComponentDataType() )
        return;
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    const size_t pixelCount = pixels->GetPixelCount();
    for ( size_t i=0; i<pixelCount; ++i )
        data[ i*4+3 ] = 255;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::RenderStage( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return false;
    CStageFrameListener listener( *m_stage );
    if ( !m_backend.DrawFrame( m_window, listener ) || !listener.WasRendered() )
        return false;
    return m_stage->ReadPixels( pixels );
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
CAssetCapture::GetWindow( void ) const
{GUCEF_TRACE;

    return m_window;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend&
CAssetCapture::GetBackend( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureViewsOf( CModelView* model, COrbitController& controller, IMAGE::TPixelMapPtr& sheet )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return false;
    const UInt32 tile = m_stage->GetWidth();
    m_stage->SetGridVisible( true );
    m_stage->SetAxesVisible( true );
    sheet = MakeSheet( GetSheetSize( tile ), GetSheetSize( tile ) );
    controller.SetAspectRatio( 1.0f );
    for ( UInt32 view=0; view<(UInt32) VIEWS_PER_SHEET; ++view )
    {
        controller.ApplyPreset( static_cast< COrbitController::EViewPreset >( view ) );
        if ( GUCEF_NULL != model )
            model->Update( controller );
        m_stage->ApplyController( controller );
        IMAGE::TPixelMapPtr picture;
        if ( !RenderStage( picture ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetCapture: View " << view << " cannot be drawn" );
            sheet.Unlink();
            return false;
        }
        UInt32 x = 0, y = 0;
        GetTileOrigin( tile, view, x, y );
        MakeOpaque( picture );
        Blit( picture, sheet, x, y );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureFourViewsOf( CModelView* model, COrbitController& controller, IMAGE::TPixelMapPtr& sheet )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return false;
    const UInt32 tile = m_stage->GetWidth();
    const UInt32 size = GetSheetSize( tile );
    if ( !m_stage->SetViewLayout( CWorkbenchViewLayout::MakeFourViews() ) )
        return false;
    m_stage->Resize( size, size );
    m_stage->SetGridVisible( true );
    m_stage->SetAxesVisible( true );
    controller.SetAspectRatio( 1.0f );
    controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
    if ( GUCEF_NULL != model )
        model->Update( controller );
    m_stage->ApplyController( controller );
    const bool drawn = RenderStage( sheet );
    if ( drawn )
        MakeOpaque( sheet );
    m_stage->SetViewLayout( CWorkbenchViewLayout::MakeSingle() );
    m_stage->Resize( tile, tile );
    if ( !drawn )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetCapture: The four views cannot be drawn" );
    return drawn;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureMeshSheet( const CORE::CString& groupName, const CORE::CString& meshName, IMAGE::TPixelMapPtr& sheet, bool fourViews )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return false;
    m_stage->Resize( m_tileSize, m_tileSize );
    CModelView model( *m_stage );
    if ( !model.LoadMesh( groupName, meshName ) )
        return false;
    COrbitController controller;
    model.FrameInController( controller );
    return fourViews ? CaptureFourViewsOf( &model, controller, sheet ) : CaptureViewsOf( &model, controller, sheet );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureTextureSheet( const CORE::CString& vfsPath, UInt32 size, bool square, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    CTextureView texture;
    if ( !texture.Load( vfsPath ) )
        return false;
    IMAGE::TPixelMapPtr source = texture.GetFirstPixelMap();
    if ( source.IsNULL() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAssetCapture: " << vfsPath << " has no picture to show: " << texture.GetInfo().note );
        return false;
    }

    // fitted in the square, keeping the shape of the picture
    const UInt32 width = source->GetWidthInPixels();
    const UInt32 height = source->GetHeightInPixels();
    if ( GUCEF_NULL != m_sheetInfo )
    {
        m_sheetInfo->pictureWidth = width;
        m_sheetInfo->pictureHeight = height;
    }
    const Float32 scale = (Float32) size / (Float32) ( width > height ? width : height );
    UInt32 targetWidth = (UInt32) ( (Float32) width * scale + 0.5f );
    UInt32 targetHeight = (UInt32) ( (Float32) height * scale + 0.5f );
    if ( targetWidth < 1 )
        targetWidth = 1;
    if ( targetHeight < 1 )
        targetHeight = 1;
    IMAGE::TPixelMapPtr scaled = source;
    if ( targetWidth != width || targetHeight != height )
        if ( !IMAGE::CPixelMapResampler::Resample( *source, targetWidth, targetHeight, IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, scaled ) )
            return false;
    if ( !square )
    {
        pixels = scaled;
        return true;
    }
    pixels = MakeSheet( size, size );
    Blit( scaled, pixels, ( size - targetWidth ) / 2, ( size - targetHeight ) / 2 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::ResolveModelSource( CAssetMounter& mounter, CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath, const CORE::CString& cookTarget,
                                   bool preferCooked, bool acceptScene, CORE::CString& meshGroup, CORE::CString& meshRelative )
{GUCEF_TRACE;

    meshGroup = mounter.GetResourceGroup( vfsPath, meshRelative );
    if ( meshGroup.IsNULLOrEmpty() )
        return false;
    // the mounter made the group for its own backend: the backend of this capture may be the one of the other line
    mounter.EnsureGroupIn( backend, meshGroup );
    const CORE::CString group = meshGroup;
    const CORE::CString relative = meshRelative;
    const CORE::CString extension = CAssetTypeResolver::GetExtension( vfsPath ).Lowercase();
    if ( preferCooked && !CCookedOutputResolver::IsCookedMainFile( vfsPath ) )
    {
        CCookedOutputResolver::SOptions options;
        if ( !cookTarget.IsNULLOrEmpty() )
            options.cookTarget = cookTarget;
        CCookedOutputResolver::SCookedOutput cooked;
        CCookedOutputResolver::ResolveInStore( vfsPath, CORE::CString::Empty, options, cooked );
        CORE::CString cookedRelative;
        const bool isScene = CAssetTypeResolver::IsCookedScene( cooked.mainFile );
        const CORE::CString cookedGroup = cooked.IsLocated() && cooked.IsCurrent() && ( isScene ? acceptScene : "mesh" == CAssetTypeResolver::GetExtension( cooked.mainFile ).Lowercase() ) ?
                                           mounter.GetResourceGroup( cooked.mainFile, cookedRelative ) : CORE::CString::Empty;
        if ( !cookedGroup.IsNULLOrEmpty() )
        {
            mounter.EnsureGroupIn( backend, cookedGroup );
            // the cooked files name each other below the folder of the profile
            const CORE::CString resourceRoot = ASSETCONVERTER::CVfsPaths::Normalize( cooked.resourceRoot );
            const CORE::CString resourceScope = ASSETCONVERTER::CVfsPaths::Normalize( cooked.resourceScope );
            if ( !resourceRoot.IsNULLOrEmpty() )
            {
                if ( resourceScope.IsNULLOrEmpty() )
                    backend.GetResourceLocations().AddLocation( cookedGroup, resourceRoot, true );
                else
                    backend.GetResourceLocations().AddScopedLocation( cookedGroup, resourceRoot, resourceScope );
            }
            if ( !isScene )
                backend.GetResourceLocations().LoadMaterialScriptsNear( cookedGroup, cookedRelative );
            meshGroup = cookedGroup;
            meshRelative = cookedRelative;
        }
    }
    // a cooked mesh names materials of the scripts next to it: they exist before the mesh is loaded
    if ( meshGroup == group && "mesh" == extension )
        backend.GetResourceLocations().LoadMaterialScriptsNear( meshGroup, meshRelative );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::LoadModelSource( CModelView& view, CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath, const CORE::CString& meshGroup,
                                const CORE::CString& meshRelative, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CSourceModelReader::IsNeeded( backend, meshRelative ) )
    {
        if ( view.LoadMesh( meshGroup, meshRelative ) )
            return true;
        problem = "the model cannot be loaded";
        return false;
    }
    ASSETCONVERTER::CAssetScene scene;
    return CSourceModelReader::Read( vfsPath, backend.GetCookTarget(), GUCEF_NULL, scene, problem ) && view.LoadBuilt( scene, meshRelative, problem );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureNonTexture( CAssetMounter& mounter, const CORE::CString& vfsPath, EAssetKind kind, bool sheetNotThumbnail, UInt32 thumbnailSize, IMAGE::TPixelMapPtr& result, bool fourViews, const SPhotoRequest* photo )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return false;
    CORE::CString relative;
    const CORE::CString group = mounter.GetResourceGroup( vfsPath, relative );
    if ( group.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetCapture: " << vfsPath << " is not in a mount" );
        return false;
    }
    mounter.EnsureGroupIn( m_backend, group );
    const UInt32 size = sheetNotThumbnail ? m_tileSize : thumbnailSize;
    m_stage->Resize( size, size );
    COrbitController controller;
    controller.SetAspectRatio( 1.0f );

    CModelView model( *m_stage );
    CMaterialView material( *m_stage );
    CSceneView scene( *m_stage );
    CStageCaptureEffectsScope effects( m_backend, *m_stage );
    CModelView* shown = GUCEF_NULL;
    switch ( kind )
    {
        case ASSETKIND_MODEL:
        {
            // the cooked output of the model when it is there and current: the picture is of that, not of the quick look
            CORE::CString meshGroup, meshRelative;
            if ( !ResolveModelSource( mounter, m_backend, vfsPath, m_backend.GetCookTarget(), GUCEF_NULL == m_preferCooked || *m_preferCooked, GUCEF_NULL == photo, meshGroup, meshRelative ) )
                return false;
            if ( CAssetTypeResolver::IsCookedScene( meshRelative ) )
            {
                if ( !scene.Load( meshGroup, meshRelative ) )
                    return false;
                if ( GUCEF_NULL != m_sheetInfo )
                    CollectSceneInfo( *m_sheetInfo );
                COrbitController::SVector3 center;
                Float32 radius = 1.0f;
                scene.GetBoundingSphere( center, radius );
                controller.SetBounds( center, radius );
                break;
            }
            CORE::CString problem;
            if ( !LoadModelSource( model, m_backend, vfsPath, meshGroup, meshRelative, problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetCapture: " << vfsPath << " cannot be shown: " << problem );
                return false;
            }
            if ( GUCEF_NULL != m_sheetInfo && model.IsLoaded() )
            {
                m_sheetInfo->statistics = model.GetStatistics();
                m_sheetInfo->meshCount = 1;
                m_sheetInfo->hasBounds = true;
                for ( int i=0; i<3; ++i )
                {
                    m_sheetInfo->boundsMin[ i ] = m_sheetInfo->statistics.boundsMin[ i ];
                    m_sheetInfo->boundsMax[ i ] = m_sheetInfo->statistics.boundsMax[ i ];
                }
            }
            model.FrameInController( controller );
            shown = &model;
            break;
        }
        case ASSETKIND_MATERIAL:
        {
            if ( !material.LoadScript( group, relative ) )
                return false;
            material.GetPreview().FrameInController( controller );
            shown = &material.GetPreview();
            break;
        }
        case ASSETKIND_SCENE:
        {
            if ( !scene.Load( group, relative ) )
                return false;
            if ( GUCEF_NULL != m_sheetInfo )
                CollectSceneInfo( *m_sheetInfo );
            effects.RunSceneParticles( scene );
            COrbitController::SVector3 center;
            Float32 radius = 1.0f;
            scene.GetBoundingSphere( center, radius );
            controller.SetBounds( center, radius );
            break;
        }
        case ASSETKIND_PARTICLE:
        {
            if ( !effects.ShowParticleScript( group, relative, controller ) )
                return false;
            break;
        }
        case ASSETKIND_EFFECT:
        case ASSETKIND_SPECIAL_EFFECT:
        {
            if ( !effects.ShowEffect( group, relative, vfsPath, ASSETKIND_SPECIAL_EFFECT == kind, controller ) )
                return false;
            break;
        }
        default:
        {
            return false;
        }
    }

    if ( GUCEF_NULL != photo )
        return TakePhotoOfStage( vfsPath, shown, controller, *photo );

    if ( sheetNotThumbnail )
        return fourViews ? CaptureFourViewsOf( shown, controller, result ) : CaptureViewsOf( shown, controller, result );

    // one picture, the three quarter view; without the grid, which is clutter at this size
    m_stage->SetGridVisible( false );
    m_stage->SetAxesVisible( false );
    controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
    if ( GUCEF_NULL != shown )
        shown->Update( controller );
    m_stage->ApplyController( controller );
    if ( !RenderStage( result ) )
        return false;
    MakeOpaque( result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::TakePhotoOfStage( const CORE::CString& vfsPath, CModelView* model, COrbitController& controller, const SPhotoRequest& photo )
{GUCEF_TRACE;

    CPhotoboothSettings settings( *photo.settings );
    CPhotoboothSceneSetup::ApplyCamera( settings, controller );
    if ( GUCEF_NULL != model )
        model->Update( controller );
    m_stage->SetLightRig( *photo.rig );
    CPhotoboothSceneSetup::ApplyModelTransform( settings, *m_stage, controller );
    m_stage->SetMainProjection( settings.projection, 0.0f );
    m_stage->ApplyController( controller );
    // the shot records the camera it was taken with
    CPhotoboothSceneSetup::StoreCamera( controller, settings );
    if ( settings.motion.IsAnimated() )
        settings.cameraFrame = photo.settings->cameraFrame;     // an automatic camera is found for the whole motion
    settings.lightRigName = photo.rig->name;
    settings.hasInlineLightRig = false;

    bool taken = false;
    {
        CPhotoboothJob job( *m_stage, m_window, m_backend, GUCEF_NULL );
        photo.limits->ApplyTo( job );
        job.SetModelView( model );
        taken = job.Run( settings, vfsPath, *photo.result );
    }
    m_stage->ResetContentTransform();
    m_stage->SetMainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE, 0.0f );
    return taken;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::TakePhoto( CAssetMounter& mounter, const CORE::CString& vfsPath, const CPhotoboothSettings& settings, const CStageLightRig& rig,
                          const CPhotoboothLimits& limits, CPhotoboothResult& result )
{GUCEF_TRACE;

    result.Clear();
    const EAssetKind kind = CAssetTypeResolver::GetKind( vfsPath );
    if ( ASSETKIND_TEXTURE == kind || ASSETKIND_IMAGE == kind )
    {
        result.problem = vfsPath + " is a picture, not a 3D asset";
        return false;
    }
    SPhotoRequest photo;
    photo.settings = &settings;
    photo.rig = &rig;
    photo.limits = &limits;
    photo.result = &result;
    IMAGE::TPixelMapPtr unused;
    if ( CaptureNonTexture( mounter, vfsPath, kind, true, 0, unused, false, &photo ) )
        return true;
    result.success = false;
    if ( result.problem.IsNULLOrEmpty() )
        result.problem = "The asset " + vfsPath + " cannot be loaded as a 3D asset of the mounts";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetCapture::CollectSceneInfo( SSheetInfo& info )
{GUCEF_TRACE;

    CStageContentInfo content;
    content.SetMeshCount( info.meshCount );
    content.SetStatistics( info.statistics );
    m_stage->CollectContentInfo( content );
    info.meshCount = content.GetMeshCount();
    info.statistics = content.GetStatistics();
    if ( content.HasBounds() )
    {
        info.hasBounds = true;
        info.boundsMin[ 0 ] = content.GetBounds().min.x;
        info.boundsMin[ 1 ] = content.GetBounds().min.y;
        info.boundsMin[ 2 ] = content.GetBounds().min.z;
        info.boundsMax[ 0 ] = content.GetBounds().max.x;
        info.boundsMax[ 1 ] = content.GetBounds().max.y;
        info.boundsMax[ 2 ] = content.GetBounds().max.z;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureContactSheet( CAssetMounter& mounter, const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& sheet, bool fourViews, SSheetInfo* info )
{GUCEF_TRACE;

    const EAssetKind kind = CAssetTypeResolver::GetKind( vfsPath );
    if ( GUCEF_NULL != info )
    {
        *info = SSheetInfo();
        info->kind = kind;
    }
    m_sheetInfo = info;
    const bool captured = ( ASSETKIND_TEXTURE == kind || ASSETKIND_IMAGE == kind ) ?
                          CaptureTextureSheet( vfsPath, GetSheetSize( m_tileSize ), true, sheet ) :
                          CaptureNonTexture( mounter, vfsPath, kind, true, 0, sheet, fourViews );
    m_sheetInfo = GUCEF_NULL;
    return captured;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::CaptureThumbnail( CAssetMounter& mounter, const CORE::CString& vfsPath, UInt32 size, IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    const EAssetKind kind = CAssetTypeResolver::GetKind( vfsPath );
    if ( ASSETKIND_TEXTURE == kind || ASSETKIND_IMAGE == kind )
        return CaptureTextureSheet( vfsPath, size, false, pixels );
    return CaptureNonTexture( mounter, vfsPath, kind, false, size, pixels );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCapture::WritePng( const IMAGE::TPixelMapPtr& pixels, const CORE::CString& path )
{GUCEF_TRACE;

    if ( pixels.IsNULL() )
        return false;
    CORE::CString problem;
    if ( !IMAGE::CPngImageCodec::WritePixelMapToFile( *pixels, path, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetCapture: The picture cannot be written to " << path << ": " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCapture::MakeSheetFileName( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    CORE::CString name = path.ReplaceChar( '/', '_' ).ReplaceChar( ' ', '_' ).ReplaceChar( ':', '_' );
    const UInt32 extensionBytes = 4;
    if ( name.ByteSize() - 1 + extensionBytes <= MaxSheetFileNameBytes )
        return name + ".png";

    // a name that long fits no file system: a hash of the whole path, which keeps the names of the assets apart, then
    // the end of the path, which says what the asset is
    const UInt32 hashChars = 12;
    const CORE::CString hash = ASSETCONVERTER::CContentHash::HashText( path ).SubstrToIndex( hashChars, true );
    const UInt32 room = MaxSheetFileNameBytes - hashChars - 1 - extensionBytes;
    while ( name.ByteSize() - 1 > room )
    {
        // characters of up to four bytes are cut from the front: never more of them than are certainly too many
        const UInt32 excess = name.ByteSize() - 1 - room;
        name = name.CutChars( excess > 4 ? excess / 4 : 1, true );
    }
    return hash + "_" + name + ".png";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
