/*
 *  AssetConverterLib_TestApp: Tests of the model of a pack project and its storage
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

#include "TestPackProjectModel.h"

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
PerformPackProjectModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectModel" );

    GUCEF_TESTFW_TESTCASE( "Model: the example project is read and written back byte for byte" )
    try
    {
        const CORE::CString text = LoadExampleText();
        ASSERT_FALSE( text.IsNULLOrEmpty() );
        CPackProject project;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackProjectStorage::Parse( text, project, problems ) );
        LogProblems( problems );
        ASSERT_TRUE( problems.empty() );
        ASSERT_TRUE( 8 == project.GetItems().size() && 1 == project.GetPacks().size() && 2 == project.GetPacks()[ 0 ].GetOutputs().size() && 1 == project.GetIndexes().size() && 1 == project.GetSaved().size() );
        const CORE::CString written = CPackProjectStorage::ToText( project );
        if ( written != text )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, written );
        ASSERT_TRUE( written == text );
        project.Validate( problems );
        LogProblems( problems );
        ASSERT_TRUE( 0 == CPackProjectProblem::CountErrors( problems ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: members this version does not know are kept at every level" )
    try
    {
        const CORE::CString json = "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"later\": { \"x\": [ 1, 2.5, \"\", null, true ] }, \"laterText\": \"t\","
            "\"mounts\": [ { \"name\": \"m\", \"kind\": \"folder\", \"path\": \"\", \"u1\": 1 } ], \"targets\": [ { \"id\": \"t\", \"u2\": {}, \"variants\": [ { \"id\": \"v\", \"profile\": \"p\", \"u3\": 3, \"overrides\": { \"audio\": { \"q\": 0.3 } } } ] } ],"
            "\"packs\": [ { \"id\": \"base\", \"u4\": 4, \"outputs\": { \"t/v\": { \"packId\": \"00000000000000000000000000000002\", \"generation\": 7, \"u5\": 5 } } } ],"
            "\"items\": [ { \"id\": \"i\", \"type\": \"image\", \"u6\": [ {} ], \"placements\": [ { \"pack\": \"base\", \"path\": \"a.png\", \"u7\": 7 } ],"
            "\"link\": { \"u8\": 8, \"original\": { \"mount\": \"m\", \"assetPath\": \"a\", \"sha256\": \"0000000000000000000000000000000000000000000000000000000000000000\", \"u9\": 9 }, \"picked\": { \"stage\": \"original\", \"u10\": 10 } },"
            "\"workflow\": { \"plannerVersion\": 1, \"u11\": 11, \"trunk\": [ { \"id\": \"s\", \"op\": \"source\", \"to\": \"gltf\" } ] } } ],"
            "\"indexes\": [ { \"id\": \"x\", \"item\": \"i\", \"codec\": \"json\", \"u12\": 12, \"references\": [ { \"select\": \"a\", \"u13\": 13 } ], \"roots\": { \"r\": { \"source\": \"relative\", \"u14\": 14 } } } ],"
            "\"saved\": [ { \"id\": \"s\", \"link\": {}, \"u15\": 15 } ], \"diagrams\": { \"i\": { \"notes\": \"n\" } } }";
        CPackProject project;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackProjectStorage::Parse( json, project, problems ) );
        LogProblems( problems );
        const CORE::CString once = CPackProjectStorage::ToText( project );
        for ( UInt32 i=1; i<=15; ++i )
        {
            const CORE::CString name = "\"u" + CORE::UInt32ToString( i ) + "\"";
            if ( once.HasSubstr( name, true ) < 0 )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Lost: " << name );
            ASSERT_TRUE( once.HasSubstr( name, true ) >= 0 );
        }
        ASSERT_TRUE( once.HasSubstr( "\"later\"", true ) >= 0 && once.HasSubstr( "\"laterText\": \"t\"", true ) >= 0 && once.HasSubstr( "\"to\": \"gltf\"", true ) >= 0 );
        ASSERT_TRUE( once.HasSubstr( "\"q\": 0.3", true ) >= 0 && once.HasSubstr( "\"path\": \"\"", true ) >= 0 );
        CPackProject again;
        ASSERT_TRUE( CPackProjectStorage::Parse( once, again, problems ) );
        ASSERT_TRUE( CPackProjectStorage::ToText( again ) == once );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: load, save and load give equal bytes, a save knows the revision it is based on, items are written in the order of their ids" )
    try
    {
        MakeWorkFolder( "packmodel" );
        const CORE::CString path = "work/packmodel/a.packproject.json";
        CPackProject project = MakeSmallProject();
        project.GetItems().push_back( MakeItem( "zeta", "z.png" ) );
        project.GetItems().push_back( MakeItem( "alpha", "a.png" ) );
        project.GetItems()[ 0 ].SetNotes( "caf\xC3\xA9 \"quoted\"\nsecond line" );
        TPackProjectProblemVector problems;
        CORE::CString first;
        ASSERT_TRUE( CPackProjectStorage::Save( path, project, CORE::CString::Empty, first, problems ) );
        LogProblems( problems );
        const CORE::CString saved = ReadVfsText( path );
        ASSERT_TRUE( saved.HasSubstr( "alpha", true ) < saved.HasSubstr( "zeta", true ) );

        CPackProject loaded;
        CORE::CString revision;
        ASSERT_TRUE( CPackProjectStorage::Load( path, loaded, revision, problems ) );
        ASSERT_TRUE( revision == first && loaded.GetItems()[ 1 ].GetNotes() == project.GetItems()[ 0 ].GetNotes() );
        CORE::CString second;
        ASSERT_TRUE( CPackProjectStorage::Save( path, loaded, revision, second, problems ) );
        ASSERT_TRUE( ReadVfsText( path ) == saved && second == first );

        // a new file is not put over an existing one, and a stale revision is refused
        problems.clear();
        ASSERT_FALSE( CPackProjectStorage::Save( path, loaded, CORE::CString::Empty, second, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeRevision ) );
        loaded.SetName( "changed" );
        CORE::CString third;
        ASSERT_TRUE( CPackProjectStorage::Save( path, loaded, revision, third, problems ) && third != first );
        problems.clear();
        ASSERT_FALSE( CPackProjectStorage::Save( path, project, first, second, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeRevision ) );
        ASSERT_TRUE( ReadVfsText( path ).HasSubstr( "changed", true ) >= 0 );
        problems.clear();
        ASSERT_FALSE( CPackProjectStorage::Load( "work/packmodel/none.packproject.json", loaded, revision, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeUnreadable ) && loaded.GetName() == "changed" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: an unknown format version, another format and text that is not JSON are refused" )
    try
    {
        CPackProject project;
        project.SetName( "kept" );
        TPackProjectProblemVector problems;
        ASSERT_FALSE( CPackProjectStorage::Parse( "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 2, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\" }", project, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeVersion ) );
        problems.clear();
        ASSERT_FALSE( CPackProjectStorage::Parse( "{ \"format\": \"other\" }", project, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeSchema ) );
        problems.clear();
        ASSERT_FALSE( CPackProjectStorage::Parse( "not a document {", project, problems ) );
        ASSERT_FALSE( problems.empty() );
        ASSERT_TRUE( project.GetName() == "kept" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a member that is a secret or a key in place of a name is refused, on a load and on a save; ids that look like one are not" )
    try
    {
        const CORE::CString head = "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", ";
        const char* const refused[] = {
            "\"password\": \"x\" }",
            "\"later\": { \"deeper\": [ { \"Private_Key\": \"x\" } ] } }",
            "\"packs\": [ { \"id\": \"b\", \"configuration\": { \"security\": { \"signing\": { \"key\": \"release\", \"seed\": \"ab\" } } } } ] }",
            "\"packs\": [ { \"id\": \"b\", \"configuration\": { \"security\": { \"signing\": { \"key\": \"../keys/release.key\" } } } } ] }",
            "\"packs\": [ { \"id\": \"b\", \"configuration\": { \"security\": { \"content\": { \"key\": \"00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff\" } } } } ] }",
            "\"packs\": [ { \"id\": \"b\", \"configuration\": { \"security\": { \"content\": { \"key\": \"dev\", \"file\": \"k\" } } } } ] }" };
        for ( UInt32 i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
        {
            CPackProject project;
            TPackProjectProblemVector problems;
            ASSERT_FALSE( CPackProjectStorage::Parse( head + refused[ i ], project, problems ) );
            if ( !HasCode( problems, CPackProjectProblem::CodeSecretMember ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Not refused as a secret: " << refused[ i ] );
            ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeSecretMember ) );
        }

        // the names of keys, public keys and ids are what a project is for
        CPackProject project;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CPackProjectStorage::Parse( head + "\"packs\": [ { \"id\": \"secret\", \"configuration\": { \"security\": { \"signing\": { \"key\": \"release-signing\", \"publicKey\": \"00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff\" } } } } ], \"diagrams\": { \"password\": { \"x\": 1 } } }", project, problems ) );
        LogProblems( problems );

        MakeWorkFolder( "packsecret" );
        CORE::CString revision;
        project.GetUnknownMembers().SetAttribute( "passphrase", CORE::CString( "x" ) );
        ASSERT_FALSE( CPackProjectStorage::Save( "work/packsecret/a.packproject.json", project, CORE::CString::Empty, revision, problems ) );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeSecretMember ) );
        ASSERT_FALSE( CORE::FileExists( WorkDiskPath( "packsecret/a.packproject.json" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: validation finds duplicate and unknown ids, bad paths and selectors, and two entries of an output with one path" )
    try
    {
        CPackProject project = MakeSmallProject();
        project.GetItems().push_back( MakeItem( "a", "p/one.png" ) );
        TPackProjectProblemVector problems;
        project.Validate( problems );
        ASSERT_TRUE( problems.empty() );

        project.GetItems().push_back( MakeItem( "a", "../two.png" ) );
        project.GetItems().push_back( MakeItem( "b", "p/three.png", "desktop" ) );
        project.GetItems().push_back( MakeItem( "c", "p/four.png", "phone/*" ) );
        project.GetItems().back().GetPlacements()[ 0 ].SetPackId( "none" );
        project.Validate( problems );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodeDuplicateId ) && HasCode( problems, CPackProjectProblem::CodePath ) &&
                     HasCode( problems, CPackProjectProblem::CodeSchema ) && HasCode( problems, CPackProjectProblem::CodeUnknownId ) );

        project = MakeSmallProject();
        project.GetItems().push_back( MakeItem( "a", "p/one.png" ) );
        project.GetItems().push_back( MakeItem( "b", "p/one.png", "desktop/low" ) );
        project.GetItems().push_back( MakeItem( "c", "p/ONE.png" ) );
        problems.clear();
        project.Validate( problems );
        LogProblems( problems );
        ASSERT_TRUE( HasCode( problems, CPackProjectProblem::CodePathConflict ) && HasCode( problems, CPackProjectProblem::CodePathCase ) );
        ASSERT_TRUE( 1 == CPackProjectProblem::CountErrors( problems ) );

        // equal content under one path is one entry
        project = MakeSmallProject();
        for ( UInt32 i=0; i<2; ++i )
        {
            project.GetItems().push_back( MakeItem( 0 == i ? "a" : "b", "p/one.png" ) );
            project.GetItems().back().GetLink().SetMount( "articles" );
            project.GetItems().back().GetLink().SetAssetPath( "one.png" );
            project.GetItems().back().GetLink().SetSha256( "0000000000000000000000000000000000000000000000000000000000000000" );
        }
        problems.clear();
        project.Validate( problems );
        ASSERT_TRUE( problems.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: path rules, selectors, the most specific placement and the names of outputs" )
    try
    {
        CORE::CString reason;
        ASSERT_TRUE( CPackProjectPathRules::IsValid( "a/b c/d.e", reason ) && reason.IsNULLOrEmpty() );
        const char* const bad[] = { "", "/a", "a/", "a//b", "./a", "a/../b", "a\\b", "c:/a", "a\tb", "\xC3" };
        for ( UInt32 i=0; i<sizeof( bad ) / sizeof( bad[ 0 ] ); ++i )
            ASSERT_FALSE( CPackProjectPathRules::IsValid( bad[ i ], reason ) );

        // a decomposed name, as some file systems give it, is composed; so are two marks and Hangul
        CORE::CString normalised;
        ASSERT_TRUE( CPackProjectPathRules::Normalise( "caf" "e\xCC\x81" "\\x.png", normalised ) && normalised == "caf\xC3\xA9/x.png" );
        ASSERT_TRUE( CPackProjectPathRules::Normalise( "u\xCC\x88\xCC\x81", normalised ) && normalised == "\xC7\x98" );
        ASSERT_TRUE( CPackProjectPathRules::Normalise( "\xE1\x84\x92\xE1\x85\xA1\xE1\x86\xAB", normalised ) && normalised == "\xED\x95\x9C" );
        const char* const forms[] = {
            "\141\314\201\314\243", "\341\272\241\314\201",   // marks in the order of their class
            "\161\314\207\314\243", "\161\314\243\314\207",   // that do not compose
            "\341\270\212\314\243", "\341\270\214\314\207",   // of a composed letter
            "\342\204\253", "\303\205",   // replaced: the angstrom sign
            "\342\204\246", "\316\251",   // the ohm sign
            "\357\244\200", "\350\261\210",   // a compatibility ideograph
            "\340\245\230", "\340\244\225\340\244\274",   // an excluded composition
            "\141\315\205\314\201", "\303\241\315\205",   // a high class first
            "\314\201\141", "\314\201\141",   // a mark without a letter
            "\141\314\201\314\201", "\303\241\314\201",   // a mark that is blocked
            "\352\260\200\341\206\250", "\352\260\201",   // Hangul with a last consonant
            "\360\221\202\233\360\221\202\272", "\360\221\202\234",   // outside of the basic plane
            "\360\257\240\200", "\344\270\275",   // an ideograph outside of the basic plane
        };
        for ( UInt32 i=0; i<sizeof( forms ) / sizeof( forms[ 0 ] ); i+=2 )
            ASSERT_TRUE( CPackProjectPathRules::Normalise( forms[ i ], normalised ) && normalised == forms[ i+1 ] );
        ASSERT_FALSE( CPackProjectPathRules::Normalise( "../a", normalised ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "A/\xC3\x89.PNG" ) == CPackProjectPathRules::MakeCaseKey( "a/\xC3\xA9.png" ) );
        // Armenian, Georgian, Cherokee, Deseret and full width letters
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "\324\261" ) == CPackProjectPathRules::MakeCaseKey( "\325\241" ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "\341\262\220" ) == CPackProjectPathRules::MakeCaseKey( "\341\203\220" ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "\341\216\240" ) == CPackProjectPathRules::MakeCaseKey( "\352\255\260" ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "\360\220\220\200" ) == CPackProjectPathRules::MakeCaseKey( "\360\220\220\250" ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeCaseKey( "\357\274\241" ) == CPackProjectPathRules::MakeCaseKey( "\357\275\201" ) );
        ASSERT_TRUE( CPackProjectPathRules::MakeItemId( "Models/Big Ship_2.mesh" ) == "models-big-ship-2-mesh" );
        ASSERT_TRUE( CPackProjectPathRules::MakeItemId( "\xC3\xA9" ) == "item" );

        const CPackProjectVariantSelector all;
        const CPackProjectVariantSelector some( "desktop/* phone/low" );
        ASSERT_TRUE( all.Matches( "x", "y" ) && some.Matches( "desktop", "high" ) && some.Matches( "phone", "low" ) && !some.Matches( "phone", "high" ) );
        ASSERT_TRUE( 0 == all.GetSpecificity() && CPackProjectVariantSelector( "*/low" ).GetSpecificity() < CPackProjectVariantSelector( "desktop/*" ).GetSpecificity() &&
                     CPackProjectVariantSelector( "desktop/*" ).GetSpecificity() < CPackProjectVariantSelector( "desktop/low" ).GetSpecificity() );
        ASSERT_TRUE( CPackProjectVariantSelector::IsValid( "" ) && CPackProjectVariantSelector::IsValid( "*/*" ) && !CPackProjectVariantSelector::IsValid( "desktop" ) && !CPackProjectVariantSelector::IsValid( "de*/x" ) );

        CPackProjectItem item = MakeItem( "a", "general" );
        CPackProjectPlacement placement = item.GetPlacements()[ 0 ];
        placement.SetPath( "special" );
        placement.GetVariants().SetText( "desktop/low" );
        item.GetPlacements().push_back( placement );
        placement.GetVariants().SetText( "desktop/high" );
        placement.SetIsExcluded( true );
        item.GetPlacements().push_back( placement );
        ASSERT_TRUE( item.FindPlacement( "base", "desktop", "low" )->GetPath() == "special" );
        ASSERT_TRUE( GUCEF_NULL == item.FindPlacement( "base", "desktop", "high" ) );
        ASSERT_TRUE( item.FindPlacement( "base", "phone", "low" )->GetPath() == "general" );
        ASSERT_TRUE( GUCEF_NULL == item.FindPlacement( "other", "phone", "low" ) );

        CPackProjectPack pack;
        pack.SetId( "base" );
        ASSERT_TRUE( pack.IsBuiltFor( "a", "b" ) && pack.MakeOutputName( "n", "t", "v" ) == "n-base-t-v.guppack" );
        pack.GetVariants().push_back( "desktop/*" );
        ASSERT_TRUE( pack.IsBuiltFor( "desktop", "b" ) && !pack.IsBuiltFor( "phone", "b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a project folder has one place in the VFS, however its path is written" )
        try
        {
            typedef CPackProjectStorage S;
            const CORE::CString here = CORE::CurrentWorkingDir();
            const CORE::CString full = S::GetFullDiskPath( here );
            const CORE::CString place = S::GetFolderMountPoint( here );
            ASSERT_TRUE( place.StartsWith( "pack-projects/" ) && full.EndsWith( place.CutChars( 13, true, 0 ) ) );
            ASSERT_TRUE( full == S::GetFullDiskPath( "." ) && full == S::GetFullDiskPath( "./" ) && full == S::GetFullDiskPath( "a/.." ) && full == S::GetFullDiskPath( here + "//" ) );
            ASSERT_TRUE( place == S::GetFolderMountPoint( "." ) && place == S::GetFolderMountPoint( "" ) && place == S::GetFolderMountPoint( "a/b/../.." ) );
            ASSERT_TRUE( full + "/b" == S::GetFullDiskPath( "a/./../b/" ) );
            ASSERT_TRUE( "pack-projects/c" == S::GetFolderMountPoint( "/a/b/../c/" ) && "/a/c" == S::GetFullDiskPath( "/a/b/../c/" ) );
            ASSERT_TRUE( "/" == S::GetFullDiskPath( "/../.." ) && "pack-projects/project" == S::GetFolderMountPoint( "/" ) );
            ASSERT_TRUE( "pack-projects/c.art" == S::GetSourceMountPoint( "pack-projects/c", "art" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a problem and the result of an import survive their documents" )
    try
    {
        CPackProjectTableImport result;
        result.GetAddedItems().push_back( "a" );
        result.GetUnknownColumns().push_back( "Colour" );
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodePath, "text", "a" );
        problem.SetPlace( "line 3" );
        result.GetProblems().push_back( problem );
        CORE::CDataNode node;
        ASSERT_TRUE( result.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CPackProjectTableImport back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( 1 == back.GetAddedItems().size() && back.GetRemovedItems().empty() && back.GetUnknownColumns()[ 0 ] == "Colour" && 1 == back.GetProblems().size() );
        ASSERT_TRUE( back.GetProblems()[ 0 ].GetSeverity() == PACKPROBLEMSEVERITY_WARNING && back.GetProblems()[ 0 ].GetPlace() == "line 3" && back.GetProblems()[ 0 ].GetItemId() == "a" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a project with 10000 items is written, loaded and validated; the times are recorded" )
    try
    {
        CPackProject project = MakeSmallProject();
        project.GetItems().reserve( 10000 );
        for ( UInt32 i=0; i<10000; ++i )
        {
            const CORE::CString number = CORE::UInt32ToString( 100000 + i );
            project.GetItems().push_back( MakeItem( "item" + number, "p/" + number + ".png" ) );
        }
        MakeWorkFolder( "packlarge" );
        const CORE::CString path = "work/packlarge/a.packproject.json";
        TPackProjectProblemVector problems;
        CORE::CString revision;
        CORE::CStopwatch watch( true );
        ASSERT_TRUE( CPackProjectStorage::Save( path, project, CORE::CString::Empty, revision, problems ) );
        const UInt64 saveMs = watch.GetElapsedMilliseconds();
        CPackProject loaded;
        watch.Restart();
        ASSERT_TRUE( CPackProjectStorage::Load( path, loaded, revision, problems ) );
        const UInt64 loadMs = watch.GetElapsedMilliseconds();
        watch.Restart();
        loaded.Validate( problems );
        const UInt64 validateMs = watch.GetElapsedMilliseconds();
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "10000 items: save " << saveMs << " ms, load " << loadMs << " ms, validate " << validateMs << " ms" );
        ASSERT_TRUE( 10000 == loaded.GetItems().size() && problems.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
