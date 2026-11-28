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

#ifndef GUCEF_GUPPACK_SGUPPACKKEYSET_H
#define GUCEF_GUPPACK_SGUPPACKKEYSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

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

/** The keys that are derived from one content key (spec section 5.3), each for one purpose only */
struct GUCEF_GUPPACK_EXPORT_CPP SGupPackKeySet
{
    SGupPackKeySet( void );
    ~SGupPackKeySet();
    void Wipe( void );

    bool valid;
    UInt8 keyId[ 16 ];
    UInt8 contentDomainId[ 16 ];
    UInt32 keyGeneration;
    CORE::CString cipherTypeName;
    UInt8 blockKey[ 32 ];           /**< "blk-enc" */
    UInt8 blockSivKey[ 32 ];        /**< "blk-siv": the nonces of blocks and of sections */
    UInt8 sectionKey[ 32 ];         /**< "sec-enc" */
    UInt8 pathTagKey[ 32 ];         /**< "path-tag" */
    UInt8 digestKey[ 32 ];          /**< "entry-digest" */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_SGUPPACKKEYSET_H ? */
