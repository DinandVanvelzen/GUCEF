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

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#define GUCEF_DRN_DRNLINKTYPES_H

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A time that never comes: nothing is due. Times are microseconds of CDRNClock, given as an argument */
static const UInt64 DRN_TIME_NEVER                  = GUCEF_UINT64MAX;

/** A rate in bytes per second, or a number of bytes, that has no limit */
static const UInt64 DRN_UNLIMITED                   = GUCEF_UINT64MAX;

/** The index of nothing: a connection, subscriber or link that does not exist */
static const UInt32 DRN_INVALID_INDEX               = 0xFFFFFFFF;

/** What a link keeps sending however little the path carries, so that it never stalls: packets per round trip */
static const UInt32 DRN_MIN_PACKETS_PER_ROUND       = 2;

/*-------------------------------------------------------------------------*/

/** Who goes first when a link cannot send everything that waits */
enum TDRNSendClass
{
    DRN_SENDCLASS_CONTROL       = 0,    /**< link and session messages, lockstep: before all others. It has no shares: while more reliable messages of it wait than can leave, unreliable ones of it wait behind them */
    DRN_SENDCLASS_INTERACTIVE   = 1,    /**< RPC, reliable grid keys, application messages */
    DRN_SENDCLASS_STATE         = 2,    /**< grid deltas, streams */
    DRN_SENDCLASS_BACKGROUND    = 3,    /**< transfers of files and resources: a small share and what the others leave */

    DRN_SENDCLASS_COUNT         = 4
};

/*-------------------------------------------------------------------------*/

/** How the body of a grid delta is written, a choice per subscriber */
enum TDRNGridFormat
{
    DRN_GRIDFORMAT_VALUES       = 0,    /**< index, type and value per key: every node reads it */
    DRN_GRIDFORMAT_RUNS         = 1     /**< runs of neighbouring keys with bare values: nodes that announced DRN_FEATURE_GRID_RUNS, see CDRNGridRunCodec */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */
