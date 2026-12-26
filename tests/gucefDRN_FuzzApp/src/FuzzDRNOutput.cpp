/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
 *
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#include "FuzzDRNOutput.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNOUTPUT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNOutput::CFuzzDRNOutput( void )
    : m_bytes()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::Clear( void )
{GUCEF_TRACE;

    m_bytes.clear();
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::WriteByte( UInt8 value )
{GUCEF_TRACE;

    m_bytes.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::WriteUInt16( UInt16 value )
{GUCEF_TRACE;

    WriteByte( (UInt8) value );
    WriteByte( (UInt8) ( value >> 8 ) );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::WriteUInt32( UInt32 value )
{GUCEF_TRACE;

    WriteUInt16( (UInt16) value );
    WriteUInt16( (UInt16) ( value >> 16 ) );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::WriteBlock( const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( size > 0xFFFF )
        size = 0xFFFF;
    WriteUInt16( (UInt16) size );
    WriteRest( data, size );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNOutput::WriteRest( const void* data, UInt32 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    if ( size > 0 )
        m_bytes.insert( m_bytes.end(), bytes, bytes + size );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CFuzzDRNOutput::GetData( void ) const
{GUCEF_TRACE;

    return m_bytes.empty() ? GUCEF_NULL : &m_bytes[ 0 ];
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNOutput::GetSize( void ) const
{GUCEF_TRACE;

    return (UInt32) m_bytes.size();
}

}; /* namespace DRNFUZZ */
