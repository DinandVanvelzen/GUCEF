/*
 *  AssetWorkbenchLib: the MCP tools of the workbench for its working copies: changes_list, changes_discard, revision_publish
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPUBLISHTOOL_H
#define ASSETWORKBENCHLIB_CWORKBENCHPUBLISHTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#include "AssetWorkbenchLib_CWorkbenchTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#include "AssetWorkbenchLib_CWorkbenchChangeSet.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCHANGESET_H ? */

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
 *  The tools of the group "publish" that a workbench host serves itself, in the place of those of the asset tools (which have
 *  no working copies), on the change set of the workbench (CWorkbenchChangeSet):
 *
 *  - changes_list: the working copies with changes, per asset its base revision, its state and the changed entries (kind,
 *    tier, target, change, size); a copy whose change set is with the service is asked about first. On the main thread;
 *  - changes_discard: undoes changes of one asset, always confirmed; on the main thread, where the open rig edit follows;
 *  - revision_publish: publishes the working copies (all with changes, or the assets named) with notes: a preview with the
 *    plan of the service and a single-use change token, then the apply with the token and the confirmation of the owner (or the
 *    token alone with unattendedPublish), one of maxPublishesPerDay. On the pool, where the service is asked;
 *  - changes_rebase: takes the current revision of an asset as the base of its working copy, the way out of a conflict of
 *    revision_publish: a preview with the files that stay, follow, go, and those the next publication replaces, and a change
 *    token, then the apply with the token and the confirmation (or the token alone with unattendedPublish). On the pool.
 *
 *  The author is the agent: caller "mcp:<subject>", machine, the client name of the session.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchPublishTool : public CWorkbenchTool
{
    public:

    CWorkbenchPublishTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name );

    virtual ~CWorkbenchPublishTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual EStep Run( CWorkbenchAutomation& automation          ,
                       const CORE::CDataNode& arguments          ,
                       SCall& call                               ,
                       bool lastTurn                             ,
                       COM::CMcpToolResult& result               ,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags ) GUCEF_VIRTUAL_OVERRIDE;

    /** The structured form of the working copies: one item per copy with its changes */
    static void DescribeCopies( const TAssetWorkingCopyVector& copies, UInt32 maxItems, CORE::CDataNode& items );

    protected:

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context      ,
                                            const CORE::CDataNode& arguments      ,
                                            COM::CMcpToolResult& result           ,
                                            COM::CMcpInputRequired& inputRequired ,
                                            SCallState& state                     ) GUCEF_VIRTUAL_OVERRIDE;

    /** changes_list: the copies that are publishing are asked about, on the pool */
    virtual bool Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COM::EMcpExecuteResult RunPublish( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result,
                                       COM::CMcpInputRequired& inputRequired );

    COM::EMcpExecuteResult RunRebase( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result,
                                      COM::CMcpInputRequired& inputRequired );

    /** Adds to the error of a conflict how it is resolved, when the caller is offered changes_rebase */
    void NameWayOutOfConflict( const CORE::CString& code, COM::CMcpToolResult& result ) const;

    /** Why an apply of the previewed publication would be refused now: a limit of the service or of the day; empty when not */
    CORE::CString GetApplyRefusal( const CWorkbenchChangeSet::SPublishResult& preview, const CORE::CString& subject ) const;

    /** The service paths of the copies of the assets the arguments name; false with the error result */
    bool SelectCopies( const CORE::CDataNode& arguments, CORE::CString::StringVector& servicePaths, COM::CMcpToolResult& result );

    /** The publication as the result of the tool */
    static void DescribePublication( const CWorkbenchChangeSet::SPublishResult& publication, CORE::CDataNode& document );

    /** The digest that binds a preview to its apply: the arguments without apply, changeToken and requestKey */
    static CORE::CString DigestOfChange( const CORE::CDataNode& arguments );

    CWorkbenchPublishTool( const CWorkbenchPublishTool& src );
    CWorkbenchPublishTool& operator=( const CWorkbenchPublishTool& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHPUBLISHTOOL_H ? */
