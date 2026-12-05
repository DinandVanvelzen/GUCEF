/*
 *  AssetWorkbenchLib: the MCP tools of the animation of the open model: rig mapping and clips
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

#ifndef GUCEF_ANIMATION_ENUMSTRINGS_H
#include "gucefANIMATION_EnumStrings.h"
#define GUCEF_ANIMATION_ENUMSTRINGS_H
#endif /* GUCEF_ANIMATION_ENUMSTRINGS_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H
#include "AssetWorkbenchLib_CWorkbenchSessionTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSESSIONTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#include "AssetWorkbenchLib_CWorkbenchAnimTool.h"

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
typedef CWorkbenchAutomation::SClipEdit TEdit;
typedef ANIMATION::CClipQualityAnalyzer TAnalyzer;

Float64
Round( Float64 value )
{
    return floor( value * 10000.0 + 0.5 ) / 10000.0;
}

CORE::CString
TrimPath( const CORE::CString& path )
{
    return ( !path.IsNULLOrEmpty() && '/' == path.C_String()[ 0 ] ) ? CORE::CString( path.C_String() + 1 ) : path;
}

void
AddStrings( CORE::CDataNode& object, const char* name, const CORE::CString::StringVector& values, UInt32 maxItems )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size() && i<maxItems; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values[ i ] ) );
}

void
AddNumbers( CORE::CDataNode& object, const char* name, const Float64* values, UInt32 count )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( UInt32 i=0; i<count; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT64 )->SetValue( CORE::CVariant( Round( values[ i ] ) ) );
}

/** The numbers of an array member; false when it has another count */
bool
GetNumbers( const CORE::CDataNode& arguments, const char* name, Float32* values, UInt32 count )
{
    const CORE::CDataNode* list = arguments.FindChild( name );
    if ( GUCEF_NULL == list )
        return false;
    UInt32 found = 0;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i, ++found )
        if ( found < count )
            values[ found ] = (Float32) (*i)->GetValue().AsFloat64( 0.0, true );
    return count == found;
}

void
WriteClip( const CWorkbenchAutomation::SClipInfo& info, bool brief, CORE::CDataNode& clip )
{
    clip.SetAttribute( "id", info.id );
    clip.SetAttribute( "name", info.name );
    clip.SetAttribute( "source", info.source );
    clip.SetAttribute( "seconds", CORE::CVariant( Round( info.seconds ) ) );
    clip.SetAttribute( "loop", info.loop );
    clip.SetAttribute( "rootMotion", info.rootMotion );
    AddStrings( clip, "tags", info.tags, brief ? 5 : 32 );
    CWorkbenchTool::SetTextOrNull( clip, "profile", info.profile );
    CWorkbenchTool::SetTextOrNull( clip, "licence", info.licence );
    if ( !brief )
        CWorkbenchTool::SetTextOrNull( clip, "origin", info.origin );
}

/** The display of the model view that a preview changes, put back when the scope ends */
class CPreviewDisplayScope
{
    public:

    explicit CPreviewDisplayScope( CModelView& view )
        : m_view( view )
        , m_mode( view.GetDisplayMode() )
        , m_skeleton( view.IsSkeletonVisible() )
        , m_names( view.GetSkeletonOverlay().GetNamesMode() )
    {
    }

    ~CPreviewDisplayScope()
    {
        m_view.SetDisplayMode( m_mode );
        m_view.GetSkeletonOverlay().SetNamesMode( m_names );
        m_view.SetSkeletonVisible( m_skeleton );
    }

    private:

    CPreviewDisplayScope( const CPreviewDisplayScope& src );
    CPreviewDisplayScope& operator=( const CPreviewDisplayScope& src );

    CModelView& m_view;
    CModelView::EDisplayMode m_mode;
    bool m_skeleton;
    CSkeletonOverlay::ENamesMode m_names;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAnimTool::CWorkbenchAnimTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name )
    : CWorkbenchTool( runtime, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAnimTool::~CWorkbenchAnimTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimTool::MakesPictures( void ) const
{GUCEF_TRACE;

    return "clip_preview" == m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimTool::RunsAsJob( const CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    return "clip_retarget" == m_name || "clip_generate" == m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimTool::Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( "clip_preview" == m_name && HasArgument( arguments, "frames" ) && HasArgument( arguments, "times" ) )
    {
        problem = "Give frames or times, not both";
        return false;
    }
    if ( "clip_edit" == m_name )
    {
        const CORE::CDataNode* commands = arguments.FindChild( "commands" );
        if ( GUCEF_NULL == commands )
        {
            problem = "No commands are given";
            return false;
        }
        const UInt32 count = (UInt32) commands->GetNrOfDirectChildNodes();
        for ( CORE::CDataNode::const_iterator i = commands->ConstBegin(); i != commands->ConstEnd(); ++i )
        {
            const CORE::CString op = GetStringArgument( *(*i), "op" );
            if ( ( "undo" == op || "redo" == op ) && count > 1 )
            {
                problem = op + " stands alone: give it as the only command";
                return false;
            }
        }
        CWorkbenchAutomation::TClipEditVector edits;
        if ( 1 != count || ( "undo" != GetStringArgument( *(*commands->ConstBegin()), "op" ) && "redo" != GetStringArgument( *(*commands->ConstBegin()), "op" ) ) )
            return ParseClipCommands( *commands, edits, problem );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimTool::ParseClipCommands( const CORE::CDataNode& commands, CWorkbenchAutomation::TClipEditVector& edits, CORE::CString& problem )
{GUCEF_TRACE;

    edits.clear();
    UInt32 index = 0;
    for ( CORE::CDataNode::const_iterator i = commands.ConstBegin(); i != commands.ConstEnd(); ++i, ++index )
    {
        const CORE::CDataNode& command = *(*i);
        const CORE::CString op = GetStringArgument( command, "op" );
        const CORE::CString at = "Command " + CORE::UInt32ToString( index ) + " (" + op + "): ";
        TEdit edit;
        edit.bone = GetStringArgument( command, "bone" );
        edit.channel = GetStringArgument( command, "channel" );
        edit.time = (Float32) GetFloat64Argument( command, "time", 0.0 );
        edit.from = (Float32) GetFloat64Argument( command, "from", -1.0 );
        edit.to = (Float32) GetFloat64Argument( command, "to", -1.0 );
        if ( "set_key" == op )
        {
            edit.kind = TEdit::KIND_SET_KEY;
            const bool rotation = edit.channel.IsNULLOrEmpty() || "rotation" == edit.channel;
            if ( rotation && GetNumbers( command, "rotationDegrees", edit.values, 3 ) )
                edit.valueCount = 3;
            else
            if ( rotation && GetNumbers( command, "rotation", edit.values, 4 ) )
                edit.valueCount = 4;
            else
            if ( !rotation && GetNumbers( command, "value", edit.values, 3 ) )
                edit.valueCount = 3;
            else
            {
                problem = at + ( rotation ? "a rotation key takes rotationDegrees or rotation" : "a position or scale key takes value" );
                return false;
            }
        }
        else
        if ( "move_keys" == op )
        {
            edit.kind = TEdit::KIND_MOVE_KEYS;
            edit.offset = (Float32) GetFloat64Argument( command, "offset", 0.0 );
        }
        else
        if ( "remove_key" == op )
            edit.kind = TEdit::KIND_REMOVE_KEYS;
        else
        if ( "set_tangent" == op )
        {
            edit.kind = TEdit::KIND_SET_TANGENT;
            edit.text = GetStringArgument( command, "ease" );
            if ( !HasArgument( command, "time" ) )
                edit.time = -1.0f;
        }
        else
        if ( "mirror_pose" == op )
            edit.kind = TEdit::KIND_MIRROR_POSE;
        else
        if ( "paste_pose" == op )
        {
            edit.kind = TEdit::KIND_PASTE_POSE;
            edit.sourceTime = (Float32) GetFloat64Argument( command, "sourceTime", 0.0 );
            GetStringListArgument( command, "bones", edit.bones );
        }
        else
        if ( "set_info" == op )
        {
            edit.kind = TEdit::KIND_SET_INFO;
            edit.text = GetStringArgument( command, "name" );
            edit.seconds = (Float32) GetFloat64Argument( command, "seconds", 0.0 );
            edit.loop = HasArgument( command, "loop" ) ? ( GetBoolArgument( command, "loop", false ) ? 1 : 0 ) : -1;
            edit.hasTags = HasArgument( command, "tags" );
            GetStringListArgument( command, "tags", edit.tags );
        }
        else
        if ( "set_event" == op || "set_sync_marker" == op )
        {
            const bool event = "set_event" == op;
            if ( HasArgument( command, "remove" ) )
            {
                edit.kind = event ? TEdit::KIND_REMOVE_EVENT : TEdit::KIND_REMOVE_SYNC_MARKER;
                edit.index = GetUInt32Argument( command, "remove", 0 );
            }
            else
            {
                edit.kind = event ? TEdit::KIND_SET_EVENT : TEdit::KIND_SET_SYNC_MARKER;
                edit.text = GetStringArgument( command, "name" );
                if ( edit.text.IsNULLOrEmpty() || !HasArgument( command, "time" ) )
                {
                    problem = at + "give name and time, or remove";
                    return false;
                }
            }
        }
        else
        {
            problem = at + "unknown command";
            return false;
        }
        edits.push_back( edit );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::Run( CWorkbenchAutomation& automation                          ,
                         const CORE::CDataNode& arguments                          ,
                         SCall& call                                               ,
                         bool lastTurn                                             ,
                         COM::CMcpToolResult& result                               ,
                         ASSETSTORE::CAssetToolContext::TContentTagVector& tags    )
{GUCEF_TRACE;

    if ( automation.GetShell().IsBusy() && !call.state.GetAttributeValue( "applied" ).AsBool( false ) )
    {
        if ( !lastTurn )
            return STEP_WAIT;
        SetToolError( result, "busy", "The workbench is still opening the asset; call again", true );
        return STEP_DONE;
    }
    if ( "rig_mapping_get" == m_name )
        return RunMappingGet( automation, arguments, result );
    if ( "rig_mapping_propose" == m_name )
        return RunMappingPropose( automation, arguments, result );
    if ( "rig_mapping_set" == m_name )
        return RunMappingSet( automation, arguments, call, lastTurn, result );
    if ( "clip_search" == m_name )
        return RunSearch( automation, arguments, result );
    if ( "clip_preview" == m_name )
        return RunPreview( automation, arguments, call, result, tags );
    if ( "clip_retarget" == m_name )
        return RunRetarget( automation, arguments, result );
    if ( "clip_generate" == m_name )
        return RunGenerate( automation, arguments, result );
    if ( "clip_edit" == m_name )
        return RunEdit( automation, arguments, result );
    if ( "clip_check" == m_name )
        return RunCheck( automation, arguments, result );
    if ( "clip_save" == m_name )
        return RunSave( automation, arguments, result );
    SetToolError( result, "failed", "The tool " + m_name + " is not an animation tool", false );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunMappingGet( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchAutomation::SMappingInfo info;
    CORE::CString message;
    const TResult::EStatus status = automation.GetRigMapping( info, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    const CORE::CString detail = GetDetail( arguments );
    const UInt32 limit = "full" == detail ? 1000 : ( "normal" == detail ? 50 : m_runtime->GetSettings().maxBriefItems );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "mapped", info.mapped );
    document.SetAttribute( "description", info.description );
    document.SetAttribute( "entryCount", (UInt32) info.entries.size() );
    CORE::CDataNode* entries = document.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    // the roles with the least confidence first: those are what to check
    GUCEF::vector< UInt32 > order;
    for ( UInt32 i=0; i<(UInt32) info.entries.size(); ++i )
        order.push_back( i );
    for ( size_t a=1; a<order.size(); ++a )
        for ( size_t b=a; b>0 && info.entries[ order[ b ] ].confidence < info.entries[ order[ b-1 ] ].confidence; --b )
        {
            const UInt32 kept = order[ b ];
            order[ b ] = order[ b-1 ];
            order[ b-1 ] = kept;
        }
    for ( size_t i=0; i<order.size() && i<limit; ++i )
    {
        const CWorkbenchAutomation::SMappingEntry& entry = info.entries[ order[ i ] ];
        CORE::CDataNode* item = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "role", entry.profile + "." + entry.role );
        AddStrings( *item, "bones", entry.bones, "brief" == detail ? 8 : 128 );
        item->SetAttribute( "confidence", CORE::CVariant( Round( entry.confidence ) ) );
        item->SetAttribute( "source", entry.source );
    }
    AddStrings( document, "unmappedRequired", info.unmappedRequired, "brief" == detail ? 20 : 200 );
    AddStrings( document, "warnings", info.warnings, 10 );
    document.SetAttribute( "fit", CORE::CVariant( Round( info.fit ) ) );
    SetTextOrNull( document, "document", info.document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunMappingPropose( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    ANIMATION::CRigMappingProposal proposal;
    CORE::CString message;
    const TResult::EStatus status = automation.ProposeRigMapping( GetStringArgument( arguments, "profile" ), proposal, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    const CORE::CString detail = GetDetail( arguments );
    const bool brief = "brief" == detail;
    const UInt32 limit = "full" == detail ? 1000 : ( "normal" == detail ? 50 : m_runtime->GetSettings().maxBriefItems );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "fit", CORE::CVariant( Round( proposal.fit ) ) );
    CORE::CString::StringVector profiles;
    for ( size_t b=0; b<proposal.mapping.bindings.size(); ++b )
        profiles.push_back( proposal.mapping.bindings[ b ].profileId );
    AddStrings( document, "profiles", profiles, 8 );
    document.SetAttribute( "roleCount", (UInt32) proposal.roles.size() );
    CORE::CDataNode* roles = document.AddChild( "roles", GUCEF_DATATYPE_ARRAY );
    // the least sure first
    GUCEF::vector< UInt32 > order;
    for ( UInt32 i=0; i<(UInt32) proposal.roles.size(); ++i )
        order.push_back( i );
    for ( size_t a=1; a<order.size(); ++a )
        for ( size_t b=a; b>0 && proposal.roles[ order[ b ] ].confidence < proposal.roles[ order[ b-1 ] ].confidence; --b )
        {
            const UInt32 kept = order[ b ];
            order[ b ] = order[ b-1 ];
            order[ b-1 ] = kept;
        }
    for ( size_t i=0; i<order.size() && i<limit; ++i )
    {
        const ANIMATION::CRigMappingProposal::SRole& role = proposal.roles[ order[ i ] ];
        CORE::CDataNode* item = roles->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "role", role.profileId + "." + role.role );
        AddStrings( *item, "bones", role.bones, brief ? 8 : 128 );
        item->SetAttribute( "confidence", CORE::CVariant( Round( role.confidence ) ) );
        CORE::CString::StringVector reasons;
        for ( Int32 r=0; r<(Int32) ANIMATION::MAPPINGREASON_COUNT; ++r )
            if ( role.HasReason( (ANIMATION::TMappingConfidenceReason) r ) )
                reasons.push_back( ANIMATION::ToString( (ANIMATION::TMappingConfidenceReason) r ) );
        AddStrings( *item, "reasons", reasons, 8 );
    }
    document.SetAttribute( "unassignedBoneCount", (UInt32) proposal.unassignedBones.size() );
    AddStrings( document, "unassignedBones", proposal.unassignedBones, brief ? 10 : 200 );
    document.SetAttribute( "ignoredBoneCount", (UInt32) proposal.ignoredBones.size() );
    AddStrings( document, "warnings", proposal.warnings, 10 );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunMappingSet( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString message;
    if ( !call.state.GetAttributeValue( "applied" ).AsBool( false ) )
    {
        CWorkbenchAutomation::TMappingChangeVector changes;
        const CORE::CDataNode* entries = arguments.FindChild( "entries" );
        if ( GUCEF_NULL != entries )
            for ( CORE::CDataNode::const_iterator i = entries->ConstBegin(); i != entries->ConstEnd(); ++i )
                changes.push_back( CWorkbenchAutomation::SMappingChange( GetStringArgument( *(*i), "role" ), GetStringArgument( *(*i), "bone" ) ) );
        const bool accept = GetBoolArgument( arguments, "acceptProposal", false );
        if ( accept || !changes.empty() )
        {
            const TResult::EStatus status = automation.SetRigMapping( GetStringArgument( arguments, "profile" ), accept, changes, message );
            if ( TResult::STATUS_OK != status )
            {
                SetAutomationError( result, status, message );
                return STEP_DONE;
            }
        }
        else
        if ( !GetBoolArgument( arguments, "save", false ) )
        {
            SetToolError( result, "invalid-arguments", "Give acceptProposal, entries or save", false );
            return STEP_DONE;
        }
        call.state.SetAttribute( "applied", true );
        if ( GetBoolArgument( arguments, "save", false ) )
        {
            const TResult::EStatus status = automation.SaveRigMapping( message );
            if ( !TResult::IsSuccess( status ) )
                call.state.SetAttribute( "saveProblem", message );
            else
                call.state.SetAttribute( "document", message );
        }
    }
    CWorkbenchAnimation* animation = automation.GetShell().GetAnimation();
    const bool saving = GUCEF_NULL != animation && animation->IsBusy();
    if ( saving && !lastTurn )
        return STEP_WAIT;

    CWorkbenchAutomation::SMappingInfo info;
    automation.GetRigMapping( info, message );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "mapped", info.mapped );
    document.SetAttribute( "description", info.description );
    document.SetAttribute( "entryCount", (UInt32) info.entries.size() );
    AddStrings( document, "unmappedRequired", info.unmappedRequired, 20 );
    if ( GetBoolArgument( arguments, "save", false ) )
    {
        CORE::CDataNode* saved = document.AddChild( "saved", GUCEF_DATATYPE_OBJECT );
        const CORE::CString problem = call.state.GetAttributeValue( "saveProblem" ).AsString();
        saved->SetAttribute( "state", !problem.IsNULLOrEmpty() ? "failed" : ( saving ? "pending" : "done" ) );
        SetTextOrNull( *saved, "document", call.state.GetAttributeValue( "document" ).AsString() );
        SetTextOrNull( *saved, "problem", problem );
        saved->SetAttribute( "published", false );
    }
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunSearch( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchAutomation::SClipQuery query;
    query.text = GetStringArgument( arguments, "text" );
    GetStringListArgument( arguments, "tags", query.tags );
    query.profile = GetStringArgument( arguments, "profile" );
    if ( HasArgument( arguments, "loop" ) )
        query.loop = GetBoolArgument( arguments, "loop", false ) ? 1 : 0;
    const CORE::CDataNode* seconds = arguments.FindChild( "seconds" );
    if ( GUCEF_NULL != seconds )
    {
        query.minSeconds = (Float32) GetFloat64Argument( *seconds, "min", -1.0 );
        query.maxSeconds = (Float32) GetFloat64Argument( *seconds, "max", -1.0 );
    }
    query.source = GetStringArgument( arguments, "source" );
    CWorkbenchAutomation::TClipInfoVector clips;
    CORE::CString message;
    const TResult::EStatus status = automation.SearchClips( query, clips, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    const UInt32 limit = GetUInt32Argument( arguments, "limit", m_runtime->GetSettings().maxBriefItems );
    const UInt32 first = GetStringArgument( arguments, "cursor" ).IsNULLOrEmpty() ? 0 : CORE::StringToUInt32( GetStringArgument( arguments, "cursor" ), 0 );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "total", (UInt32) clips.size() );
    CORE::CDataNode* list = document.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
    UInt32 listed = 0;
    for ( size_t i=first; i<clips.size() && listed<limit; ++i, ++listed )
        WriteClip( clips[ i ], true, *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    if ( first + listed < (UInt32) clips.size() )
        document.SetAttribute( "nextCursor", CORE::UInt32ToString( first + listed ) );
    else
        SetNull( document, "nextCursor" );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunPreview( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                                ASSETSTORE::CAssetToolContext::TContentTagVector& tags )
{GUCEF_TRACE;

    CWorkbenchShell& shell = automation.GetShell();
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( shell.GetShownPath().IsNULLOrEmpty() )
    {
        SetToolError( result, "not-possible", "Nothing is open: asset_open first", false );
        return STEP_DONE;
    }
    if ( !call.gateAllowed )
    {
        document.SetAttribute( "withheld", true );
        document.SetAttribute( "reason", call.gateReason );
        SetStructured( result, document );
        return STEP_DONE;
    }
    if ( TrimPath( shell.GetShownPath() ) != TrimPath( call.gatePath ) )
    {
        SetToolError( result, "change-conflict", "The open asset changed while the call waited; call again", true );
        return STEP_DONE;
    }
    const CORE::CString clipId = GetStringArgument( arguments, "clip" );
    ANIMATION::TAnimationClipPtr clip;
    CWorkbenchAutomation::SClipInfo info;
    CORE::CString message;
    TResult::EStatus status = automation.GetClip( clipId, clip, info, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    GUCEF::vector< Float32 > times;
    const CORE::CDataNode* timeList = arguments.FindChild( "times" );
    if ( GUCEF_NULL != timeList )
    {
        for ( CORE::CDataNode::const_iterator i = timeList->ConstBegin(); i != timeList->ConstEnd(); ++i )
        {
            const Float32 t = (Float32) (*i)->GetValue().AsFloat64( 0.0, true );
            times.push_back( t > info.seconds ? info.seconds : t );
        }
    }
    else
    {
        const UInt32 frames = GetUInt32Argument( arguments, "frames", 4 );
        // a looping clip ends where it starts: its frames stop one step before the end
        const Float32 span = info.loop ? info.seconds * (Float32) ( frames - 1 ) / (Float32) frames : info.seconds;
        for ( UInt32 f=0; f<frames; ++f )
            times.push_back( span * (Float32) f / (Float32) ( frames - 1 ) );
    }
    Float32 yaw = 90.0f, pitch = -10.0f;
    const CORE::CString view = GetStringArgument( arguments, "view" );
    CWorkbenchSessionTool::GetViewAngles( view.IsNULLOrEmpty() ? CORE::CString( "side" ) : view, yaw, pitch );
    const UInt32 size = GetUInt32Argument( arguments, "size", 192 );
    CORE::CString::StringSet overlays;
    GetStringSetArgument( arguments, "overlays", overlays );

    CORE::CString shownId;
    Float32 shownSeconds = 0.0f;
    const bool restore = TResult::STATUS_OK == automation.GetShownClip( shownId, shownSeconds, message );
    GUI::CTimelineForm* timeline = shell.GetTimeline();
    const bool playing = restore && GUCEF_NULL != timeline && timeline->IsPlaying();
    IMAGE::TPixelMapPtr sheet = CWorkbenchSessionTool::MakeSheet( (UInt32) times.size(), (UInt32) times.size(), size );
    CORE::CDataNode* frames = document.AddChild( "frames", GUCEF_DATATYPE_ARRAY );
    CORE::CString problem;
    {
        CModelView& model = shell.GetModelView();
        CPreviewDisplayScope display( model );
        const bool names = overlays.end() != overlays.find( "boneNames" );
        const bool skeleton = overlays.end() != overlays.find( "skeleton" ) || names;
        if ( skeleton )
            model.SetSkeletonVisible( true );
        if ( names )
            model.GetSkeletonOverlay().SetNamesMode( CSkeletonOverlay::NAMES_ALL );
        if ( overlays.end() != overlays.find( "wireframe" ) )
            model.SetDisplayMode( CModelView::DISPLAYMODE_WIREFRAME );
        else
        // a heat map a rig edit left on the view would stand in for the model the clip moves
        if ( CModelView::IsWeightDisplayMode( model.GetDisplayMode() ) )
            model.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
        if ( overlays.end() != overlays.find( "weights" ) || overlays.end() != overlays.find( "unweighted" ) || overlays.end() != overlays.find( "farFromBone" ) )
            problem = "clip_preview shows skeleton, boneNames and wireframe; weights, unweighted and farFromBone are view_capture overlays";
        for ( size_t f=0; f<times.size() && problem.IsNULLOrEmpty(); ++f )
        {
            status = automation.ShowClip( info.id, times[ f ], message );
            if ( TResult::STATUS_OK != status )
            {
                problem = message;
                break;
            }
            IMAGE::CPixelMap tile( GUCEF_NULL, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
            if ( !CWorkbenchSessionTool::CaptureTile( automation, yaw, pitch, size, skeleton, tile, problem ) )
                break;
            CWorkbenchSessionTool::PlaceTile( *sheet, (UInt32) f, (UInt32) times.size(), size, tile );
            CORE::CDataNode* frame = frames->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            frame->SetAttribute( "tile", (UInt32) f );
            frame->SetAttribute( "time", CORE::CVariant( Round( times[ f ] ) ) );
            // the root of the skeleton as posed, in the space of the model
            const CSkeletonOverlay& overlay = model.GetSkeletonOverlay();
            for ( UInt32 j=0; overlay.IsAttached() && j<overlay.GetJointCount(); ++j )
            {
                const CSkeletonOverlay::SJoint& joint = overlay.GetJoint( j );
                if ( joint.parent >= 0 )
                    continue;
                const Float64 root[ 3 ] = { joint.position.x, joint.position.y, joint.position.z };
                frame->SetAttribute( "rootJoint", joint.name );
                AddNumbers( *frame, "root", root, 3 );
                break;
            }
        }
    }
    if ( restore )
        automation.ShowClip( shownId, shownSeconds, message );
    if ( playing )
        timeline->Play();
    if ( !problem.IsNULLOrEmpty() )
    {
        SetToolError( result, "capture-failed", problem, true );
        return STEP_DONE;
    }
    CORE::CDynamicBuffer png;
    if ( !IMAGE::CPngImageCodec::EncodePixelMap( *sheet, png, problem ) )
    {
        SetToolError( result, "capture-failed", "The strip cannot be encoded as PNG: " + problem, false );
        return STEP_DONE;
    }
    if ( png.GetDataSize() > CWorkbenchSessionTool::MaxImageBytes )
    {
        SetToolError( result, "too-large", "The strip is larger than " + CORE::UInt32ToString( CWorkbenchSessionTool::MaxImageBytes ) + " bytes: ask for fewer frames or a smaller size", false );
        return STEP_DONE;
    }
    ASSETSTORE::CAssetToolContext::SContentTag tag = call.gateTag;
    tag.contentIndex = (UInt32) result.content.size();
    tags.push_back( tag );
    result.AddContent( COM::CMcpContent::Image( png, "image/png" ).SetAudience( true, true ) );
    document.SetAttribute( "withheld", false );
    WriteClip( info, true, *document.AddChild( "clip", GUCEF_DATATYPE_OBJECT ) );
    document.SetAttribute( "view", view.IsNULLOrEmpty() ? CORE::CString( "side" ) : view );
    document.SetAttribute( "size", size );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimTool::AddDraft( CWorkbenchAutomation& automation, CORE::CDataNode& document ) const
{GUCEF_TRACE;

    ANIMATION::TAnimationClipPtr clip;
    CWorkbenchAutomation::SClipInfo info;
    CORE::CString message;
    CWorkbenchAnimation* animation = automation.GetShell().GetAnimation();
    if ( GUCEF_NULL == animation || TResult::STATUS_OK != automation.GetClip( "authored", clip, info, message ) )
    {
        SetNull( document, "clip" );
        return;
    }
    const CClipAuthoring& authoring = animation->GetAuthoring();
    CORE::CDataNode* draft = document.AddChild( "clip", GUCEF_DATATYPE_OBJECT );
    WriteClip( info, true, *draft );
    UInt32 keys = 0, tracks = 0;
    const ANIMATION::CAnimationClipEditor& editor = authoring.GetEditor();
    for ( UInt32 t=0; t<editor.GetTrackCount(); ++t )
    {
        if ( editor.GetTrack( t ).keys.empty() )
            continue;
        ++tracks;
        keys += (UInt32) editor.GetTrack( t ).keys.size();
    }
    draft->SetAttribute( "tracks", tracks );
    draft->SetAttribute( "keys", keys );
    draft->SetAttribute( "events", (UInt32) editor.GetEvents().size() );
    draft->SetAttribute( "saved", !authoring.IsModified() );
    document.SetAttribute( "clipRevision", authoring.GetRevision() );
    CORE::CDataNode* history = document.AddChild( "clipHistory", GUCEF_DATATYPE_OBJECT );
    history->SetAttribute( "canUndo", authoring.CanUndo() );
    history->SetAttribute( "canRedo", authoring.CanRedo() );
    SetTextOrNull( *history, "undoAuthor", authoring.GetUndoAuthor() );
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunRetarget( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString::StringVector unmapped;
    CORE::CString message;
    const CORE::CString rootMotion = GetStringArgument( arguments, "rootMotion" );
    const TResult::EStatus status = automation.RetargetClip( GetStringArgument( arguments, "sourceClip" ), GetStringArgument( arguments, "name" ), rootMotion, unmapped, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    AddDraft( automation, document );
    document.SetAttribute( "unmappedCount", (UInt32) unmapped.size() );
    AddStrings( document, "unmapped", unmapped, 32 );
    document.SetAttribute( "rootMotion", rootMotion.IsNULLOrEmpty() ? CORE::CString( "keep" ) : rootMotion );
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunGenerate( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CDataNode* given = arguments.FindChild( "parameters" );
    const CORE::CDataNode parameters = GUCEF_NULL == given ? CORE::CDataNode( "parameters", GUCEF_DATATYPE_OBJECT ) : *given;
    const Int32 loop = HasArgument( arguments, "loop" ) ? ( GetBoolArgument( arguments, "loop", true ) ? 1 : 0 ) : -1;
    CORE::CDataNode used;
    CORE::CString message;
    const TResult::EStatus status = automation.GenerateClip( GetStringArgument( arguments, "generator" ), parameters, GetStringArgument( arguments, "name" ),
                                                              (Float32) GetFloat64Argument( arguments, "seconds", 0.0 ), loop, used, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "generator", GetStringArgument( arguments, "generator" ) );
    AddDraft( automation, document );
    document.SetAttribute( "cycles", used.GetAttributeValue( "cycles" ).AsUInt32( 1 ) );
    used.DelAttribute( "cycles" );
    used.DelAttribute( "seconds" );
    used.SetName( "parameters" );
    document.AddChild( used );
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunEdit( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = automation.GetShell().GetAnimation();
    if ( GUCEF_NULL == animation || !animation->GetAuthoring().IsOpen() )
    {
        SetToolError( result, "not-possible", "No clip is being authored: clip_generate or clip_retarget makes one", false );
        return STEP_DONE;
    }
    CClipAuthoring& authoring = animation->GetAuthoring();
    const CORE::CString clip = GetStringArgument( arguments, "clip" );
    if ( "authored" != clip && clip != authoring.GetEditor().GetInfo().name )
    {
        SetToolError( result, "not-possible", "Only the draft clip (authored) is edited; " + clip + " is not it: clip_retarget makes a draft of another clip", false );
        return STEP_DONE;
    }
    if ( HasArgument( arguments, "expectedRevision" ) && GetUInt32Argument( arguments, "expectedRevision", 0 ) != authoring.GetRevision() )
    {
        SetToolError( result, "change-conflict", "The draft clip is at revision " + CORE::UInt32ToString( authoring.GetRevision() ) + ": read it again", true );
        return STEP_DONE;
    }
    const CORE::CDataNode* commands = arguments.FindChild( "commands" );
    const CORE::CString first = GUCEF_NULL == commands || commands->ConstBegin() == commands->ConstEnd() ? CORE::CString::Empty : GetStringArgument( *(*commands->ConstBegin()), "op" );
    CORE::CString message;
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( "undo" == first || "redo" == first )
    {
        UInt32 done = 0;
        const UInt32 steps = GetUInt32Argument( *(*commands->ConstBegin()), "steps", 1 );
        const TResult::EStatus status = "undo" == first ? automation.UndoClip( steps, done, message ) : automation.RedoClip( steps, done, message );
        if ( TResult::STATUS_OK != status )
        {
            SetAutomationError( result, status, message );
            return STEP_DONE;
        }
        document.SetAttribute( first == "undo" ? "undone" : "redone", done );
    }
    else
    {
        CWorkbenchAutomation::TClipEditVector edits;
        if ( GUCEF_NULL == commands || !ParseClipCommands( *commands, edits, message ) )
        {
            SetToolError( result, "invalid-arguments", message, false );
            return STEP_DONE;
        }
        const TResult::EStatus status = automation.EditClip( edits, message );
        if ( TResult::STATUS_OK != status )
        {
            SetToolError( result, TResult::STATUS_FAILED == status ? CORE::CString( "refused" ) : CORE::CString( "not-possible" ), message, false );
            return STEP_DONE;
        }
        document.SetAttribute( "applied", (UInt32) edits.size() );
    }
    AddDraft( automation, document );
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunCheck( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    TAnalyzer::SSettings settings;
    CORE::CString::StringVector checks;
    GetStringListArgument( arguments, "checks", checks );
    if ( !checks.empty() )
    {
        settings.checks = 0;
        for ( size_t i=0; i<checks.size(); ++i )
        {
            TAnalyzer::ECheck check;
            if ( TAnalyzer::ParseCheckCode( checks[ i ], check ) )
                settings.checks |= check;
        }
    }
    const CORE::CDataNode* thresholds = arguments.FindChild( "thresholds" );
    if ( GUCEF_NULL != thresholds )
    {
        settings.loopPopDegrees = (Float32) GetFloat64Argument( *thresholds, "loopPopDegrees", settings.loopPopDegrees );
        settings.loopPopRelative = (Float32) GetFloat64Argument( *thresholds, "loopPopRelative", settings.loopPopRelative );
        settings.jointLimitToleranceDegrees = (Float32) GetFloat64Argument( *thresholds, "jointLimitToleranceDegrees", settings.jointLimitToleranceDegrees );
        settings.footContactRelative = (Float32) GetFloat64Argument( *thresholds, "footContactRelative", settings.footContactRelative );
        settings.footSlideRelative = (Float32) GetFloat64Argument( *thresholds, "footSlideRelative", settings.footSlideRelative );
        settings.rootDriftRelative = (Float32) GetFloat64Argument( *thresholds, "rootDriftRelative", settings.rootDriftRelative );
        settings.rootHeadingDegrees = (Float32) GetFloat64Argument( *thresholds, "rootHeadingDegrees", settings.rootHeadingDegrees );
    }
    TAnalyzer::SResult analysis;
    CORE::CString message;
    const CORE::CString clipId = GetStringArgument( arguments, "clip" );
    const TResult::EStatus status = automation.CheckClip( clipId, settings, analysis, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "clip", clipId );
    document.SetAttribute( "samples", analysis.samples );
    document.SetAttribute( "height", CORE::CVariant( Round( analysis.height ) ) );
    UInt32 errors = 0, warnings = 0;
    CORE::CDataNode* findings = document.AddChild( "findings", GUCEF_DATATYPE_ARRAY );
    for ( size_t f=0; f<analysis.findings.size(); ++f )
    {
        const TAnalyzer::SFinding& finding = analysis.findings[ f ];
        if ( "error" == finding.severity )
            ++errors;
        else
            ++warnings;
        CORE::CDataNode* entry = findings->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "code", finding.code );
        entry->SetAttribute( "severity", finding.severity );
        entry->SetAttribute( "jointCount", (UInt32) finding.joints.size() );
        AddStrings( *entry, "joints", finding.joints, 5 );
        GUCEF::vector< Float64 > times( finding.times.begin(), finding.times.end() );
        AddNumbers( *entry, "times", times.empty() ? GUCEF_NULL : &times[ 0 ], (UInt32) times.size() );
        entry->SetAttribute( "value", CORE::CVariant( Round( finding.value ) ) );
        entry->SetAttribute( "limit", CORE::CVariant( Round( finding.limit ) ) );
        entry->SetAttribute( "unit", finding.unit );
    }
    document.SetAttribute( "errors", errors );
    document.SetAttribute( "warnings", warnings );
    AddStrings( document, "skipped", analysis.skipped, 8 );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchAnimTool::RunSave( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = automation.GetShell().GetAnimation();
    const CORE::CString clip = GetStringArgument( arguments, "clip" );
    if ( GUCEF_NULL == animation || !animation->GetAuthoring().IsOpen() ||
         ( "authored" != clip && clip != animation->GetAuthoring().GetEditor().GetInfo().name ) )
    {
        SetToolError( result, "not-possible", "Only the draft clip (authored) is saved; there is none, or " + clip + " is not it", false );
        return STEP_DONE;
    }
    CORE::CString::StringVector tags;
    const bool hasTags = HasArgument( arguments, "tags" );
    GetStringListArgument( arguments, "tags", tags );
    CORE::CString::StringVector written;
    CORE::CString message;
    const TResult::EStatus status = automation.SaveClip( GetStringArgument( arguments, "name" ), hasTags ? &tags : GUCEF_NULL, written, message );
    if ( TResult::STATUS_OK != status )
    {
        SetAutomationError( result, status, message );
        return STEP_DONE;
    }
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "saved", true );
    AddStrings( document, "written", written, 16 );
    document.SetAttribute( "published", false );
    AddDraft( automation, document );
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
