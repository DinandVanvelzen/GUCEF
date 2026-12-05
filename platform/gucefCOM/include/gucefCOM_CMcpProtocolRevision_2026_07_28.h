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

#ifndef GUCEF_COM_CMCPPROTOCOLREVISION_2026_07_28_H
#define GUCEF_COM_CMCPPROTOCOLREVISION_2026_07_28_H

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
 *  Revision 2026-07-28: no handshake, every request carries protocol version, client identity and client capabilities
 *  in its _meta.
 */
class GUCEF_COM_PUBLIC_CPP CMcpProtocolRevision_2026_07_28 : public CIMcpProtocolRevision
{
    public:

    CMcpProtocolRevision_2026_07_28( void );

    virtual ~CMcpProtocolRevision_2026_07_28() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EMcpProtocolEra GetEra( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 ClaimRequest( const SJsonRpcRequest& request, const CORE::CString* metaVersion, bool channelInSession ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadRequestContext( CIMcpRevisionCall& call, const CORE::CDataNode* params, Int32& errorCode, CORE::CString& errorMessage ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetHeaderRules( const CORE::CString& method, CMcpHeaderRules& rules ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasMethod( const CORE::CString& method ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsClientCapable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void PrepareClientRequest( const CORE::CDataNode& meta, CORE::CDataNode& params, bool& routingHeaders ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void FinishResult( CORE::CDataNode& result, const CORE::CDataNode* serverInfo ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void AddCacheHints( CORE::CDataNode& result, UInt32 ttlMs, EMcpCacheScope scope ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Int32 GetResourceNotFoundCode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SupportsInputRequired( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CancelsExchangeRequestOnClose( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool TakesExchangeCancelNotification( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPPROTOCOLREVISION_2026_07_28_H ? */
