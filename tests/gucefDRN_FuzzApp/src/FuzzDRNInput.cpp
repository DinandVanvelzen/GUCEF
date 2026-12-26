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

#include <string.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H
#include "FuzzDRNInput.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNINPUT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

CFuzzDRNInput::CFuzzDRNInput( const UInt8* data, UInt32 size )
    : m_data( data )
    , m_size( size )
    , m_pos( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CFuzzDRNInput::IsAtEnd( void ) const
{GUCEF_TRACE;

    return m_pos >= m_size;
}

/*-------------------------------------------------------------------------*/

UInt8
CFuzzDRNInput::ReadByte( void )
{GUCEF_TRACE;

    return m_pos < m_size ? m_data[ m_pos++ ] : (UInt8) 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CFuzzDRNInput::ReadUInt16( void )
{GUCEF_TRACE;

    UInt32 low = ReadByte();
    UInt32 high = ReadByte();
    return (UInt16) ( low | ( high << 8 ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNInput::ReadUInt32( void )
{GUCEF_TRACE;

    UInt32 low = ReadUInt16();
    UInt32 high = ReadUInt16();
    return low | ( high << 16 );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CFuzzDRNInput::ReadBlock( UInt32& size )
{GUCEF_TRACE;

    size = ReadUInt16();
    if ( size > m_size - m_pos )
        size = m_size - m_pos;
    const UInt8* block = m_data + m_pos;
    m_pos += size;
    return block;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CFuzzDRNInput::ReadRest( UInt32& size )
{GUCEF_TRACE;

    size = m_size - m_pos;
    const UInt8* block = m_data + m_pos;
    m_pos = m_size;
    return block;
}

}; /* namespace DRNFUZZ */
