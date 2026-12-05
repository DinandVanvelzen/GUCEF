/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CMCPPROTOCOLREVISION_2025_11_25_H
#define GUCEF_COM_CMCPPROTOCOLREVISION_2025_11_25_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CIMCPPROTOCOLREVISION_H
#include "gucefCOM_CIMcpProtocolRevision.h"
#define GUCEF_COM_CIMCPPROTOCOLREVISION_H
#endif /* GUCEF_COM_CIMCPPROTOCOLREVISION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Revision 2025-11-25: an initialize request negotiates version and capabilities, which on a stream channel make a
 *  session. Over a transport that carries one request at a time there is no session.
 */
class GUCEF_COM_PUBLIC_CPP CMcpProtocolRevision_2025_11_25 : public CIMcpProtocolRevision
{
    public:

    CMcpProtocolRevision_2025_11_25( void );

    virtual ~CMcpProtocolRevision_2025_11_25() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EMcpProtocolEra GetEra( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 ClaimRequest( const SJsonRpcRequest& request, const CORE::CString* metaVersion, bool channelInSession ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadRequestContext( CIMcpRevisionCall& call, const CORE::CDataNode* params, Int32& errorCode, CORE::CString& errorMessage ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HandleMethod( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasMethod( const CORE::CString& method ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsClientCapable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetClientHandshake( const CORE::CString& clientName, const CORE::CString& clientVersion, CORE::CString& method,
                                     CORE::CDataNode& params, CORE::CString& doneNotification ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 GetResourceNotFoundCode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsInputRequired( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CancelsExchangeRequestOnClose( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool TakesExchangeCancelNotification( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void HandleInitialize( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const;

    virtual void HandleSubscribe( CIMcpRevisionCall& call, const CORE::CDataNode* params, bool subscribe ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPPROTOCOLREVISION_2025_11_25_H ? */
