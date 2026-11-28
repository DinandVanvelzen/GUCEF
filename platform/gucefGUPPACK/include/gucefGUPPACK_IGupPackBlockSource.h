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

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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
 *  Where the blocks of a version come from, found by their block id: the pack that a delta applies to, the blocks that
 *  the deltas of a chain carry, or the blocks that the content of a directory would make. A block id is the SHA-256 of
 *  the stored bytes of the block, so every provider of an id has the same bytes and it does not matter which one gives them.
 *  The block references of a delta pack are resolved through this interface, in the content streams of the library, in the
 *  block level updater and in the compaction.
 *  The implementations are usable from several threads once they are prepared.
 */
class GUCEF_GUPPACK_EXPORT_CPP IGupPackBlockSource
{
    public:

    virtual ~IGupPackBlockSource() {}

    /** whether the source can give the block */
    virtual bool HasBlock( const UInt8* blockId32 ) const = 0;

    /** the stored bytes of the block (sealed when the pack is encrypted), checked against the block id; false when the source cannot give them */
    virtual bool ReadStored( const UInt8* blockId32, CORE::CDynamicBuffer& stored ) = 0;

    /** the bytes of the block after decryption and decompression; false when the source cannot give them, or has no key */
    virtual bool ReadPlain( const UInt8* blockId32, CORE::CDynamicBuffer& plain ) = 0;

    /** why the last call failed */
    virtual const CORE::CString& GetErrorMessage( void ) const = 0;

    /** lets go of the files that the source reads, so that they can be replaced or removed (a source that holds none does nothing); the blocks cannot be read afterwards */
    virtual void ReleaseFiles( void ) {GUCEF_TRACE;}
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< IGupPackBlockSource, MT::CMutex > TGupPackBlockSourcePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */
