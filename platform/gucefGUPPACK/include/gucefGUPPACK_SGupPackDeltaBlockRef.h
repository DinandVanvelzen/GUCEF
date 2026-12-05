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

#ifndef GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H
#define GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A row of the block reference table of a delta pack (spec section 14.9): one block of the content of an entry of the
 *  result. A plain record that mirrors the specification, as SGupPackBlock does.
 */
struct GUCEF_GUPPACK_EXPORT_CPP SGupPackDeltaBlockRef
{
    UInt8 blockId[ 32 ];        /**< SHA-256 of the stored bytes of the block */
    UInt32 plainSize;
    UInt32 flags;               /**< CGupPackDeltaFormat::BlockRefNew: the delta carries the block, else it is a block of the base */
    UInt32 index;               /**< the row of the new block table for a carried block, else the block index in the base pack, CGupPackDeltaFormat::NoBlock when not known */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H ? */
