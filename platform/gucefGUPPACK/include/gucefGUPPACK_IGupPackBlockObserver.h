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

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#define GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H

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
 *  Sees the blocks that a builder makes, in the order of their block index, right before the builder writes them.
 *  The delta generator uses it to learn the identity and the stored bytes of the blocks of content that has no pack yet.
 *  The call is made on the thread that adds entries to the builder.
 */
class GUCEF_GUPPACK_EXPORT_CPP IGupPackBlockObserver
{
    public:

    virtual ~IGupPackBlockObserver() {}

    /**
     *  @param blockIndex the position of the block in the block table of the pack that is built
     *  @param blockId the SHA-256 of the stored bytes
     *  @param storedBytes the bytes as they are written: compressed or raw, sealed when the pack is encrypted
     *  @param plainSize the size of the block after decryption and decompression
     *  @param codecIdx the row of the codec table of the builder, 0xFFFF when stored raw
     *  @return false to end the build
     */
    virtual bool OnBlock( UInt32 blockIndex       ,
                          const UInt8* blockId32  ,
                          const void* storedBytes ,
                          UInt32 storedSize       ,
                          UInt32 plainSize        ,
                          UInt16 codecIdx         ,
                          UInt16 cipherIdx        ,
                          UInt16 keyIdx           ,
                          UInt32 flags            ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H ? */
