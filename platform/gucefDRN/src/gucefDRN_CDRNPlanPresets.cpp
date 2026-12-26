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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefDRN_CDRNPlanPresets.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A value of a preset: a struct for its aggregate initialisation */
struct SPresetValue
{
    const char* preset;
    TDRNPlanValue id;
    UInt32 value;
};

/** A row of the table of presets: a struct for its aggregate initialisation */
struct SPresetRow
{
    const char* name;
    const char* machinery;
    const char* controller;         /**< NULL = that of the machinery */
};

static const SPresetRow PresetRows[] =
{
    { "action"      , "latency"     , GUCEF_NULL },
    { "largeworld"  , "balanced"    , GUCEF_NULL },
    { "lockstep"    , "latency"     , GUCEF_NULL },
    { "turnbased"   , "balanced"    , GUCEF_NULL },
    { "distribution", "throughput"  , GUCEF_NULL },
    { "datacenter"  , "throughput"  , "fixed"    },
    { "mobile"      , "balanced"    , GUCEF_NULL }
};

static const SPresetValue PresetValues[] =
{
    { "action"      , DRN_PLANVALUE_REDUNDANCY              , 2         },
    { "largeworld"  , DRN_PLANVALUE_GRID_RELEVANCE_US       , 250000    },
    { "lockstep"    , DRN_PLANVALUE_REDUNDANCY              , 3         },
    { "turnbased"   , DRN_PLANVALUE_GRID_SEND_INTERVAL_US   , 200000    },
    { "turnbased"   , DRN_PLANVALUE_LINK_TIMEOUT_US         , 60000000  },
    { "turnbased"   , DRN_PLANVALUE_ECHO_INTERVAL_US        , 2000000   },
    { "turnbased"   , DRN_PLANVALUE_MAX_PROBE_INTERVAL_US   , 2000000   },
    { "distribution", DRN_PLANVALUE_INITIAL_PACKETS         , 32        },
    { "mobile"      , DRN_PLANVALUE_LINK_TIMEOUT_US         , 30000000  },
    { "mobile"      , DRN_PLANVALUE_ECHO_INTERVAL_US        , 2000000   },
    { "mobile"      , DRN_PLANVALUE_ACK_DELAY_US            , 20000     },
    { "mobile"      , DRN_PLANVALUE_MAX_PROBE_INTERVAL_US   , 2000000   }
};

/** The times of loss recovery per machinery: a struct for its aggregate initialisation; "balanced" first */
struct SRecoveryRow
{
    const char* machinery;
    UInt32 minRetransmitTimeoutUs;
    UInt32 maxProbeIntervalUs;
    bool probeFromOldest;
    UInt32 steadyProbingUs;
};

static const SRecoveryRow RecoveryRows[] =
{
    { "balanced"    , 50000 , 500000    , false , 0         },
    { "latency"     , 15000 , 250000    , true  , 2000000   },
    { "throughput"  , 50000 , 2000000   , false , 0         }
};

static const UInt32 PresetRowCount = sizeof( PresetRows ) / sizeof( PresetRows[ 0 ] );
static const UInt32 PresetValueCount = sizeof( PresetValues ) / sizeof( PresetValues[ 0 ] );
static const UInt32 RecoveryRowCount = sizeof( RecoveryRows ) / sizeof( RecoveryRows[ 0 ] );


bool
CDRNPlanPresets::Get( const CORE::CString& name, CORE::CString& machinery, CDRNPlanValues& values )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<PresetRowCount; ++i )
    {
        const SPresetRow& row = PresetRows[ i ];
        if ( !( name == row.name ) )
            continue;
        machinery = row.machinery;
        if ( GUCEF_NULL != row.controller )
            values.Set( DRN_PLANVALUE_CONTROLLER, CORE::CString( row.controller ), DRN_PLANORIGIN_PRESET );
        for ( UInt32 n=0; n<PresetValueCount; ++n )
            if ( name == PresetValues[ n ].preset )
                values.Set( PresetValues[ n ].id, PresetValues[ n ].value, DRN_PLANORIGIN_PRESET );
        return true;
    }
    return false;
}


void
CDRNPlanPresets::GetRecoveryDefaults( const CORE::CString& machinery, CDRNPlanValues& values )
{GUCEF_TRACE;

    UInt32 row = 0;
    for ( UInt32 i=0; i<RecoveryRowCount; ++i )
        if ( machinery == RecoveryRows[ i ].machinery )
            row = i;
    values.Set( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, RecoveryRows[ row ].minRetransmitTimeoutUs, DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, RecoveryRows[ row ].maxProbeIntervalUs, DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString( RecoveryRows[ row ].probeFromOldest ? "true" : "false" ), DRN_PLANORIGIN_DEFAULT );
    values.Set( DRN_PLANVALUE_STEADY_PROBING_US, RecoveryRows[ row ].steadyProbingUs, DRN_PLANORIGIN_DEFAULT );
}


void
CDRNPlanPresets::GetNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    for ( UInt32 i=0; i<PresetRowCount; ++i )
        names.push_back( PresetRows[ i ].name );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
