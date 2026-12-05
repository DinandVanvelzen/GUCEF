/*
 *  AssetWorkbenchLib: the MCP prompts of the workbench: recipes that name the tools of the session in order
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#include "gucefANIMATION_CProceduralClipGeneratorRegistry.h"
#define GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#endif /* GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H ? */

#include "AssetWorkbenchLib_CWorkbenchPrompt.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchPrompt::PromptCheckAndFixRig = "check-and-fix-rig";
const CORE::CString CWorkbenchPrompt::PromptAnimateModel = "animate-model";
const CORE::CString CWorkbenchPrompt::PromptPublishRevision = "publish-revision";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The motions the generators make, for the words a person may use */
struct SGeneratorWords
{
    const char* generator;
    const char* words;
};

const SGeneratorWords g_generators[] =
{
    { "serpentSlither", "slither, snake, serpent, tail wave" },
    { "quadrupedGait", "walk, trot, run of a four legged body" },
    { "breathing", "breathe" },
    { "sway", "sway, idle" }
};

/** The wait for a job a call answered, when the job tool is offered */
void
FollowJob( const CORE::CString& tool, const ASSETSTORE::CAssetToolPrompt::COffer& offer, ASSETSTORE::CAssetToolPrompt::CRecipe& recipe )
{GUCEF_TRACE;

    if ( !offer.Has( "job_status" ) )
        return;
    recipe.Say( "If the answer holds a jobId whose state is not completed, repeat this until it is completed (failed or cancelled: report and stop):" );
    recipe.Call( "job_status", "{\"jobId\":\"<jobId of " + tool + ">\"}" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::GetPromptNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( PromptCheckAndFixRig );
    names.push_back( PromptAnimateModel );
    names.push_back( PromptPublishRevision );
}

/*-------------------------------------------------------------------------*/

CWorkbenchPrompt::CWorkbenchPrompt( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name )
    : ASSETSTORE::CAssetToolPrompt( runtime->GetContext() )
    , m_runtime( runtime )
    , m_name( name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchPrompt::~CWorkbenchPrompt()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::Describe( COM::CMcpPromptDescriptor& descriptor ) const
{GUCEF_TRACE;

    descriptor.name = m_name;
    if ( PromptCheckAndFixRig == m_name )
    {
        descriptor.title = "Check and fix a rig";
        descriptor.description = "Opens a model of the store, checks its rig, applies the suggested fixes one at a time and saves them to the working copy.";
        descriptor.AddArgument( "storeAssetId", "The id of the model in the store (store_search)", true );
        return;
    }
    if ( PromptAnimateModel == m_name )
    {
        descriptor.title = "Animate a model";
        descriptor.description = "Opens a model of the store and gives it a motion: a library clip or a generated one, checked and saved to the working copy.";
        descriptor.AddArgument( "storeAssetId", "The id of the model in the store (store_search)", true );
        descriptor.AddArgument( "motion", "The motion wanted, for example \"slither loop\" or \"walk cycle\" (at most 100 characters)", true );
        return;
    }
    descriptor.title = "Publish a revision";
    descriptor.description = "Publishes the unpublished changes of the working copies as new revisions, after your agreement.";
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::GetRequiredTools( CORE::CString::StringVector& tools ) const
{GUCEF_TRACE;

    tools.clear();
    if ( PromptCheckAndFixRig == m_name )
    {
        tools.push_back( "asset_open" );
        tools.push_back( "rig_check" );
        tools.push_back( "rig_edit" );
        tools.push_back( "rig_save" );
        return;
    }
    if ( PromptAnimateModel == m_name )
    {
        tools.push_back( "asset_open" );
        tools.push_back( "clip_generate" );
        tools.push_back( "clip_check" );
        tools.push_back( "clip_save" );
        return;
    }
    tools.push_back( "changes_list" );
    tools.push_back( "revision_publish" );
    tools.push_back( "asset_history" );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPrompt::Build( const CORE::CValueList& arguments, const COffer& offer, CRecipe& recipe, CORE::CString& problem )
{GUCEF_TRACE;

    if ( PromptPublishRevision == m_name )
    {
        BuildPublish( offer, recipe );
        return true;
    }
    CORE::CString storeAssetId;
    if ( !ReadStoreId( arguments, "storeAssetId", storeAssetId, problem ) )
        return false;
    if ( PromptCheckAndFixRig == m_name )
    {
        BuildRig( storeAssetId, offer, recipe );
        return true;
    }
    CORE::CString motion;
    if ( !CleanText( GetArgument( arguments, "motion" ), MaxMotionChars, motion ) )
    {
        problem = "the argument motion names the motion wanted, in 1 to " + CORE::ToString( (UInt32) MaxMotionChars ) + " characters";
        return false;
    }
    recipe.AddData( "motion", motion );
    BuildAnimation( storeAssetId, offer, recipe );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::OpenAsset( const CORE::CString& storeAssetId, const CORE::CString& mode, const COffer& offer, CRecipe& recipe )
{GUCEF_TRACE;

    recipe.Step( "Open the model." );
    recipe.Call( "asset_open", "{\"storeAssetId\":\"" + storeAssetId + "\",\"mode\":\"" + mode + "\"}" );
    recipe.Say( "If it answers user-active, make the same call without mode." );
    if ( offer.Has( "session_info" ) )
    {
        recipe.Say( "If it fails, report why and stop. Go on only when this shows storeAssetId " + storeAssetId + " as the open asset:" );
        recipe.Call( "session_info", "{}" );
    }
    FollowJob( "asset_open", offer, recipe );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::BuildRig( const CORE::CString& storeAssetId, const COffer& offer, CRecipe& recipe )
{GUCEF_TRACE;

    recipe.Introduce( "Check the rig of the model " + storeAssetId + " and fix what the check suggests how to fix." );
    OpenAsset( storeAssetId, "rigging", offer, recipe );

    if ( offer.Has( "rig_inspect" ) )
    {
        recipe.Step( "Look at the skeleton." );
        recipe.Call( "rig_inspect", "{\"detail\":\"brief\"}" );
    }

    recipe.Step( "Check the rig. Keep the findings: they are the state before." );
    recipe.Call( "rig_check", "{\"detail\":\"brief\"}" );

    if ( offer.Has( "view_capture" ) )
    {
        recipe.Step( "Look at the model with its skeleton and the vertices no bone moves." );
        recipe.Call( "view_capture", "{\"overlays\":[\"skeleton\",\"unweighted\"]}" );
        recipe.Say( "If it answers that the picture is withheld or not possible, go on without it." );
    }

    recipe.Step( "Fix one finding. Take the first finding of the last rig_check that has severity error and a suggestion whose tool is rig_edit, and give rig_edit the arguments of that suggestion, unchanged." );
    recipe.Say( "A warning is often no defect, and far-from-bone is only a notice: its suggestion is a picture, never an edit. Add no bone for it; report what the picture shows and leave the rig as it is." );
    recipe.Call( "rig_edit", "<the arguments of the suggestion>" );
    FollowJob( "rig_edit", offer, recipe );
    recipe.Say( "A finding without a suggestion, or with a suggestion that names another tool, cannot be fixed here: keep it for the report." );
    recipe.Say( "If no finding is to be fixed, skip to the last two steps." );

    recipe.Step( "Check again: the region ids of an earlier check are no longer valid." );
    recipe.Call( "rig_check", "{\"detail\":\"brief\"}" );
    recipe.Say( "Repeat the fix and this check while a finding with severity error has a rig_edit suggestion, at most " +
                CORE::ToString( (UInt32) MaxRigEdits ) + " calls of rig_edit in all." );
    if ( offer.Has( "rig_undo" ) )
    {
        recipe.Say( "If a fix made the errors worse, take it back (one rig_undo takes one rig_edit call back) and do not try it again:" );
        recipe.Call( "rig_undo", "{}" );
    }

    if ( offer.Has( "rig_pose_test" ) )
    {
        recipe.Step( "If rig_edit added bones, bend the first of them with its chain and look at the regions that stay still." );
        recipe.Call( "rig_pose_test", "{\"joint\":\"<first bone rig_edit added>\",\"wholeChain\":true,\"bendDegrees\":30,\"steps\":2}" );
    }

    recipe.Step( "If you made an edit you keep, save it to the working copy. Nothing is published by this." );
    recipe.Call( "rig_save", "{}" );

    recipe.Step( "Report the findings before and after, the edits you made and what is left to fix." );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::BuildAnimation( const CORE::CString& storeAssetId, const COffer& offer, CRecipe& recipe )
{GUCEF_TRACE;

    recipe.Introduce( "Give the model " + storeAssetId + " the motion named in the data of this prompt." );
    OpenAsset( storeAssetId, "animator", offer, recipe );

    if ( offer.Has( "rig_mapping_get" ) )
    {
        recipe.Step( "Read which bones have which role." );
        recipe.Call( "rig_mapping_get", "{}" );
        if ( offer.Has( "rig_mapping_propose" ) && offer.Has( "rig_mapping_set" ) )
        {
            recipe.Say( "Only if mapped is false or a required role has no bone, take the proposal:" );
            recipe.Call( "rig_mapping_propose", "{}" );
            recipe.Call( "rig_mapping_set", "{\"acceptProposal\":true,\"save\":true}" );
        }
    }

    const bool retarget = offer.Has( "clip_search" ) && offer.Has( "clip_retarget" );
    if ( retarget )
    {
        recipe.Step( "Look for a clip of the library that fits the motion." );
        recipe.Call( "clip_search", "{\"source\":\"library\"}" );
        recipe.Say( "If the name or a tag of a clip fits the motion, bake it onto the model and skip the next step:" );
        recipe.Call( "clip_retarget", "{\"sourceClip\":\"<id of the clip>\",\"name\":\"<short name for the new clip>\"}" );
        FollowJob( "clip_retarget", offer, recipe );
    }

    recipe.Step( CORE::CString( retarget ? "Otherwise generate" : "Generate" ) + " the motion. Pick the generator whose words fit the motion best:" );
    const ANIMATION::CProceduralClipGeneratorRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetProceduralClipGeneratorRegistry();
    for ( UInt32 i=0; i<sizeof( g_generators ) / sizeof( g_generators[ 0 ] ); ++i )
        if ( registry.IsRegistered( g_generators[ i ].generator ) )
            recipe.Say( CORE::CString( g_generators[ i ].generator ) + " for: " + g_generators[ i ].words );
    recipe.Call( "clip_generate", "{\"generator\":\"<generator>\",\"name\":\"<short name for the new clip>\",\"seconds\":2}" );
    FollowJob( "clip_generate", offer, recipe );
    recipe.Say( "If it answers that the generator does not fit the model, report its message and stop. If no generator fits the motion, say so and stop." );

    recipe.Step( "Check the new clip. Its id is authored." );
    recipe.Call( "clip_check", "{\"clip\":\"authored\"}" );
    if ( offer.Has( "clip_edit" ) )
    {
        recipe.Say( "Only for a finding loop-pop: make the last frame the first one for the joints the finding names, then check again, at most 2 times. "
                    "The length of the clip in seconds is in the answer that made it. Without bones every joint would be keyed." );
        recipe.Call( "clip_edit", "{\"clip\":\"authored\",\"commands\":[{\"op\":\"paste_pose\",\"sourceTime\":0,\"time\":\"<length of the clip in seconds, a number>\",\"bones\":[\"<a joint the finding names>\"]}]}" );
    }
    recipe.Say( "Keep other findings for the report." );

    if ( offer.Has( "clip_preview" ) )
    {
        recipe.Step( "Look at the motion." );
        recipe.Call( "clip_preview", "{\"clip\":\"authored\",\"frames\":4,\"overlays\":[\"skeleton\"]}" );
        recipe.Say( "If it answers that the picture is withheld or not possible, go on without it." );
    }

    recipe.Step( "Save the clip to the working copy. Nothing is published by this." );
    recipe.Call( "clip_save", "{\"clip\":\"authored\"}" );

    recipe.Step( "Report the clip, how you made it and the findings that remain." );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPrompt::BuildPublish( const COffer& offer, CRecipe& recipe )
{GUCEF_TRACE;

    recipe.Introduce( "Publish the unpublished changes of the working copies as new revisions. The person decides." );

    recipe.Step( "List the changes." );
    recipe.Call( "changes_list", "{}" );
    recipe.Say( "If total is 0, say that there is nothing to publish and stop." );
    recipe.Say( "If unsavedRigEdits is true, tell the person that those edits are not part of the publication." );
    recipe.Say( "An item whose storeAssetId is null is still being looked up in the store: call changes_list again, a few times at most. If it stays null, report the problem of the item and stop." );

    recipe.Step( "For each item of the list, read the history of its asset." );
    recipe.Call( "asset_history", "{\"storeAssetId\":\"<storeAssetId of the item>\"}" );

    recipe.Step( "Write the notes of the publication: what changed and why, from the list of changes and the work of this session. A few plain sentences." );

    recipe.Step( "Make the preview. Nothing is published by this." );
    recipe.Call( "revision_publish", "{\"notes\":\"<your notes>\"}" );

    if ( offer.Has( "changes_rebase" ) )
    {
        recipe.Say( "If it answers conflict, someone else published the asset since your changes began. Make a preview of a rebase, show it to the person, and apply it only when the person agrees; then make the publish preview again:" );
        recipe.Call( "changes_rebase", "{\"storeAssetId\":\"<storeAssetId of the item in conflict>\"}" );
        recipe.Call( "changes_rebase", "{\"storeAssetId\":\"<the same storeAssetId>\",\"apply\":true,\"changeToken\":\"<changeToken of the rebase preview>\"}" );
    }

    recipe.Step( "Show the person the plan of the preview (assets, files, sizes) and the notes. Stop and wait until the person agrees. Without the agreement, do not go on." );

    recipe.Step( "Publish with the changeToken of the preview and the same notes, unchanged." );
    recipe.Call( "revision_publish", "{\"notes\":\"<the same notes>\",\"apply\":true,\"changeToken\":\"<changeToken of the preview>\"}" );
    recipe.Say( "The server may ask the person to confirm. If it answers not-confirmed, report it and stop; do not try again." );
    recipe.Say( "If it answers change-token-invalid or preview-stale, make a new preview and ask the person again." );

    recipe.Step( "Follow the publication: repeat until no item has the state publishing, a few times at most." );
    recipe.Call( "changes_list", "{}" );

    recipe.Step( "Read the history of each published asset: its newest revision is yours." );
    recipe.Call( "asset_history", "{\"storeAssetId\":\"<storeAssetId of the item>\"}" );

    recipe.Step( "Report the new revision of each asset, or what went wrong." );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
