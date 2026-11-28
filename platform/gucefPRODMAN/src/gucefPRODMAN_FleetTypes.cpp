/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include "gucefPRODMAN_FleetTypes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* ForcePushPolicyNames[] = { "refuse", "accept" };
static const char* OrderKindNames[] = { "update", "verify", "repair" };
static const char* OrderModeNames[] = { "prepareOnly", "prepareAndApply" };
static const char* OrderStrategyNames[] = { "allAtOnce", "waves" };
static const char* OrderStatusNames[] = { "active", "haltedByOperator", "haltedByThreshold", "completed", "expired", "cancelled" };
static const char* NodeStateNames[] = { "pending", "preparing", "prepared", "applying", "verifying", "done", "refused",
                                        "skipped", "failed", "rolledBack", "aborted", "unreachable" };
static const char* CommandTypeNames[] = { "prepare", "apply", "abort" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The index of the name the text equals, ignoring case; -1 when there is none */
static Int32
FindName( const char** names, UInt32 count, const CORE::CString& text )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( text.Equals( names[ i ], false ) )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
NameOf( const char** names, UInt32 count, Int32 value )
{GUCEF_TRACE;

    if ( value < 0 || (UInt32) value >= count )
        return CORE::CString::Empty;
    return names[ value ];
}

/*-------------------------------------------------------------------------*/

#define GUCEF_PRODMAN_COUNTOF( a ) ( (UInt32) ( sizeof( a ) / sizeof( a[ 0 ] ) ) )

/*-------------------------------------------------------------------------*/

CORE::CString
FleetForcePushPolicyToString( TFleetForcePushPolicy policy )
{GUCEF_TRACE;

    return NameOf( ForcePushPolicyNames, GUCEF_PRODMAN_COUNTOF( ForcePushPolicyNames ), (Int32) policy );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetForcePushPolicy( const CORE::CString& text, TFleetForcePushPolicy& policy )
{GUCEF_TRACE;

    Int32 index = FindName( ForcePushPolicyNames, GUCEF_PRODMAN_COUNTOF( ForcePushPolicyNames ), text );
    if ( index < 0 )
        return false;
    policy = (TFleetForcePushPolicy) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetOrderKindToString( TFleetOrderKind kind )
{GUCEF_TRACE;

    return NameOf( OrderKindNames, GUCEF_PRODMAN_COUNTOF( OrderKindNames ), (Int32) kind );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetOrderKind( const CORE::CString& text, TFleetOrderKind& kind )
{GUCEF_TRACE;

    Int32 index = FindName( OrderKindNames, GUCEF_PRODMAN_COUNTOF( OrderKindNames ), text );
    if ( index < 0 )
        return false;
    kind = (TFleetOrderKind) index;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
FleetOrderKindBit( TFleetOrderKind kind )
{GUCEF_TRACE;

    if ( (UInt32) kind >= (UInt32) FLEETORDERKIND_COUNT )
        return 0;
    return (UInt32) 1 << (UInt32) kind;
}

/*-------------------------------------------------------------------------*/

UInt32
GetAllFleetOrderKindsMask( void )
{GUCEF_TRACE;

    return ( (UInt32) 1 << (UInt32) FLEETORDERKIND_COUNT ) - 1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetOrderModeToString( TFleetOrderMode mode )
{GUCEF_TRACE;

    return NameOf( OrderModeNames, GUCEF_PRODMAN_COUNTOF( OrderModeNames ), (Int32) mode );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetOrderMode( const CORE::CString& text, TFleetOrderMode& mode )
{GUCEF_TRACE;

    Int32 index = FindName( OrderModeNames, GUCEF_PRODMAN_COUNTOF( OrderModeNames ), text );
    if ( index < 0 )
        return false;
    mode = (TFleetOrderMode) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetOrderStrategyToString( TFleetOrderStrategy strategy )
{GUCEF_TRACE;

    return NameOf( OrderStrategyNames, GUCEF_PRODMAN_COUNTOF( OrderStrategyNames ), (Int32) strategy );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetOrderStrategy( const CORE::CString& text, TFleetOrderStrategy& strategy )
{GUCEF_TRACE;

    Int32 index = FindName( OrderStrategyNames, GUCEF_PRODMAN_COUNTOF( OrderStrategyNames ), text );
    if ( index < 0 )
        return false;
    strategy = (TFleetOrderStrategy) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetOrderStatusToString( TFleetOrderStatus status )
{GUCEF_TRACE;

    return NameOf( OrderStatusNames, GUCEF_PRODMAN_COUNTOF( OrderStatusNames ), (Int32) status );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetOrderStatus( const CORE::CString& text, TFleetOrderStatus& status )
{GUCEF_TRACE;

    Int32 index = FindName( OrderStatusNames, GUCEF_PRODMAN_COUNTOF( OrderStatusNames ), text );
    if ( index < 0 )
        return false;
    status = (TFleetOrderStatus) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetNodeStateToString( TFleetNodeState state )
{GUCEF_TRACE;

    return NameOf( NodeStateNames, GUCEF_PRODMAN_COUNTOF( NodeStateNames ), (Int32) state );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetNodeState( const CORE::CString& text, TFleetNodeState& state )
{GUCEF_TRACE;

    Int32 index = FindName( NodeStateNames, GUCEF_PRODMAN_COUNTOF( NodeStateNames ), text );
    if ( index < 0 )
        return false;
    state = (TFleetNodeState) index;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetCommandTypeToString( TFleetCommandType type )
{GUCEF_TRACE;

    return NameOf( CommandTypeNames, GUCEF_PRODMAN_COUNTOF( CommandTypeNames ), (Int32) type );
}

/*-------------------------------------------------------------------------*/

bool
TryParseFleetCommandType( const CORE::CString& text, TFleetCommandType& type )
{GUCEF_TRACE;

    Int32 index = FindName( CommandTypeNames, GUCEF_PRODMAN_COUNTOF( CommandTypeNames ), text );
    if ( index < 0 )
        return false;
    type = (TFleetCommandType) index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsFleetNodeStateTerminal( TFleetNodeState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case FLEETNODESTATE_DONE:
        case FLEETNODESTATE_REFUSED:
        case FLEETNODESTATE_SKIPPED:
        case FLEETNODESTATE_FAILED:
        case FLEETNODESTATE_ROLLED_BACK:
        case FLEETNODESTATE_ABORTED:
            return true;
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsFleetNodeStateReportable( TFleetNodeState state )
{GUCEF_TRACE;

    return state >= FLEETNODESTATE_PREPARING && state <= FLEETNODESTATE_ROLLED_BACK;
}

/*-------------------------------------------------------------------------*/

bool
IsFleetNodeStateFailure( TFleetNodeState state )
{GUCEF_TRACE;

    return FLEETNODESTATE_FAILED == state || FLEETNODESTATE_ROLLED_BACK == state;
}

/*-------------------------------------------------------------------------*/

bool
IsFleetOrderStatusOpen( TFleetOrderStatus status )
{GUCEF_TRACE;

    return FLEETORDERSTATUS_ACTIVE == status || FLEETORDERSTATUS_HALTED_BY_OPERATOR == status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
