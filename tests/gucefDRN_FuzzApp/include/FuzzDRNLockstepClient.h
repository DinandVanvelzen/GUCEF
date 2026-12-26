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
#define GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** A simulation without state: what a member of a lockstep run needs */
class CFuzzDRNLockstepClient : public DRN::CIDRNLockstepClient
{
    public:

    virtual bool BeginLockstepRun( const DRN::CDRNLockstepRunInfo& runInfo ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SimulateLockstepTick( const DRN::CDRNLockstepTurn& turn, UInt32 tickInTurn ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetLockstepStateHash( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SaveLockstepState( CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadLockstepState( const CORE::CDynamicBuffer& state ) GUCEF_VIRTUAL_OVERRIDE;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLOCKSTEPCLIENT_H ? */
