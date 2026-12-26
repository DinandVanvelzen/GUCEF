/*
 *  AssetWorkbenchStageConformance_TestApp: tests of the pack designer in the shell of the workbench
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#include "AssetWorkbenchLib_CWorkbenchReduction.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestWorkbenchLayoutProbe.h"
#include "TestAssetWorkbenchPackDesigner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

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

/** The window sizes that are checked */
const UInt32 g_sizes[][ 2 ] = { { 1280, 720 }, { 1920, 1080 }, { 3440, 1440 } };
const UInt32 g_sizeCount = 3;

CORE::CString
ArticlesMount( void )
{GUCEF_TRACE;

    return CAssetMounter::LocalStoreRoot + "/articles";
}

CORE::CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( CORE::DirExists( path ) )
            return path;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

bool
CopyTree( const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;

    CORE::CreateDirs( to );
    CORE::CFileSystemIterator entry;
    if ( !entry.FindFirst( from ) )
        return false;
    do
    {
        const CORE::CString name = entry.GetResourceName();
        if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
            continue;
        if ( entry.IsADirectory() ? !CopyTree( from + "/" + name, to + "/" + name ) : !CORE::CopyFile( from + "/" + name, to + "/" + name, true ) )
            return false;
    }
    while ( entry.FindNext() );
    return true;
}

/** Edits the value of the row with the name */
bool
SetValue( CPackValueTableModel& model, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<model.GetRowCount(); ++r )
        if ( name == model.GetCellText( r, CPackValueTableModel::COLUMN_NAME ) )
        {
            const GUI::CTableEditResult result = model.SetCellValue( r, CPackValueTableModel::COLUMN_VALUE, CORE::CVariant( value ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerValue: " << name << ": " << result.message );
            return result.IsAccepted();
        }
    return false;
}

/** Moves the file of an item with its name in the tree */
bool
MoveInTree( CPackTreeModel& tree, const CORE::CString& itemId, const CORE::CString& path )
{GUCEF_TRACE;

    const Int32 row = tree.RevealItem( itemId );
    if ( row < 0 )
        return false;
    const GUI::CTableEditResult result = tree.SetCellValue( (UInt32) row, CPackTreeModel::COLUMN_NAME, CORE::CVariant( path ) );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerTree: " << path << ": " << result.message );
    return result.IsAccepted();
}

/** Runs a line of the console; whether the output has the text then */
bool
Says( CWorkbenchConsoleCommands& commands, GUI::CDeveloperConsoleForm& console, const CORE::CString& line, const CORE::CString& expected )
{GUCEF_TRACE;

    console.ClearOutput();
    GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
    if ( !commands.Run( line ) || GUCEF_NULL == output )
        return false;
    if ( output->GetTextAsString().HasSubstr( expected ) >= 0 )
        return true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerConsole: " << line << ": " << output->GetTextAsString() );
    return false;
}

/** The workbench in the window of the tests with a copy of the example pack project, whose articles are mounted for the browser */
class CPackDesignerFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    CORE::CString name;
    bool ready;

    explicit CPackDesignerFixture( const CORE::CString& testName )
        : contextPtr()
        , context( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , name( testName )
        , ready( false )
    {GUCEF_TRACE;

        if ( GetMainTestWindow().IsNULL() )
            return;
        const CORE::CString example = FindExampleFolder();
        dir = MakeCleanTestDir( name );
        if ( example.IsNULLOrEmpty() || !CopyTree( example, dir ) || !mounter.Mount( ArticlesMount(), dir + "/articles" ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetTestBackend() );
        ready = capture->Initialize( 64 ) && StartShell();
    }

    ~CPackDesignerFixture()
    {GUCEF_TRACE;

        StopShell();
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    bool StartShell( void )
    {GUCEF_TRACE;

        shell = GUCEF_NEW CWorkbenchShell( mounter, &GetTestBackend() );
        return shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    void StopShell( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == shell )
            return;
        shell->Shutdown();
        GUCEF_DELETE shell;
        shell = GUCEF_NULL;
    }

    CORE::CString GetProjectFile( void ) const
    {GUCEF_TRACE;

        return dir + "/example.packproject.json";
    }

    bool OpenProject( void )
    {GUCEF_TRACE;

        CPackWorkspace* workspace = shell->GetPackWorkspace();
        return GUCEF_NULL != workspace && workspace->OpenProject( GetProjectFile(), true ) && Workspaces().SwitchTo( CPackWorkspace::WorkspaceId ) && WaitWhileBusy();
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {GUCEF_TRACE;

        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            pulseGenerator->ForceDirectPulse();
            shell->Update( 5 );
            RenderTestWindowFrame( &pixels );
        }
        return pixels;
    }

    bool WaitWhileBusy( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<4000 && ( shell->IsBusy() || shell->GetPackProjectSession()->IsBusy() || 0 == i ); ++i )
        {
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        Frames( 2 );
        return !shell->GetPackProjectSession()->IsBusy();
    }

    GUI::CWorkspaceManager& Workspaces( void )
    {GUCEF_TRACE;

        return shell->GetFrame()->GetWorkspaces();
    }

    CPackProjectSession& Session( void )
    {GUCEF_TRACE;

        return *shell->GetPackProjectSession();
    }

    /** The project as text, to compare */
    CORE::CString GetText( void )
    {GUCEF_TRACE;

        CORE::CDataNode document;
        Session().GetProject().Serialize( document, CORE::CDataNodeSerializableSettings() );
        return ASSETCONVERTER::CCanonicalJson::ToJson( document );
    }

    /** The browser in the folder of the mounted articles with the file selected */
    bool SelectArticle( const CORE::CString& folder, const CORE::CString& fileName )
    {GUCEF_TRACE;

        GUI::CContentBrowserForm* browser = shell->GetBrowser();
        browser->SetFilter( CORE::CString::Empty );
        browser->SetTypeFilter( CORE::CString::Empty );
        if ( !browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" + ArticlesMount() + "/" + folder ) )
            return false;
        CORE::CString::StringVector names;
        names.push_back( fileName );
        browser->SelectNames( names );
        Frames( 1 );
        return 1 == browser->GetSelection().size();
    }

    /** Lints the window at every size of the test and dumps a picture at the size of the window; how many errors there are */
    UInt32 CheckLayout( const CORE::CString& situation )
    {GUCEF_TRACE;

        UInt32 errors = 0;
        for ( UInt32 s=0; s<=g_sizeCount; ++s )
        {
            const bool isWindow = s == g_sizeCount;
            context->SetLogicalResolution( isWindow ? 0 : g_sizes[ s ][ 0 ], isWindow ? 0 : g_sizes[ s ][ 1 ] );
            context->InjectMouseMove( -100, -100 );
            const IMAGE::TPixelMapPtr pixels = Frames( 3 );
            CWorkbenchLayoutProbe::TResult result;
            CWorkbenchLayoutProbe::Measure( *shell, *context, situation, result );
            errors += result.errors;
            for ( size_t f=0; f<result.findings.size(); ++f )
                if ( GUI::LAYOUTLINTSEVERITY_INFO != result.findings[ f ].severity )
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerLint: " << situation << " " << result.width << "x" << result.height << ": " << result.findings[ f ].Describe() );
            if ( isWindow )
                DumpPicture( pixels, "pack_" + situation + "_" + CORE::Int32ToString( result.width ) + "x" + CORE::Int32ToString( result.height ) );
        }
        return errors;
    }

    private:

    CPackDesignerFixture( const CPackDesignerFixture& src );              /**< not implemented */
    CPackDesignerFixture& operator=( const CPackDesignerFixture& src );   /**< not implemented */
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestPackDesignerLayout( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: the start, the table, the tree, the workflow, the pages, the plan of a build and the bar of the links have no layout defect at 1280 x 720, 1920 x 1080 and 3440 x 1440" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackDesignerFixture fixture( "pack_layout" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CPackWorkspace& workspace = *fixture.shell->GetPackWorkspace();
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CPackWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "start" ) );

        ASSERT_TRUE( fixture.OpenProject() );
        fixture.Session().RequestPlan();
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        workspace.SelectItem( "cube" );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "table" ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionViewTree ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "tree" ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionViewFlow ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "flow" ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionViewConfiguration ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "configuration" ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionViewTargets ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "targets" ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionViewTable ) );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionBuild ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "build" ) );

        fixture.Session().SetLookingFor( "checker" );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionFindSource ) );
        ASSERT_TRUE( fixture.SelectArticle( "pictures", "frame.png" ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( fixture.shell->GetFrame()->IsBarVisible() );
        fixture.CheckLayout( "find" );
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

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerEdits( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: every edit of the table, the inspector, the configuration, the targets and the buttons can be undone and done again with the Edit menu of the workbench, which leaves the project as it was; nothing is done while nothing changes" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackDesignerFixture fixture( "pack_edits" );
        ASSERT_TRUE( fixture.ready && fixture.OpenProject() );
        if ( !fixture.ready || !fixture.Session().IsOpen() )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CPackProjectSession& session = fixture.Session();
        CPackWorkspace& workspace = *shell.GetPackWorkspace();
        fixture.Frames( 3 );
        CPackProjectForm& form = *workspace.GetForm();
        const CORE::CString undo = "Edit/Undo   Ctrl+Z";
        const CORE::CString redo = "Edit/Redo   Ctrl+Y";

        enum { EDIT_PATH = 0, EDIT_NOTES, EDIT_KIND, EDIT_CONFIGURATION, EDIT_PROFILE, EDIT_VARIANT, EDIT_UNLINK, EDIT_ADD, EDIT_REMOVE, EDIT_PACK, EDIT_TREE, EDIT_FLOW_NOTE, EDIT_COUNT };
        for ( UInt32 e=0; e<(UInt32) EDIT_COUNT; ++e )
        {
            workspace.SelectItem( "checker" );
            fixture.Frames( 1 );
            const CORE::CString before = fixture.GetText();
            CPackItemTableModel& table = *form.GetTable();
            const Int32 row = table.FindRow( "checker" );
            ASSERT_TRUE( row >= 0 );
            CORE::CString message;
            bool isDone = false;
            switch ( e )
            {
                case EDIT_PATH:             isDone = table.SetCellValue( (UInt32) row, CPackItemTableModel::COLUMN_PATH, CORE::CVariant( CORE::CString( "pictures/other.dds" ) ) ).IsAccepted(); break;
                case EDIT_NOTES:            isDone = table.SetCellValue( (UInt32) row, CPackItemTableModel::COLUMN_NOTES, CORE::CVariant( CORE::CString( "a note" ) ) ).IsAccepted(); break;
                case EDIT_KIND:             isDone = SetValue( *form.GetInspector()->GetModel(), "Usage", "ui" ); break;
                case EDIT_CONFIGURATION:    isDone = workspace.RunPackAction( CPackWorkspace::ActionViewConfiguration ) && SetValue( *form.GetConfigurationForm()->GetModel(), "Creator", "a test" ); break;
                case EDIT_PROFILE:          isDone = workspace.RunPackAction( CPackWorkspace::ActionViewTargets ) && form.GetTargetsForm()->SetProfile( "example-desktop-2026" ); break;
                case EDIT_VARIANT:          isDone = form.GetTargetsForm()->AddVariant( "desktop", "extra", "example-desktop-2026" ); break;
                case EDIT_UNLINK:           isDone = workspace.RunPackAction( CPackWorkspace::ActionUnlink ); break;
                case EDIT_ADD:              isDone = workspace.RunPackAction( CPackWorkspace::ActionAddItem ); break;
                case EDIT_REMOVE:           isDone = workspace.RunPackAction( CPackWorkspace::ActionRemoveItem ); break;
                case EDIT_PACK:             isDone = workspace.RunPackAction( CPackWorkspace::ActionAddPack ); break;
                case EDIT_TREE:             isDone = workspace.RunPackAction( CPackWorkspace::ActionViewTree ) && fixture.WaitWhileBusy() && MoveInTree( *form.GetTree(), "checker", "moved/checker.dds" ); break;
                default:                    isDone = workspace.RunPackAction( CPackWorkspace::ActionViewFlow ) && workspace.RunPackAction( CPackWorkspace::ActionAddNote ); break;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerEdit: " << e << " " << ( isDone ? "done" : "refused" ) );
            ASSERT_TRUE( isDone && fixture.WaitWhileBusy() );
            const CORE::CString after = fixture.GetText();
            ASSERT_TRUE( after != before && session.IsModified() );
            // the workflows that the project keeps follow with the next plan
            ASSERT_TRUE( shell.ActivateMenuPath( undo ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( before == fixture.GetText() );
            ASSERT_TRUE( shell.ActivateMenuPath( redo ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( after == fixture.GetText() );
            ASSERT_TRUE( shell.ActivateMenuPath( undo ) );
            ASSERT_TRUE( fixture.WaitWhileBusy() && before == fixture.GetText() );
            workspace.RunPackAction( CPackWorkspace::ActionViewTable );
        }

        // nothing changes, so nothing is made again
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        fixture.Frames( 5 );
        const UInt32 refreshes = form.GetRefreshCount();
        fixture.Frames( 30 );
        ASSERT_TRUE( refreshes == form.GetRefreshCount() );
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

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerLinkRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: Find a source goes to the Catalog with a filter for the item, Link to the pack item links the selected file and goes on with the next item without a source, Undo takes it back, a kind that does not fit is refused with the reason, and Back to item shows the row again" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackDesignerFixture fixture( "pack_roundtrip" );
        ASSERT_TRUE( fixture.ready && fixture.OpenProject() );
        if ( !fixture.ready || !fixture.Session().IsOpen() )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CPackProjectSession& session = fixture.Session();
        CPackWorkspace& workspace = *shell.GetPackWorkspace();
        fixture.Frames( 3 );
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        workspace.SelectItem( "checker" );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionUnlink ) && fixture.WaitWhileBusy() );
        const CORE::CString unlinked = fixture.GetText();
        ASSERT_FALSE( shell.GetFrame()->IsBarVisible() );

        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionFindSource ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && shell.GetFrame()->IsBarVisible() );
        ASSERT_TRUE( "checker" == session.GetLookingFor() && "checker" == shell.GetBrowser()->GetFilter() );
        ASSERT_TRUE( workspace.GetLinkBar()->GetText().HasSubstr( "checker" ) >= 0 );

        // the file that is selected, with the menu of the workbench
        ASSERT_TRUE( fixture.SelectArticle( "pictures", "checker.png" ) );
        ASSERT_TRUE( shell.ActivateMenuPath( "Edit/Link to the pack item   Ctrl+L" ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        const ASSETCONVERTER::CPackProjectItem* item = session.GetProject().FindItem( "checker" );
        ASSERT_TRUE( GUCEF_NULL != item && item->GetLink().IsLinked() && "pictures/checker.png" == item->GetLink().GetAssetPath() && "articles" == item->GetLink().GetMount() );
        // on with the next item without a source; a picture is no video
        ASSERT_TRUE( "intro" == session.GetLookingFor() );
        ASSERT_TRUE( workspace.GetLinkBar()->GetText().HasSubstr( "Linked" ) >= 0 );
        const CORE::CString linked = fixture.GetText();
        shell.ActivateMenuPath( "Edit/Link to the pack item   Ctrl+L" );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( linked == fixture.GetText() && "intro" == session.GetLookingFor() );
        ASSERT_TRUE( workspace.GetLinkBar()->GetText().HasSubstr( "video" ) >= 0 );
        // the mark of the browser, and only what is in the project
        ASSERT_TRUE( CPackProjectSession::ASSETMARK_LINKED == session.GetAssetMark( ArticlesMount() + "/pictures/checker.png" ) );

        // the undo of the bar
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionUndo ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( unlinked == fixture.GetText() );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionRedo ) && fixture.WaitWhileBusy() && linked == fixture.GetText() );

        // back to the row of the item
        session.SetLookingFor( "checker" );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionShowItem ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CPackWorkspace::WorkspaceId == workspaces.GetActiveId() && "checker" == workspace.GetShownItem() );
        ASSERT_FALSE( shell.GetFrame()->IsBarVisible() );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionStopLooking ) && session.GetLookingFor().IsNULLOrEmpty() );

        // only the assets of the project are listed
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( CORE::CopyFile( fixture.dir + "/articles/pictures/frame.png", fixture.dir + "/articles/pictures/unused.png", true ) );
        shell.GetBrowser()->Refresh();
        ASSERT_TRUE( fixture.SelectArticle( "pictures", "unused.png" ) );
        const UInt32 all = shell.GetBrowser()->GetListedCount();
        ASSERT_TRUE( shell.ActivateMenuPath( "View/Only assets in the pack project (on or off)" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( workspace.IsOnlyInProject() && all == shell.GetBrowser()->GetListedCount() + 1 );
        ASSERT_TRUE( shell.ActivateMenuPath( "View/Only assets in the pack project (on or off)" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( all == shell.GetBrowser()->GetListedCount() );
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

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerEveryWorkspace( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: the asset that a workspace shows can be linked, added as an item and saved for later in every workspace; the tray without a project comes back after a restart and the next project takes it over" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CTestSourceModels sourceModels;     // a stage that draws cooked models only builds the glTF with its cooker
        ASSERT_TRUE( sourceModels.IsUsable() );
        CPackDesignerFixture fixture( "pack_everywhere" );
        ASSERT_TRUE( fixture.ready && fixture.OpenProject() );
        if ( !fixture.ready || !fixture.Session().IsOpen() )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CPackProjectSession& session = fixture.Session();
        CPackWorkspace& workspace = *shell.GetPackWorkspace();
        fixture.Frames( 3 );
        GUI::CWorkspaceManager& workspaces = fixture.Workspaces();
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( shell.OpenAsset( "/" + ArticlesMount() + "/models/cube.gltf" ) && fixture.WaitWhileBusy() );
        CORE::CString::StringVector ids;
        for ( UInt32 w=0; w<workspaces.GetCount(); ++w )
            if ( CPackWorkspace::WorkspaceId != workspaces.GetAt( w )->GetId() )
                ids.push_back( workspaces.GetAt( w )->GetId() );
        ASSERT_TRUE( 6 == ids.size() );
        const CORE::CString before = fixture.GetText();
        for ( size_t w=0; w<ids.size(); ++w )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerWorkspace: " << ids[ w ] );
            ASSERT_TRUE( workspaces.SwitchTo( ids[ w ] ) && fixture.WaitWhileBusy() );
            ASSERT_FALSE( shell.GetSubjectAsset().IsNULLOrEmpty() );
            session.SetLookingFor( "cube" );
            fixture.Frames( 1 );
            ASSERT_TRUE( shell.GetFrame()->IsBarVisible() );
            // saved, and made an item
            const size_t saved = session.GetTray().size();
            ASSERT_TRUE( shell.ActivateMenuPath( "Edit/Save for a pack later   Ctrl+Shift+D" ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( saved + 1 == session.GetTray().size() );
            ASSERT_TRUE( shell.ActivateMenuPath( "Edit/Add as new pack item" ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( before != fixture.GetText() );
            // chosen from the list of items
            ASSERT_TRUE( shell.ActivateMenuPath( "Edit/Link to a pack item...   Ctrl+Shift+L" ) );
            fixture.Frames( 2 );
            CPackItemPickerForm* picker = workspace.GetItemPicker();
            ASSERT_TRUE( GUCEF_NULL != picker && picker->IsOpen() );
            CORE::CString::StringVector choices;
            if ( GUCEF_NULL != picker )
            {
                picker->GetItems( choices );
                picker->Close();
            }
            ASSERT_TRUE( !choices.empty() );
            while ( session.CanUndo() )
                session.Undo();
            ASSERT_TRUE( fixture.WaitWhileBusy() && before == fixture.GetText() );
        }

        // the tray without a project
        session.Close();
        ASSERT_FALSE( session.IsOpen() );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( fixture.SelectArticle( "pictures", "frame.png" ) );
        ASSERT_TRUE( shell.ActivateMenuPath( "Edit/Save for a pack later   Ctrl+Shift+D" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( 1 == session.GetUserTray().size() );
        CORE::CDataNode section( "Workspaces" );
        ASSERT_TRUE( workspaces.Save( section ) );
        fixture.StopShell();
        ASSERT_TRUE( fixture.StartShell() );
        ASSERT_TRUE( 0 == fixture.Session().GetUserTray().size() );
        ASSERT_TRUE( fixture.Workspaces().Load( section ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 1 == fixture.Session().GetUserTray().size() );
        ASSERT_TRUE( fixture.OpenProject() );
        const size_t inProject = fixture.Session().GetProject().GetSaved().size();
        ASSERT_TRUE( fixture.shell->GetPackWorkspace()->RunPackAction( CPackWorkspace::ActionTakeOver ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( fixture.Session().GetUserTray().empty() && inProject + 1 == fixture.Session().GetProject().GetSaved().size() );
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

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerConsole( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer, the command pack of the console: opens a project, shows a view, runs operations with JSON arguments, undoes, looks for a source, links and saves" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackDesignerFixture fixture( "pack_console" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CPackProjectSession& session = fixture.Session();
        fixture.Frames( 3 );
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        GUI::CTextbox* output = console.GetWidgetAs< GUI::CTextbox >( "Output" );
        ASSERT_TRUE( GUCEF_NULL != output );
        if ( GUCEF_NULL == output )
            return;
        ASSERT_TRUE( commands.Run( "pack" ) && output->GetTextAsString().HasSubstr( "No pack project is open" ) >= 0 );
        ASSERT_TRUE( Says( commands, console, "pack save", "No pack project is open" ) );
        ASSERT_TRUE( Says( commands, console, "pack open " + fixture.dir + "/none.packproject.json", "cannot be opened" ) );
        ASSERT_TRUE( commands.Run( "pack open " + fixture.GetProjectFile() ) && session.IsOpen() );
        ASSERT_TRUE( fixture.WaitWhileBusy() && CPackWorkspace::WorkspaceId == fixture.Workspaces().GetActiveId() );
        const CORE::CString before = fixture.GetText();
        ASSERT_TRUE( commands.Run( "pack run packproject_items_edit {\"apply\":true,\"operations\":[{\"action\":\"change\",\"id\":\"checker\",\"item\":{\"notes\":\"by a command\"}}]}" ) );
        ASSERT_TRUE( before != fixture.GetText() && output->GetTextAsString().HasSubstr( "\"success\"" ) >= 0 );
        ASSERT_TRUE( Says( commands, console, "pack open " + fixture.GetProjectFile(), "not saved" ) );
        ASSERT_TRUE( commands.Run( "pack undo" ) && fixture.WaitWhileBusy() && before == fixture.GetText() );
        ASSERT_TRUE( commands.Run( "pack redo" ) && fixture.WaitWhileBusy() && before != fixture.GetText() );
        ASSERT_TRUE( Says( commands, console, "pack run packproject_items_edit {not json", "not JSON" ) );
        ASSERT_TRUE( Says( commands, console, "pack run no_such_operation {}", "\"success\": false" ) );
        ASSERT_TRUE( commands.Run( "pack view flow" ) && CPackProjectForm::VIEW_FLOW == shell.GetPackWorkspace()->GetForm()->GetView() );
        ASSERT_TRUE( Says( commands, console, "pack view sideways", "pack [open" ) );
        ASSERT_TRUE( Says( commands, console, "pack find nothing", "no item nothing" ) );
        ASSERT_TRUE( commands.Run( "pack find intro" ) );
        ASSERT_TRUE( "intro" == session.GetLookingFor() && CCatalogWorkspace::WorkspaceId == fixture.Workspaces().GetActiveId() );
        ASSERT_TRUE( commands.Run( "pack link frame " + ArticlesMount() + "/pictures/checker.png" ) && fixture.WaitWhileBusy() );
        const ASSETCONVERTER::CPackProjectItem* frame = session.GetProject().FindItem( "frame" );
        ASSERT_TRUE( GUCEF_NULL != frame && "pictures/checker.png" == frame->GetLink().GetAssetPath() );
        // what takes time tells its result when it is there
        console.ClearOutput();
        ASSERT_TRUE( commands.Run( "pack run packproject_plan {}" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( output->GetTextAsString().HasSubstr( "\"steps\"" ) >= 0 || output->GetTextAsString().HasSubstr( "\"summary\"" ) >= 0 || output->GetTextAsString().HasSubstr( "\"outputs\"" ) >= 0 );
        ASSERT_TRUE( commands.Run( "pack save" ) && !session.IsModified() );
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

/*-------------------------------------------------------------------------*/

static void
PressKey( CPackDesignerFixture& fixture, INPUT::KeyCode key, UInt32 modifiers )
{GUCEF_TRACE;

    fixture.context->InjectKey( key, true, modifiers );
    fixture.context->InjectKey( key, false, modifiers );
    fixture.Frames( 2 );
}

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerKeys( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack Designer: Ctrl+7 shows it, Alt+1 to Alt+5 show its views and pages, Ctrl+F looks for a source, Ctrl+Z and Ctrl+Y undo and redo, Ctrl+S saves" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackDesignerFixture fixture( "pack_keys" );
        ASSERT_TRUE( fixture.ready && fixture.OpenProject() );
        if ( !fixture.ready || !fixture.Session().IsOpen() )
            return;
        CPackProjectSession& session = fixture.Session();
        CPackWorkspace& workspace = *fixture.shell->GetPackWorkspace();
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        PressKey( fixture, INPUT::KEYCODE_7, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( CPackWorkspace::WorkspaceId == fixture.Workspaces().GetActiveId() );

        CPackProjectForm& form = *workspace.GetForm();
        PressKey( fixture, INPUT::KEYCODE_2, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( CPackProjectForm::PAGE_ITEMS == form.GetPage() && CPackProjectForm::VIEW_TREE == form.GetView() );
        PressKey( fixture, INPUT::KEYCODE_3, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( CPackProjectForm::VIEW_FLOW == form.GetView() );
        workspace.SelectPack( "base" );
        PressKey( fixture, INPUT::KEYCODE_4, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( CPackProjectForm::PAGE_CONFIGURATION == form.GetPage() );
        PressKey( fixture, INPUT::KEYCODE_5, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( CPackProjectForm::PAGE_TARGETS == form.GetPage() );
        PressKey( fixture, INPUT::KEYCODE_1, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( CPackProjectForm::PAGE_ITEMS == form.GetPage() && CPackProjectForm::VIEW_TABLE == form.GetView() );

        const CORE::CString before = fixture.GetText();
        workspace.SelectItem( "checker" );
        fixture.Frames( 1 );
        CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* change = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        change->SetAttribute( "action", CORE::CString( "change" ) );
        change->SetAttribute( "id", CORE::CString( "checker" ) );
        change->AddChild( "item", GUCEF_DATATYPE_OBJECT )->SetAttribute( "notes", CORE::CString( "by key" ) );
        CORE::CString message;
        ASSERT_TRUE( session.EditItems( operations, message ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() && before != fixture.GetText() );
        PressKey( fixture, INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( fixture.WaitWhileBusy() && before == fixture.GetText() );
        PressKey( fixture, INPUT::KEYCODE_Y, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( fixture.WaitWhileBusy() && before != fixture.GetText() && session.IsModified() );
        PressKey( fixture, INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( fixture.WaitWhileBusy() && !session.IsModified() );

        workspace.SelectItem( "intro" );
        PressKey( fixture, INPUT::KEYCODE_F, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "intro" == session.GetLookingFor() && CCatalogWorkspace::WorkspaceId == fixture.Workspaces().GetActiveId() );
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

/*-------------------------------------------------------------------------*/

static void
TestPackDesignerSurface( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: the inspector sets the reduction, the textures and the importance of the parts of a model, and the inspection of the surface shows the item with them" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CTestSourceModels sourceModels;     // a stage that draws cooked models only builds the glTF with its cooker
        ASSERT_TRUE( sourceModels.IsUsable() );
        // the inspection reads the model with the importer of the converter, whatever the stage loads
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        ASSERT_TRUE( pluginControl.AddPluginFromDir( "$MODULEDIR$/assetpluginGLTF_d", "PackSurfaceImporters", true ) ||
                     pluginControl.AddPluginFromDir( "$MODULEDIR$/assetpluginGLTF", "PackSurfaceImporters", true ) );
        CPackDesignerFixture fixture( "pack_surface" );
        ASSERT_TRUE( fixture.ready && fixture.OpenProject() );
        if ( !fixture.ready || !fixture.Session().IsOpen() )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CPackProjectSession& session = fixture.Session();
        CPackWorkspace& workspace = *shell.GetPackWorkspace();
        const CORE::CString before = fixture.GetText();
        workspace.SelectItem( "checker" );
        fixture.Frames( 1 );
        ASSERT_FALSE( workspace.RunPackAction( CPackWorkspace::ActionInspectSurface ) );
        workspace.SelectItem( "cube" );
        fixture.Frames( 1 );
        CPackValueTableModel& rows = *workspace.GetForm()->GetInspector()->GetModel();
        ASSERT_TRUE( SetValue( rows, "Triangles kept", "0.5" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( SetValue( rows, "Texture size", "512" ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( SetValue( rows, "Textures", "rebake" ) && fixture.WaitWhileBusy() );
        const ASSETCONVERTER::CPackBuildStep* step = CSurfaceInspectionSubject::FindConversion( session.GetPlan(), "cube", CORE::CString::Empty );
        const CORE::CString settings = GUCEF_NULL != step ? ASSETCONVERTER::CCanonicalJson::ToJson( step->GetSettings() ) : CORE::CString::Empty;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerSurface: " << settings );
        ASSERT_TRUE( settings.HasSubstr( "\"ratio\"", true ) >= 0 && settings.HasSubstr( "\"rebake\"", true ) >= 0 && settings.HasSubstr( "512", true ) >= 0 );
        ASSERT_TRUE( "0.5" == rows.GetValue( "rules.SimplifyMeshes.ratio" ) && "512" == rows.GetValue( "rules.TransferSurface.textureSize" ) && "rebake" == rows.GetValue( "rules.TransferSurface.method" ) );
        ASSERT_FALSE( SetValue( rows, "Triangles kept", "many" ) );
        // a number of triangles takes the place of the part, and the other way round
        ASSERT_TRUE( SetValue( rows, "Triangles kept", "6" ) && fixture.WaitWhileBusy() && "6" == rows.GetValue( "rules.SimplifyMeshes.ratio" ) );
        ASSERT_TRUE( SetValue( rows, "Triangles kept", "25%" ) && fixture.WaitWhileBusy() && "0.25" == rows.GetValue( "rules.SimplifyMeshes.ratio" ) );

        // the view of the importance, from the inspector
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionPartImportance ) && fixture.WaitWhileBusy() );
        CWorkbenchSurfaceInspection& inspection = *shell.GetSurfaceInspection();
        ASSERT_TRUE( inspection.IsActive() && "cube" == inspection.GetSubject().GetItemId() && CSurfacePainter::VIEW_IMPORTANCE == inspection.GetView() && inspection.CanSetParts() );
        CORE::CString problem;
        ASSERT_TRUE( !inspection.GetParts().empty() );
        if ( !inspection.GetParts().empty() )
        {
            const CModelPartImportance::CPart part = inspection.GetParts()[ 0 ];
            ASSERT_TRUE( inspection.PickPart( 0, problem ) && fixture.WaitWhileBusy() );
            inspection.GetForm()->SetImportance( "2.5" );
            ASSERT_TRUE( inspection.GetForm()->Press( CSurfaceInspectionForm::ActionSetPart ) && fixture.WaitWhileBusy() );
            const CSurfacePainter::CFacts* const facts = inspection.GetFacts( CSurfaceInspectionJob::SIDE_SOURCE );
            ASSERT_TRUE( GUCEF_NULL != facts && facts->mostImportance > 2.4f );
            const CORE::CString key = CORE::CString( "part." ) + CModelPartImportance::CPart::KindToString( part.kind ) + "." + part.name;
            // a reduction of the source of the item takes the importance along
            CORE::CString source;
            CORE::CDataNode reductionSettings;
            CWorkbenchReduction& reduction = *shell.GetReduction();
            ASSERT_TRUE( session.GetSourcePath( "cube", source, problem ) && shell.OpenAsset( source ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( CWorkbenchReduction::MakeSettings( "50%", CORE::CString::Empty, CORE::CString::Empty, reductionSettings, problem ) && reduction.Reduce( reductionSettings, problem ) );
            for ( UInt32 i=0; i<4000 && reduction.IsBusy(); ++i )
            {
                fixture.Frames( 1 );
                MT::ThreadDelay( 5 );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackDesignerSurface: reduction: " << problem << reduction.GetProblem() << reduction.GetReport() );
            ASSERT_TRUE( !reduction.IsBusy() && reduction.GetReport().HasSubstr( "importance of the parts", true ) >= 0 );
            ASSERT_TRUE( fixture.Workspaces().SwitchTo( CPackWorkspace::WorkspaceId ) && fixture.WaitWhileBusy() );
            ASSERT_TRUE( "2.5" == rows.GetValue( key ) );
            ASSERT_TRUE( SetValue( rows, part.name, "3" ) && fixture.WaitWhileBusy() && "3" == rows.GetValue( key ) );
            ASSERT_FALSE( SetValue( rows, part.name, "9" ) );
            ASSERT_TRUE( SetValue( rows, part.name, CORE::CString::Empty ) && fixture.WaitWhileBusy() && rows.FindRow( key ) < 0 );
        }
        for ( UInt32 i=0; i<20 && session.CanUndo(); ++i )
            ASSERT_TRUE( session.Undo() && fixture.WaitWhileBusy() );
        ASSERT_TRUE( before == fixture.GetText() );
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

static void
TestPackDesignerPublish( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pack designer: Publish puts the built packs in the asset store, asks before it replaces files that differ, and No leaves them" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        const char* const plugins[] = { "codecspluginZSTD", "vfspluginGUPPACK" };
        for ( size_t p=0; p<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++p )
        {
            ASSERT_TRUE( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ] + "_d", "PackPublish", true ) ||
                         pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ], "PackPublish", true ) );
        }
        CPackDesignerFixture fixture( "pack_publish" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CAssetSourcesSettings settings;
        const CORE::CString storeDir = fixture.dir + "_store";
        CORE::DeleteDir( storeDir, true );
        CORE::CreateDirs( storeDir );
        settings.primaryStore.locations[ 0 ].vfsRoot = "avpack/publish";
        settings.primaryStore.locations[ 0 ].fileSystemPath = storeDir;
        settings.primaryStore.database.database = "avpack/publish/catalogue";
        const CORE::CString published = storeDir + "/projects/example/";
        ASSERT_TRUE( fixture.shell->InitializeSources( settings ) );
        CPackWorkspace& workspace = *fixture.shell->GetPackWorkspace();
        CPackProjectSession& session = fixture.Session();
        ASSERT_TRUE( !workspace.IsPackActionEnabled( CPackWorkspace::ActionPublish ) );
        ASSERT_TRUE( fixture.OpenProject() );

        // a text is packed as it is: no converter and no codec for pictures or sounds is needed
        CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
        const ASSETCONVERTER::CPackProject project( session.GetProject() );
        for ( size_t i=0; i<project.GetItems().size(); ++i )
        {
            if ( "readme" == project.GetItems()[ i ].GetId() )
                continue;
            CORE::CDataNode* operation = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            operation->SetAttribute( "action", CORE::CString( "remove" ) );
            operation->SetAttribute( "id", project.GetItems()[ i ].GetId() );
        }
        CORE::CString message;
        // the index first: the item that it is made of stays while it is there
        CORE::CDataNode indexes( "operations", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* index = indexes.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        index->SetAttribute( "remove", CORE::CString( "index" ) );
        index->SetAttribute( "id", CORE::CString( "resources" ) );
        session.EditProject( indexes, message );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        const bool isEdited = session.EditItems( operations, message );
        if ( !isEdited )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackDesignerPublish: " << message );
        ASSERT_TRUE( isEdited && fixture.WaitWhileBusy() );

        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionStartBuild ) && fixture.WaitWhileBusy() );
        ASSERT_TRUE( session.GetBuildResult().IsSuccess() );
        ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionPublish ) );
        ASSERT_TRUE( !workspace.IsPackActionEnabled( CPackWorkspace::ActionPublish ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() && session.GetPublishResult().IsSuccess() );
        if ( !session.GetPublishResult().IsSuccess() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackDesignerPublish: " << session.GetBuildResult().GetMessage() << " / " << session.GetPublishResult().GetMessage() );
        ASSERT_TRUE( GUCEF_NULL == workspace.GetPublishQuestion() );
        ASSERT_TRUE( CORE::FileExists( published + "packages/desktop/modern/assets.guppack" ) );
        ASSERT_TRUE( 0 == fixture.CheckLayout( "published" ) );

        const CORE::CString readme = published + "sources/articles/texts/readme.txt";
        ASSERT_TRUE( CORE::WriteStringAsTextFile( readme, "changed by hand" ) );
        for ( UInt32 round=0; round<2; ++round )
        {
            ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionPublish ) && fixture.WaitWhileBusy() );
            GUI::CMessageBoxForm* question = workspace.GetPublishQuestion();
            ASSERT_TRUE( GUCEF_NULL != question && question->IsOpen() );
            if ( GUCEF_NULL == question )
                return;
            ASSERT_TRUE( 0 == fixture.CheckLayout( "publish_question" ) );
            question->Choose( 0 == round ? GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO : GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
            ASSERT_TRUE( fixture.WaitWhileBusy() );
            CORE::CString text;
            ASSERT_TRUE( CORE::LoadTextFileAsString( readme, text ) );
            ASSERT_TRUE( ( 0 == round ) == ( text.HasSubstr( "changed by hand", true ) >= 0 ) );
        }
        ASSERT_TRUE( session.GetPublishResult().IsSuccess() );
        ASSERT_TRUE( CORE::FileExists( storeDir + "/generations/projects/example/previous/sources/articles/texts/readme.txt" ) );

        // the previous generation comes back after a question
        for ( UInt32 round=0; round<2; ++round )
        {
            ASSERT_TRUE( workspace.RunPackAction( CPackWorkspace::ActionRestorePublished ) );
            GUI::CMessageBoxForm* question = workspace.GetPublishQuestion();
            ASSERT_TRUE( GUCEF_NULL != question && question->IsOpen() );
            if ( GUCEF_NULL == question )
                return;
            ASSERT_TRUE( 0 == fixture.CheckLayout( "restore_question" ) );
            question->Choose( 0 == round ? GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO : GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
            ASSERT_TRUE( fixture.WaitWhileBusy() );
            CORE::CString text;
            ASSERT_TRUE( CORE::LoadTextFileAsString( readme, text ) );
            ASSERT_TRUE( ( 1 == round ) == ( text.HasSubstr( "changed by hand", true ) >= 0 ) );
        }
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
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "PackPublish" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      API                                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchPackDesignerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.PackDesigner" );
    TestPackDesignerLayout();
    TestPackDesignerEdits();
    TestPackDesignerLinkRoundTrip();
    TestPackDesignerEveryWorkspace();
    TestPackDesignerConsole();
    TestPackDesignerKeys();
    TestPackDesignerSurface();
    TestPackDesignerPublish();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( "PackSurfaceImporters" );
}

/*-------------------------------------------------------------------------*/
