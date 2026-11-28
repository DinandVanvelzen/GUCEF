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

#ifndef GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H
#define GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H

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
 *  A row of the new block table of a delta pack (spec section 14.10): a block that the delta carries. A plain record
 *  that mirrors the specification.
 */
struct GUCEF_GUPPACK_EXPORT_CPP SGupPackDeltaNewBlock
{
    UInt8 blockId[ 32 ];        /**< SHA-256 of the stored bytes */
    UInt32 storedSize;
    UInt32 plainSize;
    UInt16 codecIdx;            /**< a row of the codec table of the delta, 0xFFFF when stored raw */
    UInt16 cipherIdx;           /**< 0xFFFF when not sealed */
    UInt16 keyIdx;
    UInt16 dictIdx;
    UInt32 flags;               /**< the block flags of the pack format */
    UInt64 dataOffset;          /**< where the stored bytes are, from the start of the data region */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H ? */
