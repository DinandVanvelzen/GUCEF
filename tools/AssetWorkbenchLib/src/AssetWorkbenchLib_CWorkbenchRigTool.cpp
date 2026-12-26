/*
 *  AssetWorkbenchLib: the MCP tools of the rig of the open asset: inspect, check, edit, pose test, undo, redo, save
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#include "AssetWorkbenchLib_CRigEditOperations.h"
#define ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#include "AssetWorkbenchLib_CRigPoseTester.h"
#define ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#endif /* ASSETWORKBENCHLIB_CRIGPOSETESTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H
#include "AssetWorkbenchLib_CWorkbenchSessionTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#include "gucefASSETSTORE_CAssetToolPrompt.h"
#define GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLPROMPT_H ? */

#include "AssetWorkbenchLib_CWorkbenchRigTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CWorkbenchAutomationResult TResult;
typedef ASSETCONVERTER::CRigQualityAnalyzer TAnalyzer;

/** The code of the check of rig_check that the mapping has a bone for every required role */
const char* const UnmappedRolesCode = "unmapped-roles";
typedef CRigSurfaceProbe::TPoint TPoint;
typedef CRigSurfaceProbe::TVector TVector;

const Float64 Pi = 3.14159265358979323846;

Float64
Round( Float64 value )
{
    return floor( value * 10000.0 + 0.5 ) / 10000.0;
}

void
AddNumbers( CORE::CDataNode& object, const char* name, const Float64* values, UInt32 count )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT64 )->SetValue( CORE::CVariant( Round( values[ i ] ) ) );
}

void
AddStrings( CORE::CDataNode& object, const char* name, const CORE::CString::StringVector& values, UInt32 maxItems )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size() && i<maxItems; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values[ i ] ) );
}

bool
JointPosition( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, Float64* position )
{
    CRigEditOperations::TMatrix bind;
    if ( !CRigEditOperations::GetBindWorld( scene, joint, bind ) )
        return false;
    position[ 0 ] = bind( 0, 3 );
    position[ 1 ] = bind( 1, 3 );
    position[ 2 ] = bind( 2, 3 );
    return true;
}

UInt32
JointDepth( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint )
{
    CORE::CString::StringVector children;
    CRigEditOperations::GetChildJoints( scene, joint, children );
    UInt32 deepest = 0;
    for ( size_t i=0; i<children.size(); ++i )
    {
        const UInt32 depth = 1 + JointDepth( scene, children[ i ] );
        if ( depth > deepest )
            deepest = depth;
    }
    return deepest;
}

/** A point of the surface as the tools give it */
void
WriteSurfacePoint( const TAnalyzer::SSurfacePoint& point, CORE::CDataNode& node )
{
    AddNumbers( node, "point", point.point, 3 );
    node.SetAttribute( "nearestBone", point.nearestBone );
    node.SetAttribute( "distanceToNearestBone", CORE::CVariant( Round( point.distanceToNearestBone ) ) );
    node.SetAttribute( "relative", point.relative );
}

/** The suggestion of a far-from-bone finding: a picture of the largest region, so what it marks is seen before anything changes */
void
AddViewSuggestion( const CORE::CString& regionId, CORE::CDataNode& target )
{
    if ( regionId.IsNULLOrEmpty() )
        return;
    CORE::CDataNode* suggestion = target.AddChild( "suggestion", GUCEF_DATATYPE_OBJECT );
    suggestion->SetAttribute( "tool", "view_capture" );
    CORE::CDataNode* arguments = suggestion->AddChild( "arguments", GUCEF_DATATYPE_OBJECT );
    AddStrings( *arguments, "regionIds", CORE::CString::StringVector( 1, regionId ), 1 );
    AddStrings( *arguments, "overlays", CORE::CString::StringVector( 1, "skeleton" ), 1 );
}

/** The suggestion of a finding that rig_edit can act on: the tool and its arguments, or nothing */
void
AddSuggestion( const TAnalyzer::SFinding& finding, const CORE::CString& regionId, const TAnalyzer::SRegion* region, CORE::CDataNode& target )
{
    if ( TAnalyzer::CHECK_UNWEIGHTED == finding.check && GUCEF_NULL != region &&
         !region->nearestBone.IsNULLOrEmpty() && !regionId.IsNULLOrEmpty() )
    {
        CORE::CDataNode* suggestion = target.AddChild( "suggestion", GUCEF_DATATYPE_OBJECT );
        suggestion->SetAttribute( "tool", "rig_edit" );
        CORE::CDataNode* operation = suggestion->AddChild( "arguments", GUCEF_DATATYPE_OBJECT )->AddChild( "operations", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        operation->SetAttribute( "op", "add_chain" );
        operation->SetAttribute( "from", region->nearestBone );
        operation->AddChild( "tip", GUCEF_DATATYPE_OBJECT )->SetAttribute( "regionId", regionId );
        operation->SetAttribute( "count", region->vertexCount > 400 ? (UInt32) 6 : (UInt32) 3 );
        operation->SetAttribute( "name", "Chain" );
        return;
    }
    if ( TAnalyzer::CHECK_INFLUENCES == finding.check && !finding.bones.empty() )
    {
        CORE::CDataNode* suggestion = target.AddChild( "suggestion", GUCEF_DATATYPE_OBJECT );
        suggestion->SetAttribute( "tool", "rig_edit" );
        CORE::CDataNode* operation = suggestion->AddChild( "arguments", GUCEF_DATATYPE_OBJECT )->AddChild( "operations", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        operation->SetAttribute( "op", "auto_weights" );
        AddStrings( *operation, "targets", finding.bones, 8 );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchRigTool::CWorkbenchRigTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name )
    : CWorkbenchTool( runtime, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchRigTool::~CWorkbenchRigTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchRigTool::MakesPictures( void ) const
{GUCEF_TRACE;

    return "rig_pose_test" == m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchRigTool::RunsAsJob( const CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    if ( "rig_edit" != m_name || GetBoolArgument( arguments, "dryRun", false ) )
        return false;
    const CORE::CDataNode* list = arguments.FindChild( "operations" );
    if ( GUCEF_NULL == list )
        return false;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        const CORE::CString op = GetStringArgument( *(*i), "op" );
        if ( "auto_weights" == op || ( "add_chain" == op && GetBoolArgument( *(*i), "autoWeights", true ) ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchRigTool::CancelRun( CWorkbenchAutomation& automation, SCall& call )
{GUCEF_TRACE;

    if ( "rig_edit" != m_name )
        return;
    const CORE::CDataNode* weights = call.state.FindChild( "weights" );
    call.state.SetAttribute( "nextWeights", GUCEF_NULL == weights ? (UInt32) 0 : (UInt32) weights->GetNrOfDirectChildNodes() );
    if ( automation.GetShell().GetRigEditSession().IsSolvingWeights() )
    {
        CORE::CString message;
        automation.CancelAutoWeights( message );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchRigTool::RevertRun( CWorkbenchAutomation& automation, SCall& call )
{GUCEF_TRACE;

    if ( "rig_edit" != m_name || !call.state.GetAttributeValue( "weightsCursor" ).IsInitialized() )
        return;
    const UInt32 cursor = call.state.GetAttributeValue( "weightsCursor" ).AsUInt32( 0 );
    CRigEditSession& session = automation.GetShell().GetRigEditSession();
    // the automation of an agent undoes its own steps only: a step of the person on top stays, and what is below it
    UInt32 done = 1;
    CORE::CString message;
    while ( done > 0 && GUCEF_NULL != session.GetHistory() && session.GetHistory()->GetCursor() > cursor )
    {
        done = 0;
        if ( !CWorkbenchAutomationResult::IsSuccess( automation.UndoRig( 1, done, message ) ) )
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchRigTool::GetEulerDegrees( const MATH::TFloat32Matrix4D& bind, Float64* degrees )
{GUCEF_TRACE;

    // the rotation part with the scale divided out, as R = Rz Ry Rx
    Float64 r[ 3 ][ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float64 length = sqrt( (Float64) bind( 0, c ) * bind( 0, c ) + (Float64) bind( 1, c ) * bind( 1, c ) + (Float64) bind( 2, c ) * bind( 2, c ) );
        for ( UInt32 row=0; row<3; ++row )
            r[ row ][ c ] = length > 0.0 ? bind( row, c ) / length : 0.0;
    }
    Float64 s = -r[ 2 ][ 0 ];
    if ( s > 1.0 ) s = 1.0;
    if ( s < -1.0 ) s = -1.0;
    degrees[ 1 ] = asin( s ) * 180.0 / Pi;
    degrees[ 0 ] = atan2( r[ 2 ][ 1 ], r[ 2 ][ 2 ] ) * 180.0 / Pi;
    degrees[ 2 ] = atan2( r[ 1 ][ 0 ], r[ 0 ][ 0 ] ) * 180.0 / Pi;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchRigTool::GetPoseChain( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& joint, bool wholeChain, CORE::CString::StringVector& chain )
{GUCEF_TRACE;

    chain.clear();
    chain.push_back( joint );
    CORE::CString current = joint;
    while ( wholeChain && chain.size() < 256 )
    {
        CORE::CString::StringVector children;
        CRigEditOperations::GetChildJoints( scene, current, children );
        if ( children.empty() )
            break;
        UInt32 deepest = 0;
        CORE::CString next;
        for ( size_t i=0; i<children.size(); ++i )
        {
            const UInt32 depth = 1 + JointDepth( scene, children[ i ] );
            if ( depth > deepest )
            {
                deepest = depth;
                next = children[ i ];
            }
        }
        chain.push_back( next );
        current = next;
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::EnsureRigSession( CWorkbenchAutomation& automation, SCall& call, bool lastTurn, COM::CMcpToolResult& result, bool& ready )
{GUCEF_TRACE;

    ready = false;
    CRigEditSession& session = automation.GetShell().GetRigEditSession();
    if ( session.IsActive() && !session.IsLoading() )
    {
        ready = true;
        return STEP_DONE;
    }
    CORE::CString message;
    if ( !session.IsLoading() )
    {
        if ( call.state.GetAttributeValue( "rigStarted" ).AsBool( false ) )
        {
            SetToolError( result, "failed", "The rig of the open asset could not be read: " + session.GetProblem(), false );
            return STEP_DONE;
        }
        if ( automation.GetShell().GetShownPath().IsNULLOrEmpty() )
        {
            SetToolError( result, "not-possible", "Nothing is open: asset_open first", false );
            return STEP_DONE;
        }
        const TResult::EStatus status = automation.StartRigEdit( CRigEditSession::MODE_BIND, message );
        if ( !TResult::IsSuccess( status ) )
        {
            SetAutomationError( result, status, message );
            return STEP_DONE;
        }
        call.state.SetAttribute( "rigStarted", true );
        if ( session.IsActive() && !session.IsLoading() )
        {
            ready = true;
            return STEP_DONE;
        }
    }
    if ( lastTurn )
    {
        SetToolError( result, "busy", "The rig of the open asset is still being read; call again", true );
        return STEP_DONE;
    }
    return STEP_WAIT;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::Run( CWorkbenchAutomation& automation                          ,
                        const CORE::CDataNode& arguments                          ,
                        SCall& call                                               ,
                        bool lastTurn                                             ,
                        COM::CMcpToolResult& result                               ,
                        ASSETSTORE::CAssetToolContext::TContentTagVector& tags    )
{GUCEF_TRACE;

    if ( "rig_undo" == m_name || "rig_redo" == m_name || "rig_save" == m_name )
        return RunHistory( automation, arguments, result );
    if ( !call.state.GetAttributeValue( "applied" ).AsBool( false ) )
    {
        bool ready = false;
        const EStep step = EnsureRigSession( automation, call, lastTurn, result, ready );
        if ( !ready )
            return step;
    }
    if ( "rig_inspect" == m_name )
        return RunInspect( automation, arguments, result );
    if ( "rig_check" == m_name )
        return RunCheck( automation, arguments, result );
    if ( "rig_edit" == m_name )
        return RunEdit( automation, arguments, call, lastTurn, result );
    if ( "rig_pose_test" == m_name )
        return RunPoseTest( automation, arguments, call, result, tags );
    SetToolError( result, "failed", "The tool " + m_name + " is not a rig tool", false );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::RunInspect( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CRigEditSession& session = automation.GetShell().GetRigEditSession();
    const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
    TAnalyzer analyzer;
    TAnalyzer::SSettings settings;
    settings.checks = 0;
    TAnalyzer::SResult analysis;
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "revision", session.GetRevision() );
    if ( !analyzer.Analyze( scene, settings, analysis ) )
    {
        SetToolError( result, "not-possible", "The open asset has no skinned mesh: " + analysis.problem, false );
        return STEP_DONE;
    }
    const CORE::CString detail = GetDetail( arguments );
    const UInt32 defaultLimit = "full" == detail ? 100 : ( "normal" == detail ? 25 : m_runtime->GetSettings().maxBriefItems );
    const UInt32 limit = GetUInt32Argument( arguments, "limit", defaultLimit );
    const UInt32 first = GetStringArgument( arguments, "cursor" ).IsNULLOrEmpty() ? 0 : CORE::StringToUInt32( GetStringArgument( arguments, "cursor" ), 0 );
    CORE::CString::StringSet only;
    GetStringSetArgument( arguments, "bones", only );
    const CORE::CDataNode* roles = scene.m_rig.FindChild( "roles" );

    document.SetAttribute( "boneCount", (UInt32) analysis.joints.size() );
    document.SetAttribute( "skinnedMeshes", analysis.skinnedMeshCount );
    document.SetAttribute( "vertexCount", analysis.vertexCount );
    CORE::CDataNode* histogram = document.AddChild( "influenceHistogram", GUCEF_DATATYPE_OBJECT );
    const char* const bins[ 6 ] = { "0", "1", "2", "3", "4", "more" };
    for ( UInt32 b=0; b<6; ++b )
        histogram->SetAttribute( bins[ b ], analysis.influenceHistogram[ b ] );
    CORE::CDataNode* bones = document.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    UInt32 matched = 0, listed = 0;
    for ( size_t j=0; j<analysis.joints.size(); ++j )
    {
        const TAnalyzer::SJoint& joint = analysis.joints[ j ];
        if ( !only.empty() && only.end() == only.find( joint.name ) )
            continue;
        ++matched;
        if ( matched <= first || listed >= limit )
            continue;
        ++listed;
        CORE::CDataNode* bone = bones->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        bone->SetAttribute( "name", joint.name );
        SetTextOrNull( *bone, "parent", joint.parent );
        CORE::CString role;
        if ( GUCEF_NULL != roles )
            role = roles->GetAttributeValue( joint.name ).AsString();
        SetTextOrNull( *bone, "role", role );
        AddNumbers( *bone, "position", joint.head, 3 );
        CRigEditOperations::TMatrix bind;
        if ( "brief" != detail && CRigEditOperations::GetBindWorld( scene, joint.name, bind ) )
        {
            Float64 euler[ 3 ];
            GetEulerDegrees( bind, euler );
            AddNumbers( *bone, "rotationDegrees", euler, 3 );
        }
        bone->SetAttribute( "length", CORE::CVariant( Round( joint.length ) ) );
        bone->SetAttribute( "children", joint.childCount );
        bone->SetAttribute( "weightedVertices", joint.weightedVertices );
        bone->SetAttribute( "weightSum", CORE::CVariant( Round( joint.weightSum ) ) );
    }
    document.SetAttribute( "total", matched );
    if ( first + listed < matched )
        document.SetAttribute( "nextCursor", CORE::UInt32ToString( first + listed ) );
    else
        SetNull( document, "nextCursor" );
    SetNull( document, "mapping" );

    // where the surface is: a chain tip is taken from here instead of guessed
    TAnalyzer::TSurfacePointVector extremities;
    Float64 boundsMin[ 3 ] = { 0.0, 0.0, 0.0 }, boundsMax[ 3 ] = { 0.0, 0.0, 0.0 };
    CORE::CString problem;
    if ( analyzer.FindExtremities( scene, "brief" == detail ? 6 : 12, extremities, boundsMin, boundsMax, problem ) )
    {
        CORE::CDataNode* bounds = document.AddChild( "meshBounds", GUCEF_DATATYPE_OBJECT );
        AddNumbers( *bounds, "min", boundsMin, 3 );
        AddNumbers( *bounds, "max", boundsMax, 3 );
        CORE::CDataNode* list = document.AddChild( "extremities", GUCEF_DATATYPE_ARRAY );
        for ( size_t e=0; e<extremities.size(); ++e )
            WriteSurfacePoint( extremities[ e ], *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    const CORE::CDataNode* surface = arguments.FindChild( "surface" );
    if ( GUCEF_NULL != surface )
    {
        Float64 values[ 3 ] = { 0.0, 0.0, 0.0 };
        TAnalyzer::SSurfacePoint point;
        const bool furthest = GetVector3( *surface, "direction", values );
        if ( !furthest && !GetVector3( *surface, "near", values ) )
        {
            SetToolError( result, "invalid-arguments", "surface needs direction or near, three numbers each", false );
            return STEP_DONE;
        }
        if ( furthest ? !analyzer.FindFurthest( scene, values, point, problem ) : !analyzer.FindNearest( scene, values, point, problem ) )
        {
            SetToolError( result, "invalid-arguments", "No point of the surface: " + problem, false );
            return STEP_DONE;
        }
        WriteSurfacePoint( point, *document.AddChild( "surfacePoint", GUCEF_DATATYPE_OBJECT ) );
    }
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchRigTool::IsToolOffered( const CORE::CString& name ) const
{GUCEF_TRACE;

    COM::CMcpServer* server = m_context.GetServer();
    return GUCEF_NULL == server || ASSETSTORE::CAssetToolPrompt::IsToolOffered( *server, COM::CMcpPrincipal(), name );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchRigTool::WriteFinding( const TAnalyzer::SFinding& finding, const CORE::CString& detail, UInt32 revision,
                                 GUCEF::vector< CWorkbenchToolRuntime::SRegion >* regions, CORE::CDataNode& findings ) const
{GUCEF_TRACE;

    const UInt32 maxRegions = "full" == detail ? 16 : ( "normal" == detail ? 8 : 3 );
    CORE::CDataNode* entry = findings.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "code", finding.code );
    entry->SetAttribute( "severity", finding.severity );
    entry->SetAttribute( "vertexCount", finding.vertexCount );
    entry->SetAttribute( "regionCount", finding.regionCount );
    entry->SetAttribute( "worst", CORE::CVariant( Round( finding.worstValue ) ) );
    AddStrings( *entry, "bones", finding.bones, "brief" == detail ? 5 : 16 );
    CORE::CDataNode* list = entry->AddChild( "regions", GUCEF_DATATYPE_ARRAY );
    CORE::CString firstId;
    for ( size_t r=0; r<finding.regions.size(); ++r )
    {
        const TAnalyzer::SRegion& region = finding.regions[ r ];
        CORE::CString regionId;
        if ( GUCEF_NULL != regions )
        {
            CWorkbenchToolRuntime::SRegion kept;
            kept.id = "r" + CORE::UInt32ToString( revision ) + "-" + CORE::UInt32ToString( (UInt32) regions->size() + 1 );
            kept.revision = revision;
            kept.code = finding.code;
            kept.mesh = region.mesh;
            kept.subMesh = region.subMesh;
            kept.vertexCount = region.vertexCount;
            kept.nearestBone = region.nearestBone;
            kept.vertices = region.vertices;
            for ( UInt32 i=0; i<3; ++i )
            {
                kept.centroid[ i ] = region.centroid[ i ];
                kept.farPoint[ i ] = region.farPoint[ i ];
            }
            regions->push_back( kept );
            regionId = kept.id;
        }
        if ( 0 == r )
            firstId = regionId;
        if ( r >= maxRegions )
            continue;
        CORE::CDataNode* item = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        SetTextOrNull( *item, "regionId", regionId );
        item->SetAttribute( "submesh", CORE::UInt32ToString( region.mesh ) + "/" + CORE::UInt32ToString( region.subMesh ) );
        item->SetAttribute( "vertexCount", region.vertexCount );
        AddNumbers( *item, "centroid", region.centroid, 3 );
        if ( "brief" != detail )
        {
            CORE::CDataNode* bounds = item->AddChild( "bounds", GUCEF_DATATYPE_OBJECT );
            AddNumbers( *bounds, "min", region.boundsMin, 3 );
            AddNumbers( *bounds, "max", region.boundsMax, 3 );
        }
        item->SetAttribute( "relative", region.relative );
        SetTextOrNull( *item, "nearestBone", region.nearestBone );
        item->SetAttribute( "distanceToNearestBone", CORE::CVariant( Round( region.distanceToNearestBone ) ) );
        if ( TAnalyzer::CHECK_FAR_FROM_BONE == finding.check )
            item->SetAttribute( "bodyThickness", CORE::CVariant( Round( region.thickness ) ) );
    }
    // a suggestion names a tool: only one the caller is offered
    if ( TAnalyzer::CHECK_FAR_FROM_BONE == finding.check )
    {
        entry->SetAttribute( "note", "No fault by itself: these vertices are outside the reach of every bone. Look at them; a bone is needed only for a part that has to move and stays still (rig_pose_test)." );
        if ( IsToolOffered( "view_capture" ) )
            AddViewSuggestion( firstId, *entry );
    }
    else
    if ( IsToolOffered( "rig_edit" ) )
    {
        AddSuggestion( finding, firstId, finding.regions.empty() ? GUCEF_NULL : &finding.regions[ 0 ], *entry );
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::RunCheck( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CRigEditSession& session = automation.GetShell().GetRigEditSession();
    TAnalyzer::SSettings settings;
    CORE::CString::StringVector checks;
    GetStringListArgument( arguments, "checks", checks );
    bool unmappedRoles = checks.empty();
    if ( !checks.empty() )
    {
        settings.checks = 0;
        for ( size_t i=0; i<checks.size(); ++i )
        {
            TAnalyzer::ECheck check;
            if ( TAnalyzer::ParseCheckCode( checks[ i ], check ) )
                settings.checks |= check;
            else
            if ( UnmappedRolesCode == checks[ i ] )
                unmappedRoles = true;
        }
    }
    const CORE::CDataNode* thresholds = arguments.FindChild( "thresholds" );
    if ( GUCEF_NULL != thresholds )
    {
        settings.maxInfluences = GetUInt32Argument( *thresholds, "maxInfluences", settings.maxInfluences );
        settings.farFromBoneRelative = GetFloat64Argument( *thresholds, "farFromBoneRelative", settings.farFromBoneRelative );
        settings.farFromBoneThickness = GetFloat64Argument( *thresholds, "farFromBoneThickness", settings.farFromBoneThickness );
        settings.normalisationTolerance = GetFloat64Argument( *thresholds, "normalisationTolerance", settings.normalisationTolerance );
        settings.asymmetryTolerance = GetFloat64Argument( *thresholds, "asymmetryTolerance", settings.asymmetryTolerance );
        const CORE::CString axis = GetStringArgument( *thresholds, "mirrorAxis" );
        settings.mirrorAxis = "y" == axis ? 1 : ( "z" == axis ? 2 : 0 );
    }
    TAnalyzer analyzer;
    TAnalyzer::SResult analysis;
    if ( !analyzer.Analyze( session.GetScene(), settings, analysis ) )
    {
        SetToolError( result, "not-possible", "The open asset has no skinned mesh: " + analysis.problem, false );
        return STEP_DONE;
    }
    const CORE::CString detail = GetDetail( arguments );
    const UInt32 revision = session.GetRevision();
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "revision", revision );
    document.SetAttribute( "vertexCount", analysis.vertexCount );
    document.SetAttribute( "boneCount", (UInt32) analysis.joints.size() );
    document.SetAttribute( "diagonal", CORE::CVariant( Round( analysis.diagonal ) ) );
    UInt32 errors = 0, warnings = 0, notices = 0;
    GUCEF::vector< CWorkbenchToolRuntime::SRegion > regions;
    CORE::CDataNode* findings = document.AddChild( "findings", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<analysis.findings.size(); ++f )
    {
        const TAnalyzer::SFinding& finding = analysis.findings[ f ];
        if ( "error" == finding.severity )
            ++errors;
        else
        if ( "warning" == finding.severity )
            ++warnings;
        else
            ++notices;
        WriteFinding( finding, detail, revision, &regions, *findings );
    }
    if ( unmappedRoles )
    {
        // the required roles of the rig mapping that have no bone: what animation through the mapping cannot drive
        CWorkbenchAutomation::SMappingInfo mapping;
        CORE::CString message;
        if ( TResult::STATUS_OK == automation.GetRigMapping( mapping, message ) && ( !mapping.mapped || !mapping.unmappedRequired.empty() ) )
        {
            CORE::CDataNode* entry = findings->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "code", UnmappedRolesCode );
            entry->SetAttribute( "severity", "warning" );
            entry->SetAttribute( "vertexCount", (UInt32) 0 );
            entry->SetAttribute( "regionCount", (UInt32) 0 );
            entry->SetAttribute( "worst", CORE::CVariant( (Float64) mapping.unmappedRequired.size() ) );
            AddStrings( *entry, "bones", CORE::CString::StringVector(), 0 );
            entry->AddChild( "regions", GUCEF_DATATYPE_ARRAY );
            AddStrings( *entry, "roles", mapping.unmappedRequired, "brief" == detail ? 10 : 64 );
            entry->SetAttribute( "mapped", mapping.mapped );
            const CORE::CString tool = mapping.mapped ? "rig_mapping_set" : "rig_mapping_propose";
            if ( IsToolOffered( tool ) )
            {
                CORE::CDataNode* suggestion = entry->AddChild( "suggestion", GUCEF_DATATYPE_OBJECT );
                suggestion->SetAttribute( "tool", tool );
                CORE::CDataNode* suggested = suggestion->AddChild( "arguments", GUCEF_DATATYPE_OBJECT );
                if ( mapping.mapped && !mapping.unmappedRequired.empty() )
                {
                    CORE::CDataNode* list = suggested->AddChild( "entries", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    list->SetAttribute( "role", mapping.unmappedRequired[ 0 ] );
                    list->SetAttribute( "bone", "<a bone of rig_inspect>" );
                }
            }
            ++warnings;
        }
    }
    document.SetAttribute( "errors", errors );
    document.SetAttribute( "warnings", warnings );
    document.SetAttribute( "notices", notices );
    if ( analysis.mirrorMatchedFraction >= 0.0 )
        document.SetAttribute( "mirrorMatched", CORE::CVariant( Round( analysis.mirrorMatchedFraction ) ) );
    m_runtime->SetRegions( regions );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchRigTool::BuildOperation( CWorkbenchAutomation& automation, const CORE::CDataNode& operation, CORE::CDataNode& outcome,
                                   CRigEditHistory::TOperationVector& operations, CORE::CDataNode& weights, CORE::CString& problem )
{GUCEF_TRACE;

    CRigEditSession& session = automation.GetShell().GetRigEditSession();
    const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
    const CORE::CString op = GetStringArgument( operation, "op" );
    outcome.SetAttribute( "op", op );
    if ( "add_bone" == op )
    {
        Float64 head[ 3 ], tail[ 3 ];
        if ( !GetVector3( operation, "head", head ) || !GetVector3( operation, "tail", tail ) )
        {
            problem = "head and tail need three numbers each";
            return false;
        }
        TVector primary( tail[ 0 ] - head[ 0 ], tail[ 1 ] - head[ 1 ], tail[ 2 ] - head[ 2 ] );
        TVector unit;
        if ( !primary.TryNormalize( unit, 1e-9 ) )
            unit = TVector( 0.0, 1.0, 0.0 );
        const TVector up = fabs( unit.z ) > 0.9 ? TVector( 1.0, 0.0, 0.0 ) : TVector( 0.0, 0.0, 1.0 );
        const CORE::CString name = GetStringArgument( operation, "name" );
        operations.push_back( CRigEditOperations::MakeAddBone( name, GetStringArgument( operation, "parent" ),
                                                               CRigEditOperations::MakeBind( TPoint( head[ 0 ], head[ 1 ], head[ 2 ] ), unit, up ),
                                                               GetStringArgument( operation, "role" ) ) );
        AddStrings( outcome, "bones", CORE::CString::StringVector( 1, name ), 1 );
        return true;
    }
    if ( "add_chain" == op )
    {
        const CORE::CString from = GetStringArgument( operation, "from" );
        CRigEditOperations::TMatrix attachBind;
        if ( !CRigEditOperations::GetBindWorld( scene, from, attachBind ) )
        {
            problem = "There is no bone " + from;
            return false;
        }
        const CORE::CDataNode* tipNode = operation.FindChild( "tip" );
        Float64 tip[ 3 ] = { 0.0, 0.0, 0.0 };
        bool hasTip = false;
        if ( GUCEF_NULL != tipNode )
        {
            const CORE::CString tipBone = GetStringArgument( *tipNode, "bone" );
            const CORE::CString regionId = GetStringArgument( *tipNode, "regionId" );
            if ( !tipBone.IsNULLOrEmpty() )
            {
                hasTip = JointPosition( scene, tipBone, tip );
                if ( !hasTip )
                {
                    problem = "There is no bone " + tipBone;
                    return false;
                }
            }
            else
            if ( !regionId.IsNULLOrEmpty() )
            {
                const CWorkbenchToolRuntime::SRegion* region = m_runtime->FindRegion( regionId );
                if ( GUCEF_NULL == region || region->revision != session.GetRevision() )
                {
                    problem = "region-expired: the region " + regionId + " is not one of the last rig_check of this revision; run rig_check again";
                    return false;
                }
                for ( UInt32 i=0; i<3; ++i )
                    tip[ i ] = region->farPoint[ i ];
                hasTip = true;
            }
            else
            {
                hasTip = GetVector3( *tipNode, "point", tip );
            }
        }
        if ( !hasTip )
        {
            problem = "The tip needs one of bone, point or regionId";
            return false;
        }
        CRigSurfaceProbe* probe = session.GetSurfaceProbe();
        if ( GUCEF_NULL == probe )
        {
            problem = "The surface of the model is not known";
            return false;
        }
        CRigSurfaceProbe::TFitter::SParameters parameters;
        parameters.attachJoint = TPoint( attachBind( 0, 3 ), attachBind( 1, 3 ), attachBind( 2, 3 ) );
        TVector up( attachBind( 0, 2 ), attachBind( 1, 2 ), attachBind( 2, 2 ) );
        TVector upUnit;
        parameters.attachUp = up.TryNormalize( upUnit, 1e-9 ) ? upUnit : TVector( 0.0, 0.0, 1.0 );
        parameters.tip = TPoint( tip[ 0 ], tip[ 1 ], tip[ 2 ] );
        const UInt32 count = GetUInt32Argument( operation, "count", 4 );
        parameters.boneCount = count;
        parameters.spacing = CRigSurfaceProbe::TFitter::SPACING_TAPERED;
        CRigSurfaceProbe::TFitter::SResult fit;
        if ( CRigSurfaceProbe::TFitter::FITSTATUS_OK != probe->FitChain( parameters, fit ) || fit.joints.size() != (size_t) count + 1 )
        {
            problem = "The chain cannot be fitted from " + from + " to the tip (fit status " + CORE::Int32ToString( (Int32) fit.status ) + "): try another tip or fewer bones";
            return false;
        }
        CORE::CString::StringVector names;
        CRigEditOperations::MakeChainNames( scene, GetStringArgument( operation, "name" ), count, names );
        CRigEditOperations::TMatrixVector binds;
        CRigEditOperations::GetChainBinds( fit, binds );
        operations.push_back( CRigEditOperations::MakeAddChain( from, names, binds, CRigEditOperations::ChainRole, tip, count, "tapered" ) );
        AddStrings( outcome, "bones", names, 32 );
        outcome.SetAttribute( "length", CORE::CVariant( Round( fit.length ) ) );
        AddNumbers( outcome, "tip", tip, 3 );
        if ( GetBoolArgument( operation, "autoWeights", true ) )
        {
            CORE::CDataNode* request = weights.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
            for ( size_t i=0; i<names.size(); ++i )
                request->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( names[ i ] ) );
        }
        return true;
    }
    if ( "insert_bone" == op )
    {
        const CORE::CString bone = GetStringArgument( operation, "bone" );
        CORE::CString::StringVector children;
        CRigEditOperations::GetChildJoints( scene, bone, children );
        if ( children.empty() )
        {
            problem = bone + " has no child joint: a bone is split towards its child";
            return false;
        }
        CORE::CString name = GetStringArgument( operation, "name" );
        if ( name.IsNULLOrEmpty() )
            name = CRigEditOperations::MakeUniqueName( scene, bone + "_split" );
        operations.push_back( CRigEditOperations::MakeInsertBone( bone, (Float32) GetFloat64Argument( operation, "at", 0.5 ), name, children[ 0 ] ) );
        AddStrings( outcome, "bones", CORE::CString::StringVector( 1, name ), 1 );
        return true;
    }
    if ( "delete_bone" == op )
    {
        const CORE::CString weightsTo = GetStringArgument( operation, "weightsTo" );
        operations.push_back( CRigEditOperations::MakeDeleteBone( GetStringArgument( operation, "bone" ), weightsTo.IsNULLOrEmpty() ? CORE::CString( "parent" ) : weightsTo, CORE::CString::Empty ) );
        return true;
    }
    if ( "rename_bone" == op )
    {
        operations.push_back( CRigEditOperations::MakeRenameBone( GetStringArgument( operation, "from" ), GetStringArgument( operation, "to" ) ) );
        AddStrings( outcome, "bones", CORE::CString::StringVector( 1, GetStringArgument( operation, "to" ) ), 1 );
        return true;
    }
    if ( "reparent_bone" == op )
    {
        operations.push_back( CRigEditOperations::MakeReparentBone( GetStringArgument( operation, "bone" ), GetStringArgument( operation, "parent" ) ) );
        return true;
    }
    if ( "set_bind" == op )
    {
        const CORE::CString bone = GetStringArgument( operation, "bone" );
        CRigEditOperations::TMatrix bind;
        if ( !CRigEditOperations::GetBindWorld( scene, bone, bind ) )
        {
            problem = "There is no bone " + bone;
            return false;
        }
        Float64 rotate[ 3 ];
        if ( GetVector3( operation, "rotateDegrees", rotate ) )
        {
            // R = Rz Ry Rx in model space, about the joint
            Float64 r[ 3 ][ 3 ] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
            for ( Int32 a=0; a<3; ++a )
            {
                const Float64 angle = rotate[ a ] * Pi / 180.0, c = cos( angle ), s = sin( angle );
                Float64 m[ 3 ][ 3 ] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
                const UInt32 i = ( a + 1 ) % 3, j = ( a + 2 ) % 3;
                m[ i ][ i ] = c; m[ i ][ j ] = -s; m[ j ][ i ] = s; m[ j ][ j ] = c;
                Float64 out[ 3 ][ 3 ];
                for ( UInt32 x=0; x<3; ++x )
                    for ( UInt32 y=0; y<3; ++y )
                        out[ x ][ y ] = m[ x ][ 0 ] * r[ 0 ][ y ] + m[ x ][ 1 ] * r[ 1 ][ y ] + m[ x ][ 2 ] * r[ 2 ][ y ];
                for ( UInt32 x=0; x<3; ++x )
                    for ( UInt32 y=0; y<3; ++y )
                        r[ x ][ y ] = out[ x ][ y ];
            }
            CRigEditOperations::TMatrix turned = bind;
            for ( UInt32 x=0; x<3; ++x )
                for ( UInt32 y=0; y<3; ++y )
                    turned( x, y ) = (Float32) ( r[ x ][ 0 ] * bind( 0, y ) + r[ x ][ 1 ] * bind( 1, y ) + r[ x ][ 2 ] * bind( 2, y ) );
            bind = turned;
        }
        Float64 translate[ 3 ];
        if ( GetVector3( operation, "translate", translate ) )
        {
            for ( UInt32 i=0; i<3; ++i )
                bind( i, 3 ) = (Float32) ( bind( i, 3 ) + translate[ i ] );
        }
        MATH::TFloat32Transform3D transform;
        if ( !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bind, transform ) )
        {
            problem = "The bind of " + bone + " is not a rotation, scale and position";
            return false;
        }
        CORE::CDataNode node( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpSetBind );
        node.SetAttribute( "bone", bone );
        ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *node.AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
        node.SetAttribute( "children", GetBoolArgument( operation, "childrenFollow", false ) ? "follow" : "keep" );
        operations.push_back( node );
        return true;
    }
    if ( "set_role" == op )
    {
        CORE::CDataNode node( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpSetRole );
        node.SetAttribute( "bone", GetStringArgument( operation, "bone" ) );
        node.SetAttribute( "role", GetStringArgument( operation, "role" ) );
        operations.push_back( node );
        return true;
    }
    if ( "mirror" == op )
    {
        CORE::CString::StringVector bones;
        GetStringListArgument( operation, "bones", bones );
        operations.push_back( CRigEditOperations::MakeMirrorBones( bones, GetBoolArgument( operation, "weights", true ) ) );
        return true;
    }
    if ( "auto_weights" == op )
    {
        CORE::CString::StringVector targets;
        GetStringListArgument( operation, "targets", targets );
        for ( size_t i=0; i<targets.size(); ++i )
        {
            if ( scene.FindNode( targets[ i ] ) < 0 )
            {
                problem = "There is no bone " + targets[ i ];
                return false;
            }
        }
        const CORE::CString attach = GetStringArgument( operation, "attach" );
        if ( !attach.IsNULLOrEmpty() && scene.FindNode( attach ) < 0 )
        {
            problem = "There is no joint " + attach + " to blend into";
            return false;
        }
        CORE::CDataNode* request = weights.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        if ( !attach.IsNULLOrEmpty() )
            request->SetAttribute( "attach", attach );
        for ( size_t i=0; i<targets.size(); ++i )
            request->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( targets[ i ] ) );
        return true;
    }
    problem = "Unknown operation " + op;
    return false;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::RunEdit( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CRigEditSession& session = automation.GetShell().GetRigEditSession();
    CORE::CString message;
    if ( !call.state.GetAttributeValue( "applied" ).AsBool( false ) )
    {
        if ( HasArgument( arguments, "expectedRevision" ) && GetUInt32Argument( arguments, "expectedRevision", 0 ) != session.GetRevision() )
        {
            SetToolError( result, "change-conflict", "The rig is at revision " + CORE::UInt32ToString( session.GetRevision() ) + ": read it again (session_info, rig_inspect)", true );
            return STEP_DONE;
        }
        const CORE::CDataNode* list = arguments.FindChild( "operations" );
        if ( GUCEF_NULL == list )
        {
            SetToolError( result, "invalid-arguments", "No operations are given", false );
            return STEP_DONE;
        }
        CRigEditHistory::TOperationVector operations;
        CORE::CDataNode weights( "weights", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode outcomes( "operations", GUCEF_DATATYPE_ARRAY );
        UInt32 index = 0;
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i, ++index )
        {
            CORE::CDataNode* outcome = outcomes.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CORE::CString problem;
            if ( !BuildOperation( automation, *(*i), *outcome, operations, weights, problem ) )
            {
                SetToolError( result, "invalid-arguments", "Operation " + CORE::UInt32ToString( index ) + ": " + problem + ". Nothing was applied", false );
                return STEP_DONE;
            }
        }
        if ( GetBoolArgument( arguments, "dryRun", false ) )
        {
            CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            document.SetAttribute( "dryRun", true );
            document.AddChild( outcomes );
            document.SetAttribute( "weightRequests", (UInt32) weights.GetNrOfDirectChildNodes() );
            AddSnapshot( automation, document );
            SetStructured( result, document );
            return STEP_DONE;
        }
        const UInt32 before = GUCEF_NULL != session.GetHistory() ? session.GetHistory()->GetCursor() : 0;
        if ( !operations.empty() )
        {
            const TResult::EStatus status = automation.ApplyRigOperations( operations, message );
            if ( TResult::STATUS_OK != status )
            {
                SetToolError( result, "refused", "The rig refused the operations, nothing was applied: " + message, false );
                return STEP_DONE;
            }
        }
        call.state.SetAttribute( "applied", true );
        call.state.SetAttribute( "nextWeights", (UInt32) 0 );
        call.state.SetAttribute( "stepCursor", before );
        if ( !operations.empty() && GUCEF_NULL != session.GetHistory() )
            call.state.SetAttribute( "stepSerial", session.GetHistory()->GetSerial( before ) );
        // the steps the automatic weights add come after this one
        if ( weights.GetNrOfDirectChildNodes() > 0 && GUCEF_NULL != session.GetHistory() )
            call.state.SetAttribute( "weightsCursor", session.GetHistory()->GetCursor() );
        call.state.DelChild( "weights" );
        call.state.AddChild( weights );
        call.state.DelChild( "operations" );
        call.state.AddChild( outcomes );
    }

    // the automatic weights asked for, one after the other
    const CORE::CDataNode* weights = call.state.FindChild( "weights" );
    const UInt32 count = GUCEF_NULL == weights ? 0 : (UInt32) weights->GetNrOfDirectChildNodes();
    UInt32 next = call.state.GetAttributeValue( "nextWeights" ).AsUInt32( 0 );
    bool running = session.IsSolvingWeights();
    if ( !running && next < count )
    {
        UInt32 at = 0;
        for ( CORE::CDataNode::const_iterator w = weights->ConstBegin(); w != weights->ConstEnd(); ++w, ++at )
        {
            if ( at != next )
                continue;
            CORE::CString::StringVector targets;
            for ( CORE::CDataNode::const_iterator t = (*w)->ConstBegin(); t != (*w)->ConstEnd(); ++t )
                targets.push_back( (*t)->GetValue().AsString() );
            const TResult::EStatus status = automation.AutoWeights( targets, (*w)->GetAttributeValue( "attach" ).AsString(), message );
            if ( !TResult::IsSuccess( status ) )
                call.state.SetAttribute( "weightsProblem", message );
            break;
        }
        call.state.SetAttribute( "nextWeights", ++next );
        running = session.IsSolvingWeights();
    }
    SetProgress( call, running && next > 0 ? next - 1 : next, count, running ? CORE::CString( "automatic weights" ) : CORE::CString::Empty );
    if ( ( running || next < count ) && !lastTurn )
        return STEP_WAIT;
    // the automatic weights are steps of their own while they are computed: with them the call is one step
    if ( count > 0 && !running && next >= count && GUCEF_NULL != session.GetHistory() )
    {
        UInt64 serial = call.state.GetAttributeValue( "stepSerial" ).AsUInt64( 0 );
        if ( 0 == serial )
            serial = session.GetHistory()->GetSerial( call.state.GetAttributeValue( "stepCursor" ).AsUInt32( 0 ) );
        if ( 0 != serial )
            session.JoinSteps( serial );
    }

    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "dryRun", false );
    const CORE::CDataNode* outcomes = call.state.FindChild( "operations" );
    if ( GUCEF_NULL != outcomes )
        document.AddChild( *outcomes );
    CORE::CDataNode* weightState = document.AddChild( "weights", GUCEF_DATATYPE_OBJECT );
    weightState->SetAttribute( "requested", count );
    weightState->SetAttribute( "state", running || next < count ? "running" : ( count > 0 ? "done" : "none" ) );
    if ( count > 0 && !running && next >= count )
        SetTextOrNull( *weightState, "summary", session.GetWeightSummary() );
    SetTextOrNull( *weightState, "problem", call.state.GetAttributeValue( "weightsProblem" ).AsString() );
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::RunPoseTest( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                                ASSETSTORE::CAssetToolContext::TContentTagVector& tags )
{GUCEF_TRACE;

    CWorkbenchShell& shell = automation.GetShell();
    CRigEditSession& session = shell.GetRigEditSession();
    const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
    const CORE::CString joint = GetStringArgument( arguments, "joint" );
    if ( scene.FindNode( joint ) < 0 )
    {
        SetToolError( result, "not-found", "There is no joint " + joint, false );
        return STEP_DONE;
    }
    const bool wholeChain = GetBoolArgument( arguments, "wholeChain", false );
    const Float64 bend = GetFloat64Argument( arguments, "bendDegrees", 0.0 );
    const Float64 twist = GetFloat64Argument( arguments, "twistDegrees", 0.0 );
    const UInt32 steps = GetUInt32Argument( arguments, "steps", 2 );
    if ( 0.0 == bend && 0.0 == twist )
    {
        SetToolError( result, "invalid-arguments", "Give bendDegrees or twistDegrees", false );
        return STEP_DONE;
    }
    CORE::CString::StringVector chain;
    GetPoseChain( scene, joint, wholeChain, chain );

    // the axes of the joints as the pose tester turns them: the bone, and the level axis across it
    GUCEF::vector< Float64 > along( chain.size() * 3 ), side( chain.size() * 3 );
    for ( size_t c=0; c<chain.size(); ++c )
    {
        Float64 head[ 3 ], next[ 3 ];
        JointPosition( scene, chain[ c ], head );
        CORE::CString::StringVector children;
        CRigEditOperations::GetChildJoints( scene, chain[ c ], children );
        TVector axis( 0.0, 1.0, 0.0 );
        if ( c + 1 < chain.size() || !children.empty() )
        {
            JointPosition( scene, c + 1 < chain.size() ? chain[ c + 1 ] : children[ 0 ], next );
            axis = TVector( next[ 0 ] - head[ 0 ], next[ 1 ] - head[ 1 ], next[ 2 ] - head[ 2 ] );
        }
        else
        {
            const CORE::CString parent = session.GetParentName( chain[ c ] );
            if ( !parent.IsNULLOrEmpty() && JointPosition( scene, parent, next ) )
                axis = TVector( head[ 0 ] - next[ 0 ], head[ 1 ] - next[ 1 ], head[ 2 ] - next[ 2 ] );
        }
        TVector unit;
        if ( !axis.TryNormalize( unit, 1e-9 ) )
            unit = TVector( 0.0, 1.0, 0.0 );
        TVector across = unit.Cross( TVector( 0.0, 1.0, 0.0 ) );
        if ( across.Dot( across ) < 0.01 )
            across = unit.Cross( TVector( 1.0, 0.0, 0.0 ) );
        TVector acrossUnit;
        if ( !across.TryNormalize( acrossUnit, 1e-9 ) )
            acrossUnit = TVector( 1.0, 0.0, 0.0 );
        along[ c * 3 ] = unit.x; along[ c * 3 + 1 ] = unit.y; along[ c * 3 + 2 ] = unit.z;
        side[ c * 3 ] = acrossUnit.x; side[ c * 3 + 1 ] = acrossUnit.y; side[ c * 3 + 2 ] = acrossUnit.z;
    }

    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "joint", joint );
    AddStrings( document, "chain", chain, 32 );
    CORE::CDataNode* stepList = document.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    TAnalyzer analyzer;
    TAnalyzer::SResult analysis;
    for ( UInt32 s=1; s<=steps; ++s )
    {
        const Float64 fraction = (Float64) s / (Float64) steps;
        TAnalyzer::TJointTurnVector turns;
        for ( size_t c=0; c<chain.size(); ++c )
        {
            TAnalyzer::SJointTurn turn;
            turn.joint = chain[ c ];
            if ( 0.0 != bend )
            {
                for ( UInt32 i=0; i<3; ++i )
                    turn.axis[ i ] = side[ c * 3 + i ];
                turn.degrees = bend * fraction / (Float64) chain.size();
                turns.push_back( turn );
            }
            if ( 0.0 != twist )
            {
                for ( UInt32 i=0; i<3; ++i )
                    turn.axis[ i ] = along[ c * 3 + i ];
                turn.degrees = twist * fraction / (Float64) chain.size();
                turns.push_back( turn );
            }
        }
        Float64 maxMovement = 0.0;
        if ( !analyzer.AnalyzeDeformation( scene, turns, TAnalyzer::SDeformationSettings(), analysis, maxMovement ) )
        {
            SetToolError( result, "not-possible", "The pose cannot be analysed: " + analysis.problem, false );
            return STEP_DONE;
        }
        CORE::CDataNode* step = stepList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        step->SetAttribute( "step", s );
        step->SetAttribute( "bendDegrees", CORE::CVariant( Round( bend * fraction ) ) );
        step->SetAttribute( "twistDegrees", CORE::CVariant( Round( twist * fraction ) ) );
        step->SetAttribute( "maxMovement", CORE::CVariant( Round( maxMovement ) ) );
    }
    CORE::CDataNode* findings = document.AddChild( "findings", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<analysis.findings.size(); ++f )
        WriteFinding( analysis.findings[ f ], "brief", session.GetRevision(), GUCEF_NULL, *findings );

    // pictures of the steps, with the pose of the tester on the model that is shown; the pose is put back after
    if ( !call.gateAllowed )
    {
        document.SetAttribute( "picturesWithheld", true );
        document.SetAttribute( "reason", call.gateReason );
    }
    else
    {
        CORE::CString problem;
        shell.GetJointEditTool().SyncDisplay( problem );
        // the pictures show the model itself, not a heat map a rig edit left on the view
        CModelView& view = shell.GetModelView();
        const CModelView::EDisplayMode displayMode = view.GetDisplayMode();
        if ( CModelView::IsWeightDisplayMode( displayMode ) )
            view.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
        const bool hasSkeleton = view.IsLoaded() && !view.GetStageModel().GetSkeletonDefinition().IsNULL();
        CORE::CString::StringVector names;
        GetStringListArgument( arguments, "views", names );
        if ( names.empty() )
        {
            names.push_back( "front" );
            names.push_back( "side" );
        }
        GUCEF::vector< Float32 > angles;
        for ( size_t i=0; i<names.size(); ++i )
        {
            Float32 yaw = 0.0f, pitch = 0.0f;
            CWorkbenchSessionTool::GetViewAngles( names[ i ], yaw, pitch );
            angles.push_back( yaw );
            angles.push_back( pitch );
        }
        const UInt32 size = GetUInt32Argument( arguments, "size", 192 );
        CWorkbenchSessionTool* pictures = static_cast< CWorkbenchSessionTool* >( m_runtime->GetTool( "view_capture" ).GetPointerAlways() );
        CRigPoseTester tester;
        CORE::CString pictureProblem;
        for ( UInt32 s=1; s<=steps && hasSkeleton && GUCEF_NULL != pictures && pictureProblem.IsNULLOrEmpty(); ++s )
        {
            CRigPoseTester::SSettings settings;
            settings.wholeChain = wholeChain;
            settings.bendDegrees = (Float32) ( bend * s / steps );
            settings.twistDegrees = (Float32) ( twist * s / steps );
            if ( !tester.Apply( view.GetStageModel(), joint, settings, pictureProblem ) )
                break;
            if ( shell.GetModelView().GetSkeletonOverlay().IsAttached() )
                shell.GetModelView().GetSkeletonOverlay().Refresh();
            IMAGE::TPixelMapPtr sheet;
            CORE::CDataNode views( "views", GUCEF_DATATYPE_ARRAY );
            if ( CWorkbenchSessionTool::CaptureSheet( automation, names, angles, size, true, sheet, views, pictureProblem ) )
                pictures->AddPicture( sheet, call, result, tags, pictureProblem );
        }
        tester.Reset( hasSkeleton ? &view.GetStageModel() : GUCEF_NULL );
        view.SetDisplayMode( displayMode );
        if ( shell.GetModelView().GetSkeletonOverlay().IsAttached() )
            shell.GetModelView().GetSkeletonOverlay().Refresh();
        shell.GetStage().MarkDirty();
        document.SetAttribute( "picturesWithheld", false );
        document.SetAttribute( "pictures", (UInt32) tags.size() );
        SetTextOrNull( document, "pictureProblem", !hasSkeleton ? CORE::CString( "No model is shown" ) : pictureProblem );
    }
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchRigTool::RunHistory( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString message;
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( "rig_save" == m_name )
    {
        const TResult::EStatus status = automation.SaveRig( message );
        if ( TResult::STATUS_OK != status )
        {
            SetAutomationError( result, status, message );
            return STEP_DONE;
        }
        const CRigEditSession& session = automation.GetShell().GetRigEditSession();
        document.SetAttribute( "saved", true );
        document.SetAttribute( "document", session.GetPlace().documentVfsPath );
        document.SetAttribute( "operations", session.GetOperationCount() );
        document.SetAttribute( "published", false );
    }
    else
    {
        const UInt32 steps = GetUInt32Argument( arguments, "steps", 1 );
        UInt32 done = 0;
        const TResult::EStatus status = "rig_undo" == m_name ? automation.UndoRig( steps, done, message ) : automation.RedoRig( steps, done, message );
        if ( TResult::STATUS_OK != status )
        {
            SetAutomationError( result, status, message );
            return STEP_DONE;
        }
        document.SetAttribute( "done", done );
    }
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
