/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#include "gucefCORE_CThreadCurrentContextArbiter.h"
#define GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H
#endif /* GUCEF_CORE_CTHREADCURRENTCONTEXTARBITER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#include <unistd.h>
#include <dirent.h>
#endif

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreLineFixtureModule.h"
#include "OgreLineLogRecorder.h"
#include "TestOgreLineWindows.h"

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

const UInt32 WindowWidth = 160;
const UInt32 WindowHeight = 120;

/** The window backend parameter of the windows that have no platform window and draw to offscreen surfaces of the engine */
const char* const OffscreenBackendName = "Offscreen";

/** The plugin group of the platform window driver that both lines make their windows on */
const char* const PlatformPluginGroup = "coexistenceplatformwindows";

/*-------------------------------------------------------------------------*/

bool
EnvIs( const char* name, char value )
{GUCEF_TRACE;

    const char* text = ::getenv( name );
    return GUCEF_NULL != text && value == text[ 0 ];
}

/*-------------------------------------------------------------------------*/

/** Why the headless cases cannot run here; empty when they can */
CORE::CString
GetNoHeadlessReason( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering cases";
    const char* display = ::getenv( "DISPLAY" );
    if ( GUCEF_NULL != display && '\0' != display[ 0 ] )
        return "DISPLAY is set: Ogre 1.x chooses between X11 and headless operation once, when its plugins are installed, so the headless cases need a process without a display";
    return CORE::CString::Empty;
    #else
    return "the headless cases run on Linux";
    #endif
}

/*-------------------------------------------------------------------------*/

UInt32
CountProcessThreads( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    UInt32 count = 0;
    DIR* tasks = ::opendir( "/proc/self/task" );
    if ( GUCEF_NULL == tasks )
        return 0;
    struct dirent* entry = GUCEF_NULL;
    while ( GUCEF_NULL != ( entry = ::readdir( tasks ) ) )
        if ( '.' != entry->d_name[ 0 ] )
            ++count;
    ::closedir( tasks );
    return count;
    #else
    return 0;
    #endif
}

/*-------------------------------------------------------------------------*/

/** The resident memory of this process in kilobytes, 0 when it cannot be told */
UInt64
ReadResidentKiloBytes( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    // the second number of statm is the resident set in pages
    CORE::CFileAccess file( "/proc/self/statm", "rb" );
    if ( !file.Opened() )
        return 0;
    char text[ 256 ];
    const UInt32 got = (UInt32) file.Read( text, 1, sizeof( text ) - 1 );
    text[ got ] = '\0';
    const CORE::CString::StringVector numbers = CORE::CString( text ).ParseElements( ' ', false );
    if ( numbers.size() < 2 )
        return 0;
    return CORE::StringToUInt64( numbers[ 1 ], 0 ) * (UInt64) ::sysconf( _SC_PAGESIZE ) / 1024;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    CORE::TProcessMemoryUsageInfo usage;
    memset( &usage, 0, sizeof( usage ) );
    if ( 0 == CORE::GetProcessMemoryUsage( CORE::GetOwnProcessId(), &usage, GUCEF_NULL ) )
        return 0;
    return (UInt64) usage.workingSetSizeInBytes / 1024;
    #else
    return 0;
    #endif
}

/*-------------------------------------------------------------------------*/

UInt64
GetMilliSecondsNow( void )
{GUCEF_TRACE;

    return MT::PrecisionTickCount() * 1000 / MT::PrecisionTimerResolution();
}

/*-------------------------------------------------------------------------*/

/** One line of a pair: its fixture, the colours of its window and the texture work that the other line causes in it */
class CLineSide
{
    public:

    CLineSide( EOgreLine line, const CORE::CString& platformBackend, UInt8 clearR, UInt8 clearG, UInt8 clearB, UInt8 quadR, UInt8 quadG, UInt8 quadB )
        : m_module( line )
        , m_platformBackend( platformBackend )
        , m_windowId( 0 )
        , m_width( WindowWidth )
        , m_height( WindowHeight )
        , m_textureCount( 0 )
        , m_textureName()
        , m_textureColour( 0 )
        , m_started( false )
    {GUCEF_TRACE;

        m_clear[ 0 ] = clearR; m_clear[ 1 ] = clearG; m_clear[ 2 ] = clearB;
        m_quad[ 0 ] = quadR; m_quad[ 1 ] = quadG; m_quad[ 2 ] = quadB;
    }

    EOgreLine GetLine( void ) const {GUCEF_TRACE; return m_module.GetLine(); }
    IOgreLineFixture* GetFixture( void ) const {GUCEF_TRACE; return m_module.GetFixture(); }
    UInt32 GetWindowId( void ) const {GUCEF_TRACE; return m_windowId; }
    bool IsStarted( void ) const {GUCEF_TRACE; return m_started; }
    const UInt8* GetClear( void ) const {GUCEF_TRACE; return m_clear; }
    const UInt8* GetQuad( void ) const {GUCEF_TRACE; return m_quad; }

    /** Loads the support library of the line, the fixture and the Root of the renderer, and makes the window with its picture */
    bool Start( const CORE::CString& renderer, CORE::CString& reason )
    {GUCEF_TRACE;

        m_started = true;
        if ( !LoadOgreLine( m_module.GetLine() ) )
        {
            reason = "the support library of " + GetOgreLineName( m_module.GetLine() ) + " did not load";
            return false;
        }
        if ( !m_module.Attach() )
        {
            reason = "the fixture module of " + GetOgreLineName( m_module.GetLine() ) + " is not beside the test application";
            return false;
        }
        if ( !GetFixture()->StartLine( renderer, reason ) )
            return false;
        m_windowId = GetFixture()->MakeWindow( WindowWidth, WindowHeight, m_platformBackend );
        if ( 0 == m_windowId )
        {
            reason = "no " + GetOgreLineName( m_module.GetLine() ) + " window on the renderer " + renderer;
            return false;
        }
        return MakePicture( m_windowId );
    }

    /** The picture of the fixture windows: the clear colour of the line with its flat quad */
    bool MakePicture( UInt32 windowId )
    {GUCEF_TRACE;

        return GetFixture()->SetClearColour( windowId, m_clear[ 0 ], m_clear[ 1 ], m_clear[ 2 ] ) &&
               GetFixture()->SetQuad( windowId, 10, 10, 60, 40, m_quad[ 0 ], m_quad[ 1 ], m_quad[ 2 ] );
    }

    /** Another window with the same picture takes the place of the window of the line, which is closed after both have drawn a frame */
    bool ReplaceWindow( void )
    {GUCEF_TRACE;

        const UInt32 oldWindowId = m_windowId;
        const UInt32 newWindowId = GetFixture()->MakeWindow( m_width, m_height, m_platformBackend );
        if ( 0 == newWindowId || !MakePicture( newWindowId ) || !DrawAndCheck() )
            return false;
        const CORE::CString oldName = m_textureName;
        m_textureName.Clear();
        m_windowId = newWindowId;
        return DrawAndCheck() && GetFixture()->CloseWindow( oldWindowId ) && ( oldName.IsNULLOrEmpty() || GetFixture()->DropTexture( oldName ) );
    }

    /** Stops the line, in the order of an application, and unloads its support library and its fixture */
    void Stop( void )
    {GUCEF_TRACE;

        if ( !m_started )
            return;
        m_started = false;
        if ( GUCEF_NULL != GetFixture() )
        {
            GetFixture()->StopLine();
            m_textureName.Clear();
        }
        m_module.Detach();
        UnloadOgreLine( m_module.GetLine() );
        m_windowId = 0;
    }

    /**
     *  A texture of the next colour is made and a quad that draws it is put in the window, outside of any frame of this
     *  line (the other line draws a frame before and after), the texture of the earlier round goes
     */
    bool DoResourceWork( void )
    {GUCEF_TRACE;

        static const UInt8 colours[ 3 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 255 }, { 255, 255, 255 } };
        const UInt32 colour = m_textureCount % 3;
        const CORE::CString oldName = m_textureName;
        m_textureName = GetOgreLineName( m_module.GetLine() ) + "CoexistenceTexture" + CORE::UInt32ToString( m_textureCount );
        ++m_textureCount;
        m_textureColour = colour;
        if ( !GetFixture()->MakeTexture( m_textureName, 16, 16, colours[ colour ][ 0 ], colours[ colour ][ 1 ], colours[ colour ][ 2 ] ) ||
             !GetFixture()->SetTextureQuad( m_windowId, m_textureName, 90, 60, 60, 40 ) )
            return false;
        return oldName.IsNULLOrEmpty() || GetFixture()->DropTexture( oldName );
    }

    /** Draws a frame of the window and checks the clear colour, the flat quad and, once resource work was done, the textured quad */
    bool DrawAndCheck( void )
    {GUCEF_TRACE;

        static const UInt8 colours[ 3 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 255 }, { 255, 255, 255 } };
        COgreLineFixturePixels pixels;
        if ( !GetFixture()->RenderFrame( m_windowId, &pixels ) || m_width != pixels.GetWidth() || m_height != pixels.GetHeight() )
            return false;
        bool good = pixels.PixelIs( 5, 110, m_clear[ 0 ], m_clear[ 1 ], m_clear[ 2 ] ) &&
                    pixels.PixelIs( 85, 15, m_clear[ 0 ], m_clear[ 1 ], m_clear[ 2 ] ) &&
                    pixels.PixelIs( 40, 30, m_quad[ 0 ], m_quad[ 1 ], m_quad[ 2 ] );
        if ( m_textureName.IsNULLOrEmpty() )
            good = good && pixels.PixelIs( 120, 80, m_clear[ 0 ], m_clear[ 1 ], m_clear[ 2 ] );
        else
            good = good && pixels.PixelIs( 120, 80, colours[ m_textureColour ][ 0 ], colours[ m_textureColour ][ 1 ], colours[ m_textureColour ][ 2 ] );
        return good;
    }

    /** Gives the first window of the line a new size */
    bool ResizeWindow( UInt32 width, UInt32 height )
    {GUCEF_TRACE;

        if ( !GetFixture()->ResizeWindow( m_windowId, width, height ) )
            return false;
        m_width = width;
        m_height = height;
        return true;
    }

    private:

    CLineSide( const CLineSide& src );                /**< not implemented */
    CLineSide& operator=( const CLineSide& src );     /**< not implemented */

    private:

    COgreLineFixtureModule m_module;
    CORE::CString m_platformBackend;
    UInt32 m_windowId;
    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_textureCount;
    CORE::CString m_textureName;
    UInt32 m_textureColour;
    bool m_started;
    UInt8 m_clear[ 3 ];
    UInt8 m_quad[ 3 ];
};

/*-------------------------------------------------------------------------*/

/** Resident memory, threads and time after a step of the start-up of a pair */
class CStartupSample
{
    public:

    CStartupSample( void ) : m_label(), m_milliSeconds( 0 ), m_residentKiloBytes( 0 ), m_threads( 0 ) {GUCEF_TRACE;}

    void Take( const CORE::CString& label, UInt64 startMilliSeconds )
    {GUCEF_TRACE;

        m_label = label;
        m_milliSeconds = GetMilliSecondsNow() - startMilliSeconds;
        m_residentKiloBytes = ReadResidentKiloBytes();
        m_threads = CountProcessThreads();
    }

    const CORE::CString& GetLabel( void ) const {GUCEF_TRACE; return m_label; }
    UInt64 GetMilliSeconds( void ) const {GUCEF_TRACE; return m_milliSeconds; }
    UInt64 GetResidentKiloBytes( void ) const {GUCEF_TRACE; return m_residentKiloBytes; }
    UInt32 GetThreads( void ) const {GUCEF_TRACE; return m_threads; }

    private:

    CORE::CString m_label;
    UInt64 m_milliSeconds;
    UInt64 m_residentKiloBytes;
    UInt32 m_threads;
};

/*-------------------------------------------------------------------------*/

/** A window of Ogre 1.x and a window of OgreNext, made on the renderers of a pair, and the way to take them down in an order */
class CPairRig
{
    public:

    /** 'headless' makes the windows of both lines offscreen surfaces of the engines, with no platform window driver */
    explicit CPairRig( bool headless )
        : m_ogre( OGRELINE_OGRE1X, headless ? CORE::CString( OffscreenBackendName ) : GetPlatformWindowBackendName(), 0, 0, 255, 255, 255, 0 )
        , m_next( OGRELINE_OGRENEXT, headless ? CORE::CString( OffscreenBackendName ) : GetPlatformWindowBackendName(), 0, 255, 0, 255, 0, 255 )
        , m_headless( headless )
        , m_platformLoaded( false )
        , m_baseline()
        , m_afterFirst()
        , m_afterBoth()
        , m_firstIsOgre( true )
    {GUCEF_TRACE;

    }

    ~CPairRig()
    {GUCEF_TRACE;

        TearDown( true, GUCEF_NULL );
    }

    CLineSide& GetOgre( void ) {GUCEF_TRACE; return m_ogre; }
    CLineSide& GetNext( void ) {GUCEF_TRACE; return m_next; }
    const CStartupSample& GetBaseline( void ) const {GUCEF_TRACE; return m_baseline; }
    const CStartupSample& GetAfterFirst( void ) const {GUCEF_TRACE; return m_afterFirst; }
    const CStartupSample& GetAfterBoth( void ) const {GUCEF_TRACE; return m_afterBoth; }
    bool IsFirstOgre( void ) const {GUCEF_TRACE; return m_firstIsOgre; }

    /** Starts the lines one after the other, the line that 'ogreFirst' says first, each with a window that has drawn a frame */
    bool SetUp( const CORE::CString& rendererOgre, const CORE::CString& rendererNext, bool ogreFirst, CORE::CString& reason )
    {GUCEF_TRACE;

        m_firstIsOgre = ogreFirst;
        m_baseline.Take( "no engine", GetMilliSecondsNow() );
        const UInt64 start = GetMilliSecondsNow();

        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        m_platformLoaded = !m_headless;
        if ( !m_headless )
        {
            const CORE::CString pluginName = GetPlatformWindowPluginName();
            if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/" + pluginName, PlatformPluginGroup, true ) )
                if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/" + pluginName + "_d", PlatformPluginGroup, true ) )
                {
                    reason = "the plugin " + pluginName + " is not beside the test application";
                    return false;
                }
        }

        CLineSide& first = ogreFirst ? m_ogre : m_next;
        CLineSide& second = ogreFirst ? m_next : m_ogre;
        if ( !first.Start( ogreFirst ? rendererOgre : rendererNext, reason ) || !first.GetFixture()->RenderFrame( first.GetWindowId(), GUCEF_NULL ) )
        {
            if ( reason.IsNULLOrEmpty() )
                reason = "the first frame of " + GetOgreLineName( first.GetLine() ) + " failed";
            return false;
        }
        m_afterFirst.Take( GetOgreLineName( first.GetLine() ) + " window and first frame", start );

        const UInt64 secondStart = GetMilliSecondsNow();
        if ( !second.Start( ogreFirst ? rendererNext : rendererOgre, reason ) || !second.GetFixture()->RenderFrame( second.GetWindowId(), GUCEF_NULL ) )
        {
            if ( reason.IsNULLOrEmpty() )
                reason = "the first frame of " + GetOgreLineName( second.GetLine() ) + " failed";
            return false;
        }
        m_afterBoth.Take( "both lines, " + GetOgreLineName( second.GetLine() ) + " window and first frame", secondStart );
        return true;
    }

    /**
     *  Takes the pair down, the line that 'ogreFirst' says first. 'otherStillDraws' tells whether the line that is left drew a
     *  frame with the right pixels after the first one was gone
     */
    void TearDown( bool ogreFirst, bool* otherStillDraws )
    {GUCEF_TRACE;

        CLineSide& first = ogreFirst ? m_ogre : m_next;
        CLineSide& second = ogreFirst ? m_next : m_ogre;
        first.Stop();
        if ( GUCEF_NULL != otherStillDraws )
            *otherStillDraws = second.IsStarted() && second.DrawAndCheck() && second.DrawAndCheck();
        second.Stop();
        if ( m_platformLoaded )
        {
            CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PlatformPluginGroup );
            ClearPluginEntries( PlatformPluginGroup );
        }
        m_platformLoaded = false;
    }

    private:

    CPairRig( const CPairRig& src );                /**< not implemented */
    CPairRig& operator=( const CPairRig& src );     /**< not implemented */

    private:

    CLineSide m_ogre;
    CLineSide m_next;
    bool m_headless;
    bool m_platformLoaded;
    CStartupSample m_baseline;
    CStartupSample m_afterFirst;
    CStartupSample m_afterBoth;
    bool m_firstIsOgre;
};

/*-------------------------------------------------------------------------*/

/** A pair of renderers: the one of Ogre 1.x and the one of OgreNext */
class CRendererPair
{
    public:

    CRendererPair( const CORE::CString& rendererOgre, const CORE::CString& rendererNext )
        : m_rendererOgre( rendererOgre ), m_rendererNext( rendererNext ) {GUCEF_TRACE;}

    const CORE::CString& GetRendererOgre( void ) const {GUCEF_TRACE; return m_rendererOgre; }
    const CORE::CString& GetRendererNext( void ) const {GUCEF_TRACE; return m_rendererNext; }

    /** T6 for two OpenGL renderers, T8 for two Vulkan renderers, T7 for a mix; T14 for every pair on Windows */
    CORE::CString GetCaseName( void ) const
    {GUCEF_TRACE;

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        return "T14";
        #else
        if ( m_rendererOgre.Equals( "OpenGL", false ) && m_rendererNext.Equals( "OpenGL", false ) )
            return "T6";
        if ( m_rendererOgre.Equals( "Vulkan", false ) && m_rendererNext.Equals( "Vulkan", false ) )
            return "T8";
        return "T7";
        #endif
    }

    CORE::CString GetLabel( void ) const
    {GUCEF_TRACE;

        return GetCaseName() + " Ogre 1.x " + m_rendererOgre + " with OgreNext " + m_rendererNext;
    }

    private:

    CORE::CString m_rendererOgre;
    CORE::CString m_rendererNext;
};

typedef GUCEF::vector< CRendererPair > TRendererPairVector;

/*-------------------------------------------------------------------------*/

/**
 *  The pairs to run: GUCEF_TEST_OGRE_COEXIST_PAIRS lists them as "OpenGL+OpenGL,Vulkan+OpenGL" (Ogre 1.x first). Without it Linux runs
 *  the four pairs of OpenGL and Vulkan and Windows runs Direct3D 11 with Direct3D 11, OpenGL (WGL) with OpenGL and Direct3D 11 with Vulkan
 *  in both assignments; a pair with a renderer that the machine does not have is skipped
 */
TRendererPairVector
GetPairsToRun( void )
{GUCEF_TRACE;

    TRendererPairVector pairs;
    const CORE::CString selection = CORE::GetEnv( "GUCEF_TEST_OGRE_COEXIST_PAIRS" );
    if ( selection.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
        pairs.push_back( CRendererPair( "Direct3D 11", "Direct3D 11" ) );
        pairs.push_back( CRendererPair( "OpenGL", "OpenGL" ) );
        pairs.push_back( CRendererPair( "Direct3D 11", "Vulkan" ) );
        pairs.push_back( CRendererPair( "Vulkan", "Direct3D 11" ) );
        #else
        pairs.push_back( CRendererPair( "OpenGL", "OpenGL" ) );
        pairs.push_back( CRendererPair( "Vulkan", "OpenGL" ) );
        pairs.push_back( CRendererPair( "OpenGL", "Vulkan" ) );
        pairs.push_back( CRendererPair( "Vulkan", "Vulkan" ) );
        #endif
        return pairs;
    }
    CORE::CString::StringVector items = selection.ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString::StringVector parts = items[ i ].ParseElements( '+', false );
        if ( 2 == parts.size() )
            pairs.push_back( CRendererPair( parts[ 0 ], parts[ 1 ] ) );
    }
    return pairs;
}

/*-------------------------------------------------------------------------*/

/** Draws the frames of an order such as "ABAB" (A is Ogre 1.x, B is OgreNext); before each frame the other line does resource work */
bool
RunFrameOrder( CPairRig& rig, const char* order )
{GUCEF_TRACE;

    for ( const char* step = order; '\0' != *step; ++step )
    {
        CLineSide& drawing = 'A' == *step ? rig.GetOgre() : rig.GetNext();
        CLineSide& working = 'A' == *step ? rig.GetNext() : rig.GetOgre();
        if ( !working.DoResourceWork() || !drawing.DrawAndCheck() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RunFrameOrder: order " << order << " failed at step " << (UInt32) ( step - order ) << " drawing " << GetOgreLineName( drawing.GetLine() ) );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  A second window of 'resized' with a clear colour and a quad is made, resized and closed, and the first window of 'resized' gets a new size,
 *  while the window of 'other' keeps drawing; every frame has the right pixels. The windows of one line draw geometry in turns
 */
bool
RunResizeAndClose( CLineSide& resized, CLineSide& other )
{GUCEF_TRACE;

    IOgreLineFixture* fixture = resized.GetFixture();
    const UInt32 windowId = fixture->MakeWindow( 100, 80, GetPlatformWindowBackendName() );
    if ( 0 == windowId || !fixture->SetClearColour( windowId, 255, 0, 0 ) || !fixture->SetQuad( windowId, 10, 10, 60, 40, 0, 255, 255 ) )
        return false;
    COgreLineFixturePixels pixels;
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !fixture->RenderFrame( windowId, &pixels ) || 100 != pixels.GetWidth() || 80 != pixels.GetHeight() ||
             !pixels.PixelIs( 90, 70, 255, 0, 0 ) || !pixels.PixelIs( 40, 30, 0, 255, 255 ) )
            return false;
        if ( !resized.DrawAndCheck() || !other.DrawAndCheck() )
            return false;
    }

    // a new size of the second window of one line while the other line draws
    if ( !fixture->ResizeWindow( windowId, 200, 150 ) || !other.DrawAndCheck() )
        return false;
    if ( !fixture->RenderFrame( windowId, &pixels ) || 200 != pixels.GetWidth() || 150 != pixels.GetHeight() ||
         !pixels.PixelIs( 190, 140, 255, 0, 0 ) || !pixels.PixelIs( 40, 30, 0, 255, 255 ) )
        return false;

    // and of the first window, which keeps its quads
    if ( !resized.ResizeWindow( 200, 150 ) || !other.DrawAndCheck() || !resized.DrawAndCheck() )
        return false;
    if ( !resized.ResizeWindow( WindowWidth, WindowHeight ) || !other.DrawAndCheck() || !resized.DrawAndCheck() )
        return false;

    // the second window goes and the other line keeps drawing, and so does the first window of the line that lost one
    if ( !fixture->CloseWindow( windowId ) )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( !other.DrawAndCheck() || !resized.DrawAndCheck() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A window of the platform window driver with its own OpenGL context, that no rendering engine knows, with a picture of its own */
class CPlainGlWindow
{
    public:

    CPlainGlWindow( UInt8 clearR, UInt8 clearG, UInt8 clearB )
        : m_window()
        , m_clearColor( GUCEF_NULL )
        , m_clear( GUCEF_NULL )
        , m_readPixels( GUCEF_NULL )
        , m_genTextures( GUCEF_NULL )
        , m_bindTexture( GUCEF_NULL )
        , m_isTexture( GUCEF_NULL )
        , m_getError( GUCEF_NULL )
        , m_texture( 0 )
    {GUCEF_TRACE;

        m_colour[ 0 ] = clearR; m_colour[ 1 ] = clearG; m_colour[ 2 ] = clearB;
    }

    ~CPlainGlWindow()
    {GUCEF_TRACE;

        Close();
    }

    /** Makes the window with a texture in its context; false when the platform window driver makes no OpenGL contexts */
    bool Open( void )
    {GUCEF_TRACE;

        GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( GetPlatformWindowBackendName() );
        if ( backend.IsNULL() )
            return false;
        m_window = backend->CreateWindowContext( "PlainGlWindow", WindowWidth, WindowHeight, false );
        if ( m_window.IsNULL() )
            return false;
        const TGetProcAddress getProcAddress = (TGetProcAddress) CORE::StringToPointer( m_window->GetProperty( "GL_GETPROCADDRESS" ) );
        if ( GUCEF_NULL == getProcAddress || !m_window->MakeGraphicsContextCurrent() )
            return false;
        m_clearColor = (TClearColor) getProcAddress( "glClearColor" );
        m_clear = (TClear) getProcAddress( "glClear" );
        m_readPixels = (TReadPixels) getProcAddress( "glReadPixels" );
        m_genTextures = (TGenTextures) getProcAddress( "glGenTextures" );
        m_bindTexture = (TBindTexture) getProcAddress( "glBindTexture" );
        m_isTexture = (TIsTexture) getProcAddress( "glIsTexture" );
        m_getError = (TGetError) getProcAddress( "glGetError" );
        if ( GUCEF_NULL == m_clearColor || GUCEF_NULL == m_clear || GUCEF_NULL == m_readPixels || GUCEF_NULL == m_genTextures ||
             GUCEF_NULL == m_bindTexture || GUCEF_NULL == m_isTexture || GUCEF_NULL == m_getError )
            return false;

        // the clear colour is state of the context and is set once: drawing in the context of somebody else shows
        m_clearColor( m_colour[ 0 ] / 255.0f, m_colour[ 1 ] / 255.0f, m_colour[ 2 ] / 255.0f, 1.0f );
        // and so is a name far above the ones that the engines have made
        for ( UInt32 i=0; i<ExtraNames; ++i )
            m_genTextures( 1, &m_texture );
        m_bindTexture( Texture2D, m_texture );
        return DrawAndCheck();
    }

    /** Draws in the window, outside of its redraw event, and checks the pixels, the texture and that the window is the active owner */
    bool DrawAndCheck( void )
    {GUCEF_TRACE;

        if ( m_window.IsNULL() || !m_window->MakeGraphicsContextCurrent() )
            return false;
        const CORE::CIThreadCurrentContextOwner* owner = CORE::CCoreGlobal::Instance()->GetThreadCurrentContextArbiter().GetActiveOwner();
        if ( GUCEF_NULL == owner || owner != dynamic_cast< const CORE::CIThreadCurrentContextOwner* >( m_window.GetPointerAlways() ) )
            return false;
        while ( 0 != m_getError() ) {}
        m_clear( ColourBufferBit );
        UInt8 pixel[ 4 ] = { 1, 2, 3, 4 };
        m_readPixels( WindowWidth / 2, WindowHeight / 2, 1, 1, FormatRgba, TypeUnsignedByte, pixel );
        return 0 == m_getError() && 0 != m_isTexture( m_texture ) &&
               m_colour[ 0 ] == pixel[ 0 ] && m_colour[ 1 ] == pixel[ 1 ] && m_colour[ 2 ] == pixel[ 2 ];
    }

    void Close( void )
    {GUCEF_TRACE;

        m_window.Unlink();
    }

    private:

    typedef void* ( *TGetProcAddress )( const char* name );
    typedef void ( *TClearColor )( float r, float g, float b, float a );
    typedef void ( *TClear )( unsigned int mask );
    typedef void ( *TReadPixels )( int x, int y, int width, int height, unsigned int format, unsigned int type, void* pixels );
    typedef void ( *TGenTextures )( int count, UInt32* names );
    typedef void ( *TBindTexture )( unsigned int target, unsigned int name );
    typedef unsigned char ( *TIsTexture )( unsigned int name );
    typedef unsigned int ( *TGetError )( void );

    enum
    {
        ExtraNames       = 5000 ,
        ColourBufferBit  = 0x4000 ,
        Texture2D        = 0x0DE1 ,
        FormatRgba       = 0x1908 ,
        TypeUnsignedByte = 0x1401
    };

    CPlainGlWindow( const CPlainGlWindow& src );                /**< not implemented */
    CPlainGlWindow& operator=( const CPlainGlWindow& src );     /**< not implemented */

    private:

    GUI::TWindowContextPtr m_window;
    TClearColor m_clearColor;
    TClear m_clear;
    TReadPixels m_readPixels;
    TGenTextures m_genTextures;
    TBindTexture m_bindTexture;
    TIsTexture m_isTexture;
    TGetError m_getError;
    UInt32 m_texture;
    UInt8 m_colour[ 3 ];
};

/*-------------------------------------------------------------------------*/

/** Draws two windows with OpenGL contexts of their own between the frames and the resource work of both lines; the first one is closed on the way */
bool
RunWithPlainGlWindows( CPairRig& rig, CPlainGlWindow& firstWindow, CPlainGlWindow& secondWindow )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
    {
        if ( !firstWindow.DrawAndCheck() || !rig.GetOgre().DrawAndCheck() ||
             !secondWindow.DrawAndCheck() || !rig.GetNext().DrawAndCheck() ||
             !firstWindow.DrawAndCheck() || !secondWindow.DrawAndCheck() ||
             !rig.GetOgre().DoResourceWork() || !firstWindow.DrawAndCheck() ||
             !rig.GetNext().DoResourceWork() || !secondWindow.DrawAndCheck() ||
             !RunFrameOrder( rig, "AB" ) )
            return false;
    }

    // the window that closes is the active owner, and then it is not
    if ( !firstWindow.DrawAndCheck() )
        return false;
    firstWindow.Close();
    if ( !RunFrameOrder( rig, "ABBA" ) || !secondWindow.DrawAndCheck() || !rig.GetNext().DrawAndCheck() )
        return false;
    secondWindow.Close();
    return RunFrameOrder( rig, "BAAB" );
}

/*-------------------------------------------------------------------------*/

void
LogSample( const CStartupSample& sample, const CStartupSample& before, const CORE::CString& pairLabel )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "T13 start-up cost " << pairLabel << ": " << sample.GetLabel() << " took " << sample.GetMilliSeconds()
        << " ms, resident memory " << sample.GetResidentKiloBytes() << " kB (+" << ( sample.GetResidentKiloBytes() - before.GetResidentKiloBytes() )
        << " kB), " << sample.GetThreads() << " threads (+" << ( (Int32) sample.GetThreads() - (Int32) before.GetThreads() ) << ")" );
}

/*-------------------------------------------------------------------------*/

void
TestRendererPair( const CRendererPair& pair )
{GUCEF_TRACE;

    const CORE::CString label = pair.GetLabel();

    // the first run: Ogre 1.x starts first and goes first
    CPairRig rig( false );
    CORE::CString reason;
    const bool ready = rig.SetUp( pair.GetRendererOgre(), pair.GetRendererNext(), true, reason );

    GUCEF_TESTFW_TESTCASE( ( label + ": each window shows its clear colour and quads in the frame orders ABAB, AABB and BBAA, with texture work of the other line between the frames" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( rig.GetOgre().DrawAndCheck() );
            ASSERT_TRUE( rig.GetNext().DrawAndCheck() );
            ASSERT_TRUE( RunFrameOrder( rig, "ABAB" ) );
            ASSERT_TRUE( RunFrameOrder( rig, "AABB" ) );
            ASSERT_TRUE( RunFrameOrder( rig, "BBAA" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( "T9 " + label + ": a window of one line is resized and closed while the other line keeps drawing, in both directions" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( RunResizeAndClose( rig.GetOgre(), rig.GetNext() ) );
            ASSERT_TRUE( RunResizeAndClose( rig.GetNext(), rig.GetOgre() ) );
            ASSERT_TRUE( RunFrameOrder( rig, "ABBA" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( "T9 " + label + ": the first window of a line is closed while a later one of the line and the other line keep drawing, in both directions" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( rig.GetOgre().ReplaceWindow() );
            ASSERT_TRUE( RunFrameOrder( rig, "ABBA" ) );
            ASSERT_TRUE( rig.GetNext().ReplaceWindow() );
            ASSERT_TRUE( RunFrameOrder( rig, "ABBA" ) );
            ASSERT_TRUE( RunResizeAndClose( rig.GetOgre(), rig.GetNext() ) );
            ASSERT_TRUE( RunResizeAndClose( rig.GetNext(), rig.GetOgre() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( "T16 " + label + ": windows with OpenGL contexts of their own draw on the thread of both lines, and every one keeps its context" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            CPlainGlWindow firstWindow( 255, 0, 0 );
            CPlainGlWindow secondWindow( 0, 255, 255 );
            ASSERT_TRUE( firstWindow.Open() );
            ASSERT_TRUE( secondWindow.Open() );
            ASSERT_TRUE( RunWithPlainGlWindows( rig, firstWindow, secondWindow ) );
            #else
            GUCEF_TESTFW_SKIP( "the platform window driver of this test makes no OpenGL contexts here" );
            #endif
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( "T10 " + label + ": Ogre 1.x is unloaded first, OgreNext keeps drawing and is unloaded after it" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            bool otherStillDraws = false;
            rig.TearDown( true, &otherStillDraws );
            ASSERT_TRUE( otherStillDraws );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the second run: OgreNext starts first and goes first
    CPairRig secondRig( false );
    CORE::CString secondReason;
    const bool secondReady = ready && secondRig.SetUp( pair.GetRendererOgre(), pair.GetRendererNext(), false, secondReason );

    GUCEF_TESTFW_TESTCASE( ( "T10 " + label + ": OgreNext is unloaded first, Ogre 1.x keeps drawing and is unloaded after it" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( secondReady );
            ASSERT_TRUE( RunFrameOrder( secondRig, "BABA" ) );
            bool otherStillDraws = false;
            secondRig.TearDown( false, &otherStillDraws );
            ASSERT_TRUE( otherStillDraws );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( "T13 " + label + ": start-up cost of one plugin set and of both, written to the test log" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ASSERT_TRUE( secondReady );
            LogSample( rig.GetAfterFirst(), rig.GetBaseline(), label + ", Ogre 1.x started first" );
            LogSample( rig.GetAfterBoth(), rig.GetAfterFirst(), label + ", Ogre 1.x started first" );
            LogSample( secondRig.GetAfterFirst(), secondRig.GetBaseline(), label + ", OgreNext started first" );
            LogSample( secondRig.GetAfterBoth(), secondRig.GetAfterFirst(), label + ", OgreNext started first" );
            ASSERT_TRUE( 0 != rig.GetAfterFirst().GetResidentKiloBytes() );
            ASSERT_TRUE( rig.GetAfterBoth().GetResidentKiloBytes() >= rig.GetAfterFirst().GetResidentKiloBytes() );
            ASSERT_TRUE( rig.GetAfterBoth().GetThreads() >= rig.GetAfterFirst().GetThreads() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The renderers of the headless pairs: Ogre 1.x draws with OpenGL on the EGL device, OgreNext with Vulkan (null window) or OpenGL (headless EGL) */
TRendererPairVector
GetHeadlessPairs( void )
{GUCEF_TRACE;

    TRendererPairVector pairs;
    if ( !CORE::GetEnv( "GUCEF_TEST_OGRE_COEXIST_PAIRS" ).IsNULLOrEmpty() )
    {
        // the selection names pairs for both kinds of cases; the ones that draw Ogre 1.x with OpenGL are the headless pairs
        const TRendererPairVector selected = GetPairsToRun();
        for ( size_t i=0; i<selected.size(); ++i )
            if ( selected[ i ].GetRendererOgre().Equals( "OpenGL", false ) )
                pairs.push_back( selected[ i ] );
        return pairs;
    }
    pairs.push_back( CRendererPair( "OpenGL", "Vulkan" ) );
    pairs.push_back( CRendererPair( "OpenGL", "OpenGL" ) );
    return pairs;
}

/*-------------------------------------------------------------------------*/

/**
 *  One run of a headless pair: both lines start in the order that 'ogreFirst' says, each draws offscreen pixels in the frame orders
 *  with texture work of the other line between the frames, and the pair is taken down with the line that 'ogreFirst' says unloaded
 *  first. The two lines can use the same EGL device: the line that is left has to draw on after the first unload.
 */
bool
RunHeadlessPair( const CRendererPair& pair, bool ogreFirst, CORE::CString& reason )
{GUCEF_TRACE;

    COgreLineLogRecorder recorder;
    CPairRig rig( true );
    if ( !rig.SetUp( pair.GetRendererOgre(), pair.GetRendererNext(), ogreFirst, reason ) )
        return false;
    bool good = rig.GetOgre().DrawAndCheck() && rig.GetNext().DrawAndCheck() &&
                RunFrameOrder( rig, "ABAB" ) && RunFrameOrder( rig, "AABB" ) && RunFrameOrder( rig, "BBAA" );
    if ( !good )
        reason = "the offscreen pixels of a line are not the ones drawn";
    bool otherStillDraws = false;
    rig.TearDown( ogreFirst, &otherStillDraws );
    if ( good && !otherStillDraws )
    {
        reason = "the line that is left does not draw after the unload of the other line";
        good = false;
    }
    if ( good && 0 != recorder.Count( "failed to make its context current" ) )
    {
        reason = "a render system lost its context";
        good = false;
    }
    return good;
}

/*-------------------------------------------------------------------------*/

void
TestHeadlessPair( const CRendererPair& pair )
{GUCEF_TRACE;

    const CORE::CString label = "Ogre 1.x " + pair.GetRendererOgre() + " with OgreNext " + pair.GetRendererNext();

    GUCEF_TESTFW_TESTCASE( ( "T11 " + label + ": offscreen pixels of both lines without a display, Ogre 1.x is unloaded first and OgreNext after it" ).C_String() )
        try
        {
            CORE::CString reason;
            const bool good = RunHeadlessPair( pair, true, reason );
            if ( !good && reason.HasSubstr( "is not available to" ) >= 0 )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            if ( !good )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RunHeadlessPair: " << reason );
            ASSERT_TRUE( good );
        }
        catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // the second run starts on what the first one left behind: the EGL display of the device has to be usable again
    GUCEF_TESTFW_TESTCASE( ( "T11 " + label + ": offscreen pixels of both lines without a display, OgreNext is unloaded first and Ogre 1.x after it" ).C_String() )
        try
        {
            CORE::CString reason;
            const bool good = RunHeadlessPair( pair, false, reason );
            if ( !good && reason.HasSubstr( "is not available to" ) >= 0 )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            if ( !good )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RunHeadlessPair: " << reason );
            ASSERT_TRUE( good );
        }
        catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWindowPairTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.WindowPairs" );

    const CORE::CString noWindowReason = GetNoWindowReason();
    if ( !noWindowReason.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "T6 to T10, T13, T14 window pairs: windows of both lines are made on an X server for tests (Xvfb) with GUCEF_TEST_X11_WINDOWS=1 on Linux and on Windows unless GUCEF_TEST_RENDER_GPU=0" )
            GUCEF_TESTFW_SKIP( noWindowReason.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    const TRendererPairVector pairs = GetPairsToRun();
    for ( size_t i=0; i<pairs.size(); ++i )
        TestRendererPair( pairs[ i ] );
}

/*-------------------------------------------------------------------------*/

void
PerformHeadlessPairTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "OgreLineCoexistence.HeadlessPairs" );

    const CORE::CString noHeadlessReason = GetNoHeadlessReason();
    if ( !noHeadlessReason.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "T11 headless pairs: offscreen pixels of both lines are drawn only in a process without a display" )
            GUCEF_TESTFW_SKIP( noHeadlessReason.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    const TRendererPairVector pairs = GetHeadlessPairs();
    for ( size_t i=0; i<pairs.size(); ++i )
        TestHeadlessPair( pairs[ i ] );
}

/*-------------------------------------------------------------------------*/
