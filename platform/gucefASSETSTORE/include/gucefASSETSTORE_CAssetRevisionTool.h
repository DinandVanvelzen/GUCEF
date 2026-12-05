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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONTOOL_H
#define GUCEF_ASSETSTORE_CASSETREVISIONTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#include "gucefASSETSTORE_CAssetToolBase.h"
#define GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLBASE_H ? */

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
 *  The publication tools (group "publish", off by default), on the revision operations of CIAssetStoreService only, so
 *  the in-process service and a remote one behave the same:
 *
 *  - revision_publish: the files of the new revisions are read from a folder below a writable root (sourceRooted), laid
 *    out as intermediate/<relativePath> and target/<targetId>/<relativePath>; their SHA-256 and sizes make the entries of
 *    PublishRevision(). The preview gives the plan of the service and a single-use change token that keeps the preview
 *    digest; the apply needs the token and the confirmation of the owner through a form (whatever confirmWrites says),
 *    or, with unattendedPublish in the exposure, the token alone. It takes one of maxPublishesPerDay, stages the content
 *    under its SHA-256 below the root (sourceVfsFolder of the request: the remote proxy uploads from there) and removes
 *    the staging afterwards;
 *  - revision_make_current: SetCurrentRevision() with the same preview, token, confirmation and quota;
 *  - asset_history: GetAssetRevisions(), notes as untrusted text;
 *  - revision_get: a revision of GetAssetRevisions() and, with an entry, a part of its content by GetRevisionFile(),
 *    withheld when the content gate withholds the asset;
 *  - changes_list, changes_discard: the working copies of a workbench session; this host has none and answers
 *    no-working-copy.
 *
 *  The request carries caller "mcp:<subject>", machine true and the client name the MCP client reported as authorClient,
 *  so the author of the set is the agent; the arguments cannot set them. A service that does not carry out an operation
 *  (CAssetServiceInfo::CanUseRevisionOperation(), a service too old for revisions) is answered unsupported with its text.
 *  Every write notes its facts for the audit (CAssetToolContext::AddAuditNote()).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionTool : public CAssetToolBase
{
    public:

    /** The largest file revision_publish reads into memory */
    static const UInt32 MaxFileBytes = 268435456;

    CAssetRevisionTool( CAssetToolContext& context, const CORE::CString& name );

    virtual ~CAssetRevisionTool() GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context      ,
                                            const CORE::CDataNode& arguments      ,
                                            COM::CMcpToolResult& result           ,
                                            COM::CMcpInputRequired& inputRequired ,
                                            SCallState& state                     ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** Whether the service carries out the operation; false with the error result */
    bool CheckOperation( const CORE::CString& operation, COM::CMcpToolResult& result );

    /** The request of revision_publish from the arguments and the files; 'stageFolder' non-empty: the content is copied there under its SHA-256 */
    bool BuildPublishRequest( const CORE::CDataNode& arguments, const CORE::CString& stageFolder, CAssetRevisionRequest& request,
                              CORE::CString& stageRoot, COM::CMcpToolResult& result );

    /** The request of revision_make_current from the arguments */
    bool BuildMakeCurrentRequest( const CORE::CDataNode& arguments, CAssetRevisionRequest& request, COM::CMcpToolResult& result );

    /** The error of a refused revision request: the problem code of the service as the code of the tool, with the conflicts */
    void SetRevisionError( COM::CMcpToolResult& result, TAssetStoreStatus status, const CAssetServiceDocument& answer );

    COM::EMcpExecuteResult RunWrite( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result,
                                     COM::CMcpInputRequired& inputRequired );

    COM::EMcpExecuteResult RunHistory( const CORE::CDataNode& arguments, COM::CMcpToolResult& result );

    COM::EMcpExecuteResult RunGet( const CORE::CDataNode& arguments, COM::CMcpToolResult& result );

    /** The digest that binds a preview to its apply: the arguments without apply, changeToken, requestKey */
    static CORE::CString DigestOfChange( const CORE::CDataNode& arguments );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONTOOL_H ? */
