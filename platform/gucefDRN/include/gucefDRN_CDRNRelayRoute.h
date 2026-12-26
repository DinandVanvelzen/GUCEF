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

#ifndef GUCEF_DRN_CDRNRELAYROUTE_H
#define GUCEF_DRN_CDRNRELAYROUTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNRELAYROUTESETTINGS_H
#include "gucefDRN_CDRNRelayRouteSettings.h"
#define GUCEF_DRN_CDRNRELAYROUTESETTINGS_H
#endif /* GUCEF_DRN_CDRNRELAYROUTESETTINGS_H ? */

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
 *  Which of several relays a pair of nodes uses: the one with the lowest ping from the one end to the other, changed
 *  only for a clear gain or when it fails. Figures and the time go in, the choice comes out. No network, no clock.
 *  The same input gives the same choice; of equal paths the one with the lowest id is taken.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayRoute
{
    public:

    CDRNRelayRoute( void );

    ~CDRNRelayRoute();

    void SetSettings( const CDRNRelayRouteSettings& settings );

    /**
     *  What is known of a path, a relay both ends are bound at. A path in use that is not usable any more has failed: the
     *  next Update() takes another one and holds this one back, as after OnPathFailed()
     *  @param pathId       from 1, given by the caller
     *  @param ownPingUs    0 while it is not measured
     *  @param otherPingUs  0 while the other end did not tell
     *  @param samples      of both pings, the lower number
     */
    void SetPath( UInt32 pathId, UInt32 ownPingUs, UInt32 otherPingUs, UInt32 samples, bool isUsable );

    /** Forgets a path, its failures included */
    void RemovePath( UInt32 pathId );

    /** The relay is gone, silent or loses too much */
    void OnPathFailed( UInt32 pathId, UInt64 nowMs );

    /**
     *  Takes the choice of the other end, or the path a link was made over. False for a path that is not known or cannot be
     *  used. A path that was held back for a failure is not any more
     */
    bool SetChoice( UInt32 pathId, UInt64 nowMs );

    /**
     *  @param onlyFailures no change for a better ping (during an election)
     *  @param pathId       receives the choice, 0 when no path can be used
     *  @return true when the choice changed
     */
    bool Update( UInt64 nowMs, bool onlyFailures, UInt32& pathId );

    UInt32 GetPath( void ) const;

    /** Whether there is a path besides the given one that can be used and is not held back for a failure */
    bool HasOtherPath( UInt32 pathId, UInt64 nowMs ) const;

    /** From one end to the other over the path, 0 while it is not known */
    UInt32 GetCumulativePingUs( UInt32 pathId ) const;

    private:

    class CPath
    {
        public:

        UInt32 pathId;
        UInt32 ownPingUs;
        UInt32 otherPingUs;
        UInt32 samples;
        bool isUsable;
        bool wasUsable;                 /**< at the last Update() */
        UInt32 failures;
        bool isHeldBack;                /**< it failed and did not work long enough since */
        UInt64 worksSinceMs;            /**< of a path that is held back and usable */
        bool isBetter;                  /**< by the gain asked for, in every look since betterSinceMs */
        UInt64 betterSinceMs;

        CPath( void );

        bool IsMeasured( void ) const;
        UInt64 GetPingUs( void ) const;
    };

    typedef GUCEF::vector< CPath > TPathVector;

    CDRNRelayRoute( const CDRNRelayRoute& src );
    CDRNRelayRoute& operator=( const CDRNRelayRoute& src );

    CPath* FindPath( UInt32 pathId );
    const CPath* FindPath( UInt32 pathId ) const;
    UInt64 GetHoldMs( const CPath& path ) const;
    void Fail( CPath& path, UInt64 nowMs );
    const CPath* FindNearest( bool heldBackToo ) const;
    static bool IsNearer( const CPath& path, const CPath& other );
    bool Choose( UInt32 pathId, UInt64 nowMs );
    void ForgetGains( void );

    CDRNRelayRouteSettings m_settings;
    UInt32 m_pathId;
    TPathVector m_paths;
    bool m_isFirstChoiceDone;           /**< between relays whose pings were known */
    bool m_hasChanged;
    UInt64 m_lastChangeMs;
    bool m_hasLooked;
    UInt64 m_lastLookMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRELAYROUTE_H ? */
