/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CPACKDELTAPLANNER_H
#define GUCEF_PATCHER_CPACKDELTAPLANNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEPACK_H
#include "gucefPATCHER_CReleasePack.h"
#define GUCEF_PATCHER_CRELEASEPACK_H
#endif /* GUCEF_PATCHER_CRELEASEPACK_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASETTINGS_H
#include "gucefPATCHER_CPackDeltaSettings.h"
#define GUCEF_PATCHER_CPACKDELTASETTINGS_H
#endif /* GUCEF_PATCHER_CPACKDELTASETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The decision whether a pack is brought to the version of a release by a chain of deltas or by fetching the base
 *  (notes of the delta packs, section 12.4): a pure function in the shape of CReleasePlanner. The same inputs give the
 *  same decision: no I/O, no clock, no threads, and the order of the links in the manifest does not matter.
 *
 *  The base is the full pack of the release, which every manifest that has a pack lists as a file. The chain is the
 *  cheapest route, by the bytes of its links, from the version that is installed to the version of the release, over the
 *  links that have not failed before (the excluded blobs), with at most maxChainLength links. Among routes of equal
 *  bytes the one with fewer links wins, and then the one whose blob digests come first, so the choice is the same on
 *  every machine.
 *
 *  The chain is taken when the bytes that it fetches are at most maxChainPercentOfBase percent of the stored size of the
 *  base. What applying a link costs locally (a rewrite of the pack) is what the percentage stands for: the planner
 *  counts what is downloaded.
 */
class GUCEF_PATCHER_EXPORT_CPP CPackDeltaPlanner
{
    public:

    enum TAction
    {
        ACTION_FETCH_BASE = 0   ,   /**< the base is fetched like any file: nothing is done for the pack */
        ACTION_APPLY_CHAIN      ,   /**< the links of the decision are applied in order to the installed pack */
        ACTION_ALREADY_CURRENT      /**< the installed pack is the version of the release; if its bytes differ the base is fetched all the same */
    };

    enum TReason
    {
        REASON_NONE = 0             ,
        REASON_CHAIN_CHEAPER        ,   /**< APPLY_CHAIN: the chain fetches less than the base by the policy */
        REASON_ALREADY_CURRENT      ,   /**< the installed version is the version of the release */
        REASON_DISABLED             ,   /**< the policy does not use deltas */
        REASON_NO_STRATEGY          ,   /**< no strategy of the kind is registered */
        REASON_NO_INSTALLED_VERSION ,   /**< there is no installed pack, or the strategy could not tell its version */
        REASON_NO_ROUTE             ,   /**< no chain of links leads from the installed version to the version of the release */
        REASON_ROUTE_EXCLUDED       ,   /**< a route exists, but only over links that failed before */
        REASON_CHAIN_TOO_LONG       ,   /**< a route exists, but it needs more links than the policy allows */
        REASON_BASE_TOO_SMALL       ,   /**< the base is below the minimum size: not worth a chain */
        REASON_CHAIN_NOT_CHEAPER        /**< the chain fetches more than the policy allows against the base */
    };

    /** What the decision is made from */
    class GUCEF_PATCHER_EXPORT_CPP CInput
    {
        public:

        const CReleasePack* pack;                   /**< the pack of the target release; GUCEF_NULL gives FETCH_BASE with NO_ROUTE */
        UInt64 baseStoredBytes;                     /**< the stored size of the file entry of the target: what fetching the base transfers */
        CORE::CString installedVersion;             /**< the version of the installed pack as the strategy found it; empty when there is none */
        bool strategyAvailable;                     /**< a strategy of the kind of the pack is registered */
        CPackDeltaSettings settings;
        CORE::CString::StringSet excludedBlobs;     /**< blobs of links that failed in this process: they are not routed over */

        CInput( void );
        CInput( const CInput& src );
        ~CInput();
        CInput& operator=( const CInput& src );
    };

    /** What was decided */
    class GUCEF_PATCHER_EXPORT_CPP CDecision
    {
        public:

        TAction action;
        TReason reason;
        TReleasePackDeltaVector chain;              /**< APPLY_CHAIN: the links in the order they are applied */
        UInt64 chainBytes;                          /**< what fetching the chain transfers; also set when the chain was not taken and one exists */
        UInt64 baseBytes;                           /**< what fetching the base transfers */

        CDecision( void );
        CDecision( const CDecision& src );
        ~CDecision();
        CDecision& operator=( const CDecision& src );
        bool operator==( const CDecision& other ) const;

        /** Bytes that the decision saves against the base: zero unless the chain is taken */
        UInt64 GetSavedBytes( void ) const;
    };

    /** The decision; always fills in the result */
    static void Plan( const CInput& input, CDecision& decision );

    static const char* ActionToString( TAction action );
    static const char* ReasonToString( TReason reason );

    private:

    CPackDeltaPlanner( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPACKDELTAPLANNER_H ? */
