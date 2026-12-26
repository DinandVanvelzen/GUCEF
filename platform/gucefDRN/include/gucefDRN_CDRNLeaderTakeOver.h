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

#ifndef GUCEF_DRN_CDRNLEADERTAKEOVER_H
#define GUCEF_DRN_CDRNLEADERTAKEOVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERCHECK_H
#include "gucefDRN_CDRNLeaderCheck.h"
#define GUCEF_DRN_CDRNLEADERCHECK_H
#endif /* GUCEF_DRN_CDRNLEADERCHECK_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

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
 *  The winner of a round takes over: message TAKEOVER
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderTakeOver
{
    public:

    UInt32 m_term;
    UInt32 m_rosterVersion;
    UInt32 m_peerId;                          /**< of the sender */
    UInt8 m_digest[ DRN_LEADER_DIGEST_SIZE ]; /**< of the aggregate that made it the winner */
    UInt64 m_sessionTime;                     /**< in microseconds, as the winner knows it */
    TDRNLeaderCheckVector m_checks;           /**< the CHECKs it has */

    CDRNLeaderTakeOver( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERTAKEOVER_H ? */
