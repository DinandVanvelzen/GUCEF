/*
 *  GucefLogServiceClientPlugin: Plugin that sends the log output of a process to the Logging service
 *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H
#include "GucefLogServiceLib_CLogSvcClient.h"
#define GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H
#endif /* GUCEF_LOGSERVICELIB_CLOGSVCCLIENT_H ? */

#include "GucefLogServiceClientPlugin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LOGSERVICECLIENTPLUGIN {

/*--------------------------------------------------------------------------*/

using namespace LOGSERVICELIB;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CLogSvcClient, MT::CMutex > TLogSvcClientPtr;

static TLogSvcClientPtr g_svcClient;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
ParseParams( const int argc                 ,
             const char* argv[]             ,
             CORE::CValueList& keyValueList )
{GUCEF_TRACE;

    keyValueList.DeleteAll();

    // Every argument is a key=value pair, or several of them with the ' symbol between them
    for ( int i=0; i<argc; ++i )
        keyValueList.SetMultiple( CORE::CString( argv[ i ] ), '\'' );
}

/*--------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX 
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    // Make sure our dependencies are initialized
    CORE::CCoreGlobal::Instance();
    COMCORE::CComCoreGlobal::Instance();
    
    // Parse the plugin parameters
    CORE::CValueList keyValueList;
    ParseParams( argc, argv, keyValueList );

    CORE::CString addressOfService = keyValueList.GetValueAlways( "logServiceAddress" );
    if ( 0 == addressOfService.Length() )
    {
        // Connecting to localhost is the default
        addressOfService = "localhost";
    }
    
    CORE::UInt16 logServicePort = 43557;
    CORE::CVariant value;
    if ( keyValueList.TryGetValue( "logServicePort", value ) )
    {
        logServicePort = value.AsUInt16( logServicePort );
    }

    bool blockingConnect = true;
    if ( keyValueList.TryGetValue( "blockingConnect", value ) )
    {
        blockingConnect = value.AsBool( blockingConnect );
    }

    if ( g_svcClient.IsNULL() )
    {
        g_svcClient = TLogSvcClientPtr( GUCEF_NEW CLogSvcClient() );
    }

    if ( keyValueList.TryGetValue( "logApplicationName", value ) )
    {
        g_svcClient->SetApplicationName( value.AsString() );
    }

    g_svcClient->ConnectTo( addressOfService, logServicePort, blockingConnect );

    // The client is a task that sends what it is given: without it running nothing leaves this process
    if ( !g_svcClient->IsRunning() &&
         !CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->StartTaskWithConsumer( g_svcClient, GUCEF_NULL ).HasAFuture() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "GucefLogServiceClientPlugin: Failed to start the task that sends the log messages" );
        g_svcClient.Unlink();
        return 0;
    }

    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( g_svcClient.GetPointerAlways() );
    
    return 1;
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX 
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( g_svcClient.IsNULL() )
        return;

    // No new messages, then the task sends what it still has and ends
    CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( g_svcClient.GetPointerAlways() );
    CORE::CCoreGlobal::Instance()->GetTaskManager().GetThreadPool()->RequestTaskToStop( g_svcClient->GetCurrentTaskId(), true );
    g_svcClient->Close();
    g_svcClient.Unlink();
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX 
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    versionInfo->major = 1; 
    versionInfo->minor = 0;
    versionInfo->patch = 0;
    versionInfo->release = 0;
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX 
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;
    
    return "Copyright (C) 2010.  Dinand Vanvelzen, Released under LGPLv2 or later";
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX 
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Generic GUCEF plugin for communication with the GUCEF Log service";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LOGSERVICECLIENTPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
