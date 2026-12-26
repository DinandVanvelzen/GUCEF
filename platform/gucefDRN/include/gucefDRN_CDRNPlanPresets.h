/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNPLANPRESETS_H
#define GUCEF_DRN_CDRNPLANPRESETS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNPLANVALUES_H
#include "gucefDRN_CDRNPlanValues.h"
#define GUCEF_DRN_CDRNPLANVALUES_H
#endif /* GUCEF_DRN_CDRNPLANVALUES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Named configurations: a machinery with matching values
 *
 *      action          latency, small unreliable messages repeated
 *      largeworld      balanced, relevance asked 4 times a second of the grids that have it
 *      lockstep        latency, small unreliable messages (the inputs) repeated
 *      turnbased       balanced, grids 5 times a second, long timeouts
 *      distribution    throughput, large first flight
 *      datacenter      throughput, controller "fixed" for a rate the application gives. Datagrams keep the
 *                      size every network passes; maxPacketSize raises it where all of the network does more
 *      mobile          balanced, fewer wake-ups, longer timeouts
 */
class GUCEF_DRN_EXPORT_CPP CDRNPlanPresets
{
    public:

    /**
     *  @param machinery the name of the machinery of the preset
     *  @param values merged with the values of the preset, with the origin PRESET
     *  @return false when there is no preset of this name
     */
    static bool Get( const CORE::CString& name, CORE::CString& machinery, CDRNPlanValues& values );

    static void GetNames( CORE::CString::StringVector& names );

    /**
     *  The times of loss recovery a machinery has unless a setting says otherwise: minRetransmitTimeoutUs,
     *  maxProbeIntervalUs, probeFromOldest and steadyProbingUs, with the origin DEFAULT. An application's machinery gets those of "balanced"
     */
    static void GetRecoveryDefaults( const CORE::CString& machinery, CDRNPlanValues& values );

    private:

    CDRNPlanPresets( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPLANPRESETS_H ? */
