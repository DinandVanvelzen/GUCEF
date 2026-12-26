/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#include "gucefASSETSTORE_CAssetToolsProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetToolsProfile::ProfileFind = "find";
const CORE::CString CAssetToolsProfile::ProfileRig = "rig";
const CORE::CString CAssetToolsProfile::ProfileAnim = "anim";
const CORE::CString CAssetToolsProfile::ProfilePublish = "publish";
const CORE::CString CAssetToolsProfile::ProfileProduct = "product";
const CORE::CString CAssetToolsProfile::ProfileWorkflow = "workflow";
const CORE::CString CAssetToolsProfile::ProfileFull = "full";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const g_product[] =
{
    "store_search", "store_asset", "render_sheet", "packproject_list", "packproject_items", "packproject_items_edit", "packproject_suggest_sources",
    "packproject_plan", "packproject_build", "job_status", "job_result", GUCEF_NULL
};

/** Of the profile product alone, so that the union stays within its budget */
const char* const g_productOnly[] = { "packproject_get", "packproject_publish", GUCEF_NULL };

const char* const g_find[] =
{
    "store_search", "store_asset", "store_pack", "render_sheet", "online_library", "online_item", "online_import", "upload_list", "local_upload",
    "job_status", "job_result", "asset_open", "session_info", GUCEF_NULL
};

const char* const g_rig[] =
{
    "store_search", "session_info", "asset_open", "view_capture", "rig_inspect", "rig_check", "rig_edit", "rig_pose_test", "rig_undo",
    "rig_redo", "rig_save", "job_status", "job_result", GUCEF_NULL
};

const char* const g_anim[] =
{
    "store_search", "session_info", "asset_open", "view_capture", "rig_mapping_get", "rig_mapping_propose", "rig_mapping_set", "clip_search",
    "clip_preview", "clip_retarget", "clip_generate", "clip_edit", "clip_check", "clip_save", "job_status", GUCEF_NULL
};

const char* const g_publish[] =
{
    "session_info", "changes_list", "changes_discard", "changes_rebase", "revision_publish", "asset_history", "revision_get", "revision_make_current",
    GUCEF_NULL
};

bool
InList( const char* const* list, const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; GUCEF_NULL != list[ i ]; ++i )
        if ( name == list[ i ] )
            return true;
    return false;
}

void
AddList( const char* const* list, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    for ( UInt32 i=0; GUCEF_NULL != list[ i ]; ++i )
    {
        bool known = false;
        for ( size_t n=0; n<names.size() && !known; ++n )
            known = names[ n ] == list[ i ];
        if ( !known )
            names.push_back( list[ i ] );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetToolsProfile::IsKnown( const CORE::CString& profile )
{GUCEF_TRACE;

    return ProfileFind == profile || ProfileRig == profile || ProfileAnim == profile || ProfilePublish == profile ||
           ProfileProduct == profile || ProfileWorkflow == profile || ProfileFull == profile;
}

/*-------------------------------------------------------------------------*/

void
CAssetToolsProfile::GetProfileNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( ProfileFind );
    names.push_back( ProfileRig );
    names.push_back( ProfileAnim );
    names.push_back( ProfilePublish );
    names.push_back( ProfileProduct );
    names.push_back( ProfileWorkflow );
    names.push_back( ProfileFull );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolsProfile::GetChoices( void )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    GetProfileNames( names );
    CORE::CString choices;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( i > 0 )
            choices += '|';
        choices += names[ i ];
    }
    return choices;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsProfile::IsLocal( const CORE::CString& profile )
{GUCEF_TRACE;

    return IsKnown( profile ) && ProfileFull != profile;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsProfile::GetToolNames( const CORE::CString& profile, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    if ( ProfileFind == profile || ProfileWorkflow == profile )
        AddList( g_find, names );
    if ( ProfileRig == profile || ProfileWorkflow == profile )
        AddList( g_rig, names );
    if ( ProfileAnim == profile || ProfileWorkflow == profile )
        AddList( g_anim, names );
    if ( ProfilePublish == profile || ProfileWorkflow == profile )
        AddList( g_publish, names );
    if ( ProfileProduct == profile || ProfileWorkflow == profile )
        AddList( g_product, names );
    if ( ProfileProduct == profile )
        AddList( g_productOnly, names );
    return !names.empty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsProfile::Contains( const CORE::CString& profile, const CORE::CString& toolName )
{GUCEF_TRACE;

    if ( ProfileFull == profile )
        return true;
    if ( ProfileFind == profile )
        return InList( g_find, toolName );
    if ( ProfileRig == profile )
        return InList( g_rig, toolName );
    if ( ProfileAnim == profile )
        return InList( g_anim, toolName );
    if ( ProfilePublish == profile )
        return InList( g_publish, toolName );
    if ( ProfileProduct == profile )
        return InList( g_product, toolName ) || InList( g_productOnly, toolName );
    if ( ProfileWorkflow == profile )
        return InList( g_find, toolName ) || InList( g_rig, toolName ) || InList( g_anim, toolName ) || InList( g_publish, toolName ) ||
               InList( g_product, toolName );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolsProfile::FindProfileOf( const CORE::CString& toolName )
{GUCEF_TRACE;

    if ( InList( g_publish, toolName ) )
        return ProfilePublish;
    if ( InList( g_find, toolName ) )
        return ProfileFind;
    if ( InList( g_rig, toolName ) )
        return ProfileRig;
    if ( InList( g_anim, toolName ) )
        return ProfileAnim;
    if ( InList( g_product, toolName ) || InList( g_productOnly, toolName ) )
        return ProfileProduct;
    return ProfileFull;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolsProfile::GetNotInProfileReason( const CORE::CString& profile, const CORE::CString& toolName )
{GUCEF_TRACE;

    return "the tool is not in the tool profile " + profile + "; it is in the profile " + FindProfileOf( toolName );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolsProfile::GetMaxResultBytes( const CORE::CString& profile )
{GUCEF_TRACE;

    return IsLocal( profile ) ? LocalMaxResultBytes : FullMaxResultBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetToolsProfile::GetDefaultLimit( const CORE::CString& profile )
{GUCEF_TRACE;

    return IsLocal( profile ) ? LocalDefaultLimit : FullDefaultLimit;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
