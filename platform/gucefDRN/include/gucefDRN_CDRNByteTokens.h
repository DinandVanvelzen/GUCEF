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

#ifndef GUCEF_DRN_CDRNBYTETOKENS_H
#define GUCEF_DRN_CDRNBYTETOKENS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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
 *  What may be sent under a limit of bytes per second. What is not used is saved up, for a tenth of a second at most (or
 *  for one interval of a slower sender). Unlike CORE::CRateLimiter it can be overdrawn, by one message at a time, so that
 *  a small budget does not break the data up into tiny messages; it works in node time and takes no lock.
 */
class GUCEF_DRN_EXPORT_CPP CDRNByteTokens
{
    public:

    CDRNByteTokens( void );

    /**
     *  Adds what the time since the last call allows. The first call fills it up.
     *  @param messageBudget the size of a whole message, at least this much can be saved up
     *  @param sendRateHz how often the sender sends, 0 = every tick
     *  @return how many bytes may be sent: 0 while it is overdrawn, otherwise at least a whole message
     */
    UInt32 Refill( UInt64 now, UInt32 bytesPerSecond, UInt32 messageBudget, UInt32 sendRateHz = 0 );

    /**
     *  Takes what was sent; does nothing before the first Refill(). It is never overdrawn by more than can be saved up,
     *  so that something large that is not held back, as a snapshot, does not silence what follows for long.
     */
    void Take( UInt32 bytes );

    private:

    Int64 m_available;
    UInt32 m_capacity;
    UInt64 m_lastRefill;                /**< 0 = never */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNBYTETOKENS_H ? */
