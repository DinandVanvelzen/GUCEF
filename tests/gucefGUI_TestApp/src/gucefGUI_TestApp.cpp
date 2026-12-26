/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

/* the test framework is implemented in this source, before anything includes its header */
#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestDiagramCanvas.h"
#include "gucefGUI_TestDiagramForm.h"
#include "gucefGUI_TestDiagramEditing.h"
#include "gucefGUI_TestDiagramState.h"
#include "gucefGUI_TestChoreography.h"
#include "gucefGUI_TestAutopilot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        GUCEF::CORE::CString logFilename = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( logFilename, "gucefGUI_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );
        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF::GUI::CGuiGlobal::Instance();

        GUCEF_TESTFW_INIT( "gucefGUI_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "gucefGUI_TestApp_Results.xml" );

        PerformGuiCoreTests();
        PerformGuiFormFactoryEventTests();
        PerformGuiWidgetTests();
        PerformGuiLayoutTests();
        PerformGuiLayoutAdditionTests();
        PerformGuiMediaTests();
        PerformGuiRenderTests();
        PerformGuiSphereEffectTests();
        PerformGuiSkinTests();
        PerformGuiInputTests();
        PerformGuiArbitrationTests();
        PerformGuiOnScreenKeyboardTests();
        PerformGuiSoftKeyboardTests();
        PerformGuiSecretInputTests();
        PerformGuiWindowTests();
        PerformGuiGraphicsApiTests();
        PerformGuiScrollPanelTests();
        PerformGuiPropertyTests();
        PerformGuiBrowserTests();
        PerformGuiChartTests();
        PerformGuiChartMarkerTests();
        PerformGuiFontTests();
        PerformGuiSettingsTests();
        PerformGuiAudioSettingsFormTests();
        PerformGuiUserActionLogTests();
        PerformGuiGridModelTests();
        PerformGuiGridSelectionTests();
        PerformGuiGridLayoutTests();
        PerformGuiGridRenderTests();
        PerformGuiGridFixTests();
        PerformGuiGridEditingTests();
        PerformGuiGridClipboardTests();
        PerformGuiGridEditRenderTests();
        PerformGuiGridColumnsAndExportTests();
        PerformGuiFileDialogTests();
        PerformGuiTimelineFormTests();
        PerformGuiReportViewFormTests();
        PerformGuiTransferQueueFormTests();
        PerformGuiAssetSearchFormTests();
        PerformGuiViewportFormTests();
        PerformGuiTransformGizmoControllerTests();
        PerformGuiPropertyInspectorFormTests();
        PerformGuiColourFieldFormTests();
        PerformGuiLightRigFormTests();
        PerformGuiContentBrowserFormTests();
        PerformGuiImageViewFormTests();
        PerformGuiTooltipAndHelpTests();
        PerformGuiGridUxTests();
        PerformGuiNavigationUxTests();
        PerformGuiWebViewTests();
        PerformGuiActivityServiceTests();
        PerformGuiLayoutLintTests();
        PerformGuiSplitterTests();
        PerformGuiInstallSettingsTests();
        PerformGuiCarouselTests();
        PerformGuiRichTextViewTests();
        PerformGuiTickerTests();
        PerformGuiSpriteImageTests();
        PerformGuiTextEditorTests();
        PerformGuiLocalizedStringsTests();
        PerformGuiWorkspaceTests();
        PerformGuiMenuModelTests();
        PerformGuiRadialLayoutTests();
        PerformGuiRadialSelectorTests();
        PerformGuiRadialMenuTests();
        PerformGuiListMenuTests();
        PerformGuiMenuRenderTests();
        PerformGuiActionAdapterTests();
        PerformGuiInputBindingPageTests();
        PerformGuiDiagramCanvasTests();
        PerformGuiDiagramFormTests();
        PerformGuiDiagramEditingTests();
        PerformGuiDiagramStateTests();
        PerformGuiChoreographyTests();
        PerformGuiAutopilotTests();
        // GUCEF_TEST_REPEAT_SPLITTER=<n> runs the suite of the splitters and the layout n times (to see that it does not depend on the order)
        for ( GUCEF::UInt32 repeat=1; repeat<GUCEF::CORE::StringToUInt32( GUCEF::CORE::CString( GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_REPEAT_SPLITTER" ).c_str() ), 1 ); ++repeat )
            PerformGuiSplitterTests();

        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        GUCEF::CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                       "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
