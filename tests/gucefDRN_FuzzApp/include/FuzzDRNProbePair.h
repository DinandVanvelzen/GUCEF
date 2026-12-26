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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Two members that look for a direct path to each other, with a key both have */
class CFuzzDRNProbePair
{
    public:

    CFuzzDRNProbePair( void );

    const DRN::CDRNEndpoint& GetAddress( UInt32 side ) const;

    /** Hands over every probe that is due */
    void Exchange( void );

    DRN::CDRNConnectivityChecker checkers[ 2 ];     /**< 0 is the controlling side */

    private:

    CFuzzDRNProbePair( const CFuzzDRNProbePair& src );
    CFuzzDRNProbePair& operator=( const CFuzzDRNProbePair& src );

    DRN::CDRNEndpoint m_addresses[ 2 ];
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H ? */
