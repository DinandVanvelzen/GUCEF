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

#ifndef GUCEF_DRN_CDRNRECEIVEGROUPS_H
#define GUCEF_DRN_CDRNRECEIVEGROUPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  Brings the reliable messages of a lane in order per group: a message that comes too early is held back until the ones
 *  before it are there. The order holds within a group only, so that a lost packet of one group does not hold up another.
 *  A lane without groups is group 0; one object per lane.
 *
 *  Use: Take() for a message that arrived. With RESULT_DELIVER the caller hands it over, and then the held ones that
 *  TakeNext() gives until it returns false.
 *
 *  Once warm nothing allocates: the memory of held messages is used again.
 */
class GUCEF_DRN_EXPORT_CPP CDRNReceiveGroups
{
    public:

    /** The lane of messages with an ordering group, for nodes that announced DRN_FEATURE_ORDERING_GROUPS */
    static const UInt8 GroupLane = 4;

    enum TResult
    {
        RESULT_DELIVER      ,   /**< it is the next one of its group */
        RESULT_HELD         ,   /**< too early, a copy is kept */
        RESULT_DUPLICATE    ,   /**< it was there before */
        RESULT_WINDOW_FULL  ,   /**< beyond the window of its group: its packet must not be acknowledged */
        RESULT_LIMIT            /**< more groups or more held bytes than allowed: the peer does not keep to the limits */
    };

    CDRNReceiveGroups( void );

    ~CDRNReceiveGroups();

    /**
     *  Closes every group
     *  @param window messages of one group held at most, a power of 2: that of the sender
     *  @param maxGroups 0 = no limit
     *  @param maxHeldBytes of all groups together, 0 = no limit
     */
    void Reset( UInt32 window, UInt32 maxGroups, UInt32 maxHeldBytes );

    /** What Take() would say, without taking it: a packet is taken whole or not at all */
    TResult Check( UInt32 group, UInt32 laneSequence, UInt32 payloadSize ) const;

    TResult Take( UInt32 group, const CDRNMessageView& message );

    /** The next held message of the group whose turn it is; its payload is valid until the next call of this object */
    bool TakeNext( UInt32 group, CDRNMessageView& message );

    /** Forgets a group and what it holds */
    void CloseGroup( UInt32 group );

    UInt32 GetGroupCount( void ) const;

    UInt32 GetHeldBytes( void ) const;

    private:

    class CHeldMessage
    {
        public:
        CDRNMessageView view;               /**< its payload is in the buffer */
        CORE::CDynamicBuffer payload;

        CHeldMessage( void );
    };

    class CGroup
    {
        public:
        UInt32 next;                            /**< the message whose turn it is */
        GUCEF::vector< CHeldMessage* > held;    /**< by number, the size is the window; made when first needed. NULL = not held */

        CGroup( void );
    };

    typedef GUCEF::map< UInt32, CGroup* > TGroupMap;

    CDRNReceiveGroups( const CDRNReceiveGroups& src );
    CDRNReceiveGroups& operator=( const CDRNReceiveGroups& src );

    void Clear( void );
    void DeleteGroup( CGroup* group );
    CGroup* FindGroup( UInt32 group ) const;

    /** Doubles the number of messages there is memory for, so that a link that gets busier soon stops allocating */
    void AddFreeMessages( void );

    TGroupMap m_groups;
    GUCEF::vector< CHeldMessage* > m_free;      /**< used again, by any group; has room for all of them */
    UInt32 m_messageCount;                      /**< held and free */
    UInt32 m_window;
    UInt32 m_maxGroups;
    UInt32 m_maxHeldBytes;
    UInt32 m_heldBytes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRECEIVEGROUPS_H ? */
