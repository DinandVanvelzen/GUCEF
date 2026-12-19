/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginUSD_CUsdValueRep.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt64 IsArrayBit = ( (UInt64) 1 ) << 63;
static const UInt64 IsInlinedBit = ( (UInt64) 1 ) << 62;
static const UInt64 IsCompressedBit = ( (UInt64) 1 ) << 61;
static const UInt64 IsArrayEditBit = ( (UInt64) 1 ) << 60;
static const UInt64 PayloadMask = ( ( (UInt64) 1 ) << 48 ) - 1;

/*-------------------------------------------------------------------------*/

CUsdValueRep::CUsdValueRep( void )
    : m_bits( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdValueRep::CUsdValueRep( UInt64 bits )
    : m_bits( bits )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdValueRep::CUsdValueRep( UInt32 type, bool isInlined, bool isArray, UInt64 payload )
    : m_bits( ( isArray ? IsArrayBit : 0 ) | ( isInlined ? IsInlinedBit : 0 ) | ( ( (UInt64) ( type & 0xFF ) ) << 48 ) | ( payload & PayloadMask ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CUsdValueRep::GetBits( void ) const
{GUCEF_TRACE;

    return m_bits;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::IsArray( void ) const
{GUCEF_TRACE;

    return 0 != ( m_bits & IsArrayBit );
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::IsInlined( void ) const
{GUCEF_TRACE;

    return 0 != ( m_bits & IsInlinedBit );
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::IsCompressed( void ) const
{GUCEF_TRACE;

    return 0 != ( m_bits & IsCompressedBit );
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::IsArrayEdit( void ) const
{GUCEF_TRACE;

    return 0 != ( m_bits & IsArrayEditBit );
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValueRep::GetType( void ) const
{GUCEF_TRACE;

    return (UInt32) ( ( m_bits >> 48 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

UInt64
CUsdValueRep::GetPayload( void ) const
{GUCEF_TRACE;

    return m_bits & PayloadMask;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdValueRep::GetInlinedBits( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_bits & 0xFFFFFFFFULL );
}

/*-------------------------------------------------------------------------*/

void
CUsdValueRep::SetIsCompressed( void )
{GUCEF_TRACE;

    m_bits |= IsCompressedBit;
}

/*-------------------------------------------------------------------------*/

void
CUsdValueRep::SetIsArrayEdit( void )
{GUCEF_TRACE;

    m_bits |= IsArrayEditBit;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::operator==( const CUsdValueRep& other ) const
{GUCEF_TRACE;

    return m_bits == other.m_bits;
}

/*-------------------------------------------------------------------------*/

bool
CUsdValueRep::operator<( const CUsdValueRep& other ) const
{GUCEF_TRACE;

    return m_bits < other.m_bits;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
