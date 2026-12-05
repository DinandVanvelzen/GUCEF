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

#ifndef GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H
#define GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COM_CMCPREQUESTCONTEXT_H
#include "gucefCOM_CMcpRequestContext.h"
#define GUCEF_COM_CMCPREQUESTCONTEXT_H
#endif /* GUCEF_COM_CMCPREQUESTCONTEXT_H ? */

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
 *  A host that decides about the writes of the asset tools itself, for example with a person who sits at the program that
 *  serves them, instead of the form elicitation of the client. Set on the CAssetToolContext of the tool sets
 *  (SetConfirmation()); without one the tools behave as their settings and the client say.
 *
 *  Both questions are asked on the thread the call runs on. LATER ends the call as deferred: CAssetToolBase::Execute() then
 *  hands the call to Defer(), and the host runs it again (Execute() of the tool with the same request context and
 *  arguments) once it has the answer, which the question then gives, and completes the request context with the result.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CIAssetToolConfirmation
{
    public:

    enum EVerdict
    {
        VERDICT_ALLOW = 0   ,   /**< go on */
        VERDICT_REFUSE      ,   /**< end the call with the error 'code' and 'reason'; nothing is written */
        VERDICT_LATER           /**< not decided yet: the call is deferred */
    };

    CIAssetToolConfirmation( void );

    virtual ~CIAssetToolConfirmation();

    /** Asked before every call of a tool does its work: whether writes are held now. A call that only reads is allowed */
    virtual EVerdict Admit( const COM::CMcpRequestContext& context ,
                            const CORE::CString& toolName          ,
                            const CORE::CDataNode& arguments       ,
                            CORE::CString& code                    ,
                            CORE::CString& reason                  ) = 0;

    /** Asked by a tool before it applies the change described by 'what' */
    virtual EVerdict Confirm( const COM::CMcpRequestContext& context ,
                              const CORE::CString& toolName          ,
                              const CORE::CString& what              ,
                              CORE::CString& code                    ,
                              CORE::CString& reason                  ) = 0;

    /** Told of a call that ended as deferred; a call the host did not answer LATER is none of its business */
    virtual void Defer( const COM::CMcpRequestContextPtr& context ,
                        const CORE::CString& toolName             ,
                        const CORE::CDataNode& arguments          ) = 0;

    private:

    CIAssetToolConfirmation( const CIAssetToolConfirmation& src );              /**< not implemented */
    CIAssetToolConfirmation& operator=( const CIAssetToolConfirmation& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H ? */
