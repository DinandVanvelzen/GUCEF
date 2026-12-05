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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefGUPPACK_CGupPackStringPool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackStringPool::CGupPackStringPool( void )
    : m_buffer( true )
    , m_offsets()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackStringPool::~CGupPackStringPool()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackStringPool::AddString( const CORE::CString& value )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, UInt32 >::const_iterator i = m_offsets.find( value );
    if ( i != m_offsets.end() )
        return (*i).second;

    const UInt32 offset = m_buffer.GetDataSize();
    CGupPackFormat::PutU16( m_buffer, (UInt16) CGupPackFormat::ByteLength( value ) );
    CGupPackFormat::PutBytes( m_buffer, value.C_String(), CGupPackFormat::ByteLength( value ) );
    m_offsets[ value ] = offset;
    return offset;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackStringPool::AddParams( const CORE::CString::StringMap& params, UInt32& paramsSize )
{GUCEF_TRACE;

    paramsSize = 0;
    if ( params.empty() )
        return CGupPackFormat::NoOffset32;

    const UInt32 offset = m_buffer.GetDataSize();
    CGupPackFormat::PutU32( m_buffer, (UInt32) params.size() );
    for ( CORE::CString::StringMap::const_iterator i = params.begin(); i != params.end(); ++i )
    {
        CGupPackFormat::PutU16( m_buffer, (UInt16) CGupPackFormat::ByteLength( (*i).first ) );
        CGupPackFormat::PutBytes( m_buffer, (*i).first.C_String(), CGupPackFormat::ByteLength( (*i).first ) );
        CGupPackFormat::PutU32( m_buffer, CGupPackFormat::ByteLength( (*i).second ) );
        CGupPackFormat::PutBytes( m_buffer, (*i).second.C_String(), CGupPackFormat::ByteLength( (*i).second ) );
    }
    paramsSize = m_buffer.GetDataSize() - offset;
    return offset;
}


/*-------------------------------------------------------------------------*/


const CORE::CDynamicBuffer&
CGupPackStringPool::GetBuffer( void ) const
{GUCEF_TRACE;

    return m_buffer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
