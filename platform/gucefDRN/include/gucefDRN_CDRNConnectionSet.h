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

#ifndef GUCEF_DRN_CDRNCONNECTIONSET_H
#define GUCEF_DRN_CDRNCONNECTIONSET_H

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
 *  Which of the connections to one member are open, and when to open and to close them. The session makes the links; this
 *  says when. One per member and direction of opening; "main" (index 0) is not handled here: it decides whether the member
 *  is there at all.
 */
class GUCEF_DRN_EXPORT_CPP CDRNConnectionSet
{
    public:

    enum TState
    {
        STATE_CLOSED    ,
        STATE_OPENING   ,
        STATE_OPEN      ,
        STATE_FAILED        /**< could not be opened; tried again when it is wanted after the time to retry */
    };

    /** How long after a failure before a connection is tried again */
    static const UInt32 RetryDelayMs = 1000;

    CDRNConnectionSet( void );

    ~CDRNConnectionSet();

    /** @param links the plans of the session, by index of the connection. The other side has to have the features of them, see SetSupported() */
    void Reset( UInt64 now, const TDRNLinkPlanVector& links );

    /** Without DRN_FEATURE_CONNECTIONS at the other side everything travels over "main" */
    void SetSupported( bool supported );

    /** The connection that carries what is meant for this one at present: itself when it is open, else 0 */
    UInt32 GetCarrier( UInt32 connection ) const;

    /** Something has to be sent or received over the connection */
    void OnWanted( UInt32 connection, UInt64 now );

    /** The next connection that has to be opened now, once each; it is STATE_OPENING then */
    bool TakeOpen( UInt64 now, UInt32& connection );

    void OnOpened( UInt32 connection, UInt64 now );

    /** Something was sent or received over it */
    void OnActivity( UInt32 connection, UInt64 now );

    /** It closed or could not be opened */
    void OnClosed( UInt32 connection, UInt64 now, bool failed );

    /** The next connection that was idle long enough to be closed, once each; it is STATE_CLOSED then */
    bool TakeClose( UInt64 now, UInt32& connection );

    TState GetState( UInt32 connection ) const;

    /** When TakeOpen() or TakeClose() have something to give at the latest, DRN_TIME_NEVER = nothing is due */
    UInt64 GetNextTime( void ) const;

    private:

    class CEntry
    {
        public:
        TState state;
        bool wanted;
        UInt64 closeAfterIdleUs;        /**< 0 = never */
        UInt64 lastActivity;
        UInt64 retryTime;

        CEntry( void );
    };

    typedef GUCEF::vector< CEntry > TEntryVector;

    CDRNConnectionSet( const CDRNConnectionSet& src );
    CDRNConnectionSet& operator=( const CDRNConnectionSet& src );

    TEntryVector m_entries;
    bool m_supported;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNCONNECTIONSET_H ? */
