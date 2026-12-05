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

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUEWRITETOOL_H
#define GUCEF_ASSETSTORE_CASSETCATALOGUEWRITETOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#include "gucefASSETSTORE_CAssetToolBase.h"
#define GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLBASE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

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
 *  The previewed writes of the catalogue (group "catalog") and of the clip harvest (group "anim"):
 *
 *  - pack_metadata_set: UpdatePackMetadata() of the pack as GetPack() gives it with the title, description and tags of
 *    the arguments, at the catalogue revision the caller read (a refusal of the service with "conflict" is the code
 *    conflict);
 *  - asset_tags_set: SetAssetTags(); a service that does not list the operation is answered unsupported with its text;
 *  - harvest_decide: the pipeline operation harvest_decide, previewed with RunPipelineQuery() and applied with
 *    ApplyPipelineChange(), as the agent ("mcp:<subject>");
 *  - location_relocate: RelocateLocation() to a VFS root;
 *  - pack_remove: RemovePack(); the preview names the pack, its counts and the revisions of its assets.
 *
 *  Without apply a tool answers the current and the new state with a single-use change token kept by the tool set
 *  (bound to the principal and the arguments); the apply needs the token. pack_remove and location_relocate are always
 *  confirmed by the owner (a form), whatever confirmWrites says; without a form they are refused unless the exposure
 *  sets unattendedPublish. The others follow confirmWrites. Every apply takes one of the hourly writes of the principal.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetCatalogueWriteTool : public CAssetToolBase
{
    public:

    /** The assets of a pack whose revisions pack_remove counts in its preview */
    static const UInt32 MaxAssetsCounted = 200;

    CAssetCatalogueWriteTool( CAssetToolContext& context, const CORE::CString& name );

    virtual ~CAssetCatalogueWriteTool() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the tool is always confirmed by the owner, whatever confirmWrites says */
    static bool IsAlwaysConfirmed( const CORE::CString& toolName );

    protected:

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context      ,
                                            const CORE::CDataNode& arguments      ,
                                            COM::CMcpToolResult& result           ,
                                            COM::CMcpInputRequired& inputRequired ,
                                            SCallState& state                     ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The preview of the tool: 'document' for the caller, 'what' the text of the confirmation; false with the error result */
    bool Preview( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what,
                  COM::CMcpToolResult& result );

    /** The write; false with the error result */
    bool Apply( const COM::CMcpPrincipal& principal, const CORE::CString& commandId, const CORE::CDataNode& arguments, CORE::CDataNode& document,
                COM::CMcpToolResult& result );

    bool PreviewPackMetadata( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result );
    bool PreviewAssetTags( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result );
    bool PreviewPackRemoval( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result );
    bool PreviewRelocation( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result );
    bool PreviewHarvestDecision( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, CORE::CDataNode& document,
                                 CORE::CString& what, COM::CMcpToolResult& result );

    /** The request of harvest_decide from the arguments */
    void BuildHarvestRequest( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, bool apply, CAssetPipelineRequest& request ) const;

    /** Whether the service carries the operation out; false with the error result */
    bool CheckOperation( const CORE::CString& operation, COM::CMcpToolResult& result );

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

#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUEWRITETOOL_H ? */
