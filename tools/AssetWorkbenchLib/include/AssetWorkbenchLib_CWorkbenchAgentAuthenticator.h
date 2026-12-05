/*
 *  AssetWorkbenchLib: the authenticator of the agent access over HTTP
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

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
 *  The "static-bearer" authenticator with the product name of the User-Agent field of an accepted request as the scope
 *  UserAgentScopePrefix + name of its principal. A client of the 2025-11-25 era names itself only in initialize, which the
 *  stateless transport cannot keep for its later requests: the name of this scope stands in for it. It is what the client
 *  says about itself and is never used for a decision.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentAuthenticator : public WEB::CIMcpHttpAuthenticator
{
    public:

    static const CORE::CString AuthenticatorName;       /**< "workbench-agent" */
    static const CORE::CString UserAgentScopePrefix;    /**< "user-agent:" */

    CWorkbenchAgentAuthenticator( void );

    virtual ~CWorkbenchAgentAuthenticator() GUCEF_VIRTUAL_OVERRIDE;

    void SetTokenFile( const CORE::CString& tokenFile );

    void SetTokenLabel( const CORE::CString& label );

    /** The product of a User-Agent field: up to the first '/' or space, letters, digits, '.', '_' and '-', at most 64 */
    static CORE::CString GetProductName( const CORE::CString& userAgent );

    virtual const CORE::CString& GetAuthenticatorName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Prepare( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Authenticate( const WEB::CHttpRequestData& request ,
                               COM::CMcpPrincipal& principal        ,
                               WEB::CHttpResponseData& challenge    ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& cfg ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& cfg ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchAgentAuthenticator( const CWorkbenchAgentAuthenticator& src );
    CWorkbenchAgentAuthenticator& operator=( const CWorkbenchAgentAuthenticator& src );

    WEB::CMcpStaticBearerAuthenticator m_bearer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTAUTHENTICATOR_H ? */
