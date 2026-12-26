/*
 *  AssetWorkbenchLib: the MCP tools of the session of the workbench: names, groups, families and schemas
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

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#include "gucefANIMATION_CProceduralClipGeneratorRegistry.h"
#define GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H
#endif /* GUCEF_ANIMATION_CPROCEDURALCLIPGENERATORREGISTRY_H ? */

#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"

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

const CORE::CString CWorkbenchToolCatalogue::GroupRead = "read";
const CORE::CString CWorkbenchToolCatalogue::GroupSession = "session";
const CORE::CString CWorkbenchToolCatalogue::GroupRig = "rig";
const CORE::CString CWorkbenchToolCatalogue::GroupAnim = "anim";
const CORE::CString CWorkbenchToolCatalogue::GroupPublish = "publish";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef COM::CMcpSchemaBuilder S;

const CWorkbenchToolCatalogue::SEntry g_entries[] =
{
    { "session_info", "read", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Session of the workbench",
      "The session of the workbench: the open asset and its revision, the mode, unsaved edits, the rig edit state, the skeleton, the store, the seat and the groups enabled." },
    { "asset_open", "session", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Open a store asset",
      "Opens a store asset (storeAssetId from store_search), local or remote, converting a model first if needed, and waits until it is shown." },
    { "mode_set", "session", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Switch the mode",
      "Switches the mode of the workbench: catalog, import, photobooth, animator or rigging." },
    { "mesh_reduce", "session", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Reduce triangles",
      "Makes a copy of the open model with fewer triangles and shows it in its place; the model itself is not changed. Shows either one again, and saves the copy as glTF." },
    { "selection_get", "read", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Selection",
      "The joints selected in the skeleton, the selected region of the last rig_check, and the clip and time shown." },
    { "selection_set", "session", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Select joints",
      "Selects joints of the skeleton by name (an empty list clears the selection), and optionally a region of the last rig_check, a clip and a time." },
    { "view_capture", "read", CWorkbenchToolCatalogue::FAMILY_SESSION, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Picture of the 3D view",
      "Pictures of the open asset from named views or an orbit; overlays show skeleton, weights, wireframe or vertices in red; frame zooms to a joint, chain, region or bounds. Licences can withhold them." },
    { "rig_inspect", "read", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Inspect the rig",
      "The skeleton (bones with parent, role, bind position, length, weighted vertices; paged), the influence histogram, mesh bounds and extremity points of the surface to use as chain tips." },
    { "rig_check", "read", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Check the rig",
      "Checks skin and rig: weights, vertices far from every bone, mirror asymmetry, zero-length bones, roles without a bone. Findings name vertex regions and suggestions." },
    { "rig_edit", "rig", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, "Edit the rig",
      "Applies 1 to 32 rig operations as one undo step: add_bone, add_chain (to a bone, point or rig_check region), insert_bone, delete_bone, rename_bone, reparent_bone, set_bind, set_role, mirror, auto_weights. dryRun previews." },
    { "rig_pose_test", "read", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Test a pose",
      "Bends or twists a joint or its chain in steps, pictures each step and finds regions that stay static while their bone moves, and stretched regions. The pose is restored." },
    { "rig_undo", "rig", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, "Undo rig edits",
      "Undoes the newest rig edit steps of this agent (not-own-change when the step on top is someone else's)." },
    { "rig_redo", "rig", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, "Redo rig edits",
      "Redoes rig edit steps of this agent that were undone." },
    { "rig_save", "rig", CWorkbenchToolCatalogue::FAMILY_RIG, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Save the rig edits",
      "Writes the rig edit document of the open asset to the working copy. Nothing is published." },
    { "rig_mapping_get", "read", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Rig mapping in use",
      "The rig mapping of the open model: per role of each profile its bones, confidence and source (auto, user, agent), and the required roles without a bone." },
    { "rig_mapping_propose", "read", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Propose a rig mapping",
      "What the auto mapper proposes for the skeleton, optionally for one primary profile: roles with bones, confidence and reasons, bones left over, warnings. Applies nothing." },
    { "rig_mapping_set", "anim", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Set the rig mapping",
      "Uses the proposal (acceptProposal) and/or sets roles to bones (profile.Role, a bone, first..last for a chain, empty clears). save writes the mapping file to the working copy." },
    { "clip_search", "read", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Search clips",
      "Clips of the open model, of the clip library and the draft being authored, by words, tags, profile, loop and length. Ids are source:<name>, library:<path> or authored. Paged." },
    { "clip_preview", "read", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Preview a clip",
      "A strip of pictures of the model playing a clip at evenly spread frames or given times, with the root position per frame. Withheld for an asset whose licence does not allow content." },
    { "clip_retarget", "anim", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Retarget a clip",
      "Bakes a clip (a role space clip of the library through the rig mapping) onto the open model as the new draft clip; names the roles that have no bone. rootMotion keep or inplace." },
    { "clip_generate", "anim", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Generate a clip",
      "Bakes procedural motion (slither, quadruped gait, breathing, sway) of a generator with its own parameters onto the open model as the new draft clip, whole cycles close to seconds." },
    { "clip_edit", "anim", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Edit the draft clip",
      "Applies 1 to 64 commands to the draft clip as one undo step: set_key, move_keys, remove_key, set_tangent, mirror_pose, paste_pose, set_info, set_event, set_sync_marker; or undo or redo alone." },
    { "clip_check", "read", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Check a clip",
      "Checks a clip on the open model: loop-pop, joint-limit (roles of the mapping), foot-sliding, root-drift. Findings name joints, times, the value and the limit." },
    { "clip_save", "anim", CWorkbenchToolCatalogue::FAMILY_ANIM, COM::MCP_TOOLEFFECT_ADDITIVE, true, "Save the draft clip",
      "Writes the draft clip (.gucanim, role space per mapped profile) into the clip library of the working copy, with a new name or tags first when given. Nothing is published." },
    { "changes_list", "publish", CWorkbenchToolCatalogue::FAMILY_PUBLISH, COM::MCP_TOOLEFFECT_READ_ONLY, true, "Pending changes",
      "The working copies of this workbench with changes that are not published: per asset its base revision, its state and the changed files (kind, tier, target, change, size)." },
    { "changes_discard", "publish", CWorkbenchToolCatalogue::FAMILY_PUBLISH, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, "Discard pending changes",
      "Undoes changes of the working copy of an asset (all, or the files named) back to its base revision. Always confirmed by the owner." },
    { "changes_rebase", "publish", CWorkbenchToolCatalogue::FAMILY_PUBLISH, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Rebase pending changes",
      "Resolves a conflict of revision_publish: bases the working copy of an asset on its current revision, its changes kept. Preview first; apply with the changeToken, confirmed by the owner." },
    { "revision_publish", "publish", CWorkbenchToolCatalogue::FAMILY_PUBLISH, COM::MCP_TOOLEFFECT_ADDITIVE, false, "Publish a revision",
      "Publishes the working copies (all with changes, or the assets named) as new revisions, one change set per pack, with notes. Preview first; apply with the changeToken, confirmed by the owner." }
};

const UInt32 g_entryCount = sizeof( g_entries ) / sizeof( g_entries[ 0 ] );

CORE::CDataNode
Detail( void )
{
    CORE::CString::StringVector values;
    values.push_back( "brief" );
    values.push_back( "normal" );
    values.push_back( "full" );
    return S::Enum( values, "brief (default): counts and the first 10 entries; normal; full" );
}

CORE::CDataNode
Name( const char* description )
{
    return S::String( 1, 256, description );
}

CORE::CDataNode
Vector3( const char* description )
{
    return S::Array( S::UnboundedNumber(), 3, 3, description );
}

CORE::CDataNode
Views( UInt32 maxItems )
{
    CORE::CString::StringVector names;
    CWorkbenchToolCatalogue::GetViewNames( names );
    return S::Array( S::Enum( names ), 1, maxItems, "Named views; default front, side, top, threeQuarter" );
}

CORE::CDataNode
Operation( const char* op )
{
    CORE::CDataNode schema = S::Object();
    S::AddProperty( schema, "op", S::Const( CORE::CVariant( op ) ), true );
    return schema;
}

CORE::CDataNode
RigOperations( void )
{
    GUCEF::vector< CORE::CDataNode > ops;

    CORE::CDataNode addBone = Operation( "add_bone" );
    S::AddProperty( addBone, "name", Name( "The name of the new bone" ), true );
    S::AddProperty( addBone, "parent", Name( "The parent bone" ), true );
    S::AddProperty( addBone, "head", Vector3( "The joint, in model space" ), true );
    S::AddProperty( addBone, "tail", Vector3( "Where the bone points to, in model space" ), true );
    S::AddProperty( addBone, "role", S::String( 1, 64, "A role of the rig profile" ) );
    ops.push_back( addBone );

    CORE::CDataNode tip = S::Object( "The end of the chain: one of bone, point or regionId" );
    S::AddProperty( tip, "bone", Name( "A bone the chain ends at" ) );
    S::AddProperty( tip, "point", Vector3( "A point on the surface, in model space" ) );
    S::AddProperty( tip, "regionId", S::String( 1, 64, "A region of the last rig_check: the chain ends at its far end" ) );
    CORE::CDataNode addChain = Operation( "add_chain" );
    S::AddProperty( addChain, "from", Name( "The bone the chain hangs from" ), true );
    S::AddProperty( addChain, "tip", tip, true );
    S::AddProperty( addChain, "count", S::Integer( 2, 32, "Bones of the chain" ), true );
    S::AddProperty( addChain, "name", S::String( 1, 64, "The chain: its bones are <name>_01 .." ), true );
    S::AddProperty( addChain, "autoWeights", S::Boolean( "Automatic weights for the new bones, default true", true, true ) );
    ops.push_back( addChain );

    CORE::CDataNode insertBone = Operation( "insert_bone" );
    S::AddProperty( insertBone, "bone", Name( "The bone that is split" ), true );
    S::AddProperty( insertBone, "at", S::Number( 0.0, 1.0, "Where along the bone, 0.5 the middle" ) );
    S::AddProperty( insertBone, "name", Name( "The name of the new joint" ) );
    ops.push_back( insertBone );

    CORE::CString::StringVector weightsTo;
    weightsTo.push_back( "parent" );
    weightsTo.push_back( "nearest" );
    CORE::CDataNode deleteBone = Operation( "delete_bone" );
    S::AddProperty( deleteBone, "bone", Name( "The bone" ), true );
    S::AddProperty( deleteBone, "weightsTo", S::Enum( weightsTo, "Where its weights go, default parent" ) );
    ops.push_back( deleteBone );

    CORE::CDataNode renameBone = Operation( "rename_bone" );
    S::AddProperty( renameBone, "from", Name( "The bone" ), true );
    S::AddProperty( renameBone, "to", Name( "Its new name" ), true );
    ops.push_back( renameBone );

    CORE::CDataNode reparentBone = Operation( "reparent_bone" );
    S::AddProperty( reparentBone, "bone", Name( "The bone" ), true );
    S::AddProperty( reparentBone, "parent", S::String( 0, 256, "The new parent; empty makes it a root" ), true );
    ops.push_back( reparentBone );

    CORE::CDataNode setBind = Operation( "set_bind" );
    S::AddProperty( setBind, "bone", Name( "The bone" ), true );
    S::AddProperty( setBind, "translate", Vector3( "Moves the joint by this offset, model space" ) );
    S::AddProperty( setBind, "rotateDegrees", Vector3( "Turns the bone about the model axes x, y, z, in this order" ) );
    S::AddProperty( setBind, "childrenFollow", S::Boolean( "The children move along, default false", true, false ) );
    ops.push_back( setBind );

    CORE::CDataNode setRole = Operation( "set_role" );
    S::AddProperty( setRole, "bone", Name( "The bone" ), true );
    S::AddProperty( setRole, "role", S::String( 0, 64, "A role of the rig profile; empty clears it" ), true );
    ops.push_back( setRole );

    CORE::CDataNode mirror = Operation( "mirror" );
    S::AddProperty( mirror, "bones", S::StringList( 64, 256, "The bones to mirror across x" ), true );
    S::AddProperty( mirror, "weights", S::Boolean( "Mirror their weights too, default true", true, true ) );
    ops.push_back( mirror );

    CORE::CDataNode autoWeights = Operation( "auto_weights" );
    S::AddProperty( autoWeights, "targets", S::StringList( 64, 256, "The bones that get new weights" ), true );
    S::AddProperty( autoWeights, "attach", Name( "The joint whose weights the new ones blend into; default the parent of the first target" ) );
    ops.push_back( autoWeights );

    return S::Array( S::OneOfList( ops ), 1, 32, "The operations, applied in order as one undo step" );
}

CORE::CDataNode
Seconds( Float64 maximum, const char* description )
{
    return S::Number( 0.0, maximum, description );
}

CORE::CDataNode
Channel( void )
{
    CORE::CString::StringVector channels;
    channels.push_back( "rotation" );
    channels.push_back( "position" );
    channels.push_back( "scale" );
    return S::Enum( channels, "Default rotation" );
}

CORE::CDataNode
Overlays( void )
{
    CORE::CString::StringVector overlays;
    CWorkbenchToolCatalogue::GetOverlayNames( overlays );
    return S::Array( S::Enum( overlays ), 0, (UInt32) overlays.size(), "skeleton, boneNames (all joint names), weights (heat map), wireframe, unweighted (vertices without weights), farFromBone (vertices far from every bone, red)" );
}

CORE::CDataNode
ClipCommands( void )
{
    GUCEF::vector< CORE::CDataNode > ops;

    CORE::CDataNode setKey = Operation( "set_key" );
    S::AddProperty( setKey, "bone", Name( "The bone" ), true );
    S::AddProperty( setKey, "channel", Channel() );
    S::AddProperty( setKey, "time", Seconds( 600.0, "Seconds" ), true );
    S::AddProperty( setKey, "rotationDegrees", Vector3( "Turns about the bone's own x, y, z from its bind rotation" ) );
    S::AddProperty( setKey, "rotation", S::Array( S::UnboundedNumber(), 4, 4, "A local quaternion x, y, z, w" ) );
    S::AddProperty( setKey, "value", Vector3( "A position or scale, local" ) );
    ops.push_back( setKey );

    CORE::CDataNode moveKeys = Operation( "move_keys" );
    S::AddProperty( moveKeys, "from", Seconds( 600.0, "Default 0" ) );
    S::AddProperty( moveKeys, "to", Seconds( 600.0, "Default the end" ) );
    S::AddProperty( moveKeys, "offset", S::Number( -600.0, 600.0, "Seconds" ), true );
    S::AddProperty( moveKeys, "bone", Name( "Only this bone" ) );
    S::AddProperty( moveKeys, "channel", Channel() );
    ops.push_back( moveKeys );

    CORE::CDataNode removeKey = Operation( "remove_key" );
    S::AddProperty( removeKey, "from", Seconds( 600.0, "Seconds" ), true );
    S::AddProperty( removeKey, "to", Seconds( 600.0, "Seconds" ), true );
    S::AddProperty( removeKey, "bone", Name( "Only this bone" ) );
    S::AddProperty( removeKey, "channel", Channel() );
    ops.push_back( removeKey );

    CORE::CDataNode setTangent = Operation( "set_tangent" );
    S::AddProperty( setTangent, "bone", Name( "The bone" ), true );
    S::AddProperty( setTangent, "channel", Channel() );
    S::AddProperty( setTangent, "ease", S::String( 1, 64, "Linear, Step, Smooth (the whole track) or an easing function such as EaseInOutQuad (the segment after a key)" ), true );
    S::AddProperty( setTangent, "time", Seconds( 600.0, "The key; default every key" ) );
    ops.push_back( setTangent );

    CORE::CDataNode mirror = Operation( "mirror_pose" );
    S::AddProperty( mirror, "from", Seconds( 600.0, "Default 0" ) );
    S::AddProperty( mirror, "to", Seconds( 600.0, "Default the end: the whole clip" ) );
    ops.push_back( mirror );

    CORE::CDataNode paste = Operation( "paste_pose" );
    S::AddProperty( paste, "sourceTime", Seconds( 600.0, "Where the pose is taken" ), true );
    S::AddProperty( paste, "time", Seconds( 600.0, "Where it is keyed" ), true );
    S::AddProperty( paste, "bones", S::StringList( 128, 256, "Only these bones; default all" ) );
    ops.push_back( paste );

    CORE::CDataNode setInfo = Operation( "set_info" );
    S::AddProperty( setInfo, "name", Name( "The name of the clip" ) );
    S::AddProperty( setInfo, "seconds", S::Number( 0.01, 600.0, "The length" ) );
    S::AddProperty( setInfo, "loop", S::Boolean( "Whether it loops" ) );
    S::AddProperty( setInfo, "tags", S::StringList( 32, 128, "Tag paths such as serpent/locomotion/slither" ) );
    ops.push_back( setInfo );

    CORE::CDataNode setEvent = Operation( "set_event" );
    S::AddProperty( setEvent, "time", Seconds( 600.0, "Seconds" ) );
    S::AddProperty( setEvent, "name", Name( "The event" ) );
    S::AddProperty( setEvent, "remove", S::Integer( 0, 1023, "Deletes the event of this index in time order instead" ) );
    ops.push_back( setEvent );

    CORE::CDataNode setMarker = Operation( "set_sync_marker" );
    S::AddProperty( setMarker, "time", Seconds( 600.0, "Seconds" ) );
    S::AddProperty( setMarker, "name", Name( "The marker" ) );
    S::AddProperty( setMarker, "remove", S::Integer( 0, 1023, "Deletes the marker of this index in time order instead" ) );
    ops.push_back( setMarker );

    CORE::CDataNode undo = Operation( "undo" );
    S::AddProperty( undo, "steps", S::Integer( 1, 20, "Default 1; only steps of this agent" ) );
    ops.push_back( undo );

    CORE::CDataNode redo = Operation( "redo" );
    S::AddProperty( redo, "steps", S::Integer( 1, 20, "Default 1; only steps of this agent" ) );
    ops.push_back( redo );

    return S::Array( S::OneOfList( ops ), 1, 64, "The commands, applied in order as one undo step; undo and redo stand alone" );
}

CORE::CDataNode
Snapshot( void )
{
    CORE::CDataNode snapshot = S::Object( "The session after the call", true );
    S::AddProperty( snapshot, "revision", S::UnboundedInteger(), true );
    S::AddProperty( snapshot, "mode", S::String(), true );
    S::AddProperty( snapshot, "dirty", S::Boolean(), true );
    return snapshot;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CWorkbenchToolCatalogue::GetCount( void )
{GUCEF_TRACE;

    return g_entryCount;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchToolCatalogue::SEntry*
CWorkbenchToolCatalogue::GetEntry( UInt32 index )
{GUCEF_TRACE;

    return index < g_entryCount ? &g_entries[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CWorkbenchToolCatalogue::SEntry*
CWorkbenchToolCatalogue::Find( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_entryCount; ++i )
        if ( name == g_entries[ i ].name )
            return &g_entries[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchToolCatalogue::GetGroup( const CORE::CString& name )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    return GUCEF_NULL == entry ? CORE::CString::Empty : CORE::CString( entry->group );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolCatalogue::IsWriteTool( const CORE::CString& name )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    return GUCEF_NULL != entry && COM::MCP_TOOLEFFECT_READ_ONLY != entry->effect;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCatalogue::GetViewNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( "front" );
    names.push_back( "back" );
    names.push_back( "side" );
    names.push_back( "otherSide" );
    names.push_back( "top" );
    names.push_back( "threeQuarter" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCatalogue::GetOverlayNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( "skeleton" );
    names.push_back( "boneNames" );
    names.push_back( "weights" );
    names.push_back( "wireframe" );
    names.push_back( "unweighted" );
    names.push_back( "farFromBone" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCatalogue::GetRigCheckNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( "influences-over-limit" );
    names.push_back( "unweighted" );
    names.push_back( "far-from-bone" );
    names.push_back( "not-normalised" );
    names.push_back( "asymmetry" );
    names.push_back( "zero-length-bone" );
    names.push_back( "unmapped-roles" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchToolCatalogue::GetModeNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( "catalog" );
    names.push_back( "import" );
    names.push_back( "photobooth" );
    names.push_back( "animator" );
    names.push_back( "rigging" );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CWorkbenchToolCatalogue::BuildInputSchema( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode schema = S::Object();
    CORE::CString::StringVector modes;
    GetModeNames( modes );
    if ( "session_info" == name || "rig_check" == name )
        S::AddProperty( schema, "detail", Detail() );
    if ( "asset_open" == name )
    {
        CORE::CString::StringVector stages;
        stages.push_back( "intermediate" );
        stages.push_back( "cooked" );
        stages.push_back( "source" );
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "The id of an asset of the primary store (store_search, store_asset); or storePackId with assetPath" ) );
        S::AddProperty( schema, "storePackId", S::String( 1, 128, "With assetPath, in place of storeAssetId" ) );
        S::AddProperty( schema, "assetPath", S::String( 1, 1024, "The path of the asset in its pack" ) );
        S::AddProperty( schema, "stage", S::Enum( stages, "intermediate (default): the converted file when there is one; cooked: the runtime files; source: the original" ) );
        S::AddProperty( schema, "convertIfNeeded", S::Boolean( "Default true" ) );
        S::AddProperty( schema, "mode", S::Enum( modes, "The mode to show it in" ) );
        CORE::CString::StringVector cookTargets;
        cookTargets.push_back( "ogre" );
        cookTargets.push_back( "ogrenext" );
        S::AddProperty( schema, "showInTarget", S::Enum( cookTargets, "Also opens a window on the stage of this cook target that shows the asset, to compare the targets side by side" ) );
        S::AddProperty( schema, "waitMs", S::Integer( 0, 60000, "Default 20000" ) );
        S::AddProperty( schema, "requestKey", S::String( 1, 128, "A repeat with the same key answers the open of the first call" ) );
    }
    else
    if ( "mode_set" == name )
    {
        S::AddProperty( schema, "mode", S::Enum( modes ), true );
    }
    else
    if ( "mesh_reduce" == name )
    {
        CORE::CString::StringVector foliage;
        foliage.push_back( "auto" );
        foliage.push_back( "on" );
        foliage.push_back( "off" );
        CORE::CString::StringVector views;
        views.push_back( "reduced" );
        views.push_back( "original" );
        S::AddProperty( schema, "triangles", S::Integer( 2, 100000000, "The triangles the whole model may have" ) );
        S::AddProperty( schema, "ratio", S::Number( 0.0001, 0.9999, "The part of the triangles of every mesh that stays" ) );
        S::AddProperty( schema, "maxDeviation", S::Number( 0.000001, 1.0, "How far the surface may move, as a part of the largest side of a mesh" ) );
        S::AddProperty( schema, "foliage", S::Enum( foliage, "Whether loose cards of leaves are merged into larger ones; default auto" ) );
        S::AddProperty( schema, "view", S::Enum( views, "What is shown afterwards; default reduced after a reduction" ) );
        S::AddProperty( schema, "save", S::Boolean( "Saves the copy in a new folder of the cache of the workbench; the answer has its path" ) );
        S::AddProperty( schema, "waitMs", S::Integer( 0, 60000, "Default 20000" ) );
    }
    else
    if ( "selection_set" == name )
    {
        S::AddProperty( schema, "joints", S::StringList( 64, 256, "Joint names; empty clears the selection" ) );
        S::AddProperty( schema, "regionId", S::String( 0, 64, "A region of the last rig_check; empty clears it" ) );
        S::AddProperty( schema, "clip", S::String( 1, 512, "A clip id of clip_search to show, paused; none shows the bind pose" ) );
        S::AddProperty( schema, "time", S::Number( 0.0, 600.0, "Seconds into the clip" ) );
    }
    else
    if ( "view_capture" == name )
    {
        CORE::CDataNode orbit = S::Object( "Pictures around the asset instead of named views" );
        S::AddProperty( orbit, "count", S::Integer( 2, 8 ), true );
        S::AddProperty( orbit, "pitchDegrees", S::Number( -60.0, 60.0 ) );
        CORE::CDataNode pose = S::Object( "The pose pictured; the model shows what it showed before afterwards" );
        S::AddProperty( pose, "bind", S::Boolean( "Every joint in its rest pose" ) );
        S::AddProperty( pose, "clip", S::String( 1, 512, "A clip id of clip_search: the model posed by it at time" ) );
        S::AddProperty( pose, "time", Seconds( 600.0, "Seconds into the clip, default 0" ) );
        S::AddProperty( schema, "views", Views( 8 ) );
        S::AddProperty( schema, "cookTarget", S::String( 1, 32, "The cook target to render with, default the one of the main window" ) );
        S::AddProperty( schema, "orbit", orbit );
        S::AddProperty( schema, "size", S::Integer( 128, 768, "Pixels of a picture, default 256" ) );
        S::AddProperty( schema, "overlays", Overlays() );
        S::AddProperty( schema, "weightBone", Name( "The bone of the weights heat map; without it the selected joints" ) );
        S::AddProperty( schema, "regionIds", S::StringList( 16, 64, "Regions of the last rig_check whose vertices are shown red, the others blue" ) );
        S::AddProperty( schema, "farFromBoneRelative", S::Number( 0.001, 1.0, "farFromBone overlay: as rig_check" ) );
        S::AddProperty( schema, "farFromBoneThickness", S::Number( 0.0, 10.0, "farFromBone overlay: as rig_check" ) );
        S::AddProperty( schema, "pose", pose );
        CORE::CDataNode box = S::Object();
        S::AddProperty( box, "min", S::Array( S::UnboundedNumber(), 3, 3 ), true );
        S::AddProperty( box, "max", S::Array( S::UnboundedNumber(), 3, 3 ), true );
        CORE::CDataNode frame = S::Object( "Frames a part instead of the whole asset: one of joint (chain true: and all below it), regionId, bounds" );
        S::AddProperty( frame, "joint", Name( "The joint" ) );
        S::AddProperty( frame, "chain", S::Boolean( "With the joints below it" ) );
        S::AddProperty( frame, "regionId", S::String( 1, 64, "A region of the last rig_check" ) );
        S::AddProperty( frame, "bounds", box );
        S::AddProperty( schema, "frame", frame );
    }
    else
    if ( "rig_inspect" == name )
    {
        S::AddProperty( schema, "detail", Detail() );
        S::AddProperty( schema, "bones", S::StringList( 64, 256, "Only these bones" ) );
        S::AddProperty( schema, "cursor", S::String( 0, 64, "nextCursor of an earlier page" ) );
        S::AddProperty( schema, "limit", S::Integer( 1, 100, "Bones per page, default 10" ) );
        CORE::CDataNode surface = S::Object( "One point of the surface: furthest along direction, or nearest to near" );
        S::AddProperty( surface, "direction", S::Array( S::UnboundedNumber(), 3, 3 ) );
        S::AddProperty( surface, "near", S::Array( S::UnboundedNumber(), 3, 3 ) );
        S::AddProperty( schema, "surface", surface );
    }
    if ( "rig_check" == name )
    {
        CORE::CString::StringVector checks;
        GetRigCheckNames( checks );
        CORE::CString::StringVector axes;
        axes.push_back( "x" );
        axes.push_back( "y" );
        axes.push_back( "z" );
        CORE::CDataNode thresholds = S::Object();
        S::AddProperty( thresholds, "maxInfluences", S::Integer( 1, 16, "Default 4, the limit of the Ogre cooker" ) );
        S::AddProperty( thresholds, "farFromBoneRelative", S::Number( 0.001, 1.0, "Least reach of a bone, part of the diagonal, default 0.06" ) );
        S::AddProperty( thresholds, "farFromBoneThickness", S::Number( 0.0, 10.0, "Reach in body thicknesses, default 2" ) );
        S::AddProperty( thresholds, "normalisationTolerance", S::Number( 0.0, 0.5, "Default 0.001" ) );
        S::AddProperty( thresholds, "asymmetryTolerance", S::Number( 0.0, 1.0, "Default 0.05" ) );
        S::AddProperty( thresholds, "mirrorAxis", S::Enum( axes, "Default x" ) );
        S::AddProperty( schema, "checks", S::Array( S::Enum( checks ), 1, (UInt32) checks.size(), "Default all" ) );
        S::AddProperty( schema, "thresholds", thresholds );
    }
    else
    if ( "rig_edit" == name )
    {
        S::AddProperty( schema, "operations", RigOperations(), true );
        S::AddProperty( schema, "dryRun", S::Boolean( "Checks and describes the operations without applying them", true, false ) );
        S::AddProperty( schema, "expectedRevision", S::Integer( 0, 4294967295LL, "The revision of session_info the edit is based on; a different one is change-conflict" ) );
        S::AddProperty( schema, "waitMs", S::Integer( 0, 60000, "How long to wait for automatic weights, default 20000" ) );
    }
    else
    if ( "rig_pose_test" == name )
    {
        S::AddProperty( schema, "joint", Name( "The joint that bends" ), true );
        S::AddProperty( schema, "wholeChain", S::Boolean( "The bend is spread over the joint and its main chain below it, default false", true, false ) );
        S::AddProperty( schema, "bendDegrees", S::Number( -90.0, 90.0, "About the level axis across the bone: a positive bend lifts it" ) );
        S::AddProperty( schema, "twistDegrees", S::Number( -90.0, 90.0, "About the bone" ) );
        S::AddProperty( schema, "steps", S::Integer( 1, 4, "Steps up to the full bend, each pictured, default 2" ) );
        S::AddProperty( schema, "views", Views( 4 ) );
        S::AddProperty( schema, "size", S::Integer( 128, 512, "Pixels of a picture, default 192" ) );
    }
    else
    if ( "rig_undo" == name || "rig_redo" == name )
    {
        S::AddProperty( schema, "steps", S::Integer( 1, 20, "Default 1" ) );
    }
    else
    if ( "rig_mapping_get" == name )
    {
        S::AddProperty( schema, "detail", Detail() );
    }
    else
    if ( "rig_mapping_propose" == name )
    {
        S::AddProperty( schema, "profile", S::String( 1, 64, "One primary profile such as humanoid, quadruped, serpent; default every profile" ) );
        S::AddProperty( schema, "detail", Detail() );
    }
    else
    if ( "rig_mapping_set" == name )
    {
        CORE::CDataNode entry = S::Object();
        S::AddProperty( entry, "role", S::String( 3, 128, "profile.Role, such as serpent.Body" ), true );
        S::AddProperty( entry, "bone", S::String( 0, 520, "A bone; first..last for a chain role; empty clears the role" ), true );
        S::AddProperty( schema, "profile", S::String( 1, 64, "With acceptProposal: the proposal for this primary profile" ) );
        S::AddProperty( schema, "acceptProposal", S::Boolean( "Start from the proposal of the auto mapper instead of the mapping in use", true, false ) );
        S::AddProperty( schema, "entries", S::Array( entry, 1, 64, "Roles to set, in order, after the proposal" ) );
        S::AddProperty( schema, "save", S::Boolean( "Write the mapping file to the working copy", true, false ) );
    }
    else
    if ( "clip_search" == name )
    {
        CORE::CString::StringVector sources;
        sources.push_back( "model" );
        sources.push_back( "library" );
        sources.push_back( "draft" );
        sources.push_back( "placeholder" );
        CORE::CDataNode seconds = S::Object( "The length in seconds" );
        S::AddProperty( seconds, "min", Seconds( 600.0, "At least" ) );
        S::AddProperty( seconds, "max", Seconds( 600.0, "At most" ) );
        S::AddProperty( schema, "text", S::String( 1, 200, "Words in the name, path, tags or origin" ) );
        S::AddProperty( schema, "tags", S::StringList( 8, 128, "Tag paths the clip has, or tags below them" ) );
        S::AddProperty( schema, "profile", S::String( 1, 64, "Role space clips of this rig profile" ) );
        S::AddProperty( schema, "loop", S::Boolean( "Only clips that loop, or only those that do not" ) );
        S::AddProperty( schema, "seconds", seconds );
        S::AddProperty( schema, "source", S::Enum( sources, "Default all" ) );
        S::AddProperty( schema, "cursor", S::String( 0, 64, "nextCursor of an earlier page" ) );
        S::AddProperty( schema, "limit", S::Integer( 1, 100, "Clips per page, default 10" ) );
    }
    else
    if ( "clip_preview" == name )
    {
        CORE::CString::StringVector views;
        GetViewNames( views );
        S::AddProperty( schema, "clip", S::String( 1, 512, "A clip id of clip_search" ), true );
        S::AddProperty( schema, "frames", S::Integer( 2, 8, "Frames spread from the start to the end, default 4" ) );
        S::AddProperty( schema, "times", S::Array( Seconds( 600.0, "Seconds" ), 1, 8, "These times instead of frames" ) );
        S::AddProperty( schema, "view", S::Enum( views, "Default side" ) );
        S::AddProperty( schema, "overlays", Overlays() );
        S::AddProperty( schema, "size", S::Integer( 128, 384, "Pixels of a picture, default 192" ) );
        S::AddProperty( schema, "cookTarget", S::String( 1, 32, "The cook target to render with, default the one of the main window" ) );
    }
    else
    if ( "clip_retarget" == name )
    {
        CORE::CString::StringVector modes;
        modes.push_back( "keep" );
        modes.push_back( "inplace" );
        S::AddProperty( schema, "sourceClip", S::String( 1, 512, "A clip id of clip_search" ), true );
        S::AddProperty( schema, "name", Name( "The name of the new clip" ), true );
        S::AddProperty( schema, "rootMotion", S::Enum( modes, "keep (default): the root motion of the clip; inplace: none" ) );
        S::AddProperty( schema, "waitMs", S::Integer( 0, 60000, "How long to wait for the job, default 20000" ) );
    }
    else
    if ( "clip_generate" == name )
    {
        CORE::CString::StringSet types;
        ANIMATION::CAnimationGlobal::Instance()->GetProceduralClipGeneratorRegistry().ObtainTypeNames( types );
        const CORE::CString::StringVector generators( types.begin(), types.end() );
        S::AddProperty( schema, "generator", S::Enum( generators, "serpentSlither (bones or the serpent.Body chain), quadrupedGait, breathing, sway" ), true );
        S::AddProperty( schema, "parameters", S::Object( "The settings of the generator, such as frequency, amplitude, bones", true ) );
        S::AddProperty( schema, "name", Name( "The name of the new clip" ), true );
        S::AddProperty( schema, "seconds", Seconds( 600.0, "About this long, in whole cycles; default one cycle" ) );
        S::AddProperty( schema, "loop", S::Boolean( "Default true" ) );
        S::AddProperty( schema, "waitMs", S::Integer( 0, 60000, "How long to wait for the job, default 20000" ) );
    }
    else
    if ( "clip_edit" == name )
    {
        S::AddProperty( schema, "clip", S::String( 1, 512, "authored: the draft clip" ), true );
        S::AddProperty( schema, "commands", ClipCommands(), true );
        S::AddProperty( schema, "expectedRevision", S::Integer( 0, 4294967295LL, "The clipRevision the edit is based on; a different one is change-conflict" ) );
    }
    else
    if ( "clip_check" == name )
    {
        CORE::CString::StringVector checks;
        checks.push_back( "loop-pop" );
        checks.push_back( "joint-limit" );
        checks.push_back( "foot-sliding" );
        checks.push_back( "root-drift" );
        CORE::CDataNode thresholds = S::Object();
        S::AddProperty( thresholds, "loopPopDegrees", S::Number( 0.0, 180.0, "Default 5" ) );
        S::AddProperty( thresholds, "loopPopRelative", S::Number( 0.0, 1.0, "Of the height, default 0.02" ) );
        S::AddProperty( thresholds, "jointLimitToleranceDegrees", S::Number( 0.0, 90.0, "Default 2" ) );
        S::AddProperty( thresholds, "footContactRelative", S::Number( 0.0, 1.0, "Of the height, default 0.03" ) );
        S::AddProperty( thresholds, "footSlideRelative", S::Number( 0.0, 1.0, "Of the height, default 0.03" ) );
        S::AddProperty( thresholds, "rootDriftRelative", S::Number( 0.0, 10.0, "Of the height, default 0.05" ) );
        S::AddProperty( thresholds, "rootHeadingDegrees", S::Number( 0.0, 360.0, "Default 5" ) );
        S::AddProperty( schema, "clip", S::String( 1, 512, "A clip id of clip_search" ), true );
        S::AddProperty( schema, "checks", S::Array( S::Enum( checks ), 1, 4, "Default all" ) );
        S::AddProperty( schema, "thresholds", thresholds );
    }
    else
    if ( "clip_save" == name )
    {
        S::AddProperty( schema, "clip", S::String( 1, 512, "authored: the draft clip" ), true );
        S::AddProperty( schema, "name", Name( "A new name first" ) );
        S::AddProperty( schema, "tags", S::StringList( 32, 128, "New tags first" ) );
    }
    else
    if ( "changes_list" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "Only the changes of this asset" ) );
        S::AddProperty( schema, "limit", S::Integer( 1, 200, "The most assets, default the page size" ) );
    }
    else
    if ( "changes_discard" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "The asset whose changes go" ), true );
        S::AddProperty( schema, "entries", S::StringList( 256, 1024, "Only these files (intermediate/<path>, target/<targetId>/<path>)" ) );
    }
    else
    if ( "changes_rebase" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "The asset whose working copy is rebased" ), true );
        S::AddProperty( schema, "apply", S::Boolean( "false (default): the preview and a changeToken; true: rebase", true, false ) );
        S::AddProperty( schema, "changeToken", S::String( 1, 256, "The token of the preview" ) );
        S::AddProperty( schema, "requestKey", S::String( 1, 128, "Makes a repeated apply answer the first outcome" ) );
    }
    else
    if ( "revision_publish" == name )
    {
        S::AddProperty( schema, "notes", S::String( 1, 4000, "What changed and why; required" ), true );
        S::AddProperty( schema, "assets", S::StringList( 64, 128, "The store asset ids to publish; default every working copy with changes" ) );
        S::AddProperty( schema, "apply", S::Boolean( "false (default): the preview and a changeToken; true: publish with the changeToken", true, false ) );
        S::AddProperty( schema, "changeToken", S::String( 1, 256, "The token of the preview" ) );
        S::AddProperty( schema, "requestKey", S::String( 1, 128, "Makes a repeated apply answer the first outcome" ) );
    }
    return schema;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CWorkbenchToolCatalogue::BuildOutputSchema( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode schema = S::Object( "The result", true );
    // the tools that may run as session jobs may answer with the job object of a job that goes on, without the snapshot
    if ( IsWriteTool( name ) )
        S::AddProperty( schema, "session", Snapshot(), "asset_open" != name && "mesh_reduce" != name && "rig_edit" != name && "clip_retarget" != name && "clip_generate" != name &&
                        "revision_publish" != name && "changes_rebase" != name );
    if ( "rig_check" == name || "rig_pose_test" == name || "clip_check" == name )
        S::AddProperty( schema, "findings", S::Array( S::Object( "A finding", true ) ), true );
    return schema;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchToolCatalogue::BuildDescriptor( const CORE::CString& name, COM::CMcpToolDescriptor& descriptor )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    if ( GUCEF_NULL == entry )
        return false;
    descriptor = COM::CMcpToolDescriptor();
    descriptor.name = entry->name;
    descriptor.title = entry->title;
    descriptor.description = entry->description;
    descriptor.effect = entry->effect;
    descriptor.idempotent = entry->idempotent;
    descriptor.openWorld = false;
    descriptor.inputSchema = BuildInputSchema( name );
    descriptor.outputSchema = BuildOutputSchema( name );
    descriptor.hasOutputSchema = true;
    // the compact list of a local profile: what a small model rarely needs is taken but not listed
    static const char* const rare[] = { "requestKey", "waitMs", "expectedRevision", "farFromBoneRelative", "farFromBoneThickness", "thresholds", "cookTarget" };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( rare ) / sizeof( rare[ 0 ] ) ); ++i )
        descriptor.compactOmitArguments.insert( rare[ i ] );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
