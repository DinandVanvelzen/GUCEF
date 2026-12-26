/*
 *  AssetConverterLib_TestApp: Tests of the mapping table of a pack project as CSV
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CSTOPWATCH_H
#include "gucefCORE_CStopwatch.h"
#define GUCEF_CORE_CSTOPWATCH_H
#endif /* GUCEF_CORE_CSTOPWATCH_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#include "AssetConverterLib_CPackProjectTableImport.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPackProjectTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** The text of the example project of the source tree, empty when the tree is not there */
CORE::CString
LoadExampleText( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example/example.packproject.json" );
        CORE::CString text;
        if ( CORE::FileExists( path ) && CORE::LoadTextFileAsString( path, text, true, "\n" ) )
            return text;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
HasCode( const TPackProjectProblemVector& problems, const CORE::CString& code )
{GUCEF_TRACE;

    for ( size_t i=0; i<problems.size(); ++i )
        if ( problems[ i ].GetCode() == code )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
LogProblems( const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    for ( size_t i=0; i<problems.size(); ++i )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, problems[ i ].GetCode() << " " << problems[ i ].GetPlace() << ": " << problems[ i ].GetText() );
}

/*-------------------------------------------------------------------------*/

/** Traces paths below the mount 'articles' that end in ".wav"; the folder resolver is not part of these tests */
class CTestResolver : public CIPackBuildSourceResolver
{
    public:

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "test"; }

    virtual bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, CPackProjectLink& link, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( mount != "articles" || path.HasSubstr( ".wav", true ) < 0 )
        {
            reason = "no such file";
            return false;
        }
        link = CPackProjectLink();
        link.SetMount( mount );
        link.SetAssetPath( path );
        link.SetPickedPath( path );
        link.SetIsExactFile( exactFile );
        link.SetSha256( "1111111111111111111111111111111111111111111111111111111111111111" );
        return true;
    }

    virtual bool Resolve( const CPackProjectLink&, CPackBuildSource& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Fetch( const CPackProjectLink&, CIPackBuildObserver*, CPackBuildSource& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool MakeIntermediate( const CPackProjectLink&, CIPackBuildObserver*, CPackBuildSource& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Suggest( const CPackProjectItem&, UInt32, TPackBuildSourceCandidateVector& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/*-------------------------------------------------------------------------*/

/** A project with a pack, a target with two variants and no items */
CPackProject
MakeSmallProject( void )
{GUCEF_TRACE;

    CPackProject project;
    project.SetName( "small" );
    project.SetTitleId( "00000000000000000000000000000001" );
    CPackProjectTarget target;
    target.SetId( "desktop" );
    CPackProjectVariant variant;
    variant.SetId( "high" );
    variant.SetProfileId( "p" );
    target.GetVariants().push_back( variant );
    variant.SetId( "low" );
    target.GetVariants().push_back( variant );
    project.GetTargets().push_back( target );
    CPackProjectPack pack;
    pack.SetId( "base" );
    project.GetPacks().push_back( pack );
    CPackProjectMount mount;
    mount.SetName( "articles" );
    mount.SetKind( PACKMOUNTKIND_FOLDER );
    mount.SetPath( "articles" );
    project.GetMounts().push_back( mount );
    return project;
}

/*-------------------------------------------------------------------------*/

CPackProjectItem
MakeItem( const CORE::CString& id, const CORE::CString& path, const CORE::CString& variants = CORE::CString::Empty )
{GUCEF_TRACE;

    CPackProjectItem item;
    item.SetId( id );
    item.SetType( "image" );
    CPackProjectPlacement placement;
    placement.SetPackId( "base" );
    placement.SetPath( path );
    placement.GetVariants().SetText( variants );
    item.GetPlacements().push_back( placement );
    return item;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectTableTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectTable" );

    GUCEF_TESTFW_TESTCASE( "Table: the export of the example imports back without a change, merged and replaced" )
    try
    {
        CPackProject project;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackProjectStorage::Parse( LoadExampleText(), project, problems ) );
        const CORE::CString before = CPackProjectStorage::ToText( project );
        CORE::CString csv;
        ASSERT_TRUE( CPackProjectTable::Export( project, GUCEF_NULL, csv ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, csv );
        ASSERT_TRUE( 0 == csv.HasSubstr( "AssetType,TargetFormat,PackPath,SourcePath,Pack,Variants,ItemId,Required,Usage,Notes,OriginalPath,Status\n", true ) );
        const EPackTableImportMode modes[] = { PACKTABLEIMPORTMODE_MERGE, PACKTABLEIMPORTMODE_REPLACE };
        for ( UInt32 m=0; m<2; ++m )
        {
            CPackProjectTableImport result;
            ASSERT_TRUE( CPackProjectTable::Import( csv, modes[ m ], GUCEF_NULL, project, result ) );
            LogProblems( result.GetProblems() );
            ASSERT_TRUE( result.GetAddedItems().empty() && result.GetChangedItems().empty() && result.GetRemovedItems().empty() && result.GetMissingItems().empty() && result.GetUnknownColumns().empty() );
            ASSERT_TRUE( CPackProjectStorage::ToText( project ) == before );
            CORE::CString again;
            ASSERT_TRUE( CPackProjectTable::Export( project, GUCEF_NULL, again ) && again == csv );
        }

        CPackBuildPlan plan;
        plan.GetItemStates().SetAttribute( "cube", CORE::CString( "ready" ) );
        CORE::CString planned;
        ASSERT_TRUE( CPackProjectTable::Export( project, &plan, planned ) );
        ASSERT_TRUE( planned.HasSubstr( "models/cube.gltf,ready\n", true ) >= 0 && planned.HasSubstr( ",open\n", true ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Table: a list of two needs becomes items, a merge never clears, a replace removes what it does not list" )
    try
    {
        CPackProject project = MakeSmallProject();
        CPackProjectTableImport result;
        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath,Notes\nmodel,models/scout.mesh,\"small, fast\"\naudio,sound/click.ogg,short\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        ASSERT_TRUE( 2 == result.GetAddedItems().size() && 2 == project.GetItems().size() );
        CPackProjectItem* model = project.FindItem( "models-scout-mesh" );
        ASSERT_TRUE( GUCEF_NULL != model && model->GetNotes() == "small, fast" && model->IsRequired() && model->GetPlacements()[ 0 ].GetFormat() == "auto" && model->GetPlacements()[ 0 ].GetPackId() == "base" );
        model->SetUsage( "ui" );

        // by path, without an id: empty cells keep what is there
        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath,Notes,Usage,TargetFormat,Required\nmodel,models/scout.mesh,,,engine,no\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        model = project.FindItem( "models-scout-mesh" );
        ASSERT_TRUE( 1 == result.GetChangedItems().size() && 1 == result.GetMissingItems().size() && result.GetMissingItems()[ 0 ] == "sound-click-ogg" );
        ASSERT_TRUE( model->GetNotes() == "small, fast" && model->GetUsage() == "ui" && !model->IsRequired() && model->GetPlacements()[ 0 ].GetFormat() == "engine" );

        // by id: a changed path moves the placement
        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath,ItemId\nmodel,models/ships/scout.mesh,models-scout-mesh\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        model = project.FindItem( "models-scout-mesh" );
        ASSERT_TRUE( 1 == model->GetPlacements().size() && model->GetPlacements()[ 0 ].GetPath() == "models/ships/scout.mesh" && model->GetPlacements()[ 0 ].GetFormat() == "engine" );

        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath,ItemId,Notes\nmodel,models/ships/scout.mesh,models-scout-mesh,\n", PACKTABLEIMPORTMODE_REPLACE, GUCEF_NULL, project, result ) );
        ASSERT_TRUE( 1 == project.GetItems().size() && 1 == result.GetRemovedItems().size() && result.GetRemovedItems()[ 0 ] == "sound-click-ogg" );
        ASSERT_TRUE( project.GetItems()[ 0 ].GetNotes().IsNULLOrEmpty() && project.GetItems()[ 0 ].GetUsage() == "ui" );

        // a new project gets a pack
        CPackProject empty;
        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath\nimage,a.png\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, empty, result ) );
        ASSERT_TRUE( 1 == empty.GetPacks().size() && empty.GetPacks()[ 0 ].GetId() == "base" && 1 == empty.GetItems().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Table: quoted, multi-line and non-ASCII cells, a byte order mark and CR LF come through both ways" )
    try
    {
        CPackProject project = MakeSmallProject();
        CPackProjectTableImport result;
        const CORE::CString csv = "\xEF\xBB\xBF" "AssetType,PackPath,Notes,ItemId\r\nimage,\"p/a, b.png\",\"say \"\"hi\"\"\r\nsecond \xE2\x82\xAC\",0007\r\nimage,p/e\xCC\x81.png, padded ,true\r\n";
        ASSERT_TRUE( CPackProjectTable::Import( csv, PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        LogProblems( result.GetProblems() );
        const CPackProjectItem* first = project.FindItem( "0007" );
        const CPackProjectItem* second = project.FindItem( "true" );
        ASSERT_TRUE( GUCEF_NULL != first && GUCEF_NULL != second );
        ASSERT_TRUE( first->GetPlacements()[ 0 ].GetPath() == "p/a, b.png" && first->GetNotes() == "say \"hi\"\r\nsecond \xE2\x82\xAC" );
        ASSERT_TRUE( second->GetPlacements()[ 0 ].GetPath() == "p/\xC3\xA9.png" && second->GetNotes() == " padded " );
        CORE::CString exported;
        ASSERT_TRUE( CPackProjectTable::Export( project, GUCEF_NULL, exported ) );
        const CORE::CString before = CPackProjectStorage::ToText( project );
        ASSERT_TRUE( CPackProjectTable::Import( exported, PACKTABLEIMPORTMODE_REPLACE, GUCEF_NULL, project, result ) );
        ASSERT_TRUE( result.GetChangedItems().empty() && result.GetAddedItems().empty() && CPackProjectStorage::ToText( project ) == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Table: a duplicate place names both lines, other faults their line, and a table with a fault changes nothing" )
    try
    {
        CPackProject project = MakeSmallProject();
        const CORE::CString before = CPackProjectStorage::ToText( project );
        CPackProjectTableImport result;
        // the first record spans two lines and is followed by an empty one
        ASSERT_FALSE( CPackProjectTable::Import( "AssetType,PackPath,Notes\nimage,a.png,\"x\ny\"\n\nimage,a.png,z\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        LogProblems( result.GetProblems() );
        ASSERT_TRUE( 1 == result.GetProblems().size() && result.GetProblems()[ 0 ].GetPlace() == "line 5" && result.GetProblems()[ 0 ].GetText().HasSubstr( "lines 2 and 5", true ) >= 0 );

        const char* const bad[] = {
            "AssetType,PackPath\nimage,../a.png\n",
            "AssetType,PackPath,Pack\nimage,a.png,none\n",
            "AssetType,PackPath,Variants\nimage,a.png,desktop\n",
            "AssetType,PackPath,Required\nimage,a.png,maybe\n",
            "AssetType,PackPath,Usage\nimage,a.png,sound\n",
            "AssetType,PackPath\n,a.png\n",
            "AssetType,PackPath\nimage,\n",
            "AssetType,PackPath,ItemId,Notes\nimage,a.png,i,one\nimage,b.png,i,two\n" };
        for ( UInt32 i=0; i<sizeof( bad ) / sizeof( bad[ 0 ] ); ++i )
        {
            ASSERT_FALSE( CPackProjectTable::Import( bad[ i ], PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
            ASSERT_TRUE( 0 < CPackProjectProblem::CountErrors( result.GetProblems() ) && 0 == result.GetProblems().back().GetPlace().HasSubstr( "line ", true ) );
        }
        ASSERT_FALSE( CPackProjectTable::Import( "PackPath\na.png\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        ASSERT_FALSE( CPackProjectTable::Import( "", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        ASSERT_TRUE( CPackProjectStorage::ToText( project ) == before );

        ASSERT_TRUE( CPackProjectTable::Import( "AssetType,PackPath,Colour\nimage,a.png,red\n", PACKTABLEIMPORTMODE_MERGE, GUCEF_NULL, project, result ) );
        ASSERT_TRUE( 1 == result.GetUnknownColumns().size() && result.GetUnknownColumns()[ 0 ] == "Colour" && 1 == result.GetProblems().size() && result.GetProblems()[ 0 ].GetSeverity() == PACKPROBLEMSEVERITY_WARNING );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Table: a source is traced by the resolver, one that cannot be is kept as text and marked" )
    try
    {
        CPackProject project = MakeSmallProject();
        CPackProjectTableImport result;
        CTestResolver resolver;
        const CORE::CString csv = "AssetType,PackPath,SourcePath,ItemId\naudio,a.ogg,articles/sounds/a.wav,a\naudio,b.ogg,elsewhere/b.wav,b\naudio,c.ogg,articles:/sounds/c.txt,c\n";
        ASSERT_TRUE( CPackProjectTable::Import( csv, PACKTABLEIMPORTMODE_MERGE, &resolver, project, result ) );
        LogProblems( result.GetProblems() );
        ASSERT_TRUE( project.FindItem( "a" )->GetLink().IsLinked() && project.FindItem( "a" )->GetLink().GetAssetPath() == "sounds/a.wav" );
        ASSERT_TRUE( !project.FindItem( "b" )->GetLink().IsLinked() && project.FindItem( "b" )->GetLink().GetUnresolvedPath() == "elsewhere/b.wav" );
        ASSERT_TRUE( !project.FindItem( "c" )->GetLink().IsLinked() && project.FindItem( "c" )->GetLink().GetUnresolvedPath() == "articles:/sounds/c.txt" );
        ASSERT_TRUE( 2 == result.GetProblems().size() && result.GetProblems()[ 0 ].GetCode() == CPackProjectProblem::CodeItemUnavailable );

        // the text is saved, exported again and changes nothing
        const CORE::CString before = CPackProjectStorage::ToText( project );
        CPackProject loaded;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackProjectStorage::Parse( before, loaded, problems ) );
        CORE::CString exported;
        ASSERT_TRUE( CPackProjectTable::Export( loaded, GUCEF_NULL, exported ) );
        ASSERT_TRUE( CPackProjectTable::Import( exported, PACKTABLEIMPORTMODE_REPLACE, &resolver, loaded, result ) );
        ASSERT_TRUE( result.GetChangedItems().empty() && CPackProjectStorage::ToText( loaded ) == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Table: 10000 items are exported and imported; the times are recorded" )
    try
    {
        CPackProject project = MakeSmallProject();
        for ( UInt32 i=0; i<10000; ++i )
        {
            const CORE::CString number = CORE::UInt32ToString( 100000 + i );
            project.GetItems().push_back( MakeItem( "item" + number, "p/" + number + ".png" ) );
        }
        CORE::CString csv;
        CORE::CStopwatch watch( true );
        ASSERT_TRUE( CPackProjectTable::Export( project, GUCEF_NULL, csv ) );
        const UInt64 exportMs = watch.GetElapsedMilliseconds();
        CPackProjectTableImport result;
        watch.Restart();
        ASSERT_TRUE( CPackProjectTable::Import( csv, PACKTABLEIMPORTMODE_REPLACE, GUCEF_NULL, project, result ) );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "10000 items: export " << exportMs << " ms, import " << watch.GetElapsedMilliseconds() << " ms" );
        ASSERT_TRUE( 10000 == project.GetItems().size() && result.GetChangedItems().empty() && result.GetAddedItems().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
