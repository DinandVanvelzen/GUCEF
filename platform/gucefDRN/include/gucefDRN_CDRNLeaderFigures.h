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

#ifndef GUCEF_DRN_CDRNLEADERFIGURES_H
#define GUCEF_DRN_CDRNLEADERFIGURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERLINKFIGURES_H
#include "gucefDRN_CDRNLeaderLinkFigures.h"
#define GUCEF_DRN_CDRNLEADERLINKFIGURES_H
#endif /* GUCEF_DRN_CDRNLEADERLINKFIGURES_H ? */

#ifndef GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H
#include "gucefDRN_CIDRNLeaderFigureSource.h"
#define GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H
#endif /* GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H ? */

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
 *  What a node reports of itself, for the ranking. All figures are whole numbers
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderFigures
{
    public:

    UInt32 m_peerId;
    bool m_isEligible;                        /**< it can become leader */
    TDRNLeaderLinkFiguresVector m_links;
    UInt32 m_ramMiB;                          /**< physical memory; 0 = not known, as with the other figures of the machine */
    UInt32 m_cores;                           /**< logical processors */
    UInt32 m_slowMHz;                         /**< the highest clock of the slowest core */
    UInt32 m_fastMHz;                         /**< the highest clock of the fastest core */
    CIDRNLeaderFigureSource::TFigureMap m_added;  /**< of the application, 0 to 1000 each */

    CDRNLeaderFigures( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );

    /** The figures of the link with a member, NULL if there are none */
    const CDRNLeaderLinkFigures* FindLink( UInt32 toPeerId ) const;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNLeaderFigures > TDRNLeaderFiguresVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERFIGURES_H ? */
