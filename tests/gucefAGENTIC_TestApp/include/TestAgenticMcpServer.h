/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

#ifndef GUCEF_AGENTIC_TESTAPP_TESTAGENTICMCPSERVER_H
#define GUCEF_AGENTIC_TESTAPP_TESTAGENTICMCPSERVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace AGENTICTEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CCountingTool;

/**
 *  An MCP server on 127.0.0.1 that wants a bearer token, with a tool that only reads (build_status) and one that
 *  changes something (start_build). It runs on a thread of its own
 */
class CTestMcpServer : public GUCEF::MT::CActiveObject
{
    public:

    CTestMcpServer( void );
    virtual ~CTestMcpServer();

    bool Start( void );

    /** http://127.0.0.1:<port>/mcp */
    GUCEF::CORE::CString GetUrl( void ) const;

    /** The file with a token: the one of the server unless another is given */
    GUCEF::CORE::CString WriteTokenFile( const char* token = GUCEF_NULL ) const;

    GUCEF::COM::CMcpClientPtr CreateClient( const char* token = GUCEF_NULL ) const;

    GUCEF::UInt32 GetStatusCalls( void ) const;
    GUCEF::UInt32 GetStartCalls( void ) const;

    virtual const GUCEF::MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CTestMcpServer( const CTestMcpServer& src );
    CTestMcpServer& operator=( const CTestMcpServer& src );

    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::COM::CMcpServer* m_server;
    GUCEF::COM::CIMcpTransportPtr m_transport;
    CCountingTool* m_status;
    CCountingTool* m_start;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTICTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_TESTAPP_TESTAGENTICMCPSERVER_H ? */
