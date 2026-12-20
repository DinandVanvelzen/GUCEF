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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTSUPPORT_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#include "AssetWorkbenchLib_CStageCapabilities.h"
#define ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Where the windows of the tests are made */
enum ETestWindowMode
{
    TESTWINDOWMODE_NONE = 0 ,   /**< no windows: GUCEF_TEST_RENDER_GPU=0, or a display server the tests may not use */
    TESTWINDOWMODE_X11      ,   /**< on XWinGL windows of the X server of DISPLAY, when GUCEF_TEST_X11_WINDOWS=1 (Xvfb) */
    TESTWINDOWMODE_OFFSCREEN,   /**< the headless EGL surface of the engine, without any display server */
    TESTWINDOWMODE_WIN32        /**< on Win32 windows of the desktop of the session (Windows has no headless surface) */
};

ETestWindowMode GetTestWindowMode( void );

/** Why there are no windows, for the skip notice */
GUCEF::CORE::CString GetNoWindowReason( void );

/** The renderer the tests ask for: GUCEF_TEST_OGRE_RENDERER ("OpenGL", "Vulkan"), "OpenGL" without it and always with the headless surface */
GUCEF::CORE::CString GetTestRenderer( void );

namespace GUCEF { namespace ASSETWORKBENCH { class CIWorkbenchStageBackend; } }

/**
 *  Loads what the host of the application needs: the support library of its rendering line, the plugins that line has, the window
 *  backend, the GUI driver and the plugins of the VFS and of the data of the workbench (LoadCommonTestPlugins()). False when the
 *  host cannot be made; every test case that needs it is skipped then
 */
bool SetUpWorkbenchTests( void );

/** Unloads what SetUpWorkbenchTests() loaded */
void TearDownWorkbenchTests( void );

/** Loads one plugin of the GUI, the VFS or the data (a GUCEF generic plugin) into the plugin group of the tests; false when it is not there */
bool LoadTestGuiPlugin( const char* moduleName );

/** Unloads the plugin group of LoadTestGuiPlugin() */
void UnloadTestGuiPlugins( void );

/** The plugins every host loads: the archives of the VFS, the fonts, the JSON and compression codecs, the table codec and the table database of the VFS */
void LoadCommonTestPlugins( void );

/** The first window, kept for all tests; NULL when none can be made */
GUCEF::GUI::TWindowContextPtr GetMainTestWindow( void );
void ReleaseMainTestWindow( void );

/** The stage backend of the cook target the application is running for: the backend of the main test window */
GUCEF::ASSETWORKBENCH::CIWorkbenchStageBackend& GetTestBackend( void );

/** The cook target of GetTestBackend() */
GUCEF::CORE::CString GetTestTarget( void );

/** Whether the target of GetTestBackend() has the capability */
bool TestTargetHasCapability( GUCEF::ASSETWORKBENCH::CStageCapabilities::ECapability capability );

/** Skips the running case, with the target and the capability in the reason, when the target of GetTestBackend() lacks the capability */
void SkipWithoutCapability( GUCEF::ASSETWORKBENCH::CStageCapabilities::ECapability capability );

/**
 *  Makes source models viewable for a case on every cook target: a target that does not import source formats itself builds
 *  them in memory with the cooker of its line, whose plugin and the one of the glTF importer are loaded while an object lives.
 *  Declared before the objects that show models.
 */
class CTestSourceModels
{
    public:

    CTestSourceModels( void );

    ~CTestSourceModels();

    /** Whether the target shows source models: it imports them itself or its plugins are loaded */
    bool IsUsable( void ) const;

    /** Whether the plugins of a cooker are loaded for the target, so also what needs a converter works */
    bool HasConverter( void ) const;

    private:

    CTestSourceModels( const CTestSourceModels& src );                /**< not implemented */
    CTestSourceModels& operator=( const CTestSourceModels& src );     /**< not implemented */

    bool m_usable;
    bool m_converter;
};

/** Skips the running case when the target of GetTestBackend() does not offer the workspace (mode) with this id */
void SkipWithoutWorkspace( const GUCEF::CORE::CString& workspaceId );

/**
 *  Draws one frame of the main test window with the backend of its target and, when 'pixels' is given, reads the picture of the
 *  whole window back; false when the frame was not drawn
 */
bool RenderTestWindowFrame( GUCEF::IMAGE::TPixelMapPtr* pixels = GUCEF_NULL );

/** A GUI context in the main window with the font and the theme of the workbench, at the real resolution of the window */
GUCEF::GUI::TGuiContextPtr CreateWorkbenchContext( void );

/** The folder of everything the tests write, below the working folder */
GUCEF::CORE::CString GetTestWorkDir( void );

/** Removes that folder with what is in it: before a run, and after one that passed */
bool RemoveTestData( void );

/** A folder of the tests that is empty, below the work folder of the test application */
GUCEF::CORE::CString MakeCleanTestDir( const GUCEF::CORE::CString& name );

bool WriteTestFile( const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& content );

/** The pixel of an RGBA pixel map */
void GetPixel( const GUCEF::IMAGE::TPixelMapPtr& pixels, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt8 rgba[ 4 ] );

/** Whether the pixel has the colour, give or take 'tolerance' per channel */
bool PixelIs( const GUCEF::IMAGE::TPixelMapPtr& pixels, GUCEF::Int32 x, GUCEF::Int32 y, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::Int32 tolerance = 6 );

/** Whether the pixel differs from the other by more than 'tolerance' in some channel */
bool PixelsDiffer( const GUCEF::IMAGE::TPixelMapPtr& pixels, GUCEF::Int32 x1, GUCEF::Int32 y1, GUCEF::Int32 x2, GUCEF::Int32 y2, GUCEF::Int32 tolerance = 12 );

/**
 *  Writes a picture as PNG when GUCEF_TEST_DUMP_DIR names a folder, for the eyes of the person who runs the tests. The
 *  pictures of each cook target are in a folder of its name below it, as the same case makes one for every target.
 *
 *  When GUCEF_TEST_BASELINE_DIR names a folder, the picture is also compared with the PNG of the same name there (the folder
 *  of an earlier run with GUCEF_TEST_DUMP_DIR, of the same renderer): a missing or different baseline picture fails the case
 *  that is running. A pixel differs when a channel differs by more than GUCEF_TEST_BASELINE_TOLERANCE (default 0). A picture
 *  may have that many differing pixels: GUCEF_TEST_BASELINE_MAX_DIFF_PIXELS (default 0), or the number that the line
 *  "<picture name> <pixels>" of the file allowed_differences.txt in the baseline folder of the target gives for that picture, for pictures
 *  with content that changes from run to run (counters, times).
 *  The failure is logged as an error, which the workbench shows in its message count: the pictures that follow the first
 *  difference of a run can differ by that count alone.
 */
void DumpPicture( const GUCEF::IMAGE::TPixelMapPtr& pixels, const GUCEF::CORE::CString& name );

/**
 *  Compares a picture with the PNG file at 'baselinePath': false with the reason in 'report' when there is no such file, the
 *  size differs or more than 'allowedDifferingPixels' pixels differ by more than 'tolerance' in a channel (of RGBA, 8 bits each)
 */
bool ComparePictureWithBaseline( const GUCEF::IMAGE::TPixelMapPtr& pixels   ,
                                 const GUCEF::CORE::CString& baselinePath   ,
                                 GUCEF::Int32 tolerance                     ,
                                 GUCEF::UInt32 allowedDifferingPixels       ,
                                 GUCEF::CORE::CString& report               );

/** The pixels of the picture 'name' that may differ from its baseline picture: the line in allowed_differences.txt of the folder, else 'defaultAllowed' */
GUCEF::UInt32 GetBaselineAllowedDifferingPixels( const GUCEF::CORE::CString& baselineFolder, const GUCEF::CORE::CString& name, GUCEF::UInt32 defaultAllowed );

namespace GUCEF { namespace ASSETWORKBENCH { class CWorkbenchShell; } }

/** The places of the modes where the forms of the shell are shown */
enum EWorkbenchPlace
{
    WORKBENCHPLACE_CONTENT = 0  ,   /**< the grid of the Catalog: the open strip, the path and the content browser */
    WORKBENCHPLACE_SCENE        ,   /**< the page Scene of the viewer of the Catalog: the scene browser */
    WORKBENCHPLACE_SOURCES      ,   /**< Import and Conversion on its page Browse: the sources */

    WORKBENCHPLACE_NONE
};

/** Switches to the mode of the place and shows it; false when the mode cannot be shown */
bool ShowWorkbenchPlace( GUCEF::ASSETWORKBENCH::CWorkbenchShell& shell, EWorkbenchPlace place );

/** The place that is shown, WORKBENCHPLACE_NONE for another mode or state */
EWorkbenchPlace GetWorkbenchPlace( const GUCEF::ASSETWORKBENCH::CWorkbenchShell& shell );

/** Counts the thumbnails a provider announces and keeps what the last one said */
class CThumbnailRecorder : public GUCEF::CORE::CObserver
{
    public:

    GUCEF::UInt32 count;
    GUCEF::CORE::CString lastPath;
    GUCEF::UInt32 lastSize;
    bool lastHadPixels;

    CThumbnailRecorder( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& id );
    virtual ~CThumbnailRecorder();

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& id, GUCEF::CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::CORE::CEvent m_eventId;
};

/** Pulses the application until the condition object answers true, about two seconds at most */
template < typename TCondition >
bool PulseUntil( TCondition condition )
{
    GUCEF::CORE::PulseGeneratorPtr pulseGenerator = GUCEF::CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    for ( GUCEF::UInt32 i=0; i<200; ++i )
    {
        pulseGenerator->ForceDirectPulse();
        if ( condition() )
            return true;
        GUCEF::MT::PrecisionDelay( 10 );
    }
    return condition();
}

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTSUPPORT_H ? */
