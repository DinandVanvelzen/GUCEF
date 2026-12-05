/*
 *  AssetStoreConverterHook: one capture process, run with a bound on its time and output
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#include "AssetStoreConverterHook_CCaptureProcess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureProcess::CCaptureProcess( void )
    : executable()
    , arguments()
    , workingDirectory()
    , environment()
    , timeoutInMs( 120000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCaptureProcess::EOutcome
CCaptureProcess::Run( const ASSETSTORE::CIAssetConversionObserver* observer, const MT::CTAtomic< UInt32 >* stop, Int32& exitCode ) const
{GUCEF_TRACE;

    exitCode = 0;
    CORE::CProcess process;
    process.SetIsolateFromParent( true );
    process.SetReplaceEnvironment( true );
    if ( CORE::CProcess::AreLimitsSupported() )
    {
        CORE::CProcess::SProcessLimits limits;
        limits.fileSizeInBytes = MaxOutputFileBytes;
        limits.cpuTimeInSecs = ( timeoutInMs / 1000 ) * 8 + 60;
        process.SetLimits( limits );
    }

    CORE::CProcess::TStringVector args( arguments.begin(), arguments.end() );
    CORE::CProcess::TStringMap variables;
    for ( TEnvironment::const_iterator i=environment.begin(); i!=environment.end(); ++i )
        variables[ (*i).first ] = (*i).second;

    if ( !process.Launch( executable, args, workingDirectory, variables, false ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CCaptureProcess: The capture program cannot be started: " << executable );
        return OUTCOME_NOT_STARTED;
    }
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CCaptureProcess: Started the capture process " << process.GetProcessId() );

    const UInt64 started = MT::PrecisionTickCount();
    const UInt64 resolution = MT::PrecisionTimerResolution();
    while ( !process.WaitForExit( 20, exitCode ) )
    {
        const bool cancelled = ( GUCEF_NULL != stop && 0 != stop->Load() ) || ( GUCEF_NULL != observer && observer->IsCancelRequested() );
        const bool late = 0 != resolution && ( MT::PrecisionTickCount() - started ) * 1000 / resolution >= timeoutInMs;
        if ( cancelled || late )
        {
            // nothing of a capture that is given up is wanted: it is ended at once
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CCaptureProcess: Ending the capture process " << process.GetProcessId() << ( cancelled ? ": cancelled" : ": it took longer than it may" ) );
            if ( !process.Terminate( false, 0 ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CCaptureProcess: The capture process " << process.GetProcessId() << " did not end" );
            return cancelled ? OUTCOME_CANCELLED : OUTCOME_TIMED_OUT;
        }
    }
    return OUTCOME_RAN;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
