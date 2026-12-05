/*
 *  AssetWorkbenchLib: the settings of the agent access of the workbench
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#include "gucefASSETSTORE_CAssetToolRoot.h"
#define GUCEF_ASSETSTORE_CASSETTOOLROOT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLROOT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the person set about agents that work in the running workbench, kept as the child "AgentAccess" of the section
 *  "AssetWorkbench" of the settings of the user. Off until the person turns it on.
 *
 *    - enabled: whether an agent of this computer may connect;
 *    - transport: "http" (streamable HTTP, the default) or "tcp" (line framed JSON over a socket), both on 127.0.0.1 only
 *      and both with the token of the owner-only token file;
 *    - port: 0 (the default) picks a free port at every start;
 *    - profile: the tool profile (ASSETSTORE::CAssetToolsProfile);
 *    - followMode: the tool profile follows the mode of the workbench;
 *    - confirmWrites: "each-write" (the default: every change of the open document, every catalog change and publication
 *      is confirmed) or "publish-only" (catalog changes and publications only);
 *    - groups: the tool groups an agent may change things with;
 *    - uploadRoots: the folders an agent may upload from as new packs (local_upload, group store), each with the licence
 *      class of what is uploaded from it, which only the person sets.
 *
 *  No token is kept here.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentAccessSettings
{
    public:

    static const CORE::CString SectionName;             /**< "AgentAccess" */
    static const CORE::CString TransportHttp;           /**< "http" */
    static const CORE::CString TransportTcp;            /**< "tcp" */
    static const CORE::CString ConfirmEachWrite;        /**< "each-write" */
    static const CORE::CString ConfirmPublishOnly;      /**< "publish-only" */

    bool enabled;
    CORE::CString transport;
    UInt32 port;
    CORE::CString profile;
    bool followMode;
    CORE::CString confirmWrites;
    CORE::CString::StringSet groups;
    ASSETSTORE::TAssetToolRootVector uploadRoots;       /**< of the kind upload, with id, diskPath and licenceClass */

    static const UInt32 MaxUploadRoots = 16;

    /** Off, HTTP on a free port, the profile full, every change confirmed, the groups session, rig and anim */
    CWorkbenchAgentAccessSettings( void );

    /** The groups an agent can be given, in the order the settings show them */
    static void GetGroupNames( CORE::CString::StringVector& names );

    /** The licence classes an upload folder can be given, in the order the settings show them */
    static void GetLicenceClasses( CORE::CString::StringVector& classes );

    /**
     *  Adds an upload folder with a licence class and gives it the next free id ("uploads", "uploads-2", ...); false with
     *  'problem' without a folder or a known class, for a folder that is there already or when there are MaxUploadRoots
     */
    bool AddUploadRoot( const CORE::CString& diskPath, const CORE::CString& licenceClass, CORE::CString& problem );

    bool RemoveUploadRoot( const CORE::CString& id );

    /** Whether the upload folders of 'other' are the same, in the same order */
    bool HasSameUploadRoots( const CWorkbenchAgentAccessSettings& other ) const;

    bool HasGroup( const CORE::CString& group ) const;

    void SetGroup( const CORE::CString& group, bool enabled );

    /** Puts every value that is not one of its choices back to its default */
    void Normalise( void );

    /** Whether a change from 'other' needs the endpoint to be made anew: the switch, the transport or the port */
    bool NeedsRestart( const CWorkbenchAgentAccessSettings& other ) const;

    bool operator==( const CWorkbenchAgentAccessSettings& other ) const;
    bool operator!=( const CWorkbenchAgentAccessSettings& other ) const;

    /** Writes the child SectionName of the section */
    void Save( CORE::CDataNode& section ) const;

    /** Reads the child SectionName of the section; what it does not hold keeps its value */
    void Load( const CORE::CDataNode& section );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H ? */
