/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#include "gucefPATCHER_IUpdateHealthProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

IUpdateHealthProbe::IUpdateHealthProbe( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IUpdateHealthProbe::~IUpdateHealthProbe()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
IUpdateHealthProbe::Reset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
IUpdateHealthProbe::HealthToString( THealth health )
{GUCEF_TRACE;

    switch ( health )
    {
        case HEALTH_HEALTHY:    return "healthy";
        case HEALTH_UNHEALTHY:  return "unhealthy";
        case HEALTH_PENDING:    return "pending";
        default:                return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
