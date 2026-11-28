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

#include <stdio.h>

#include "gucefGUPPACK_CGupPackNullOutput.h"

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

CGupPackNullOutput::CGupPackNullOutput( void )
    : CORE::CIOAccess()
    , m_pos( 0 )
    , m_size( 0 )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


CGupPackNullOutput::~CGupPackNullOutput()
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


void
CGupPackNullOutput::Open( void )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


void
CGupPackNullOutput::Close( void )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


bool
CGupPackNullOutput::Opened( void ) const
{GUCEF_TRACE;

    return true;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackNullOutput::Read( void* dest, UInt32 esize, UInt32 elements )
{GUCEF_TRACE;

    return 0;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackNullOutput::Write( const void* srcdata, UInt32 esize, UInt32 elements )
{GUCEF_TRACE;

    m_pos += (UInt64) esize * elements;
    if ( m_pos > m_size )
        m_size = m_pos;
    return elements;
}


/*-------------------------------------------------------------------------*/


UInt64
CGupPackNullOutput::Tell( void ) const
{GUCEF_TRACE;

    return m_pos;
}


/*-------------------------------------------------------------------------*/


Int32
CGupPackNullOutput::Seek( Int64 offset, Int32 origin )
{GUCEF_TRACE;

    Int64 target = 0;
    switch ( origin )
    {
        case SEEK_SET: target = offset; break;
        case SEEK_CUR: target = (Int64) m_pos + offset; break;
        case SEEK_END: target = (Int64) m_size + offset; break;
        default: return -1;
    }
    if ( target < 0 )
        return -1;
    m_pos = (UInt64) target;
    return 0;
}


/*-------------------------------------------------------------------------*/


char
CGupPackNullOutput::GetChar( void )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNullOutput::IsValid( void )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackNullOutput::Eof( void ) const
{GUCEF_TRACE;

    return true;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNullOutput::IsReadable( void ) const
{GUCEF_TRACE;

    return false;
}


/*-------------------------------------------------------------------------*/


bool
CGupPackNullOutput::IsWriteable( void ) const
{GUCEF_TRACE;

    return true;
}


/*-------------------------------------------------------------------------*/


void
CGupPackNullOutput::Flush( void )
{GUCEF_TRACE;

}


/*-------------------------------------------------------------------------*/


UInt64
CGupPackNullOutput::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}


/*-------------------------------------------------------------------------*/


CORE::CICloneable*
CGupPackNullOutput::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGupPackNullOutput( *this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
