/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include "TestDRNControlledMachinery.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

static CORE::CTFactory< DRN::CIDRNMachinery, CTControlledMachinery< DRN::CDRNBalancedMachinery >, MT::CMutex > g_balancedFactory;
static CORE::CTFactory< DRN::CIDRNMachinery, CTControlledMachinery< DRN::CDRNLatencyMachinery >, MT::CMutex > g_latencyFactory;
static CORE::CTFactory< DRN::CIDRNMachinery, CTControlledMachinery< DRN::CDRNThroughputMachinery >, MT::CMutex > g_throughputFactory;

/*-------------------------------------------------------------------------*/

void
RegisterControlledMachineries( void )
{GUCEF_TRACE;

    DRN::CDRNMachineryFactory& factory = DRN::CDRNGlobal::Instance()->GetMachineryFactory();
    factory.RegisterConcreteFactory( "controlled balanced", &g_balancedFactory );
    factory.RegisterConcreteFactory( "controlled latency", &g_latencyFactory );
    factory.RegisterConcreteFactory( "controlled throughput", &g_throughputFactory );
}

/*-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
