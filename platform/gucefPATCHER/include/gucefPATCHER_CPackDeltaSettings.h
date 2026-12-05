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

#ifndef GUCEF_PATCHER_CPACKDELTASETTINGS_H
#define GUCEF_PATCHER_CPACKDELTASETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE { class CDataNode; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The policy of the engine for packs that can be updated by deltas (notes of the delta packs, section 12.9): whether to
 *  use deltas at all, the limits that the planner decides by (CPackDeltaPlanner), and the two moments at which the
 *  engine asks the strategy for work that is not an update. The configuration names are those of the members; a value
 *  that is not in the configuration keeps its default.
 *
 *  A repair never uses deltas, whatever these say: it exists to bring back the bytes of the release from the base.
 *  Plain data, no locks.
 */
class GUCEF_PATCHER_EXPORT_CPP CPackDeltaSettings : public CORE::CIConfigurable
{
    public:

    static const UInt32 DefaultMaxChainLength = 8;
    static const UInt32 DefaultMaxChainPercentOfBase = 90;
    static const UInt64 DefaultMinimumBaseBytes = 1048576;

    bool enabled;                       /**< use deltas where a strategy and a chain exist; default false */
    UInt32 maxChainLength;              /**< links applied one after the other, at least 1; default 8 */
    UInt32 maxChainPercentOfBase;       /**< the chain is taken when the bytes it fetches are at most this share of the base, 1 to 100; default 90 */
    UInt64 minimumBaseBytes;            /**< a base below this is always fetched; default 1 MiB */
    bool recoverAtStart;                /**< a job asks the strategy to recover the packs of the installed release first; default true */
    bool maintainAfterUpdate;           /**< after a committed update the engine asks the strategy whether maintenance (a compaction) is wanted, and has it done; default false */

    CPackDeltaSettings( void );
    CPackDeltaSettings( const CPackDeltaSettings& src );
    virtual ~CPackDeltaSettings();

    CPackDeltaSettings& operator=( const CPackDeltaSettings& src );
    bool operator==( const CPackDeltaSettings& other ) const;

    /** Whether the limits can be decided by; the first problem in words when not */
    bool IsValid( CORE::CString& problem ) const;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPACKDELTASETTINGS_H ? */
