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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** What all targets share: a time of its own, the channel type "fuzz" and the pulse generator that drives the nodes */
class CFuzzDRNEnvironment
{
    public:

    static void Initialize( void );

    static UInt64 GetTime( void );

    static void AdvanceTime( UInt32 milliseconds );

    static CORE::PulseGeneratorPtr GetPulseGenerator( void );

    /**
     *  One cycle of the pulse generator of the nodes and one of the global one, where the task manager learns of the
     *  tasks that ended: without it they stay until the end of the process
     */
    static void Pulse( void );

    /** Whether the codec for the key agreement and the ciphers is there: encrypted links need it */
    static bool HasCrypto( void );

    private:

    CFuzzDRNEnvironment( void );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */
