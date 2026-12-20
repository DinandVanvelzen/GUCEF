/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

// the workbench before the headers of X11, whose macros clash with names of GUCEF
#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */

#include <stdexcept>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_GUI_CGUIINPUTADAPTER_H
#include "gucefGUI_CGUIInputAdapter.h"
#define GUCEF_GUI_CGUIINPUTADAPTER_H
#endif /* GUCEF_GUI_CGUIINPUTADAPTER_H ? */

#ifndef GUCEF_GUI_STANDARDTHEMES_H
#include "gucefGUI_StandardThemes.h"
#define GUCEF_GUI_STANDARDTHEMES_H
#endif /* GUCEF_GUI_STANDARDTHEMES_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
#ifndef GUCEF_CORE_CX11EVENTDISPATCHER_H
#include "linux/gucefCORE_CX11EventDispatcher.h"
#define GUCEF_CORE_CX11EVENTDISPATCHER_H
#endif /* GUCEF_CORE_CX11EVENTDISPATCHER_H ? */
#endif

#include "TestAssetWorkbenchSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const GuiPluginGroup = "assetWorkbenchTestGuiPlugins";

/** Told at the start of a frame that only has to be drawn */
class CIdleFrameCallback : public ASSETWORKBENCH::CIStageFrameCallback
{
    public:

    CIdleFrameCallback( void ) : ASSETWORKBENCH::CIStageFrameCallback() {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }
};

bool
EnvIs( const char* name, char value )
{
    const char* text = ::getenv( name );
    return GUCEF_NULL != text && value == text[ 0 ];
}

bool
HasDisplay( void )
{
    const char* display = ::getenv( "DISPLAY" );
    return GUCEF_NULL != display && '\0' != display[ 0 ];
}

/** Whether the X server of DISPLAY can be reached: the windows of the tests are made on it, and nothing can be shown without it */
bool
IsXServerReachable( void )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    static int reachable = -1;
    if ( reachable < 0 )
        reachable = GUCEF_NULL != CORE::CX11EventDispatcher::Instance()->GetDisplay() ? 1 : 0;
    return 1 == reachable;
    #else
    return true;
    #endif
}

}

/*-------------------------------------------------------------------------*/

ETestWindowMode
GetTestWindowMode( void )
{GUCEF_TRACE;

    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return TESTWINDOWMODE_NONE;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( HasDisplay() )
        return EnvIs( "GUCEF_TEST_X11_WINDOWS", '1' ) && IsXServerReachable() ? TESTWINDOWMODE_X11 : TESTWINDOWMODE_NONE;
    return TESTWINDOWMODE_OFFSCREEN;
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return TESTWINDOWMODE_WIN32;
    #else
    return TESTWINDOWMODE_NONE;
    #endif
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoWindowReason( void )
{GUCEF_TRACE;

    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    if ( HasDisplay() && EnvIs( "GUCEF_TEST_X11_WINDOWS", '1' ) && !IsXServerReachable() )
        return CORE::CString( "GUCEF_TEST_X11_WINDOWS=1 needs an X server and the X server of DISPLAY=" ) + ::getenv( "DISPLAY" ) + " cannot be reached: start one (xvfb-run -a) or unset DISPLAY for the offscreen windows";
    if ( HasDisplay() )
        return "windows on the X server of DISPLAY are made only with GUCEF_TEST_X11_WINDOWS=1 (a server for tests such as Xvfb)";
    return "the platform has no window mode for these tests";
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetTestRenderer( void )
{GUCEF_TRACE;

    // the headless surface is one of EGL: offscreen windows are OpenGL ones
    const char* renderer = ::getenv( "GUCEF_TEST_OGRE_RENDERER" );
    if ( GUCEF_NULL == renderer || '\0' == renderer[ 0 ] || TESTWINDOWMODE_OFFSCREEN == GetTestWindowMode() )
        return "OpenGL";
    return renderer;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CORE::CString
GetTestWorkDir( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( dir, "AssetWorkbenchLib_TestApp_Work" );
    return dir;
}

/*-------------------------------------------------------------------------*/

bool
RemoveTestData( void )
{GUCEF_TRACE;

    const CORE::CString dir = GetTestWorkDir();
    return !CORE::DirExists( dir ) || CORE::DeleteDir( dir, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeCleanTestDir( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString dir = GetTestWorkDir();
    CORE::AppendToPath( dir, name );
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
    CORE::CreatePathDirectories( dir + "/" );
    return dir;
}

/*-------------------------------------------------------------------------*/

bool
WriteTestFile( const CORE::CString& path, const CORE::CString& content )
{GUCEF_TRACE;

    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    if ( content.IsNULLOrEmpty() )
        return true;
    return 1 == file.Write( content.C_String(), content.Length(), 1 );
}

/*-------------------------------------------------------------------------*/

void
GetPixel( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 rgba[ 4 ] )
{GUCEF_TRACE;

    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    memcpy( rgba, data, 4 );
}

/*-------------------------------------------------------------------------*/

bool
PixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    UInt8 rgba[ 4 ];
    GetPixel( pixels, x, y, rgba );
    const bool same = abs( (Int32) rgba[ 0 ] - r ) <= tolerance && abs( (Int32) rgba[ 1 ] - g ) <= tolerance && abs( (Int32) rgba[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PixelIs: pixel " << x << "," << y << " is " << (UInt32) rgba[ 0 ] << "," << (UInt32) rgba[ 1 ] << ","
            << (UInt32) rgba[ 2 ] << "," << (UInt32) rgba[ 3 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

bool
PixelsDiffer( const IMAGE::TPixelMapPtr& pixels, Int32 x1, Int32 y1, Int32 x2, Int32 y2, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() )
        return false;
    UInt8 a[ 4 ], b[ 4 ];
    GetPixel( pixels, x1, y1, a );
    GetPixel( pixels, x2, y2, b );
    return abs( (Int32) a[ 0 ] - b[ 0 ] ) > tolerance || abs( (Int32) a[ 1 ] - b[ 1 ] ) > tolerance || abs( (Int32) a[ 2 ] - b[ 2 ] ) > tolerance;
}

/*-------------------------------------------------------------------------*/

bool
ComparePictureWithBaseline( const IMAGE::TPixelMapPtr& pixels   ,
                            const CORE::CString& baselinePath   ,
                            Int32 tolerance                     ,
                            UInt32 allowedDifferingPixels       ,
                            CORE::CString& report               )
{GUCEF_TRACE;

    report.Clear();
    if ( pixels.IsNULL() )
    {
        report = "there is no picture";
        return false;
    }
    if ( !CORE::FileExists( baselinePath ) )
    {
        report = "there is no baseline picture at " + baselinePath;
        return false;
    }

    CORE::CString problem;
    IMAGE::TPixelMapPtr current, baseline;
    if ( !ASSETWORKBENCH::CWorkbenchImageReader::ConvertToRgba8( *pixels, current, problem ) )
    {
        report = "the picture cannot be read as RGBA: " + problem;
        return false;
    }
    // decoded by the image codecs of gucefIMAGE: the VFS and the resource groups of the engine stay as they are for the tests that follow
    IMAGE::CImage baselineImage;
    if ( !baselineImage.Load( baselinePath, "png" ) || baselineImage.GetPixelMap( 0 ).IsNULL() )
    {
        report = "the baseline picture " + baselinePath + " cannot be decoded";
        return false;
    }
    if ( !ASSETWORKBENCH::CWorkbenchImageReader::ConvertToRgba8( *baselineImage.GetPixelMap( 0 ), baseline, problem ) )
    {
        report = "the baseline picture " + baselinePath + " cannot be converted: " + problem;
        return false;
    }
    if ( current->GetWidthInPixels() != baseline->GetWidthInPixels() || current->GetHeightInPixels() != baseline->GetHeightInPixels() )
    {
        report = "the picture is " + CORE::UInt32ToString( current->GetWidthInPixels() ) + "x" + CORE::UInt32ToString( current->GetHeightInPixels() ) +
                 ", the baseline picture " + CORE::UInt32ToString( baseline->GetWidthInPixels() ) + "x" + CORE::UInt32ToString( baseline->GetHeightInPixels() );
        return false;
    }

    const UInt8* a = static_cast< const UInt8* >( current->GetDataPtr() );
    const UInt8* b = static_cast< const UInt8* >( baseline->GetDataPtr() );
    const size_t pixelCount = (size_t) current->GetWidthInPixels() * current->GetHeightInPixels();
    UInt32 differing = 0;
    Int32 largest = 0;
    for ( size_t i=0; i<pixelCount; ++i, a += 4, b += 4 )
    {
        Int32 pixelLargest = 0;
        for ( UInt32 c=0; c<4; ++c )
        {
            const Int32 difference = abs( (Int32) a[ c ] - (Int32) b[ c ] );
            if ( difference > pixelLargest )
                pixelLargest = difference;
        }
        if ( pixelLargest > tolerance )
        {
            ++differing;
            if ( pixelLargest > largest )
                largest = pixelLargest;
        }
    }
    if ( differing > allowedDifferingPixels )
    {
        report = CORE::UInt32ToString( differing ) + " pixels differ from the baseline picture " + baselinePath + " by up to " +
                 CORE::Int32ToString( largest ) + " in a channel (allowed: " + CORE::UInt32ToString( allowedDifferingPixels ) +
                 " pixels beyond a difference of " + CORE::Int32ToString( tolerance ) + ")";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
GetBaselineAllowedDifferingPixels( const CORE::CString& baselineFolder, const CORE::CString& name, UInt32 defaultAllowed )
{GUCEF_TRACE;

    const CORE::CString listPath = baselineFolder + "/allowed_differences.txt";
    CORE::CDynamicBuffer content;
    if ( !CORE::FileExists( listPath ) || !content.LoadContentFromFile( listPath ) || 0 == content.GetDataSize() )
        return defaultAllowed;

    const CORE::CString text( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
    const CORE::CString::StringVector lines = text.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        if ( lines[ i ].IsNULLOrEmpty() || '#' == lines[ i ][ 0 ] )
            continue;
        const CORE::CString::StringVector words = lines[ i ].ParseElements( ' ', false );
        if ( words.size() >= 2 && words[ 0 ] == name )
            return CORE::StringToUInt32( words[ 1 ].Trim( true ).Trim( false ), defaultAllowed );
    }
    return defaultAllowed;
}

/*-------------------------------------------------------------------------*/

void
DumpPicture( const IMAGE::TPixelMapPtr& pixels, const CORE::CString& name )
{GUCEF_TRACE;

    if ( pixels.IsNULL() )
        return;

    const char* folder = ::getenv( "GUCEF_TEST_DUMP_DIR" );
    if ( GUCEF_NULL != folder && '\0' != folder[ 0 ] )
    {
        const CORE::CString targetFolder = CORE::CString( folder ) + "/" + GetTestTarget() + "/";
        CORE::CreatePathDirectories( targetFolder );
        CORE::CString problem;
        IMAGE::CPngImageCodec::WritePixelMapToFile( *pixels, targetFolder + name + ".png", problem );
    }

    const char* baselineRoot = ::getenv( "GUCEF_TEST_BASELINE_DIR" );
    if ( GUCEF_NULL == baselineRoot || '\0' == baselineRoot[ 0 ] )
        return;
    const CORE::CString baselineFolder = CORE::CString( baselineRoot ) + "/" + GetTestTarget();

    const char* toleranceText = ::getenv( "GUCEF_TEST_BASELINE_TOLERANCE" );
    const char* allowedText = ::getenv( "GUCEF_TEST_BASELINE_MAX_DIFF_PIXELS" );
    const Int32 tolerance = GUCEF_NULL == toleranceText ? 0 : CORE::StringToInt32( toleranceText, 0 );
    const UInt32 defaultAllowed = GUCEF_NULL == allowedText ? 0 : CORE::StringToUInt32( allowedText, 0 );
    const UInt32 allowed = GetBaselineAllowedDifferingPixels( baselineFolder, name, defaultAllowed );

    CORE::CString report;
    if ( !ComparePictureWithBaseline( pixels, baselineFolder + "/" + name + ".png", tolerance, allowed, report ) )
    {
        const CORE::CString message = "picture '" + name + "': " + report;
        TESTFW::CTestContext::Instance().RecordFailure( message.C_String(), __FILE__, __LINE__ );
    }
}

/*-------------------------------------------------------------------------*/

CThumbnailRecorder::CThumbnailRecorder( CORE::CNotifier* notifier, const CORE::CEvent& id )
    : CORE::CObserver()
    , count( 0 )
    , lastPath()
    , lastSize( 0 )
    , lastHadPixels( false )
    , m_eventId( id )
{GUCEF_TRACE;

    SubscribeTo( notifier, id );
}

/*-------------------------------------------------------------------------*/

CThumbnailRecorder::~CThumbnailRecorder()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CThumbnailRecorder::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( id != m_eventId )
        return;
    ++count;
    // the thumbnails: remember what the last one was about
    if ( GUCEF_NULL != eventData )
    {
        const GUI::CIThumbnailProvider::TThumbnailReadyEventData* ready = static_cast< const GUI::CIThumbnailProvider::TThumbnailReadyEventData* >( eventData );
        lastPath = ready->GetData().path;
        lastSize = ready->GetData().size;
        lastHadPixels = !ready->GetData().pixels.IsNULL();
    }
}

/*-------------------------------------------------------------------------*/

bool
ShowWorkbenchPlace( ASSETWORKBENCH::CWorkbenchShell& shell, EWorkbenchPlace place )
{
    if ( GUCEF_NULL == shell.GetFrame() )
        return false;
    GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
    switch ( place )
    {
        case WORKBENCHPLACE_CONTENT:
            return shell.ShowCatalogGrid();
        case WORKBENCHPLACE_SCENE:
        {
            ASSETWORKBENCH::CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
            if ( GUCEF_NULL == catalog || !workspaces.SwitchTo( ASSETWORKBENCH::CCatalogWorkspace::WorkspaceId ) )
                return false;
            // the viewer needs something shown; the page is put in front all the same
            catalog->ShowViewer();
            return catalog->ShowViewerPage( ASSETWORKBENCH::CCatalogWorkspace::VIEWERPAGE_SCENE );
        }
        case WORKBENCHPLACE_SOURCES:
        {
            ASSETWORKBENCH::CImportWorkspace* import = shell.GetImportWorkspace();
            return GUCEF_NULL != import && workspaces.SwitchTo( ASSETWORKBENCH::CImportWorkspace::WorkspaceId ) && import->ShowPage( ASSETWORKBENCH::CImportWorkspace::PAGE_BROWSE );
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

EWorkbenchPlace
GetWorkbenchPlace( const ASSETWORKBENCH::CWorkbenchShell& shell )
{
    if ( GUCEF_NULL == shell.GetFrame() )
        return WORKBENCHPLACE_NONE;
    const GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
    if ( ASSETWORKBENCH::CImportWorkspace::WorkspaceId == workspaces.GetActiveId() )
        return WORKBENCHPLACE_SOURCES;
    const ASSETWORKBENCH::CCatalogWorkspace* catalog = shell.GetCatalogWorkspace();
    if ( ASSETWORKBENCH::CCatalogWorkspace::WorkspaceId != workspaces.GetActiveId() || GUCEF_NULL == catalog )
        return WORKBENCHPLACE_NONE;
    if ( ASSETWORKBENCH::CCatalogWorkspace::STATE_GRID == catalog->GetState() )
        return WORKBENCHPLACE_CONTENT;
    return ASSETWORKBENCH::CCatalogWorkspace::VIEWERPAGE_SCENE == catalog->GetViewerPage() ? WORKBENCHPLACE_SCENE : WORKBENCHPLACE_NONE;
}

/*-------------------------------------------------------------------------*/

bool
LoadTestGuiPlugin( const char* moduleName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path, GuiPluginGroup, true ) || pluginControl.AddPluginFromDir( path + "_d", GuiPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

void
UnloadTestGuiPlugins( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( GuiPluginGroup );
}

/*-------------------------------------------------------------------------*/

void
LoadCommonTestPlugins( void )
{GUCEF_TRACE;

    // the order of the programs: of two plugins that declare one archive type the one loaded last is used, so the disc image reader comes before libarchive
    // (which also reads an iso) and the zip reader after it (libarchive reads zip members by scanning)
    LoadTestGuiPlugin( "vfspluginISO9660" );
    LoadTestGuiPlugin( "vfspluginLIBARCHIVE" );
    LoadTestGuiPlugin( "vfspluginZIP" );
    LoadTestGuiPlugin( "vfspluginUNITYPACKAGE" );
    // the files of a remote asset store: its share is mounted as an archive of the type "drn"
    LoadTestGuiPlugin( "vfspluginDRN" );
    LoadTestGuiPlugin( "fontpluginFREETYPE" );

    // what the catalogue of the primary store needs: JSON and compression for its files, the table codec and the database of the VFS tables
    LoadTestGuiPlugin( "dstorepluginJSONPARSER" );
    LoadTestGuiPlugin( "codecspluginZLIB" );
    // the sealing and key derivation of the credential stores of the sign in of the online stores
    LoadTestGuiPlugin( "codecspluginMONOCYPHER" );
    LoadTestGuiPlugin( "tablecodecpluginPARQUET" );
    LoadTestGuiPlugin( "dbpluginVFSTABLES" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetTestTarget( void )
{GUCEF_TRACE;

    return GetTestBackend().GetCookTarget();
}

/*-------------------------------------------------------------------------*/

bool
TestTargetHasCapability( ASSETWORKBENCH::CStageCapabilities::ECapability capability )
{GUCEF_TRACE;

    return ASSETWORKBENCH::CWorkbenchCapabilityGate::Has( &GetTestBackend(), capability );
}

/*-------------------------------------------------------------------------*/

void
SkipWithoutCapability( ASSETWORKBENCH::CStageCapabilities::ECapability capability )
{GUCEF_TRACE;

    if ( TestTargetHasCapability( capability ) )
        return;
    const CORE::CString reason = "the cook target " + GetTestTarget() + " lacks the capability " + ASSETWORKBENCH::CStageCapabilities::GetName( capability );
    GUCEF_TESTFW_SKIP( reason.C_String() );
}

/*-------------------------------------------------------------------------*/

CTestSourceModels::CTestSourceModels( void )
    : m_usable( TestTargetHasCapability( ASSETWORKBENCH::CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT ) )
    , m_converter( false )
{GUCEF_TRACE;

    if ( m_usable )
        return;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString plugins[] = { "assetpluginGLTF", "assetcooker" + GetTestTarget().Uppercase() };
    m_converter = true;
    m_usable = true;
    for ( UInt32 p=0; p<2; ++p )
    {
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/" + plugins[ p ] + "_d", "testsourcemodels", true ) &&
             !pluginControl.AddPluginFromDir( "$MODULEDIR$/" + plugins[ p ], "testsourcemodels", true )          )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTestSourceModels: The plugin " << plugins[ p ] << " cannot be loaded" );
            m_usable = false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CTestSourceModels::~CTestSourceModels()
{GUCEF_TRACE;

    if ( !m_converter )
        return;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( "testsourcemodels" );
    pluginControl.ClearMetaDataFromGroup( "testsourcemodels" );
}

/*-------------------------------------------------------------------------*/

bool
CTestSourceModels::IsUsable( void ) const
{GUCEF_TRACE;

    return m_usable;
}

/*-------------------------------------------------------------------------*/

bool
CTestSourceModels::HasConverter( void ) const
{GUCEF_TRACE;

    return m_converter;
}

/*-------------------------------------------------------------------------*/

void
SkipWithoutWorkspace( const CORE::CString& workspaceId )
{GUCEF_TRACE;

    CORE::CString unavailable;
    if ( ASSETWORKBENCH::CWorkbenchCapabilityGate::IsWorkspaceAvailable( &GetTestBackend(), workspaceId, unavailable ) )
        return;
    GUCEF_TESTFW_SKIP( unavailable.C_String() );
}

/*-------------------------------------------------------------------------*/

bool
RenderTestWindowFrame( IMAGE::TPixelMapPtr* pixels )
{GUCEF_TRACE;

    GUI::TWindowContextPtr window = GetMainTestWindow();
    if ( window.IsNULL() )
        return false;
    ASSETWORKBENCH::CIWorkbenchStageBackend& backend = GetTestBackend();
    if ( GUCEF_NULL != pixels )
        return backend.CaptureWindowFrame( window, *pixels );
    CIdleFrameCallback callback;
    return backend.DrawFrame( window, callback );
}

/*-------------------------------------------------------------------------*/
