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

#ifndef GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H
#define GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The string table of a pack or of a delta pack as it is written (pack format section 4.6): strings and parameter
 *  blocks that are addressed by their byte offset in the pool.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackStringPool
{
    public:

    CGupPackStringPool( void );
    ~CGupPackStringPool();

    /** the offset of the string, which is added when the pool does not have it */
    UInt32 AddString( const CORE::CString& value );

    /** adds a parameter block (pack format section 4.7) and gives its offset and size; no parameters give 0xFFFFFFFF and size 0 */
    UInt32 AddParams( const CORE::CString::StringMap& params, UInt32& paramsSize );

    /** the bytes of the string table */
    const CORE::CDynamicBuffer& GetBuffer( void ) const;

    private:

    CGupPackStringPool( const CGupPackStringPool& src );
    CGupPackStringPool& operator=( const CGupPackStringPool& src );

    private:

    CORE::CDynamicBuffer m_buffer;
    GUCEF::map< CORE::CString, UInt32 > m_offsets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H ? */
