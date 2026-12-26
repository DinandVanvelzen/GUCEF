/*
 *  AssetConverterLib_TestApp: Tests of the planner of a pack build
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H
#include "TestPackBuildRun.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKBUILDRUN_H ? */

#include "TestPackBuildPlanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE

/** Ends the test case at the first failure: what follows uses the result */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

static VFS::CVFS&
GetVfs( void )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs();
}

/*-------------------------------------------------------------------------*/

/** The severity of the first problem of the plan with the code, PACKPROBLEMSEVERITY_COUNT when it has none */
static EPackProblemSeverity
GetSeverity( const CPackBuildPlan& plan, const CORE::CString& code )
{GUCEF_TRACE;

    const TPackProjectProblemVector& problems = plan.GetProblems();
    for ( size_t p=0; p<problems.size(); ++p )
        if ( problems[ p ].GetCode() == code )
            return problems[ p ].GetSeverity();
    return PACKPROBLEMSEVERITY_COUNT;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackBuildPlannerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildPlanner" );

    GUCEF_TESTFW_TESTCASE( "A plan has the steps of each variant once, shares those that are the same, takes the formats of the profiles and changes no file" )
        try
        {
            REQUIRE( CPackBuildRig::LoadPlugins() );
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planbasic" ) );
            CORE::CDataNode before;
            CORE::CDataNode after;
            CPackBuildRig::ReadFolder( rig.folder, before );
            REQUIRE( rig.Plan() );
            CORE::CDataNode first;
            CORE::CDataNode second;
            REQUIRE( rig.plan.Serialize( first ) && rig.Plan() && rig.plan.Serialize( second ) );
            REQUIRE( CCanonicalJson::ToJson( first ) == CCanonicalJson::ToJson( second ) );
            CPackBuildRig::ReadFolder( rig.folder, after );
            REQUIRE( CCanonicalJson::ToJson( before ) == CCanonicalJson::ToJson( after ) && !GetVfs().DirExists( rig.folder + "/cache" ) );

            const CORE::CString& low = CPackBuildRig::LowVariant;
            const CORE::CString& high = CPackBuildRig::HighVariant;
            REQUIRE( 2 == rig.plan.GetOutputs().size() );
            REQUIRE( rig.FindStep( "click", "audio", low ) == rig.FindStep( "click", "audio", high ) && GUCEF_NULL != rig.FindStep( "click", "audio", low ) );
            REQUIRE( rig.FindStep( "box", "cook", low ) == rig.FindStep( "box", "cook", high ) && GUCEF_NULL != rig.FindStep( "box", "cook", low ) );
            REQUIRE( rig.FindStep( "tone", "audio", low ) != rig.FindStep( "tone", "audio", high ) );
            REQUIRE( rig.FindStep( "checker", "texture", low ) != rig.FindStep( "checker", "texture", high ) );
            REQUIRE( "flac" == CPackProject::ReadText( rig.FindStep( "tone", "audio", low )->GetSettings(), "format" ) );
            REQUIRE( GUCEF_NULL != rig.FindEntry( "sounds/tone.flac", low ) && GUCEF_NULL == rig.FindEntry( "sounds/tone.ogg", low ) && GUCEF_NULL != rig.FindEntry( "sounds/tone.ogg", high ) );
            REQUIRE( rig.FindStep( "resources", "rewrite", low ) != rig.FindStep( "resources", "rewrite", high ) );
            for ( size_t s=0; s<rig.plan.GetSteps().size(); ++s )
            {
                // every step comes after those it needs
                for ( size_t i=0; i<rig.plan.GetSteps()[ s ].GetInputSteps().size(); ++i )
                {
                    bool isBefore = false;
                    for ( size_t b=0; b<s; ++b )
                        isBefore = isBefore || rig.plan.GetSteps()[ b ].GetId() == rig.plan.GetSteps()[ s ].GetInputSteps()[ i ];
                    REQUIRE( isBefore );
                }
            }

            // one variant, and one item with what it needs
            REQUIRE( rig.Plan( high ) && 1 == rig.plan.GetOutputs().size() && high == rig.plan.GetOutputs()[ 0 ].GetVariant() );
            rig.items.push_back( "tone" );
            REQUIRE( rig.Plan( high ) && GUCEF_NULL != rig.FindStep( "tone", "audio", high ) && GUCEF_NULL == rig.FindStep( "click", "audio", high ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A model without an engine, with an engine that has no cooker, and placed as it is" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planengine" ) );
            CORE::CDataNode overrides;
            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"none\"}", overrides ) );
            for ( size_t v=0; v<2; ++v )
                rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeCookerMissing, "has no engine" ) );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetFormat( CPackProjectPlacement::FormatCopy );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetPath( "models/box.stub" );
            REQUIRE( rig.Plan() && GUCEF_NULL == rig.FindStep( "box", "cook", CPackBuildRig::HighVariant ) && GUCEF_NULL == rig.FindStep( "box", "convert", CPackBuildRig::HighVariant ) );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetFormat( "gltf" );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetPath( "models/box.gltf" );
            REQUIRE( rig.Plan() && GUCEF_NULL == rig.FindStep( "box", "cook", CPackBuildRig::HighVariant ) && GUCEF_NULL != rig.FindStep( "box", "convert", CPackBuildRig::HighVariant ) );

            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"absentengine\"}", overrides ) );
            for ( size_t v=0; v<2; ++v )
                rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetFormat( CPackProjectPlacement::FormatAuto );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetPath( "models/box.mesh" );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeCookerMissing ) && "blocked" == CPackProject::ReadText( rig.plan.GetItemStates(), "box" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "What stops a build is an error of its item: no source, another original, an original that is gone, a path that is taken, a profile that is not there" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planerrors" ) && rig.Plan() );
            REQUIRE( "open" == CPackProject::ReadText( rig.plan.GetItemStates(), "intro" ) && rig.HasProblem( CPackProjectProblem::CodeItemOpen ) );
            // an optional item without a source is a note, one that names a source that was not found a warning, a required one an error
            REQUIRE( PACKPROBLEMSEVERITY_NOTE == GetSeverity( rig.plan, CPackProjectProblem::CodeItemOpen ) );
            rig.FindItem( "intro" )->GetLink().SetUnresolvedPath( "video/not-there.webm" );
            REQUIRE( rig.Plan() && PACKPROBLEMSEVERITY_WARNING == GetSeverity( rig.plan, CPackProjectProblem::CodeItemOpen ) && rig.HasProblem( CPackProjectProblem::CodeItemOpen, "not-there" ) );
            rig.FindItem( "intro" )->GetLink().SetUnresolvedPath( CORE::CString::Empty );
            rig.FindItem( "intro" )->SetIsRequired( true );
            REQUIRE( !rig.Plan() && PACKPROBLEMSEVERITY_ERROR == GetSeverity( rig.plan, CPackProjectProblem::CodeItemOpen ) );
            rig.FindItem( "intro" )->SetIsRequired( false );

            REQUIRE( WriteWorkFile( "planerrors/articles/texts/readme.txt", "another text" ) );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeItemChanged ) && "changed" == CPackProject::ReadText( rig.plan.GetItemStates(), "readme" ) );
            REQUIRE( GetVfs().DeleteFile( rig.folder + "/articles/texts/readme.txt", true ) );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeItemUnavailable ) && "unavailable" == CPackProject::ReadText( rig.plan.GetItemStates(), "readme" ) );
            rig.FindItem( "readme" )->SetIsRequired( false );
            REQUIRE( rig.Plan() && GUCEF_NULL == rig.FindEntry( "texts/readme.txt", CPackBuildRig::HighVariant ) );

            const CORE::CString path = rig.FindItem( "frame" )->GetPlacements()[ 0 ].GetPath();
            rig.FindItem( "checker" )->GetPlacements()[ 0 ].SetFormat( "png" );
            rig.FindItem( "checker" )->GetPlacements()[ 0 ].SetPath( path );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodePathConflict ) );
            rig.FindItem( "checker" )->GetPlacements()[ 0 ].SetPath( "Pictures/Frame.png" );
            REQUIRE( rig.Plan() && rig.HasProblem( CPackProjectProblem::CodePathCase ) );
            rig.FindItem( "checker" )->GetPlacements()[ 0 ].SetPath( "pictures/checker.png" );
            REQUIRE( rig.Plan() );

            rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].SetProfileId( "not-there" );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeProfile ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A locked plan refuses what the project does not have: no workflow, another workflow, a changed profile; a release refuses an open pack" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planlocked" ) );
            rig.locked = true;
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeLocked ) );
            rig.locked = false;
            REQUIRE( rig.Plan() );
            TPackProjectProblemVector problems;
            CPackBuildPlanner::UpdateProject( rig.plan, rig.project, problems );
            const CPackProjectWorkflow& box = rig.FindItem( "box" )->GetWorkflow();
            const CPackProjectWorkflow& tone = rig.FindItem( "tone" )->GetWorkflow();
            REQUIRE( 4 == box.GetTrunk().size() && box.GetBranches().empty() && "convert" == box.GetTrunk()[ 1 ].GetOperation() && "cook" == box.GetTrunk()[ 2 ].GetOperation() );
            REQUIRE( 1 == tone.GetTrunk().size() && 2 == tone.GetBranches().size() && "audio" == tone.GetBranches()[ 0 ].GetSteps()[ 0 ].GetOperation() );
            rig.locked = true;
            REQUIRE( rig.Plan() );

            // the same project after a round trip through its file
            CORE::CString text = CPackProjectStorage::ToText( rig.project );
            CPackProject loaded;
            REQUIRE( CPackProjectStorage::Parse( text, loaded, problems ) );
            rig.project = loaded;
            REQUIRE( rig.Plan() );

            CORE::CDataNode overrides;
            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"stubcook\",\"audio\":{\"music\":{\"format\":\"flac\",\"sampleRate\":22050}}}", overrides ) );
            const CORE::CDataNode kept = rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].GetOverrides();
            rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].SetOverrides( overrides );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeLocked ) );
            rig.project.GetTargets()[ 0 ].GetVariants()[ 0 ].SetOverrides( kept );
            REQUIRE( rig.Plan() );
            CPlatformProfile changed( *rig.profiles.Find( "example-desktop-2026" ) );
            changed.GetFacts().SetAttribute( "added", 5 );
            rig.profiles.Register( changed );
            REQUIRE( !rig.Plan() && rig.HasProblem( CPackProjectProblem::CodeLocked ) );

            rig.locked = false;
            rig.release = true;
            REQUIRE( !rig.Plan() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A changed setting makes the step stale and says which one; a file that a model reads makes its conversion stale; the other steps stay" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planstale" ) && rig.Build( "out", CPackBuildRig::HighVariant ) && rig.Plan( CPackBuildRig::HighVariant ) && 0 == rig.CountToRun() );
            CORE::CDataNode overrides;
            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"stubcook\",\"audio\":{\"music\":{\"quality\":0.25}}}", overrides ) );
            for ( size_t v=0; v<2; ++v )
                if ( "modern" == rig.project.GetTargets()[ 0 ].GetVariants()[ v ].GetId() )
                    rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
            REQUIRE( rig.Plan( CPackBuildRig::HighVariant ) );
            const CPackBuildStep* step = rig.FindStep( "tone", "audio", CPackBuildRig::HighVariant );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildPlannerTests: " << ( GUCEF_NULL != step ? step->GetReason() : CORE::CString() ) );
            REQUIRE( GUCEF_NULL != step && PACKBUILDSTEPSTATE_STALE == step->GetState() && step->GetReason().HasSubstr( "quality from 0.5 to 0.25", true ) >= 0 );
            REQUIRE( PACKBUILDSTEPSTATE_EXISTS == rig.FindStep( "click", "audio", CPackBuildRig::HighVariant )->GetState() );

            REQUIRE( WriteTestPng( rig.folder + "/articles/models/box.png", 8, 8, 1, 2, 3, 255 ) && rig.Plan( CPackBuildRig::HighVariant ) );
            step = rig.FindStep( "box", "convert", CPackBuildRig::HighVariant );
            REQUIRE( GUCEF_NULL != step && PACKBUILDSTEPSTATE_EXISTS != step->GetState() );
            REQUIRE( PACKBUILDSTEPSTATE_EXISTS != rig.FindStep( "box", "cook", CPackBuildRig::HighVariant )->GetState() );
            REQUIRE( PACKBUILDSTEPSTATE_EXISTS == rig.FindStep( "checker", "texture", CPackBuildRig::HighVariant )->GetState() );

            // a newer cooker cooks again
            REQUIRE( rig.Build( "out", CPackBuildRig::HighVariant ) && rig.Plan( CPackBuildRig::HighVariant ) && 0 == rig.CountToRun() );
            ++GetStubCooker().version;
            const bool planned = rig.Plan( CPackBuildRig::HighVariant );
            --GetStubCooker().version;
            step = rig.FindStep( "box", "cook", CPackBuildRig::HighVariant );
            REQUIRE( planned && GUCEF_NULL != step && PACKBUILDSTEPSTATE_STALE == step->GetState() && step->GetReason().HasSubstr( "a tool changed", true ) >= 0 );
            REQUIRE( PACKBUILDSTEPSTATE_EXISTS == rig.FindStep( "box", "convert", CPackBuildRig::HighVariant )->GetState() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    CPackBuildRig::UnloadPlugins();
}

/*-------------------------------------------------------------------------*/
