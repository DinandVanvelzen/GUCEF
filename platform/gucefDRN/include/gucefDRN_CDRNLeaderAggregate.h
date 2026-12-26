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

#ifndef GUCEF_DRN_CDRNLEADERAGGREGATE_H
#define GUCEF_DRN_CDRNLEADERAGGREGATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERVIEW_H
#include "gucefDRN_CDRNLeaderView.h"
#define GUCEF_DRN_CDRNLEADERVIEW_H
#endif /* GUCEF_DRN_CDRNLEADERVIEW_H ? */

#ifndef GUCEF_DRN_CDRNLEADERPARTICIPANT_H
#include "gucefDRN_CDRNLeaderParticipant.h"
#define GUCEF_DRN_CDRNLEADERPARTICIPANT_H
#endif /* GUCEF_DRN_CDRNLEADERPARTICIPANT_H ? */

#ifndef GUCEF_DRN_CDRNRUNOFFRESULT_H
#include "gucefDRN_CDRNRunoffResult.h"
#define GUCEF_DRN_CDRNRUNOFFRESULT_H
#endif /* GUCEF_DRN_CDRNRUNOFFRESULT_H ? */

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
 *  The set of lists and numbers that counts in an election round, with the result: message AGGREGATE. Everybody can
 *  compute the result again from it
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderAggregate
{
    public:

    UInt32 m_term;
    UInt32 m_rosterVersion;
    UInt32 m_peerId;                          /**< of the aggregator */
    TDRNLeaderViewVector m_views;             /**< every VIEW a ballot names */
    TDRNLeaderParticipantVector m_participants;  /**< in ascending order of peer id */
    CDRNRunoffResult m_result;

    CDRNLeaderAggregate( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );

    /** SHA-256 over the encoding. It is not a part of the encoding: who reads an aggregate computes it */
    void GetDigest( UInt8* digest ) const;

    /** The sum of the numbers of all participants, which decides ties */
    UInt64 GetSumOfNumbers( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERAGGREGATE_H ? */
