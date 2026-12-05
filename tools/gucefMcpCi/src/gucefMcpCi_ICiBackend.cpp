/*
 *  gucefMcpCi: MCP server that hands the build matrix of a repository to the lab CI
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefMcpCi_ICiBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpCi {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* ICiBackend::PublishedRefPrefix = "refs/remotes/published/";
const char* ICiBackend::PublishedHeadRef = "refs/ci/published-head";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

ICiBackend::~ICiBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
ICiBackend::Submit( const CCiDefinition& ci             ,
                    const CCiSnapshot& snapshot         ,
                    const CCiSubmitOptions& options     ,
                    GUCEF::CORE::CString& runId         ,
                    GUCEF::CORE::CString& error         )
{GUCEF_TRACE;

    return SendSnapshot( ci, snapshot, error ) && StartRun( ci, snapshot, options, runId, error );
}

/*-------------------------------------------------------------------------*/

bool
ICiBackend::ListRuns( const CCiDefinition& ci                     ,
                      GUCEF::UInt32 maxRuns                       ,
                      GUCEF::vector< CCiRunStatus >& runs         ,
                      GUCEF::CORE::CString& error                 )
{GUCEF_TRACE;

    runs.clear();
    error = "The backend " + GUCEF::CORE::CString( GetBackendName() ) + " cannot list runs";
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpCi */

/*-------------------------------------------------------------------------*/
