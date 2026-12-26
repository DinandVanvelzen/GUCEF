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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H
#include "FuzzDRNLockstepClient.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

bool
CFuzzDRNLockstepClient::BeginLockstepRun( const DRN::CDRNLockstepRunInfo& /* runInfo */ )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNLockstepClient::SimulateLockstepTick( const DRN::CDRNLockstepTurn& /* turn */, UInt32 /* tickInTurn */ )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt64
CFuzzDRNLockstepClient::GetLockstepStateHash( void )
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLockstepClient::SaveLockstepState( CORE::CDynamicBuffer& state )
{GUCEF_TRACE;

    state.SetDataSize( 0 );
    state.CopyFrom( 4, "none" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNLockstepClient::LoadLockstepState( const CORE::CDynamicBuffer& /* state */ )
{GUCEF_TRACE;

    return true;
}

}; /* namespace DRNFUZZ */
