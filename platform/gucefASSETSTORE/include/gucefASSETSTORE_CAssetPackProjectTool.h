/*
 *  gucefASSETSTORE: the operations on pack projects as tools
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

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#include "gucefASSETSTORE_CAssetToolBase.h"
#define GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLBASE_H ? */

namespace GUCEF { namespace COM { class CMcpInputRequired; class CMcpRequestContext; class CMcpToolResult; } }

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

class CAssetServiceDocument;
class CAssetToolContext;

/*-------------------------------------------------------------------------*/

/**
 *  The operations on pack projects as tools (CAssetPackProjectOperations): reads through
 *  CIAssetStoreService::RunPipelineQuery(), writes with a preview and a confirmation as CAssetPipelineChangeTool has
 *  them, builds as jobs of the job tools (CAssetJobStartTool). The converter hook of the service carries them out. No tool
 *  takes, gives or lists a secret.
 *
 *  An apply names the revision of its preview, which is what CAssetPipelineChangeTool has the change token for: a project that
 *  changed since refuses it. The tools of the read group write nothing: the arguments of the operations that write an answer
 *  to a file are not among theirs. The picture of a workflow comes as an image.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetPackProjectTool : public CAssetToolBase
{
    public:

    CAssetPackProjectTool( CAssetToolContext& context, const CORE::CString& name );

    virtual ~CAssetPackProjectTool() GUCEF_VIRTUAL_OVERRIDE;

    /** The input schema of the operation as the tool has it */
    static bool BuildToolInputSchema( const CORE::CString& operation, CORE::CDataNode& schema );

    /** The members of the answer of the operation, without what is in their entries */
    static bool BuildToolOutputSchema( const CORE::CString& operation, CORE::CDataNode& schema );

    /** Fails the call with the error of the service and the first problems of the document */
    static void SetProjectError( CAssetToolContext& context, TAssetStoreStatus status, const CAssetServiceDocument& answer, COM::CMcpToolResult& result );

    protected:

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired, SCallState& state ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAssetPackProjectTool( const CAssetPackProjectTool& src );              /**< not implemented */
    CAssetPackProjectTool& operator=( const CAssetPackProjectTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H ? */
