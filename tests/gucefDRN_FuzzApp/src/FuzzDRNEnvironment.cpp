/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

UInt64 g_time = 1000000000;
bool g_isInitialized = false;
bool g_hasCrypto = false;
CORE::PulseGeneratorPtr g_pulseGenerator;

UInt64
GetFuzzTime( void )
{
    return g_time;
}

}; /* anonymous namespace */
/*-------------------------------------------------------------------------*/

void
CFuzzDRNEnvironment::Initialize( void )
{GUCEF_TRACE;

    if ( g_isInitialized )
        return;
    g_isInitialized = true;

    DRN::CDRNGlobal::Instance();
    DRN::CDRNClock::SetTimeSource( &GetFuzzTime );
    g_pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
    CFuzzDRNNetwork::RegisterFactories();

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/codecspluginMONOCYPHER", "fuzz", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/codecspluginMONOCYPHER_d", "fuzz", true );
    g_hasCrypto = DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsSignatureAvailable();
    if ( !g_hasCrypto )
        CFuzzDRNReport::Print( "note: no crypto codec plugin beside the program, the inputs for encrypted handshakes run without keys" );

    CFuzzDRNGuard::Install();
}
/*-------------------------------------------------------------------------*/

UInt64
CFuzzDRNEnvironment::GetTime( void )
{GUCEF_TRACE;

    return g_time;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNEnvironment::AdvanceTime( UInt32 milliseconds )
{GUCEF_TRACE;

    g_time += (UInt64) milliseconds * 1000;
}
/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CFuzzDRNEnvironment::GetPulseGenerator( void )
{GUCEF_TRACE;

    return g_pulseGenerator;
}
/*-------------------------------------------------------------------------*/

void
CFuzzDRNEnvironment::Pulse( void )
{GUCEF_TRACE;

    g_pulseGenerator->ForceDirectPulse();
    CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNEnvironment::HasCrypto( void )
{GUCEF_TRACE;

    return g_hasCrypto;
}

}; /* namespace DRNFUZZ */
