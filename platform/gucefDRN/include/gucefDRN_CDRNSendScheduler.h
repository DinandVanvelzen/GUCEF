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

#ifndef GUCEF_DRN_CDRNSENDSCHEDULER_H
#define GUCEF_DRN_CDRNSENDSCHEDULER_H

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
 *  Decides which send class goes next. It knows of every class how large its next message is and nothing else; the queues
 *  belong to the caller.
 *
 *  For every packet: SetWaiting() for the classes whose queue changed, then SelectNext() and OnSent() in turn until
 *  nothing fits. A class whose values are written at the moment of sending (grid deltas) waits with the smallest message
 *  that is worth sending, and OnSent() tells what it became.
 *
 *  Control goes before all others. Interactive, state and background share by weight: of every class the bytes sent,
 *  divided by its weight, are counted, and the class that is furthest behind goes next among those whose message fits.
 *  So the shares hold whatever the sizes of the messages, a class whose message does not fit keeps its turn, and nobody
 *  starves. A class that had nothing waiting starts again where the others are, at most one packet ahead of them: a
 *  share that was not used is not saved up. Room that the class whose turn it is has no use for goes to one whose message
 *  fits; that puts it back by two packets of its share at most, however long it goes on.
 */
class GUCEF_DRN_EXPORT_CPP CDRNSendScheduler
{
    public:

    CDRNSendScheduler( void );

    /** Nothing waits, equal weights */
    void Reset( void );

    /** The share of a class on a full link, relative to the others; control has none, it goes first. 1 up to 65535 */
    void SetWeight( UInt32 sendClass, UInt32 weight );
    UInt32 GetWeight( UInt32 sendClass ) const;

    /** @param nextBytes the size of the next message of the class as it goes into the packet, 0 = nothing waits */
    void SetWaiting( UInt32 sendClass, UInt32 nextBytes );

    bool HasWaiting( void ) const;

    /**
     *  @param maxBytes room left in the packet
     *  @param sendClass the class whose next message goes into it, only set with true
     *  @return false when nothing waits that fits
     */
    bool SelectNext( UInt32 maxBytes, UInt32& sendClass );

    /** So many bytes of the class went into the packet; its share pays for them */
    void OnSent( UInt32 sendClass, UInt32 bytes );

    /** Bytes sent per class since Reset() */
    UInt64 GetBytesSent( UInt32 sendClass ) const;

    private:

    UInt32 m_weights[ DRN_SENDCLASS_COUNT ];
    UInt32 m_waiting[ DRN_SENDCLASS_COUNT ];
    UInt64 m_served[ DRN_SENDCLASS_COUNT ];     /**< bytes per weight, scaled: how far the class is */
    UInt64 m_bytesSent[ DRN_SENDCLASS_COUNT ];
    UInt64 m_position;                          /**< how far the class furthest behind was when something was sent last */
    UInt32 m_packetRoom;                        /**< the most room SelectNext() was given */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSENDSCHEDULER_H ? */
