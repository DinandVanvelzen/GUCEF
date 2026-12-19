/*
 *  guidriverImGuiOgreNext_TestApp: Test application for the GUI driver ImGuiOgreNext (guidriverImGuiOgreNext)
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "OgreStagingTexture.h"
#include "OgreTextureBox.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#include "TestImGuiOgreNextSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace ImGuiOgreNextTestSupport {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const WindowPluginGroup = "guidriverImGuiOgreNextTestWindowPlugins";
const char* const OgreNextPluginGroup = "guidriverImGuiOgreNextTestOgreNextPlugins";
const char* const FontPluginGroup = "guidriverImGuiOgreNextTestFontPlugins";

/*-------------------------------------------------------------------------*/

bool
EnvIs( const char* name, char value )
{GUCEF_TRACE;

    const char* text = ::getenv( name );
    return GUCEF_NULL != text && value == text[ 0 ];
}

bool
HasDisplay( void )
{GUCEF_TRACE;

    const char* display = ::getenv( "DISPLAY" );
    return GUCEF_NULL != display && '\0' != display[ 0 ];
}

EWindowMode
GetWindowMode( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return WINDOWMODE_NONE;
    if ( HasDisplay() )
        return EnvIs( "GUCEF_TEST_X11_WINDOWS", '1' ) ? WINDOWMODE_X11 : WINDOWMODE_NONE;
    return WINDOWMODE_OFFSCREEN;
    #else
    return WINDOWMODE_NONE;
    #endif
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName, bool loadFailAllowed )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgreNextPlugin" );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

/*-------------------------------------------------------------------------*/

CLogTextCounter::CLogTextCounter( const CORE::CString& text )
    : CORE::CILogger()
    , m_text( text )
    , m_count( 0 )
    , m_lock()
{GUCEF_TRACE;

}

void
CLogTextCounter::Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( logMessage.HasSubstr( m_text ) >= 0 )
        ++m_count;
}

void
CLogTextCounter::Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
}

void
CLogTextCounter::LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage, threadId, timestamp );
}

void
CLogTextCounter::LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp )
{GUCEF_TRACE;

    Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
}

void
CLogTextCounter::FlushLog( void )
{GUCEF_TRACE;

}

void
CLogTextCounter::SetMinimalLogLevel( const Int32 minimalLogLevel )
{GUCEF_TRACE;

}

Int32
CLogTextCounter::GetMinimalLogLevel( void ) const
{GUCEF_TRACE;

    return CORE::LOGLEVEL_EVERYTHING;
}

/*-------------------------------------------------------------------------*/

/** Loads a plugin module that sits beside the test application, by its release or its debug name */
bool
LoadBesideApplication( const char* moduleName, const char* group )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName, group, true ) )
        return true;
    return pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName + "_d", group, true );
}

/*-------------------------------------------------------------------------*/

/** The image codec of the tests: "OGW1" and the four bytes of a colour become a 4 x 4 RGBA picture of that colour */
class CTestTextureCodec : public IMAGE::CIImageCodec
{
    public:

    CTestTextureCodec( void ) : IMAGE::CIImageCodec() {}
    virtual ~CTestTextureCodec() GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool Encode( const IMAGE::CImage& inputImage, CORE::CIOAccess& encodedOutput ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool DecodeMetaData( CORE::CIOAccess& encodedInput, CORE::CValueList& metaData ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Encode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Decode( CORE::CIOAccess& source, CORE::CIOAccess& dest ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_CODEC_CAPABILITY_DECODE; }
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ogwtex"; }
    virtual CORE::CString GetFamilyName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "ImageCodec"; }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CTestTextureCodec(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CTestTextureCodec";
        return classTypeName;
    }

    virtual bool Decode( CORE::CIOAccess& encodedInput, IMAGE::CImage& outputImage ) GUCEF_VIRTUAL_OVERRIDE
    {
        char header[ 8 ];
        if ( 8 != encodedInput.Read( header, 1, 8 ) || 0 != memcmp( header, "OGW1", 4 ) )
            return false;
        UInt8 pixels[ 4 * 4 * 4 ];
        for ( UInt32 i=0; i<16; ++i )
            memcpy( pixels + i*4, header + 4, 4 );
        outputImage.Assign( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( pixels, 4, 4, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) ) );
        return true;
    }
};

typedef CORE::CTSharedPtr< CTestTextureCodec, MT::CMutex > TTestTextureCodecPtr;

/*-------------------------------------------------------------------------*/

CWindowSystems::CWindowSystems( void )
    : m_loaded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWindowSystems::~CWindowSystems()
{GUCEF_TRACE;

    TearDown();
}

/*-------------------------------------------------------------------------*/

bool
CWindowSystems::SetUp( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
    {
        reason = "the support library of the OgreNext line did not start";
        return false;
    }
    m_loaded = true;

    // the image codec of the texture test is in gucefIMAGE before the codec plugin of OgreNext starts
    TTestTextureCodecPtr codec( GUCEF_NEW CTestTextureCodec() );
    IMAGE::CImageGlobal::Instance()->GetImageCodecRegistry().TryRegister( "ogwtex", codec );

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgreNextPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, renderSystemPlugin, true );
    AddPluginEntry( *group, "OgreNextPlugin_GucefVFS", true );
    AddPluginEntry( *group, "OgreNextCodec_GucefIMAGE", true );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( rendererName );
    rootSetup.SetRenderSystems( renderSystems );
    CORE::CString::StringVector available;
    if ( !rootSetup.CreateRoot() )
    {
        reason = "no OgreNext Root";
        return false;
    }
    rootSetup.GetAvailableRenderers( available );
    bool found = false;
    for ( size_t i=0; i<available.size(); ++i )
        found = found || available[ i ].Equals( rendererName, false );
    if ( !found )
    {
        reason = CORE::CString( "the renderer " ) + rendererName + " is not available on this system";
        return false;
    }

    if ( !LoadBesideApplication( "guidriverOgreNext", WindowPluginGroup ) )
    {
        reason = "the plugin guidriverOgreNext is not beside the test application";
        return false;
    }
    if ( WINDOWMODE_X11 == mode && !LoadBesideApplication( "guidriverXWinGL", WindowPluginGroup ) )
    {
        reason = "the plugin guidriverXWinGL is not beside the test application";
        return false;
    }
    return !GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" ).IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CWindowSystems::TearDown( void )
{GUCEF_TRACE;

    if ( !m_loaded )
        return;
    m_loaded = false;
    // the order of an application: the GUI and window plugins, the Root, the render system plugin
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( WindowPluginGroup );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().DestroyRoot();
    pluginControl.UnloadPluginGroup( OgreNextPluginGroup );
    pluginControl.ClearMetaDataFromGroup( OgreNextPluginGroup );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
MakeWindow( const char* rendererName, EWindowMode mode, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();
    GUI::CVideoSettings settings;
    settings.SetResolution( width, height, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( rendererName );
    settings.SetFrequency( 0 );
    CORE::CValueList params;
    params.Set( "PlatformBackend", WINDOWMODE_OFFSCREEN == mode ? "Offscreen" : "XWinGL" );
    return backend->CreateWindowContext( "ImGuiOgreNextTest", settings, &params );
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
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ImGuiOgreNextTest: pixel " << x << "," << y << " is " << (UInt32) data[ 0 ] << "," << (UInt32) data[ 1 ] << ","
            << (UInt32) data[ 2 ] << "," << (UInt32) data[ 3 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

/** A texture of the application: one colour, made by hand in the texture manager of the render system */
Ogre::TextureGpu*
MakeSolidTexture( const char* name, UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
    Ogre::TextureGpuManager* textureManager = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textureManager->createTexture( name, Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type2D );
    texture->setResolution( width, height );
    texture->setPixelFormat( Ogre::PFG_RGBA8_UNORM );
    texture->setNumMipmaps( 1u );
    texture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
    texture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

    Ogre::StagingTexture* stagingTexture = textureManager->getStagingTexture( width, height, 1u, 1u, texture->getPixelFormat() );
    stagingTexture->startMapRegion();
    Ogre::TextureBox box = stagingTexture->mapRegion( width, height, 1u, 1u, texture->getPixelFormat() );
    if ( GUCEF_NULL == box.data )
    {
        stagingTexture->stopMapRegion();
        textureManager->removeStagingTexture( stagingTexture );
        textureManager->destroyTexture( texture );
        return GUCEF_NULL;
    }
    GUCEF::vector< UInt8 > pixels;
    pixels.resize( (size_t) width * height * 4 );
    for ( size_t i=0; i<(size_t) width * height; ++i )
    {
        pixels[ i * 4 ] = r;
        pixels[ i * 4 + 1 ] = g;
        pixels[ i * 4 + 2 ] = b;
        pixels[ i * 4 + 3 ] = a;
    }
    box.copyFrom( &pixels[ 0 ], width, height, width * 4 );
    stagingTexture->stopMapRegion();
    stagingTexture->upload( box, texture, 0, GUCEF_NULL, GUCEF_NULL, true );
    textureManager->removeStagingTexture( stagingTexture );
    return texture;
}

void
DestroyTexture( Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
    Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( texture );
}

bool
TextureExists( const char* name )
{GUCEF_TRACE;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
    return GUCEF_NULL != Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->findTextureNoThrow( Ogre::IdString( name ) );
}

/*-------------------------------------------------------------------------*/

}
