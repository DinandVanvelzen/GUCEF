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

#ifndef GUCEF_DRN_CDRNSENDGROUPS_H
#define GUCEF_DRN_CDRNSENDGROUPS_H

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
 *  The windows of the sending side of reliable messages: numbers the messages of a group and tells how far ahead of the
 *  oldest one that is not acknowledged a group may go. A lane without groups is group 0; one object per lane.
 */
class GUCEF_DRN_EXPORT_CPP CDRNSendGroups
{
    public:

    CDRNSendGroups( void );

    ~CDRNSendGroups();

    /**
     *  Closes every group
     *  @param window messages of one group on their way at most, a power of 2: that of the receiver
     */
    void Reset( UInt32 window );

    /** The number of the next message of the group. Numbers start at 0 and wrap at 2^32 */
    UInt32 TakeSequence( UInt32 group );

    /** Whether the message lies within the window of its group */
    bool MaySend( UInt32 group, UInt32 laneSequence ) const;

    /** The message arrived. @return false when that was known */
    bool OnAcknowledged( UInt32 group, UInt32 laneSequence );

    /** The oldest message not acknowledged, the next number when there is none */
    UInt32 GetOldest( UInt32 group ) const;

    /** Forgets a group; it starts at 0 again when it is used again, as the receiver's does */
    void CloseGroup( UInt32 group );

    UInt32 GetGroupCount( void ) const;

    private:

    class CGroup
    {
        public:
        UInt32 next;
        UInt32 oldest;
        GUCEF::vector< UInt8 > acknowledged;    /**< by number, the size is the window */

        CGroup( void );
    };

    typedef GUCEF::map< UInt32, CGroup* > TGroupMap;

    CDRNSendGroups( const CDRNSendGroups& src );
    CDRNSendGroups& operator=( const CDRNSendGroups& src );

    void Clear( void );
    CGroup* FindGroup( UInt32 group ) const;

    TGroupMap m_groups;
    UInt32 m_window;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSENDGROUPS_H ? */
