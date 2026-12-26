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
#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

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

            // a model in a folder with its own name: the files that are made for it are named after the place
            REQUIRE( !rig.FindStep( "box", "cook", high )->GetSettings().IsAttribute( "outputPath" ) && "models" == CPackProject::ReadText( rig.FindStep( "box", "cook", high )->GetSettings(), "resourcePath" ) );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetPath( "models/props/crate/crate.mesh" );
            REQUIRE( rig.Plan() );
            REQUIRE( "crate" == CPackProject::ReadText( rig.FindStep( "box", "cook", high )->GetSettings(), "outputPath" ) );
            REQUIRE( "models/props" == CPackProject::ReadText( rig.FindStep( "box", "cook", high )->GetSettings(), "resourcePath" ) );
            REQUIRE( CPackBuildCookStepExecutor::MakeOutputPath( "models/box/box.mesh", "models/box.stub" ).IsNULLOrEmpty() );
            rig.FindItem( "box" )->GetPlacements()[ 0 ].SetPath( "models/box.mesh" );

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

    GUCEF_TESTFW_TESTCASE( "The view of a project goes to the cooks, and a variant can have another one" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planview" ) );
            TPackProjectProblemVector problems;
            CORE::CDataNode view;
            REQUIRE( CCanonicalJson::Parse( "{\"pixelSizeAtNearest\":0.25}", view ) );
            rig.project.SetView( view );
            CPackProject loaded;
            REQUIRE( CPackProjectStorage::Parse( CPackProjectStorage::ToText( rig.project ), loaded, problems ) );
            REQUIRE( Near( 0.25f, loaded.GetView().GetAttributeValue( "pixelSizeAtNearest" ).AsFloat32() ) );
            rig.project = loaded;
            CORE::CDataNode overrides;
            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"stubcook\",\"cook\":{\"pixelSizeAtNearest\":0.5,\"textureScale\":0.5}}", overrides ) );
            for ( size_t v=0; v<2; ++v )
                if ( "modern" == rig.project.GetTargets()[ 0 ].GetVariants()[ v ].GetId() )
                    rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
            REQUIRE( rig.Plan() );
            const CPackBuildStep* low = rig.FindStep( "box", "cook", CPackBuildRig::LowVariant );
            const CPackBuildStep* high = rig.FindStep( "box", "cook", CPackBuildRig::HighVariant );
            REQUIRE( GUCEF_NULL != low && GUCEF_NULL != high && low != high );
            CORE::CVariant value;
            REQUIRE( CPlatformProfileResolver::FindValue( low->GetSettings(), "profile.pixelSizeAtNearest", value ) && Near( 0.25f, value.AsFloat32() ) );
            REQUIRE( CPlatformProfileResolver::FindValue( high->GetSettings(), "profile.pixelSizeAtNearest", value ) && Near( 0.5f, value.AsFloat32() ) );
            REQUIRE( CPlatformProfileResolver::FindValue( high->GetSettings(), "profile.textureScale", value ) && Near( 0.5f, value.AsFloat32() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The view of a project and the frame of the engine go to a conversion that transfers a surface, unless it has its own" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "plantransfer" ) );
            CORE::CDataNode view, overrides;
            REQUIRE( CCanonicalJson::Parse( "{\"pixelSizeAtNearest\":0.25}", view ) );
            REQUIRE( CCanonicalJson::Parse( "{\"engine\":\"stubcook\",\"cook\":{\"pixelSizeAtNearest\":0.5}}", overrides ) );
            rig.project.SetView( view );
            for ( size_t v=0; v<2; ++v )
                if ( "modern" == rig.project.GetTargets()[ 0 ].GetVariants()[ v ].GetId() )
                    rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
            for ( UInt32 own=0; own<2; ++own )
            {
                CPackProjectWorkflowStep step;
                CORE::CDataNode settings;
                REQUIRE( CCanonicalJson::Parse( 0 == own ? "{\"rules\":{\"TransferSurface\":{}}}" : "{\"rules\":{\"TransferSurface\":{\"pixelSizeAtNearest\":2,\"tangentFrame\":\"normalised\"}}}", settings ) );
                step.SetOperation( "convert" );
                step.SetSettings( settings );
                CPackProjectItem* item = rig.project.FindItem( "box" );
                REQUIRE( GUCEF_NULL != item );
                item->GetWorkflow().GetTrunk().clear();
                step.SetId( "convert" );
                step.SetIsPinned( true );
                item->GetWorkflow().GetTrunk().push_back( step );
                REQUIRE( rig.Plan() );
                const CPackBuildStep* low = rig.FindStep( "box", "convert", CPackBuildRig::LowVariant );
                const CPackBuildStep* high = rig.FindStep( "box", "convert", CPackBuildRig::HighVariant );
                REQUIRE( GUCEF_NULL != low && GUCEF_NULL != high );
                CORE::CVariant value;
                REQUIRE( CPlatformProfileResolver::FindValue( low->GetSettings(), "rules.TransferSurface.pixelSizeAtNearest", value ) && Near( 0 == own ? 0.25f : 2.0f, value.AsFloat32() ) );
                REQUIRE( CPlatformProfileResolver::FindValue( high->GetSettings(), "rules.TransferSurface.pixelSizeAtNearest", value ) && Near( 0 == own ? 0.5f : 2.0f, value.AsFloat32() ) );
                REQUIRE( CPlatformProfileResolver::FindValue( low->GetSettings(), "rules.TransferSurface.tangentFrame", value ) && ( 0 == own ? "interpolated" : "normalised" ) == value.AsString() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Pack project: an item keeps its parts, the schema knows them, and a conversion that bakes gets them unless it has its own" )
        try
        {
            CPackBuildRig rig;
            REQUIRE( rig.SetUp( "planparts" ) );
            CPackProjectItem* const item = rig.project.FindItem( "box" );
            REQUIRE( GUCEF_NULL != item );
            CSurfacePart::TPartVector parts;
            parts.push_back( CSurfacePart( CSurfacePart::KIND_JOINT, "head", 2.0f ) );
            item->SetParts( parts );
            CORE::CDataNode written( "item", GUCEF_DATATYPE_OBJECT );
            CPackProjectItem read;
            REQUIRE( item->Serialize( written, CORE::CDataNodeSerializableSettings() ) && read.Deserialize( written, CORE::CDataNodeSerializableSettings() ) );
            REQUIRE( 1 == read.GetParts().size() && "head" == read.GetParts()[ 0 ].m_name && GUCEF_NULL == read.GetUnknownMembers().FindChild( "parts" ) );

            const char* const start = "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"items\": [ { \"id\": \"x\", \"type\": \"model\", \"parts\": [ { \"kind\": ";
            for ( UInt32 i=0; i<2; ++i )
            {
                CORE::CDataNode document;
                TPackProjectProblemVector problems;
                REQUIRE( CCanonicalJson::Parse( CORE::CString( start ) + ( 0 == i ? "\"joint\", \"name\": \"head\", \"importance\": 2 } ] } ] }" : "\"joint\", \"name\": \"head\", \"importance\": 9 } ] } ] }" ), document ) );
                REQUIRE( ( 0 == i ) == CPackProjectSchema::Validate( CPackProjectSchema::GetProjectSchema(), document, problems ) );
            }

            const char* const rules[] = { "{\"rules\":{\"TransferSurface\":{}}}", "{\"rules\":{\"SimplifyMeshes\":{\"ratio\":0.5}}}", "{\"rules\":{}}", "{\"rules\":{\"TransferSurface\":{},\"SurfaceImportance\":{\"parts\":[]}}}" };
            for ( UInt32 i=0; i<4; ++i )
            {
                CPackProjectWorkflowStep step;
                CORE::CDataNode settings;
                REQUIRE( CCanonicalJson::Parse( rules[ i ], settings ) );
                step.SetId( "convert" );
                step.SetOperation( "convert" );
                step.SetSettings( settings );
                step.SetIsPinned( true );
                item->GetWorkflow().GetTrunk().clear();
                item->GetWorkflow().GetTrunk().push_back( step );
                REQUIRE( rig.Plan() );
                const CPackBuildStep* const planned = rig.FindStep( "box", "convert", CPackBuildRig::LowVariant );
                REQUIRE( GUCEF_NULL != planned );
                const CORE::CDataNode* const plannedRules = planned->GetSettings().FindChild( "rules" );
                const CORE::CDataNode* const importance = GUCEF_NULL != plannedRules ? plannedRules->FindChild( CSurfaceImportance::SettingsName ) : GUCEF_NULL;
                CSurfacePart::TPartVector given;
                CORE::CString problem;
                const CORE::CDataNode* const list = GUCEF_NULL != importance ? importance->FindChild( CSurfaceImportance::SettingParts ) : GUCEF_NULL;
                REQUIRE( GUCEF_NULL == list || CSurfacePart::Deserialize( *list, given, problem ) );
                REQUIRE( given.size() == ( i < 2 ? 1u : 0u ) && ( GUCEF_NULL != importance ) == ( 2 != i ) );
            }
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
