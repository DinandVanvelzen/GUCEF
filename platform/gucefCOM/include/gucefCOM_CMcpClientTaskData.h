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

#ifndef GUCEF_COM_CMCPCLIENTTASKDATA_H
#define GUCEF_COM_CMCPCLIENTTASKDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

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
 *  One asynchronous call of a CMcpClient: what to call and, once the task ran, its outcome. The task keeps the client
 *  alive (a shared pointer) until it ended. The future of the call gives this data, see CMcpClient::TryGetAsyncResult().
 */
class GUCEF_COM_PUBLIC_CPP CMcpClientTaskData : public CORE::CICloneable
{
    public:

    enum EOperation
    {
        OPERATION_NONE          ,
        OPERATION_LIST_TOOLS    ,
        OPERATION_CALL_TOOL     ,
        OPERATION_GET_TASK      ,
        OPERATION_CANCEL_TASK
    };

    EOperation operation;
    CMcpClientPtr client;
    CORE::CString name;                 /**< the tool name, or the task id */
    CORE::CDataNode arguments;          /**< the arguments of a tool call */
    bool done;                          /**< the call was made: 'result' holds its outcome */
    CMcpClientToolResult result;
    CORE::CDataNode tools;              /**< the tools of a tools/list */

    CMcpClientTaskData( void );

    CMcpClientTaskData( const CMcpClientTaskData& src );

    virtual ~CMcpClientTaskData() GUCEF_VIRTUAL_OVERRIDE;

    CMcpClientTaskData& operator=( const CMcpClientTaskData& src );

    /** Makes the call on the calling thread */
    void Run( void );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* CloneableTypeName( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPCLIENTTASKDATA_H ? */
