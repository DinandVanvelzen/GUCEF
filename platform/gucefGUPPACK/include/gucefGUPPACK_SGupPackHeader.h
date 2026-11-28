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

#ifndef GUCEF_GUPPACK_SGUPPACKHEADER_H
#define GUCEF_GUPPACK_SGUPPACKHEADER_H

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

/** The header of a pack (spec section 3.2) */
struct SGupPackHeader
{
    UInt16 formatMajor;
    UInt16 formatMinor;
    UInt32 headerSize;
    UInt32 wordCount;               /**< 1 + extWordCount */
    UInt64 compat[ 4 ];
    UInt64 roCompat[ 4 ];
    UInt64 incompat[ 4 ];
    UInt8 packId[ 16 ];
    UInt8 titleId[ 16 ];
    UInt64 generation;
    UInt64 sectionTableOffset;
    UInt32 sectionCount;
    UInt32 sectionEntrySize;
    UInt8 blockAlignmentLog2;
    UInt8 viewGranularityLog2;
    UInt8 layout;
    UInt8 extWordCount;
    UInt64 localStateOffset;
    UInt64 localStateSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKHEADER_H ? */
