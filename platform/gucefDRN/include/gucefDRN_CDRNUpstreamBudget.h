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

#ifndef GUCEF_DRN_CDRNUPSTREAMBUDGET_H
#define GUCEF_DRN_CDRNUPSTREAMBUDGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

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
 *  Shares the line of a node among all its links: a limit for all of them together, divided by weight among the links that
 *  have something to send. A link that can use less than its share, see SetMaxRate(), gets what it can use and the others
 *  get the rest. Both take effect at once. One per node. Each link sends at the lower of its own rate and its share.
 *
 *  A call costs the same or grows with the logarithm of the number of links. Only AddLink() can allocate.
 */
class GUCEF_DRN_EXPORT_CPP CDRNUpstreamBudget
{
    public:

    CDRNUpstreamBudget( void );

    ~CDRNUpstreamBudget();

    /** Bytes per second of all links together, DRN_UNLIMITED = no limit, as is every limit of 2^36 and above */
    void SetLimit( UInt64 maxBytesPerSecond );
    UInt64 GetLimit( void ) const;

    /**
     *  @param weight 1 up to 65535
     *  @return the index for the other calls, used again after RemoveLink()
     */
    UInt32 AddLink( UInt32 weight );

    void RemoveLink( UInt32 link );

    /** Whether the link has anything to send, once per pass */
    void SetActive( UInt32 link, UInt64 now, bool active );

    /**
     *  What the link can send at the most, such as the rate of its path, not counting its share of the line.
     *  DRN_UNLIMITED, the value of a new link, = whatever it is given
     */
    void SetMaxRate( UInt32 link, UInt64 maxBytesPerSecond );

    /** What a link sent */
    void OnSent( UInt32 link, UInt64 now, UInt32 bytes );

    /**
     *  Bytes per second for this link, DRN_UNLIMITED = no limit. A link that is not active is told what it would get
     *  if it was. With a limit the active links together are never given more than it, except that no link that can
     *  send is given less than 1
     */
    UInt64 GetSendRate( UInt32 link, UInt64 now ) const;

    private:

    /** A link; the active ones with a rate of their own also form a search tree, ordered by rate per weight */
    class CLink
    {
        public:
        bool used;
        bool active;
        UInt32 weight;
        UInt64 maxRate;
        UInt32 left;                /**< in the tree; of a free entry: the next free one */
        UInt32 right;
        UInt64 treeRate;            /**< sum of maxRate of this entry and those below it */
        UInt64 treeWeight;          /**< sum of weight, the same way */

        CLink( void );
    };

    typedef GUCEF::vector< CLink > TLinkVector;

    CDRNUpstreamBudget( const CDRNUpstreamBudget& src );
    CDRNUpstreamBudget& operator=( const CDRNUpstreamBudget& src );

    bool IsInTree( const CLink& link ) const;
    bool IsBefore( UInt32 link, UInt32 other ) const;
    void UpdateSums( UInt32 link );
    void Split( UInt32 root, UInt32 link, UInt32& before, UInt32& after );
    UInt32 Merge( UInt32 before, UInt32 after );
    UInt32 Insert( UInt32 root, UInt32 link );
    UInt32 Remove( UInt32 root, UInt32 link );

    TLinkVector m_links;
    UInt64 m_maxBytesPerSecond;
    UInt64 m_activeWeight;
    UInt32 m_root;
    UInt32 m_firstFree;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNUPSTREAMBUDGET_H ? */
