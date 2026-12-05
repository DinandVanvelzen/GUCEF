/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_SGUPPACKLIMITS_H
#define GUCEF_GUPPACK_SGUPPACKLIMITS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The limits that a reader applies to a pack (spec section 7.7), the defaults are those of the specification */
struct SGupPackLimits
{
    SGupPackLimits( void )
        : maxEntries( 4194304 )
        , maxBlocks( 16777216 )
        , maxSectionPlainSize( (UInt64) 1024 * 1024 * 1024 )
        , maxSmallSectionSize( 1024 * 1024 )
        , maxIndexMemory( (UInt64) 2048 * 1024 * 1024 )
        , maxStreamEntrySize( (UInt64) 256 * 1024 * 1024 )
        , maxRecordSize( 4096 )
        , maxNestingDepth( 3 )
        , maxMountsPerTree( 4096 )
        , maxVolumes( 4096 )
    {}

    UInt32 maxEntries;
    UInt32 maxBlocks;
    UInt64 maxSectionPlainSize;
    UInt32 maxSmallSectionSize;     /**< SignedRoot and SignatureTable */
    UInt64 maxIndexMemory;          /**< all decoded sections of one pack together */
    UInt64 maxStreamEntrySize;
    UInt32 maxRecordSize;
    UInt32 maxNestingDepth;
    UInt32 maxMountsPerTree;
    UInt32 maxVolumes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKLIMITS_H ? */
