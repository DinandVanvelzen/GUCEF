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

#ifndef GUCEF_DRN_CDRNLEADERLINKFIGURES_H
#define GUCEF_DRN_CDRNLEADERLINKFIGURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  What a node reports of one of its links, for the ranking
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderLinkFigures
{
    public:

    UInt32 m_peerId;                          /**< the other end */
    CORE::CString m_channelType;              /**< over a relay that of the own part of the way */
    bool m_isDirect;                          /**< not over a relay or through a member */
    bool m_isIncoming;                        /**< this node can be reached: it accepted the link on a listening port */
    bool m_isOtherReachable;                  /**< this node, which accepted the link, also got a connection to a listening port of the other end */
    bool m_hasSample;                         /**< the round trip time was measured */
    UInt32 m_rttUs;
    UInt32 m_varianceUs;
    UInt32 m_lossPermille;                    /**< lost of the last 256 packets of the other end */

    CDRNLeaderLinkFigures( void );

    bool operator==( const CDRNLeaderLinkFigures& other ) const;

    bool operator!=( const CDRNLeaderLinkFigures& other ) const;

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNLeaderLinkFigures > TDRNLeaderLinkFiguresVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERLINKFIGURES_H ? */
