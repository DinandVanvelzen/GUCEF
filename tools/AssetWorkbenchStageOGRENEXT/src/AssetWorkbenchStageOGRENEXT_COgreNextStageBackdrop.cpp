/*
 *  AssetWorkbenchStageOGRENEXT: the backdrop of the stage of the cook target ogrenext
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

#include <math.h>
#include <string.h>

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreRectangle2D2.h>
#include <OgreHlms.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsDatablock.h>
#include <OgreHlmsSamplerblock.h>
#include <OgreHlmsUnlit.h>
#include <OgreHlmsUnlitDatablock.h>
#include <OgreResourceGroupManager.h>
#include <OgreStagingTexture.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpu.h>
#include <OgreTextureGpuManager.h>
#include <OgreVector2.h>
#include <OgreColourValue.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#include "AssetWorkbenchLib_EStageVisibilityKind.h"
#define ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H
#endif /* ASSETWORKBENCHLIB_ESTAGEVISIBILITYKIND_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackdrop.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The two greys that image editors show behind transparent pixels */
const UInt8 CheckerLightGrey = 204;
const UInt8 CheckerDarkGrey = 153;

/** A texture of 8 bits per channel, sRGB encoded, holding the pixels R, G, B, A of 'rgba'; NULL with the reason in the log */
Ogre::TextureGpu*
MakeRgbaTexture( const CORE::CString& name, UInt32 width, UInt32 height, const UInt8* rgba, size_t rowBytes )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getTextureGpuManager() )
        return GUCEF_NULL;
    Ogre::TextureGpuManager* textureManager = root->getRenderSystem()->getTextureGpuManager();

    Ogre::TextureGpu* texture = textureManager->createTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                                               Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    if ( GUCEF_NULL == texture )
        return GUCEF_NULL;
    try
    {
        texture->setResolution( width, height );
        texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM_SRGB );
        texture->setNumMipmaps( 1u );
        texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

        const Ogre::PixelFormatGpu format = texture->getPixelFormat();
        Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, format );
        if ( GUCEF_NULL != stagingTexture )
        {
            stagingTexture->startMapRegion();
            Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, format );
            if ( GUCEF_NULL != box.data )
            {
                box.copyFrom( rgba, width, height, (UInt32) rowBytes );
                stagingTexture->stopMapRegion();
                stagingTexture->upload( box, texture, 0, GUCEF_NULL, GUCEF_NULL, true );
                textureManager->removeStagingTexture( stagingTexture );
                return texture;
            }
            stagingTexture->stopMapRegion();
            textureManager->removeStagingTexture( stagingTexture );
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: No staging texture for " << width << " x " << height << " pixels" );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The texture " << name << " cannot be made: " << e.getFullDescription() );
    }
    textureManager->destroyTexture( texture );
    return GUCEF_NULL;
}

void
DestroyTexture( Ogre::TextureGpu*& texture )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL != texture && GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() && GUCEF_NULL != root->getRenderSystem()->getTextureGpuManager() )
    {
        try
        {
            root->getRenderSystem()->getTextureGpuManager()->destroyTexture( texture );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: A texture cannot be removed: " << e.getFullDescription() );
        }
    }
    texture = GUCEF_NULL;
}

/** A datablock of the unlit HLMS that draws 'texture' as it is, without depth, with the alpha of the texture when 'blended'; NULL with the reason in the log */
Ogre::HlmsUnlitDatablock*
MakeTextureDatablock( const CORE::CString& name, Ogre::TextureGpu* texture, bool blended, bool linear, bool wrap )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::Hlms* unlit = GUCEF_NULL != root ? root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) : GUCEF_NULL;
    if ( GUCEF_NULL == unlit )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: HlmsUnlit is not registered: the backdrop is not drawn" );
        return GUCEF_NULL;
    }
    try
    {
        Ogre::HlmsMacroblock macroblock;
        macroblock.mDepthCheck = false;
        macroblock.mDepthWrite = false;
        macroblock.mCullMode = Ogre::CULL_NONE;
        Ogre::HlmsBlendblock blendblock;
        if ( blended )
            blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
        Ogre::HlmsDatablock* datablock = unlit->createDatablock( Ogre::IdString( name.STL_String() ), name.STL_String(), macroblock, blendblock, Ogre::HlmsParamVec(),
                                                                 true, Ogre::BLANKSTRING, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        Ogre::HlmsUnlitDatablock* unlitBlock = static_cast< Ogre::HlmsUnlitDatablock* >( datablock );
        unlitBlock->setTexture( 0, texture );
        Ogre::HlmsSamplerblock sampler;
        sampler.mMinFilter = linear ? Ogre::FO_LINEAR : Ogre::FO_POINT;
        sampler.mMagFilter = linear ? Ogre::FO_LINEAR : Ogre::FO_POINT;
        sampler.mMipFilter = Ogre::FO_NONE;
        sampler.setAddressingMode( wrap ? Ogre::TAM_WRAP : Ogre::TAM_CLAMP );
        unlitBlock->setSamplerblock( 0, sampler );
        return unlitBlock;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The datablock " << name << " cannot be made: " << e.getFullDescription() );
    }
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 COgreNextStageBackdrop::CheckerSquarePixels;
const UInt32 COgreNextStageBackdrop::MaxPictureSide;
const UInt32 COgreNextStageBackdrop::ViewFillVisibilityFlag;

/*-------------------------------------------------------------------------*/

COgreNextStageBackdrop::COgreNextStageBackdrop( void )
    : m_sceneManager( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_name()
    , m_counter( 0 )
    , m_imageRectangle( GUCEF_NULL )
    , m_imageTexture( GUCEF_NULL )
    , m_imageDatablockName()
    , m_imageWidth( 0 )
    , m_imageHeight( 0 )
    , m_imageHasAlpha( false )
    , m_fit( CPhotoBackgroundCompositor::IMAGEFIT_FILL )
    , m_outputWidth( 0 )
    , m_outputHeight( 0 )
    , m_fillRectangle( GUCEF_NULL )
    , m_fillDatablockName()
    , m_fillShown( false )
    , m_checkerRectangle( GUCEF_NULL )
    , m_checkerTexture( GUCEF_NULL )
    , m_checkerDatablockName()
    , m_checkerWidth( 0 )
    , m_checkerHeight( 0 )
    , m_checkerLeft( 0 )
    , m_checkerTop( 0 )
    , m_checkerVisible( false )
{GUCEF_TRACE;

    m_corners[ 0 ] = -1.0f;
    m_corners[ 1 ] = 1.0f;
    m_corners[ 2 ] = 1.0f;
    m_corners[ 3 ] = -1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextStageBackdrop::~COgreNextStageBackdrop()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::Initialize( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
        return false;
    try
    {
        m_node = sceneManager.getRootSceneNode()->createChildSceneNode();
        m_sceneManager = &sceneManager;
        m_name = name;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The node of the backdrop cannot be made: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::ReleaseImage( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_imageRectangle )
    {
        m_imageRectangle->setVisible( false );
        // the rectangle draws with the datablock of the squares while the datablock of the picture goes
        Ogre::HlmsDatablock* fallback = m_checkerDatablockName.IsNULLOrEmpty() ? COgreNextWorkbenchDatablocks::EnsureHidden() : COgreNextWorkbenchDatablocks::Find( m_checkerDatablockName );
        if ( GUCEF_NULL != fallback )
            m_imageRectangle->setDatablock( fallback );
    }
    if ( !m_imageDatablockName.IsNULLOrEmpty() )
    {
        COgreNextWorkbenchDatablocks::Destroy( m_imageDatablockName );
        m_imageDatablockName.Clear();
    }
    DestroyTexture( m_imageTexture );
    m_imageWidth = 0;
    m_imageHeight = 0;
    m_imageHasAlpha = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::ReleaseChecker( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_checkerRectangle )
        m_checkerRectangle->setVisible( false );
    if ( !m_checkerDatablockName.IsNULLOrEmpty() )
    {
        // nothing draws with the datablock of the squares any more
        Ogre::HlmsDatablock* hidden = COgreNextWorkbenchDatablocks::EnsureHidden();
        if ( GUCEF_NULL != hidden )
        {
            if ( GUCEF_NULL != m_imageRectangle && m_imageDatablockName.IsNULLOrEmpty() )
                m_imageRectangle->setDatablock( hidden );
            if ( GUCEF_NULL != m_checkerRectangle )
                m_checkerRectangle->setDatablock( hidden );
        }
        COgreNextWorkbenchDatablocks::Destroy( m_checkerDatablockName );
        m_checkerDatablockName.Clear();
    }
    DestroyTexture( m_checkerTexture );
    m_checkerWidth = 0;
    m_checkerHeight = 0;
    m_checkerVisible = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::ReleaseFill( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_fillRectangle )
        m_fillRectangle->setVisible( false );
    if ( !m_fillDatablockName.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != m_fillRectangle )
        {
            Ogre::HlmsDatablock* hidden = COgreNextWorkbenchDatablocks::EnsureHidden();
            if ( GUCEF_NULL != hidden )
                m_fillRectangle->setDatablock( hidden );
        }
        COgreNextWorkbenchDatablocks::Destroy( m_fillDatablockName );
        m_fillDatablockName.Clear();
    }
    m_fillShown = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::SetViewFill( bool shown, Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    try
    {
        if ( shown && GUCEF_NULL == m_fillRectangle )
            m_fillRectangle = MakeRectangle( 0, ViewFillVisibilityFlag );
        if ( shown && GUCEF_NULL != m_fillRectangle && m_fillDatablockName.IsNULLOrEmpty() )
        {
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            Ogre::Hlms* unlit = GUCEF_NULL != root ? root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT ) : GUCEF_NULL;
            if ( GUCEF_NULL == unlit )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: HlmsUnlit is not registered: the views are not filled" );
                return;
            }
            Ogre::HlmsMacroblock macroblock;
            macroblock.mDepthCheck = false;
            macroblock.mDepthWrite = false;
            macroblock.mCullMode = Ogre::CULL_NONE;
            const CORE::CString name = "AssetWorkbench/BackgroundFill/" + m_name + "/" + CORE::UInt32ToString( ++m_counter );
            Ogre::HlmsDatablock* datablock = unlit->createDatablock( Ogre::IdString( name.STL_String() ), name.STL_String(), macroblock, Ogre::HlmsBlendblock(), Ogre::HlmsParamVec(),
                                                                     true, Ogre::BLANKSTRING, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
            m_fillDatablockName = name;
            static_cast< Ogre::HlmsUnlitDatablock* >( datablock )->setUseColour( true );
            m_fillRectangle->setDatablock( datablock );
        }
        if ( shown && !m_fillDatablockName.IsNULLOrEmpty() )
        {
            Ogre::HlmsDatablock* datablock = COgreNextWorkbenchDatablocks::Find( m_fillDatablockName );
            if ( GUCEF_NULL != datablock )
                static_cast< Ogre::HlmsUnlitDatablock* >( datablock )->setColour( COgreNextWorkbenchDatablocks::FromDisplay( red, green, blue ) );
        }
        if ( GUCEF_NULL != m_fillRectangle )
            m_fillRectangle->setVisible( shown );
        m_fillShown = shown;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The fill of the views cannot be made: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::Release( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    if ( GUCEF_NULL != m_sceneManager && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            ReleaseImage();
            ReleaseChecker();
            ReleaseFill();
            if ( GUCEF_NULL != m_node )
            {
                m_node->detachAllObjects();
                if ( GUCEF_NULL != m_fillRectangle )
                    m_sceneManager->destroyRectangle2D( m_fillRectangle );
                if ( GUCEF_NULL != m_imageRectangle )
                    m_sceneManager->destroyRectangle2D( m_imageRectangle );
                if ( GUCEF_NULL != m_checkerRectangle )
                    m_sceneManager->destroyRectangle2D( m_checkerRectangle );
                m_sceneManager->destroySceneNode( m_node );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The backdrop cannot be removed: " << e.getFullDescription() );
        }
    }
    m_imageRectangle = GUCEF_NULL;
    m_checkerRectangle = GUCEF_NULL;
    m_fillRectangle = GUCEF_NULL;
    m_node = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_checkerVisible = false;
}

/*-------------------------------------------------------------------------*/

Ogre::Rectangle2D*
COgreNextStageBackdrop::MakeRectangle( UInt8 renderQueue, UInt32 visibilityFlags )
{GUCEF_TRACE;

    try
    {
        Ogre::Rectangle2D* rectangle = m_sceneManager->createRectangle2D( Ogre::SCENE_DYNAMIC );
        rectangle->setGeometry( Ogre::Vector2( -1.0f, -1.0f ), Ogre::Vector2( 2.0f, 2.0f ) );
        rectangle->initialize( Ogre::BT_DEFAULT, Ogre::Rectangle2D::GeometryFlagQuad );
        rectangle->setRenderQueueGroup( renderQueue );
        rectangle->setVisibilityFlags( (Ogre::uint32) visibilityFlags );
        rectangle->setCastShadows( false );
        m_node->attachObject( rectangle );
        return rectangle;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: A rectangle of the backdrop cannot be made: " << e.getFullDescription() );
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::SetImage( const IMAGE::TPixelMapPtr& image, CPhotoBackgroundCompositor::EImageFit fit )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return false;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    m_fit = fit;
    if ( image.IsNULL() )
    {
        ReleaseImage();
        return true;
    }

    CORE::CString problem;
    IMAGE::TPixelMapPtr rgba;
    bool ok = CWorkbenchImageReader::ConvertToRgba8( *image, rgba, problem );
    const UInt32 width = image->GetWidthInPixels();
    const UInt32 height = image->GetHeightInPixels();
    const UInt32 longest = width > height ? width : height;
    if ( ok && longest > MaxPictureSide )
    {
        CPhotoBackgroundCompositor::SPlacement whole;
        whole.width = (UInt32) ( (UInt64) width * MaxPictureSide / longest );
        whole.height = (UInt32) ( (UInt64) height * MaxPictureSide / longest );
        whole.width = whole.width < 1 ? 1 : whole.width;
        whole.height = whole.height < 1 ? 1 : whole.height;
        IMAGE::TPixelMapPtr smaller( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, whole.width, whole.height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        ok = CPhotoBackgroundCompositor::DrawImage( *rgba, whole, *smaller );
        rgba = smaller;
    }
    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The background picture of " << m_name << " cannot be made: " << problem );
        ReleaseImage();
        return false;
    }

    const UInt8* data = static_cast< const UInt8* >( rgba->GetDataPtr() );
    const size_t pixels = (size_t) rgba->GetWidthInPixels() * rgba->GetHeightInPixels();
    bool alpha = false;
    for ( size_t i=0; !alpha && i<pixels; ++i )
        alpha = 255 != data[ i * 4 + 3 ];

    // a new name for every picture: the datablock of the one before is removed after the rectangle draws the new one
    const CORE::CString name = "AssetWorkbench/Background/" + m_name + "/" + CORE::UInt32ToString( ++m_counter );
    Ogre::TextureGpu* texture = MakeRgbaTexture( name, rgba->GetWidthInPixels(), rgba->GetHeightInPixels(), data, (size_t) rgba->GetWidthInPixels() * 4 );
    if ( GUCEF_NULL == texture )
    {
        ReleaseImage();
        return false;
    }
    Ogre::HlmsUnlitDatablock* datablock = MakeTextureDatablock( name, texture, alpha, true, false );
    if ( GUCEF_NULL == datablock )
    {
        DestroyTexture( texture );
        ReleaseImage();
        return false;
    }
    if ( GUCEF_NULL == m_imageRectangle )
        m_imageRectangle = MakeRectangle( 2, (UInt32) STAGEVISIBILITY_BACKGROUNDIMAGE );
    if ( GUCEF_NULL == m_imageRectangle )
    {
        COgreNextWorkbenchDatablocks::Destroy( name );
        DestroyTexture( texture );
        ReleaseImage();
        return false;
    }
    m_imageRectangle->setDatablock( datablock );
    const CORE::CString oldDatablock = m_imageDatablockName;
    Ogre::TextureGpu* oldTexture = m_imageTexture;
    m_imageDatablockName = name;
    m_imageTexture = texture;
    if ( !oldDatablock.IsNULLOrEmpty() )
        COgreNextWorkbenchDatablocks::Destroy( oldDatablock );
    DestroyTexture( oldTexture );
    m_imageWidth = width;
    m_imageHeight = height;
    m_imageHasAlpha = alpha;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::HasImage( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_imageTexture;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::SetOutputSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_outputWidth = width;
    m_outputHeight = height;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::WriteChecker( UInt32 regionLeft, UInt32 regionTop, UInt32 regionWidth, UInt32 regionHeight )
{GUCEF_TRACE;

    if ( 0 == regionWidth || 0 == regionHeight )
        return false;
    if ( GUCEF_NULL != m_checkerTexture && m_checkerWidth == regionWidth && m_checkerHeight == regionHeight && m_checkerLeft == regionLeft && m_checkerTop == regionTop )
        return true;

    // a square is CheckerSquarePixels wide from the upper left corner of the view; the first one is the light one
    CORE::CDynamicBuffer pixels;
    pixels.SetBufferSize( (UInt32) ( (size_t) regionWidth * regionHeight * 4 ) );
    UInt8* data = static_cast< UInt8* >( pixels.GetBufferPtr() );
    for ( UInt32 y=0; y<regionHeight; ++y )
    {
        const UInt32 rowSquare = ( regionTop + y ) / CheckerSquarePixels;
        for ( UInt32 x=0; x<regionWidth; ++x )
        {
            const UInt32 columnSquare = ( regionLeft + x ) / CheckerSquarePixels;
            const UInt8 grey = 0 == ( ( rowSquare + columnSquare ) & 1u ) ? CheckerLightGrey : CheckerDarkGrey;
            UInt8* pixel = data + ( (size_t) y * regionWidth + x ) * 4;
            pixel[ 0 ] = pixel[ 1 ] = pixel[ 2 ] = grey;
            pixel[ 3 ] = 255;
        }
    }

    const CORE::CString name = "AssetWorkbench/BackgroundSquares/" + m_name + "/" + CORE::UInt32ToString( ++m_counter );
    Ogre::TextureGpu* texture = MakeRgbaTexture( name, regionWidth, regionHeight, data, (size_t) regionWidth * 4 );
    if ( GUCEF_NULL == texture )
        return false;
    if ( m_checkerDatablockName.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL == MakeTextureDatablock( name, texture, false, false, false ) )
        {
            DestroyTexture( texture );
            return false;
        }
        m_checkerDatablockName = name;
    }
    else
    {
        Ogre::HlmsDatablock* found = COgreNextWorkbenchDatablocks::Find( m_checkerDatablockName );
        if ( GUCEF_NULL == found )
        {
            DestroyTexture( texture );
            return false;
        }
        static_cast< Ogre::HlmsUnlitDatablock* >( found )->setTexture( 0, texture );
    }
    Ogre::TextureGpu* oldTexture = m_checkerTexture;
    m_checkerTexture = texture;
    DestroyTexture( oldTexture );
    m_checkerWidth = regionWidth;
    m_checkerHeight = regionHeight;
    m_checkerLeft = regionLeft;
    m_checkerTop = regionTop;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageBackdrop::Update( UInt32 viewWidth, UInt32 viewHeight, Float32 backgroundAlpha )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager || 0 == viewWidth || 0 == viewHeight )
        return;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;

    const bool image = GUCEF_NULL != m_imageTexture;
    const bool checker = image ? m_imageHasAlpha : backgroundAlpha < 1.0f;
    try
    {
        Float32 corners[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
        if ( image )
        {
            const UInt32 width = m_outputWidth > 0 ? m_outputWidth : viewWidth;
            const UInt32 height = m_outputHeight > 0 ? m_outputHeight : viewHeight;
            CPhotoBackgroundCompositor::SPlacement placement;
            if ( !CPhotoBackgroundCompositor::ComputePlacement( m_imageWidth, m_imageHeight, width, height, m_fit, placement ) )
                return;
            corners[ 0 ] = (Float32) ( -1.0 + 2.0 * (Float64) placement.left / (Float64) width );
            corners[ 1 ] = (Float32) ( 1.0 - 2.0 * (Float64) placement.top / (Float64) height );
            corners[ 2 ] = (Float32) ( -1.0 + 2.0 * ( (Float64) placement.left + (Float64) placement.width ) / (Float64) width );
            corners[ 3 ] = (Float32) ( 1.0 - 2.0 * ( (Float64) placement.top + (Float64) placement.height ) / (Float64) height );
            for ( UInt32 i=0; i<4; ++i )
                m_corners[ i ] = corners[ i ];
            m_imageRectangle->setGeometry( Ogre::Vector2( corners[ 0 ], corners[ 3 ] ), Ogre::Vector2( corners[ 2 ] - corners[ 0 ], corners[ 1 ] - corners[ 3 ] ) );
            m_imageRectangle->update();
        }
        if ( GUCEF_NULL != m_imageRectangle )
            m_imageRectangle->setVisible( image );

        bool checkerShown = false;
        if ( checker )
        {
            // behind the picture only the part of it inside the view
            const Float32 left = corners[ 0 ] > -1.0f ? corners[ 0 ] : -1.0f;
            const Float32 top = corners[ 1 ] < 1.0f ? corners[ 1 ] : 1.0f;
            const Float32 right = corners[ 2 ] < 1.0f ? corners[ 2 ] : 1.0f;
            const Float32 bottom = corners[ 3 ] > -1.0f ? corners[ 3 ] : -1.0f;
            const Float32 pixelLeft = floorf( ( left + 1.0f ) * 0.5f * (Float32) viewWidth + 0.5f );
            const Float32 pixelRight = floorf( ( right + 1.0f ) * 0.5f * (Float32) viewWidth + 0.5f );
            const Float32 pixelTop = floorf( ( 1.0f - top ) * 0.5f * (Float32) viewHeight + 0.5f );
            const Float32 pixelBottom = floorf( ( 1.0f - bottom ) * 0.5f * (Float32) viewHeight + 0.5f );
            if ( pixelRight > pixelLeft && pixelBottom > pixelTop )
            {
                const UInt32 regionLeft = (UInt32) pixelLeft;
                const UInt32 regionTop = (UInt32) pixelTop;
                const UInt32 regionWidth = (UInt32) ( pixelRight - pixelLeft );
                const UInt32 regionHeight = (UInt32) ( pixelBottom - pixelTop );
                if ( WriteChecker( regionLeft, regionTop, regionWidth, regionHeight ) )
                {
                    if ( GUCEF_NULL == m_checkerRectangle )
                    {
                        m_checkerRectangle = MakeRectangle( 1, (UInt32) STAGEVISIBILITY_BACKGROUNDIMAGE );
                        if ( GUCEF_NULL != m_checkerRectangle )
                        {
                            Ogre::HlmsDatablock* datablock = COgreNextWorkbenchDatablocks::Find( m_checkerDatablockName );
                            if ( GUCEF_NULL != datablock )
                                m_checkerRectangle->setDatablock( datablock );
                        }
                    }
                    if ( GUCEF_NULL != m_checkerRectangle )
                    {
                        const Float32 w = (Float32) viewWidth;
                        const Float32 h = (Float32) viewHeight;
                        m_checkerRectangle->setGeometry( Ogre::Vector2( -1.0f + 2.0f * pixelLeft / w, 1.0f - 2.0f * pixelBottom / h ),
                                                         Ogre::Vector2( 2.0f * ( pixelRight - pixelLeft ) / w, 2.0f * ( pixelBottom - pixelTop ) / h ) );
                        m_checkerRectangle->update();
                        checkerShown = true;
                    }
                }
            }
        }
        if ( GUCEF_NULL != m_checkerRectangle )
            m_checkerRectangle->setVisible( checkerShown );
        m_checkerVisible = checkerShown;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageBackdrop: The backdrop of " << m_name << " cannot be made: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::GetImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_imageTexture )
        return false;
    left = m_corners[ 0 ];
    top = m_corners[ 1 ];
    right = m_corners[ 2 ];
    bottom = m_corners[ 3 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageBackdrop::IsCheckerVisible( void ) const
{GUCEF_TRACE;

    return m_checkerVisible;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageBackdrop::GetImageDatablockName( void ) const
{GUCEF_TRACE;

    return m_imageDatablockName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
