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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The tool profiles of the asset tools and the session tools of the workbench: a visibility filter after the tool
 *  groups, so a model with a small context gets a short tool list. A tool is visible when its group is enabled and the
 *  profile in force names it; a profile may name tools a host does not have (those are skipped).
 *
 *  - find: store search, store records, contact sheets, the online library, imports, jobs, asset_open, session_info
 *  - rig: store search, the session, captures, the rigging tools and jobs
 *  - anim: store search, the session, captures, the rig mapping and the clip tools
 *  - publish: session_info and the publication tools
 *  - product: store search and records, contact sheets, the pack project tools and jobs: find assets, link them to the items of
 *    a pack project and build its packs
 *  - workflow: the union of find, rig, anim, publish and product, without packproject_get
 *  - full: every enabled tool
 *
 *  The profiles other than full are local profiles: their results are bounded at LocalMaxResultBytes with pages of
 *  LocalDefaultLimit entries by default, their tool list is the compact one (COM::CMcpToolDescriptor::ToCompactDataNode())
 *  and stays within LocalMaxListBytes serialized, and their tool descriptions within MaxDescriptionChars.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetToolsProfile
{
    public:

    static const CORE::CString ProfileFind;         /**< "find" */
    static const CORE::CString ProfileRig;          /**< "rig" */
    static const CORE::CString ProfileAnim;         /**< "anim" */
    static const CORE::CString ProfilePublish;      /**< "publish" */
    static const CORE::CString ProfileProduct;      /**< "product" */
    static const CORE::CString ProfileWorkflow;     /**< "workflow" */
    static const CORE::CString ProfileFull;         /**< "full" */

    static const UInt32 LocalMaxResultBytes = 8192;
    static const UInt32 LocalDefaultLimit = 10;
    static const UInt32 FullMaxResultBytes = 32768;
    static const UInt32 FullDefaultLimit = 25;
    static const UInt32 LocalMaxListBytes = 24576;
    static const UInt32 MaxDescriptionChars = 300;

    /** Whether the name is one of the profiles above */
    static bool IsKnown( const CORE::CString& profile );

    /** The names of the profiles, full last */
    static void GetProfileNames( CORE::CString::StringVector& names );

    /** The names joined with '|', for a choice of a settings reader */
    static CORE::CString GetChoices( void );

    /** Whether the profile is known and not full */
    static bool IsLocal( const CORE::CString& profile );

    /** The tools a local profile names, without doubles; false for full and for an unknown profile */
    static bool GetToolNames( const CORE::CString& profile, CORE::CString::StringVector& names );

    /** Whether the profile lets the tool through: full lets every tool through, an unknown profile none */
    static bool Contains( const CORE::CString& profile, const CORE::CString& toolName );

    /** The smallest local profile that names the tool; full when none does */
    static CORE::CString FindProfileOf( const CORE::CString& toolName );

    /** The reason of the unknown tool error of a tool the profile leaves out: the profile in force and the one that has the tool */
    static CORE::CString GetNotInProfileReason( const CORE::CString& profile, const CORE::CString& toolName );

    /** The bound of a result of a tool in the profile */
    static UInt32 GetMaxResultBytes( const CORE::CString& profile );

    /** The entries of a page when none are asked for */
    static UInt32 GetDefaultLimit( const CORE::CString& profile );

    private:

    CAssetToolsProfile( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */
