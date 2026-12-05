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

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H
#define GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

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
 *  Digests of the plain content of an entry, which is not the digest that the index holds (that is of the stored
 *  blocks, spec section 4.10): the entry is read to its end through the reader, so every block is decoded and, where
 *  the pack asks for it, verified. False when the content cannot be read to its end.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackEntryDigest
{
    public:

    /** SHA-256 of the plain content of the entry of the reader, into 32 bytes */
    static bool Sha256( const TGupPackReaderPtr& reader, UInt32 entryIndex, UInt8* digest32 );

    /** MD5 of the plain content of the entry of the reader, into 16 bytes; for the callers whose own interface asks for it */
    static bool Md5( const TGupPackReaderPtr& reader, UInt32 entryIndex, UInt8* digest16 );

    /** SHA-256 of what a stream gives from its position to its end; false when it cannot be read to its end */
    static bool Sha256( CORE::CIOAccess& stream, UInt8* digest32 );

    /** MD5 of what a stream gives from its position to its end */
    static bool Md5( CORE::CIOAccess& stream, UInt8* digest16 );

    private:

    CGupPackEntryDigest( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKENTRYDIGEST_H ? */
