/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#include <stdlib.h>
#include <string.h>

#include <Ogre.h>
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreTextureGpuManager.h>
#include <OgreTextureGpu.h>
#include <OgreResourceGroupManager.h>
#include <OgreArchiveManager.h>
#include <OgreCodec.h>
#include <OgreStagingTexture.h>
#include <OgreTextureBox.h>
#include <OgreWindow.h>
#include <Vao/OgreVaoManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIIMAGECODEC_H
#include "gucefIMAGE_CIImageCodec.h"
#define GUCEF_IMAGE_CIIMAGECODEC_H
#endif /* GUCEF_IMAGE_CIIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#include "gucefIMAGE_CImageCodecRegistry.h"
#define GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#include "guidriverOgreNext_COgreNextGuiMaterial.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextGuiMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUIDRIVEROGRENEXT::COgreNextWindowContext TWindowContext;
typedef GUIDRIVEROGRENEXT::COgreNextGuiMaterial TMaterial;

const UInt32 TargetWidth = 128;
const UInt32 TargetHeight = 96;

/*-------------------------------------------------------------------------*/

/** Memory layout of one vertex in the vertex buffer of the test: position, vertex colour, texture coordinate */
struct SGuiVertex
{
    float x;
    float y;
    UInt8 r;
    UInt8 g;
    UInt8 b;
    UInt8 a;
    float u;
    float v;
};

/*-------------------------------------------------------------------------*/

/** One entry of a table of draw commands, filled by the builder function MakeQuad() and the changes of its caller */
struct SGuiDrawCommand
{
    float x0;                       ///< quad in target pixels, origin top left
    float y0;
    float x1;
    float y1;
    UInt8 r;                        ///< vertex colour
    UInt8 g;
    UInt8 b;
    UInt8 a;
    bool straightBlend;             ///< material with straight alpha, otherwise premultiplied
    UInt32 textureIndex;            ///< 0: no texture (the white one), 1: the texture with four colours
    bool scissorEnabled;
    Int32 scissorX;
    Int32 scissorY;
    Int32 scissorWidth;
    Int32 scissorHeight;
    TMaterial::TStencilMode stencilMode;
    UInt32 stencilReference;
    bool colourWrite;
    float translationX;
    float translationY;
    float transformScale;           ///< 1: no transform
};

typedef GUCEF::vector< SGuiDrawCommand > TCommandVector;

/*-------------------------------------------------------------------------*/

SGuiDrawCommand
MakeQuad( float x0, float y0, float x1, float y1, UInt8 r, UInt8 g, UInt8 b, UInt8 a = 255 )
{GUCEF_TRACE;

    SGuiDrawCommand command;
    memset( &command, 0, sizeof( command ) );
    command.x0 = x0;
    command.y0 = y0;
    command.x1 = x1;
    command.y1 = y1;
    command.r = r;
    command.g = g;
    command.b = b;
    command.a = a;
    command.stencilMode = TMaterial::STENCILMODE_OFF;
    command.colourWrite = true;
    command.transformScale = 1.0f;
    return command;
}

/*-------------------------------------------------------------------------*/

SGuiDrawCommand
WithScissor( SGuiDrawCommand command, Int32 x, Int32 y, Int32 width, Int32 height )
{GUCEF_TRACE;

    command.scissorEnabled = true;
    command.scissorX = x;
    command.scissorY = y;
    command.scissorWidth = width;
    command.scissorHeight = height;
    return command;
}

/*-------------------------------------------------------------------------*/

SGuiDrawCommand
WithStencil( SGuiDrawCommand command, TMaterial::TStencilMode mode, UInt32 reference, bool colourWrite )
{GUCEF_TRACE;

    command.stencilMode = mode;
    command.stencilReference = reference;
    command.colourWrite = colourWrite;
    return command;
}

/*-------------------------------------------------------------------------*/

/** A rig that draws a table of commands in the overlay of a window with a premultiplied and a straight material */
class CMaterialOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    CMaterialOverlay( void )
        : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
        , m_premultiplied( TMaterial::BLENDMODE_PREMULTIPLIED )
        , m_straight( TMaterial::BLENDMODE_STRAIGHT )
        , m_commands()
        , m_vertexBuffer( GUCEF_NULL )
        , m_indexBuffer( GUCEF_NULL )
        , m_vao( GUCEF_NULL )
        , m_texture( GUCEF_NULL )
        , m_renderSystem( GUCEF_NULL )
        , m_beginFailures( 0 )
        , m_renderFailures( 0 )
        , m_frames( 0 )
        , m_isCounting( false )
        , m_allocations( 0 )
    {
    }

    virtual ~CMaterialOverlay() GUCEF_VIRTUAL_OVERRIDE
    {
        TearDown();
    }

    bool SetUp( UInt32 initialDrawCapacity )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        m_renderSystem = Ogre::Root::getSingleton().getRenderSystem();
        m_premultiplied.SetInitialDrawCapacity( initialDrawCapacity );
        m_straight.SetInitialDrawCapacity( initialDrawCapacity );
        if ( !m_premultiplied.Initialize( m_renderSystem ) || !m_straight.Initialize( m_renderSystem ) )
            return false;

        // red, green / blue, yellow
        static const UInt8 quadrants[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                               0, 0, 255, 255,   255, 255, 0, 255 };
        return CreateTexture( quadrants, 2, Ogre::PFG_RGBA8_UNORM );
    }

    /** Draws a texture of one grey in place of the texture of four colours: a texture of an sRGB format */
    bool UseSrgbGrey( UInt8 grey )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        const UInt8 texel[ 4 ] = { grey, grey, grey, 255 };
        UseTexture( GUCEF_NULL );
        return CreateTexture( texel, 1, Ogre::PFG_RGBA8_UNORM_SRGB );
    }

    /** Draws the texture in place of the texture of four colours, which is destroyed; the rig owns the new one from here on */
    void UseTexture( Ogre::TextureGpu* texture )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        if ( GUCEF_NULL != m_texture )
            m_renderSystem->getTextureGpuManager()->destroyTexture( m_texture );
        m_texture = texture;
    }

    Ogre::RenderSystem* GetRenderSystem( void ) const
    {
        return m_renderSystem;
    }

    void TearDown( void )
    {
        if ( GUCEF_NULL == m_renderSystem )
            return;
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        DestroyGeometry();
        if ( GUCEF_NULL != m_texture )
            m_renderSystem->getTextureGpuManager()->destroyTexture( m_texture );
        m_texture = GUCEF_NULL;
        m_premultiplied.Release();
        m_straight.Release();
        m_renderSystem = GUCEF_NULL;
    }

    /** Makes the vertex array object of the commands: four vertices per command in a buffer that never changes */
    bool SetCommands( const TCommandVector& commands )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        DestroyGeometry();
        m_commands = commands;
        if ( commands.empty() )
            return true;

        GUCEF::vector< SGuiVertex > vertices;
        vertices.resize( commands.size() * 4 );
        for ( size_t i=0; i<commands.size(); ++i )
        {
            const SGuiDrawCommand& c = commands[ i ];
            const float xs[ 4 ] = { c.x0, c.x1, c.x1, c.x0 };
            const float ys[ 4 ] = { c.y0, c.y0, c.y1, c.y1 };
            const float us[ 4 ] = { 0.0f, 1.0f, 1.0f, 0.0f };
            const float vs[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
            for ( size_t n=0; n<4; ++n )
            {
                SGuiVertex& vertex = vertices[ i * 4 + n ];
                vertex.x = xs[ n ];
                vertex.y = ys[ n ];
                vertex.r = c.r;
                vertex.g = c.g;
                vertex.b = c.b;
                vertex.a = c.a;
                vertex.u = us[ n ];
                vertex.v = vs[ n ];
            }
        }

        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
        Ogre::VertexElement2Vec elements;
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_POSITION ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
        if ( sizeof( SGuiVertex ) != 20 )
            return false;
        m_vertexBuffer = vaoManager->createVertexBuffer( elements, vertices.size(), Ogre::BT_IMMUTABLE, &vertices[ 0 ], false );
        static GUCEF::UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        m_indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 6, Ogre::BT_IMMUTABLE, quadIndices, false );
        Ogre::VertexBufferPackedVec vertexBuffers;
        vertexBuffers.push_back( m_vertexBuffer );
        m_vao = vaoManager->createVertexArrayObject( vertexBuffers, m_indexBuffer, Ogre::OT_TRIANGLE_LIST );
        return true;
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0;
    }

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_frames;
        if ( m_isCounting )
            StartCountingAllocations();
        TMaterial* current = GUCEF_NULL;
        for ( size_t i=0; i<m_commands.size(); ++i )
        {
            const SGuiDrawCommand& c = m_commands[ i ];
            TMaterial* material = c.straightBlend ? &m_straight : &m_premultiplied;
            if ( material != current )
            {
                if ( GUCEF_NULL != current )
                    current->EndDrawing();
                current = material;
                if ( !current->BeginDrawing( drawContext ) )
                {
                    ++m_beginFailures;
                    current = GUCEF_NULL;
                    continue;
                }
            }

            material->SetTexture( 1 == c.textureIndex ? m_texture : GUCEF_NULL );
            material->SetColourWriteEnabled( c.colourWrite );
            material->SetScissor( c.scissorEnabled, c.scissorX, c.scissorY, c.scissorWidth, c.scissorHeight );
            material->SetStencil( c.stencilMode, c.stencilReference );
            material->SetTranslation( c.translationX, c.translationY );
            if ( c.transformScale != 1.0f )
            {
                Ogre::Matrix4 transform = Ogre::Matrix4::IDENTITY;
                transform[ 0 ][ 0 ] = c.transformScale;
                transform[ 1 ][ 1 ] = c.transformScale;
                material->SetTransform( &transform );
            }
            else
                material->SetTransform( GUCEF_NULL );
            if ( !material->Render( m_vao, 0, 6, (UInt32) i * 4 ) )
                ++m_renderFailures;
        }
        if ( GUCEF_NULL != current )
            current->EndDrawing();
        if ( m_isCounting )
            m_allocations += StopCountingAllocations();
    }

    TMaterial m_premultiplied;
    TMaterial m_straight;
    UInt32 m_beginFailures;
    UInt32 m_renderFailures;
    UInt32 m_frames;
    bool m_isCounting;          /**< whether the frames count what the drawing allocates */
    UInt32 m_allocations;

    private:

    void DestroyGeometry( void )
    {
        if ( GUCEF_NULL == m_renderSystem )
            return;
        Ogre::VaoManager* vaoManager = m_renderSystem->getVaoManager();
        if ( GUCEF_NULL != m_vao )
            vaoManager->destroyVertexArrayObject( m_vao );
        m_vao = GUCEF_NULL;
        if ( GUCEF_NULL != m_indexBuffer )
            vaoManager->destroyIndexBuffer( m_indexBuffer );
        m_indexBuffer = GUCEF_NULL;
        if ( GUCEF_NULL != m_vertexBuffer )
            vaoManager->destroyVertexBuffer( m_vertexBuffer );
        m_vertexBuffer = GUCEF_NULL;
    }

    bool CreateTexture( const UInt8* rgba, UInt32 size, Ogre::PixelFormatGpu format )
    {
        Ogre::TextureGpuManager* textureManager = m_renderSystem->getTextureGpuManager();
        m_texture = textureManager->createTexture( "GuiMaterialTestQuadrants", Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
        m_texture->setResolution( size, size );
        m_texture->setPixelFormat( format );
        m_texture->setNumMipmaps( 1u );
        m_texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        m_texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

        Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( size, size, 1u, 1u, m_texture->getPixelFormat() );
        stagingTexture->startMapRegion();
        Ogre::TextureBox box = stagingTexture->mapRegion( size, size, 1u, 1u, m_texture->getPixelFormat() );
        if ( GUCEF_NULL == box.data )
        {
            stagingTexture->stopMapRegion();
            textureManager->removeStagingTexture( stagingTexture );
            return false;
        }
        box.copyFrom( rgba, size, size, size * 4u );
        stagingTexture->stopMapRegion();
        stagingTexture->upload( box, m_texture, 0, GUCEF_NULL, GUCEF_NULL, true );
        textureManager->removeStagingTexture( stagingTexture );
        return true;
    }

    private:

    TCommandVector m_commands;
    Ogre::VertexBufferPacked* m_vertexBuffer;
    Ogre::IndexBufferPacked* m_indexBuffer;
    Ogre::VertexArrayObject* m_vao;
    Ogre::TextureGpu* m_texture;
    Ogre::RenderSystem* m_renderSystem;
};

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
MakeWindow( const char* rendererName, bool offscreen, UInt32 samples = 1 )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();
    GUI::CVideoSettings settings;
    settings.SetResolution( TargetWidth, TargetHeight, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( rendererName );
    settings.SetFrequency( 0 );
    settings.SetAntiAliasingFactor( samples );
    CORE::CValueList params;
    params.Set( "PlatformBackend", offscreen ? "Offscreen" : "XWinGL" );
    return backend->CreateWindowContext( "OgreNextGuiMaterialTest", settings, &params );
}

/*-------------------------------------------------------------------------*/

TWindowContext*
AsContext( const GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    if ( window.IsNULL() || TWindowContext::ClassTypeName != window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< TWindowContext* >( const_cast< GUI::CWindowContext* >( window.GetPointerAlways() ) );
}

/*-------------------------------------------------------------------------*/

void
DestroyWindow( GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( !backend.IsNULL() && !window.IsNULL() )
        backend->DestroyWindowContext( window );
    window.Unlink();
}

/*-------------------------------------------------------------------------*/

/** Whether the pixel of the RGBA pixel map has the colour, give or take 'tolerance' per channel */
bool
PixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    const bool same = abs( (Int32) data[ 0 ] - r ) <= tolerance && abs( (Int32) data[ 1 ] - g ) <= tolerance && abs( (Int32) data[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GuiMaterialTest: pixel " << x << "," << y << " is " << (UInt32) data[ 0 ] << "," << (UInt32) data[ 1 ] << ","
            << (UInt32) data[ 2 ] << "," << (UInt32) data[ 3 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

const char TextureFileMagic[ 4 ] = { 'O', 'G', 'T', '2' };
const char* const TextureCodecName = "ogtquad";

/** A codec in the registry of gucefIMAGE, in the form an image plugin has: it decodes files that begin with the magic into the four colours of the test texture */
class CQuadrantsImageCodec : public IMAGE::CIImageCodec
{
    public:

    CQuadrantsImageCodec( void ) : IMAGE::CIImageCodec() {}
    virtual ~CQuadrantsImageCodec() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Encode( const IMAGE::CImage& inputImage, CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput, CORE::CValueList& metaData ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Encode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Decode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_CODEC_CAPABILITY_DECODE; }
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return TextureCodecName; }
    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ImageCodec"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CQuadrantsImageCodec(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEF::GUIDRIVEROGRENEXT::TEST::CQuadrantsImageCodec";
        return classTypeName;
    }

    virtual bool Decode( CORE::CIOAccess& encodedInput, IMAGE::CImage& outputImage ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        char magic[ 4 ];
        if ( 4 != encodedInput.Read( magic, 1, 4 ) || 0 != memcmp( magic, TextureFileMagic, 4 ) )
            return false;

        // red, green / blue, yellow
        static const UInt8 quadrants[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                               0, 0, 255, 255,   255, 255, 0, 255 };
        outputImage.Assign( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( quadrants, 2, 2, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) ) );
        return true;
    }
};

typedef CORE::CTSharedPtr< CQuadrantsImageCodec, MT::CMutex > TQuadrantsImageCodecPtr;

/*-------------------------------------------------------------------------*/

/**
 *  The way a texture file gets to the GPU in an application: a file in a directory mounted in the VFS, read through the
 *  GucefVFS archive of a resource group by OgreNext, decoded by OgreNextCodec_GucefIMAGE from the codec of gucefIMAGE
 */
class CVfsTextureFile
{
    public:

    CVfsTextureFile( void ) : m_dir(), m_mounted( false ), m_codecRegistered( false ), m_groupMade( false ) {}
    ~CVfsTextureFile() { Remove(); }

    bool Make( void )
    {GUCEF_TRACE;

        m_dir = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( m_dir, "guidriverOgreNext_TestApp_Work" );
        if ( CORE::DirExists( m_dir ) )
            CORE::DeleteDir( m_dir, true );
        CORE::CreatePathDirectories( m_dir + "/" );
        {
            CORE::CFileAccess file( CORE::CombinePath( m_dir, CORE::CString( "quadrants." ) + TextureCodecName ), "wb" );
            if ( !file.IsValid() || 1 != file.Write( TextureFileMagic, 4, 1 ) )
                return false;
        }

        TQuadrantsImageCodecPtr codec( GUCEF_NEW CQuadrantsImageCodec() );
        m_codecRegistered = IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry().TryRegister( TextureCodecName, codec );
        if ( !Ogre::Codec::isCodecRegistered( TextureCodecName ) )
            return false;

        m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir, ArchiveName(), false, false, MountPath() );
        if ( !m_codecRegistered || !m_mounted )
            return false;

        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        groups.createResourceGroup( ResourceGroupName() );
        m_groupMade = true;
        groups.addResourceLocation( MountPath().C_String(), "GucefVFS", ResourceGroupName(), true );
        return true;
    }

    /** Takes down what Make() made, in the reverse order */
    void Remove( void )
    {GUCEF_TRACE;

        if ( m_groupMade )
            Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( ResourceGroupName() );
        m_groupMade = false;
        if ( m_mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ArchiveName() );
        m_mounted = false;
        if ( m_codecRegistered )
            IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry().Unregister( TextureCodecName );
        m_codecRegistered = false;
        if ( !m_dir.IsNULLOrEmpty() && CORE::DirExists( m_dir ) )
            CORE::DeleteDir( m_dir, true );
        m_dir = CORE::CString();
    }

    /** The texture of the file, resident and with its data uploaded, or NULL */
    static Ogre::TextureGpu* Load( Ogre::RenderSystem* renderSystem )
    {GUCEF_TRACE;

        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::TextureGpuManager* textureManager = renderSystem->getTextureGpuManager();
        Ogre::TextureGpu* texture = textureManager->createOrRetrieveTexture( CORE::CString( "quadrants." ) + TextureCodecName, Ogre::GpuPageOutStrategy::Discard,
                                                                              0u, Ogre::TextureTypes::Type2D, ResourceGroupName() );
        if ( GUCEF_NULL == texture )
            return GUCEF_NULL;
        texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        texture->waitForData();
        textureManager->waitForStreamingCompletion();
        return texture;
    }

    private:

    static CORE::CString ArchiveName( void ) { return "guidriverOgreNextTestTextureArchive"; }
    static CORE::CString MountPath( void ) { return "/guidriverOgreNextTestTextures"; }
    static CORE::CString ResourceGroupName( void ) { return "GuidriverOgreNextTestTextures"; }

    CORE::CString m_dir;
    bool m_mounted;
    bool m_codecRegistered;
    bool m_groupMade;
};

/*-------------------------------------------------------------------------*/

/** A window with an overlay that draws commands: made and taken down with the cases */
class CMaterialWindow
{
    public:

    CMaterialWindow( void ) : m_window(), m_context( GUCEF_NULL ), m_overlay(), m_registered( false ) {}

    ~CMaterialWindow()
    {
        TearDown();
    }

    bool SetUp( const char* rendererName, bool offscreen, UInt32 initialDrawCapacity, UInt32 samples = 1 )
    {
        m_window = MakeWindow( rendererName, offscreen, samples );
        m_context = AsContext( m_window );
        if ( GUCEF_NULL == m_context )
            return false;
        if ( !m_overlay.SetUp( initialDrawCapacity ) )
            return false;
        m_registered = m_context->RegisterOverlay( &m_overlay );
        return m_registered;
    }

    void TearDown( void )
    {
        if ( m_registered && GUCEF_NULL != m_context )
            m_context->UnregisterOverlay( &m_overlay );
        m_registered = false;
        m_overlay.TearDown();
        DestroyWindow( m_window );
        m_context = GUCEF_NULL;
    }

    /** Draws the commands in a frame and reads the picture back */
    bool Draw( const TCommandVector& commands, IMAGE::TPixelMapPtr& pixels )
    {
        return m_overlay.SetCommands( commands ) && m_context->RenderFrame( &pixels ) && 0 == m_overlay.m_beginFailures && 0 == m_overlay.m_renderFailures;
    }

    /** Draws the commands that are set again, in another frame */
    bool DrawAgain( IMAGE::TPixelMapPtr& pixels )
    {
        return m_context->RenderFrame( &pixels ) && 0 == m_overlay.m_beginFailures && 0 == m_overlay.m_renderFailures;
    }

    GUI::TWindowContextPtr m_window;
    TWindowContext* m_context;
    CMaterialOverlay m_overlay;

    private:

    bool m_registered;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextGuiMaterialCases( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen )
{GUCEF_TRACE;

    const CORE::CString prefix = CORE::CString( "OgreNextGuiMaterial " ) + label + ": ";

    // a run of this application with a driver that was told to have no indirect draws, see PerformOgreNextDrawPathTests()
    const char* drawPath = ::getenv( "GUCEF_TEST_OGRENEXT_DRAW_PATH" );
    if ( GUCEF_NULL != drawPath && CORE::CString( rendererName ).Equals( "OpenGL", false ) )
    {
        GUCEF_TESTFW_TESTCASE( ( prefix + "the driver of this run has no indirect draws" ).C_String() )
            if ( !ready )
                GUCEF_TESTFW_SKIP( reason );
            try
            {
                CMaterialWindow rig;
                ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );
                const Ogre::VaoManager* vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
                ASSERT_FALSE( vaoManager->supportsIndirectBuffers() );
                ASSERT_TRUE( ( '1' == drawPath[ 0 ] ) == vaoManager->supportsBaseInstance() );
                rig.TearDown();
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( ( prefix + "the material is made for the shading language of the render system, refuses a missing render system and a draw outside a drawing" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );
            const CORE::CString language = TMaterial::GetShadingLanguage();
            // OpenGL takes GLSL, Metal the Metal shading language, the others the GLSL for Vulkan
            const bool isOpenGl = CORE::CString( rendererName ).Equals( "OpenGL", false );
            const bool isMetal = CORE::CString( rendererName ).Equals( "Metal", false );
            ASSERT_TRUE( isOpenGl ? "glsl" == language : ( isMetal ? "metal" == language : "glslvk" == language ) );
            ASSERT_TRUE( rig.m_overlay.m_premultiplied.IsInitialized() && rig.m_overlay.m_straight.IsInitialized() );
            ASSERT_TRUE( TMaterial::BLENDMODE_PREMULTIPLIED == rig.m_overlay.m_premultiplied.GetBlendMode() );
            ASSERT_TRUE( TMaterial::BLENDMODE_STRAIGHT == rig.m_overlay.m_straight.GetBlendMode() );
            ASSERT_TRUE( GUCEF_NULL != rig.m_overlay.m_premultiplied.GetWhiteTexture() );
            ASSERT_TRUE( 64 == rig.m_overlay.m_premultiplied.GetDrawCapacity() );
            ASSERT_FALSE( rig.m_overlay.m_premultiplied.IsDrawing() );
            ASSERT_FALSE( rig.m_overlay.m_premultiplied.Render( GUCEF_NULL, 0, 6, 0 ) );

            TMaterial unmade;
            ASSERT_FALSE( unmade.Initialize( GUCEF_NULL ) );
            ASSERT_FALSE( unmade.IsInitialized() );

            // no GUI pass is current here: there is nothing to begin drawing in
            GUIDRIVEROGRENEXT::COgreNextGuiDrawContext noContext;
            ASSERT_FALSE( rig.m_overlay.m_premultiplied.BeginDrawing( noContext ) );
            ASSERT_FALSE( rig.m_overlay.m_premultiplied.IsDrawing() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "quads land with the origin at the top left, in both blend modes, over what is drawn before" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            commands.push_back( MakeQuad( 0, 0, 128, 96, 0, 255, 0 ) );                                        // opaque green everywhere
            commands.push_back( MakeQuad( 0, 0, 64, 48, 128, 0, 0, 128 ) );                                    // half red, premultiplied: top left
            SGuiDrawCommand straight = MakeQuad( 64, 48, 128, 96, 255, 0, 0, 128 );                            // half red, straight: bottom right
            straight.straightBlend = true;
            commands.push_back( straight );
            commands.push_back( MakeQuad( 96, 0, 128, 24, 255, 0, 0 ) );                                       // opaque red: top right

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 128, 127, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 128, 127, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 70, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 70, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 110, 10, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 110, 30, 0, 255, 0, 3 ) );
            ASSERT_TRUE( rig.m_overlay.m_premultiplied.GetDrawCallCount() == 3 && rig.m_overlay.m_straight.GetDrawCallCount() == 1 );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture is sampled with points and multiplied with the vertex colour, a draw without a texture binds white" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            SGuiDrawCommand textured = MakeQuad( 0, 0, 64, 48, 255, 255, 255 );
            textured.textureIndex = 1;
            commands.push_back( textured );
            SGuiDrawCommand modulated = MakeQuad( 64, 0, 128, 48, 128, 128, 128 );
            modulated.textureIndex = 1;
            commands.push_back( modulated );
            commands.push_back( MakeQuad( 0, 48, 64, 96, 0, 0, 255 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 40, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 40, 255, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 70, 10, 128, 0, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 120, 40, 128, 128, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 70, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 0, 0, 3 ) );

            // bilinear sampling blends the colours of the texture where point sampling gave one of them
            rig.m_overlay.m_premultiplied.SetNearestFiltering( false );
            commands.clear();
            commands.push_back( textured );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 128, 128, 64, 10 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture of an sRGB format shows its stored values, next to a draw without a texture" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );
            ASSERT_TRUE( rig.m_overlay.UseSrgbGrey( 100 ) );

            TCommandVector commands;
            SGuiDrawCommand textured = MakeQuad( 0, 0, 64, 48, 255, 255, 255 );
            textured.textureIndex = 1;
            commands.push_back( textured );
            commands.push_back( MakeQuad( 64, 0, 128, 48, 100, 100, 100 ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 30, 20, 100, 100, 100, 2 ) );
            ASSERT_TRUE( PixelIs( pixels, 90, 20, 100, 100, 100, 2 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a texture file read through GucefVFS and decoded by OgreNextCodec_GucefIMAGE is drawn with the colours of its pixels" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );
            CVfsTextureFile file;
            ASSERT_TRUE( file.Make() );

            Ogre::TextureGpu* texture = CVfsTextureFile::Load( rig.m_overlay.GetRenderSystem() );
            ASSERT_TRUE( GUCEF_NULL != texture );
            ASSERT_TRUE( 2 == texture->getWidth() && 2 == texture->getHeight() );
            ASSERT_TRUE( Ogre::PFG_RGBA8_UNORM == texture->getPixelFormat() );
            ASSERT_TRUE( Ogre::GpuResidency::Resident == texture->getResidencyStatus() );
            rig.m_overlay.UseTexture( texture );

            TCommandVector commands;
            SGuiDrawCommand textured = MakeQuad( 0, 0, 128, 96, 255, 255, 255 );
            textured.textureIndex = 1;
            commands.push_back( textured );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 20, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 70, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 255, 255, 0, 3 ) );
            rig.TearDown();
            file.Remove();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a scissor rectangle limits the draws, a change begins the render pass descriptor again, the same rectangle costs nothing" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            commands.push_back( WithScissor( MakeQuad( 0, 0, 128, 96, 255, 0, 0 ), 0, 0, 64, 48 ) );
            commands.push_back( WithScissor( MakeQuad( 0, 0, 128, 96, 0, 255, 0 ), 0, 0, 64, 48 ) );        // the same rectangle again
            commands.push_back( WithScissor( MakeQuad( 0, 0, 128, 96, 0, 0, 255 ), 64, 48, 64, 48 ) );
            commands.push_back( MakeQuad( 120, 0, 128, 8, 255, 255, 255 ) );                                  // no scissor: the whole target

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 63, 47, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 64, 48, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 20, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 70, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 64, 47, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 124, 4, 255, 255, 255, 3 ) );
            ASSERT_TRUE( 3 == rig.m_overlay.m_premultiplied.GetScissorChangeCount() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a stencil mask written without colour clips later draws, survives scissor changes and is gone in the next frame" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            commands.push_back( WithStencil( MakeQuad( 0, 0, 64, 96, 255, 0, 0 ), TMaterial::STENCILMODE_WRITE_REF, 1, false ) );
            commands.push_back( WithStencil( WithScissor( MakeQuad( 0, 0, 128, 96, 255, 255, 0 ), 0, 0, 128, 48 ), TMaterial::STENCILMODE_EQUAL_REF, 1, true ) );
            commands.push_back( WithStencil( MakeQuad( 0, 0, 128, 96, 0, 255, 255 ), TMaterial::STENCILMODE_NOTEQUAL_REF, 1, true ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 255, 255, 0, 3 ) );        // inside the mask, in the scissor
            ASSERT_TRUE( PixelIs( pixels, 10, 70, 0, 0, 0, 3 ) );            // inside the mask, outside the scissor: nothing passes
            ASSERT_TRUE( PixelIs( pixels, 100, 10, 0, 255, 255, 3 ) );       // outside the mask
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 255, 255, 3 ) );
            ASSERT_TRUE( 2 == rig.m_overlay.m_premultiplied.GetScissorChangeCount() );

            // the mask of a frame does not stay: with a mask of 0 everywhere the test "not equal to 1" passes everywhere
            commands.clear();
            commands.push_back( WithStencil( MakeQuad( 0, 0, 128, 96, 255, 0, 255 ), TMaterial::STENCILMODE_NOTEQUAL_REF, 1, true ) );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 255, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 255, 0, 255, 3 ) );

            // a draw after a drawing with a stencil state has no stencil test
            commands.clear();
            commands.push_back( WithStencil( MakeQuad( 0, 0, 64, 96, 255, 0, 0 ), TMaterial::STENCILMODE_WRITE_REF, 1, false ) );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            commands.clear();
            commands.push_back( MakeQuad( 0, 0, 128, 96, 0, 128, 255 ) );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 128, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 128, 255, 3 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a stencil draw that tests for equal and increments narrows a mask: the next test is for the incremented value" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            commands.push_back( WithStencil( MakeQuad( 0, 0, 64, 96, 255, 0, 0 ), TMaterial::STENCILMODE_WRITE_REF, 1, false ) );
            commands.push_back( WithStencil( MakeQuad( 0, 0, 128, 48, 255, 0, 0 ), TMaterial::STENCILMODE_EQUAL_INCREMENT, 1, false ) );
            commands.push_back( WithStencil( MakeQuad( 0, 0, 128, 96, 0, 255, 0 ), TMaterial::STENCILMODE_EQUAL_REF, 2, true ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 0, 255, 0, 3 ) );          // in the mask and in the narrowing quad
            ASSERT_TRUE( PixelIs( pixels, 10, 70, 0, 0, 0, 3 ) );            // in the mask only: still 1
            ASSERT_TRUE( PixelIs( pixels, 100, 10, 0, 0, 0, 3 ) );           // in the narrowing quad only: 0
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 0, 0, 3 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the translation is added before the transform and the projection" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64 ) );

            TCommandVector commands;
            SGuiDrawCommand moved = MakeQuad( 0, 0, 16, 16, 255, 0, 0 );
            moved.translationX = 64;
            moved.translationY = 48;
            commands.push_back( moved );
            SGuiDrawCommand scaled = MakeQuad( 0, 0, 16, 16, 0, 255, 0 );
            scaled.transformScale = 2.0f;
            scaled.translationX = 0;
            commands.push_back( scaled );
            SGuiDrawCommand both = MakeQuad( 0, 0, 8, 8, 0, 0, 255 );
            both.transformScale = 2.0f;
            both.translationX = 8;
            both.translationY = 8;
            commands.push_back( both );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 70, 54, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 90, 0, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 8, 8, 0, 255, 0, 3 ) );            // the scaled quad covers 0 to 32 (the blue one is drawn after it from 16)
            ASSERT_TRUE( PixelIs( pixels, 28, 28, 0, 0, 255, 3 ) );          // the blue one covers 16 to 32
            ASSERT_TRUE( PixelIs( pixels, 40, 40, 0, 0, 0, 3 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "the indirect buffer grows inside a frame without losing a draw, and the next frames make no new buffer, pipeline state object or growth and allocate nothing" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 2 ) );
            ASSERT_TRUE( 2 == rig.m_overlay.m_premultiplied.GetDrawCapacity() );

            TCommandVector commands;
            for ( UInt32 i=0; i<6; ++i )
                commands.push_back( MakeQuad( (float) i * 16 + 2, 2, (float) i * 16 + 14, 14, (UInt8) ( 40 * i + 20 ), 255 - (UInt8) ( 40 * i ), 100 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( PixelIs( pixels, (Int32) i * 16 + 8, 8, (UInt8) ( 40 * i + 20 ), 255 - (UInt8) ( 40 * i ), 100, 3 ) );
            ASSERT_TRUE( 1 == rig.m_overlay.m_premultiplied.GetGrowCount() );
            ASSERT_TRUE( 4 == rig.m_overlay.m_premultiplied.GetDrawCapacity() );
            const UInt32 psoCount = rig.m_overlay.m_premultiplied.GetNumPipelineStateObjects();
            ASSERT_TRUE( 1 == psoCount );

            // the second frame starts with the buffer of 4 draws and fills it at the fifth draw: the buffer of 8 is the last one
            ASSERT_TRUE( rig.DrawAgain( pixels ) );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( PixelIs( pixels, (Int32) i * 16 + 8, 8, (UInt8) ( 40 * i + 20 ), 255 - (UInt8) ( 40 * i ), 100, 3 ) );
            ASSERT_TRUE( 2 == rig.m_overlay.m_premultiplied.GetGrowCount() );
            ASSERT_TRUE( 8 == rig.m_overlay.m_premultiplied.GetDrawCapacity() );

            // from here on a frame makes nothing new; the first of the frames warms up what is in it
            ASSERT_TRUE( rig.DrawAgain( pixels ) );
            rig.m_overlay.m_isCounting = true;
            for ( UInt32 frame=0; frame<3; ++frame )
            {
                ASSERT_TRUE( rig.DrawAgain( pixels ) );
                for ( UInt32 i=0; i<6; ++i )
                    ASSERT_TRUE( PixelIs( pixels, (Int32) i * 16 + 8, 8, (UInt8) ( 40 * i + 20 ), 255 - (UInt8) ( 40 * i ), 100, 3 ) );
            }
            ASSERT_TRUE( psoCount == rig.m_overlay.m_premultiplied.GetNumPipelineStateObjects() );
            ASSERT_TRUE( 2 == rig.m_overlay.m_premultiplied.GetGrowCount() );
            ASSERT_TRUE( 8 == rig.m_overlay.m_premultiplied.GetDrawCapacity() );
            ASSERT_TRUE( 36 == rig.m_overlay.m_premultiplied.GetDrawCallCount() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextGuiMaterial: allocations of three warm frames of the GUI material: " << rig.m_overlay.m_allocations );
            ASSERT_TRUE( 0 == rig.m_overlay.m_allocations );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextGuiMultisampleCase( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen )
{GUCEF_TRACE;

    const CORE::CString prefix = CORE::CString( "OgreNextGuiMaterial " ) + label + ": ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "in a window with four samples per pixel the edge of a quad covers a part of a pixel, and masks work as in others" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CMaterialWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen, 64, 4 ) );
            ASSERT_TRUE( 4 == rig.m_context->GetOgreNextWindow()->getSampleDescription().getColourSamples() );

            // the stencil mask of the left half and what is drawn through it, and a quad that ends in the middle of a pixel
            TCommandVector commands;
            commands.push_back( WithStencil( MakeQuad( 0, 0, 64, 48, 255, 255, 255 ), TMaterial::STENCILMODE_WRITE_REF, 1, false ) );
            commands.push_back( WithStencil( MakeQuad( 0, 0, 128, 48, 0, 255, 0 ), TMaterial::STENCILMODE_EQUAL_REF, 1, true ) );
            commands.push_back( MakeQuad( 0, 48, 32.5f, 96, 255, 0, 0 ) );

            // glReadPixels() of a GLX window gives one of the samples with the software renderer of Mesa, not their average
            const bool averaged = offscreen || !CORE::CString( rendererName ).Equals( "OpenGL", false );
            IMAGE::TPixelMapPtr pixels;
            for ( UInt32 frame=0; frame<3; ++frame )
            {
                ASSERT_TRUE( 0 == frame ? rig.Draw( commands, pixels ) : rig.DrawAgain( pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 32, 24, 0, 255, 0, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 96, 24, 0, 0, 0, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 31, 72, 255, 0, 0, 3 ) );
                ASSERT_TRUE( !averaged || PixelIs( pixels, 32, 72, 128, 0, 0, 65 ) );
                ASSERT_TRUE( PixelIs( pixels, 33, 72, 0, 0, 0, 3 ) );
            }
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
