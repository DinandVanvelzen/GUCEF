/*
 *  GUPPatchingService: headless updater of the products of a machine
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "GUPPatchingService_CHttpHealthProbe.h"
#include "GUPPatchingService_CHttpHealthProbeFactory.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
GetParam( const CORE::CString::StringMap& params, const char* name )
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = params.find( name );
    return i == params.end() ? CORE::CString::Empty : (*i).second;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHttpHealthProbeFactory::CHttpHealthProbeFactory( void )
    : PRODMAN::IUpdateHealthProbeFactory()
    , m_probes()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHttpHealthProbeFactory::~CHttpHealthProbeFactory()
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TProbeSet::iterator i = m_probes.begin(); i != m_probes.end(); ++i )
        GUCEF_DELETE (*i);
    m_probes.clear();
}

/*-------------------------------------------------------------------------*/

bool
CHttpHealthProbeFactory::ReadParameters( const PRODMAN::CUpdateTargetSettings& target, CORE::CString& url, Int32& expectedStatus,
                                         UInt32& timeoutMs, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    const CORE::CString who = "the external health check of the target \"" + target.id + "\" ";
    url = GetParam( target.healthParams, "url" );
    if ( url.IsNULLOrEmpty() )
    {
        error = who + "needs the parameter \"url\" (an http or https URL)";
        return false;
    }
    const CORE::CString lower = url.Lowercase();
    if ( !lower.StartsWith( "http://" ) && !lower.StartsWith( "https://" ) )
    {
        error = who + "has the url \"" + url + "\", which is not an http or https URL";
        return false;
    }

    expectedStatus = CHttpHealthProbe::DefaultExpectedStatus;
    const CORE::CString status = GetParam( target.healthParams, "expectedStatus" );
    if ( !status.IsNULLOrEmpty() )
    {
        expectedStatus = CORE::StringToInt32( status, -1 );
        if ( expectedStatus < 100 || expectedStatus > 599 )
        {
            error = who + "has the expectedStatus \"" + status + "\", which is not an HTTP status";
            return false;
        }
    }

    timeoutMs = CHttpHealthProbe::DefaultTimeoutMs;
    CORE::CString timeout = GetParam( target.healthParams, "timeout" );
    if ( timeout.IsNULLOrEmpty() )
        timeout = GetParam( target.healthParams, "timeoutMs" );
    if ( !timeout.IsNULLOrEmpty() )
    {
        timeoutMs = CORE::StringToUInt32( timeout, 0 );
        if ( 0 == timeoutMs || timeoutMs > 600000 )
        {
            error = who + "has the timeout \"" + timeout + "\": milliseconds from 1 to 600000";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHttpHealthProbeFactory::AreParametersValid( const PRODMAN::CUpdateTargetSettings& target, CORE::CString& error )
{GUCEF_TRACE;

    CORE::CString url;
    Int32 expectedStatus = 0;
    UInt32 timeoutMs = 0;
    return ReadParameters( target, url, expectedStatus, timeoutMs, error );
}

/*-------------------------------------------------------------------------*/

PATCHER::IUpdateHealthProbe*
CHttpHealthProbeFactory::CreateHealthProbe( const PRODMAN::CUpdateTargetSettings& target ,
                                            UInt64 applyStartUtcMs                       ,
                                            CORE::CString& error                         )
{GUCEF_TRACE;

    CORE::CString url;
    Int32 expectedStatus = 0;
    UInt32 timeoutMs = 0;
    if ( !ReadParameters( target, url, expectedStatus, timeoutMs, error ) )
        return GUCEF_NULL;

    CHttpHealthProbe* probe = GUCEF_NEW CHttpHealthProbe( url, expectedStatus, timeoutMs );
    MT::CScopeMutex lock( m_lock );
    m_probes.insert( probe );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GUPPatchingService: The health of \"" << target.id << "\" is judged by " << url << " answering " << expectedStatus );
    return probe;
}

/*-------------------------------------------------------------------------*/

void
CHttpHealthProbeFactory::DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        TProbeSet::iterator i = m_probes.find( probe );
        if ( i == m_probes.end() )
            return;
        m_probes.erase( i );
    }
    GUCEF_DELETE probe;
}

/*-------------------------------------------------------------------------*/

UInt32
CHttpHealthProbeFactory::GetLiveProbeCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_probes.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
