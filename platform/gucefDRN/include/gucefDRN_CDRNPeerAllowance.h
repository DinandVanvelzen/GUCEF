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

#ifndef GUCEF_DRN_CDRNPEERALLOWANCE_H
#define GUCEF_DRN_CDRNPEERALLOWANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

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
 *  Keeps a sender below what its peer accepts: messages and bytes per second, and messages of which only a part arrived. A peer
 *  drops what is above these limits and closes the link when that goes on, so a sender that keeps to them is never closed for its
 *  speed. The limits are those of the plan (CDRNLinkPlan::peerMessagesPerSecond and further).
 *
 *  The peer lets a second worth of its limit arrive at once. Here it is half a second, and nine tenths of the limit after that: what
 *  the path holds up and gives all at once is still within the limits.
 *
 *  Nothing allocates. One thread at a time.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPeerAllowance
{
    public:

    CDRNPeerAllowance( void );

    ~CDRNPeerAllowance();

    void Reset( UInt64 now, const CDRNLinkPlan& plan );

    /** What the peer accepts of messages in parts, once more is known of it. What is under way keeps counting */
    void SetGroupLimits( const CDRNLinkPlan& plan );

    /** The peer takes one more packet */
    bool HasRoom( UInt64 now );

    /** When HasRoom() is true again if nothing is sent, 0 = it is */
    UInt64 GetNextTime( void ) const;

    /** @param messages those that are complete with this packet */
    void OnSent( UInt32 bytes, UInt32 messages );

    /**
     *  The peer takes another message that is cut into parts
     *  @param isOrdered on the lane that keeps the order: there the peer joins one after the other
     *  @param isFile files leave some for others
     */
    bool CanBegin( UInt32 payloadSize, UInt32 parts, bool isOrdered, bool isFile ) const;

    /** The first part leaves */
    void OnBegin( UInt32 payloadSize, UInt32 parts, bool isOrdered );

    /** All parts are acknowledged */
    void OnComplete( UInt32 payloadSize, UInt32 parts, bool isOrdered );

    /** Messages in parts that began and are not complete, of the lane that keeps the order */
    UInt32 GetOrderedGroupCount( void ) const { return m_orderedGroups; }

    private:

    class CBucket
    {
        public:

        UInt64 perSecond;       /**< 0 = no limit */
        Int64 tokens;
        UInt64 remainder;

        CBucket( void );
        void Reset( UInt32 limit );
        void Refill( UInt64 elapsedUs );
        UInt64 GetWait( void ) const;
    };

    CBucket m_messages;
    CBucket m_bytes;
    UInt64 m_time;
    UInt32 m_maxGroups;         /**< 0 = no limit */
    UInt64 m_maxGroupBytes;     /**< 0 = no limit */
    UInt32 m_groups;            /**< begun and not complete, of the lane without order */
    UInt32 m_orderedGroups;
    UInt64 m_groupBytes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPEERALLOWANCE_H ? */
