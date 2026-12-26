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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/**
 *  Bounds on the memory and the work one input may cost. With the address sanitizer every allocation between Begin() and
 *  End() is counted, without it the growth of the heap is looked at, where the C library tells it
 */
class CFuzzDRNGuard
{
    public:

    static const UInt64 DefaultMaxBytes = 64 * 1024 * 1024;
    static const UInt64 DefaultMaxAllocations = 300000;

    static void Install( void );

    static void SetLimits( UInt64 maxBytes, UInt64 maxAllocations );

    static void Begin( void );

    /** Fails when the input since Begin() went over a limit */
    static void End( const char* targetName );

    static UInt64 GetHighestBytes( void );
    static UInt64 GetHighestAllocations( void );

    private:

    CFuzzDRNGuard( void );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */
