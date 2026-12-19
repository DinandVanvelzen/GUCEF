/*
 *  assetpluginBLEND: One block of a Blender file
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

#include "assetpluginBLEND_CBlendBlock.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendBlock::CBlendBlock( void )
    : m_oldAddress( 0 )
    , m_length( 0 )
    , m_sdnaIndex( 0 )
    , m_count( 0 )
    , m_dataOffset( 0 )
{GUCEF_TRACE;

    m_code[ 0 ] = m_code[ 1 ] = m_code[ 2 ] = m_code[ 3 ] = '\0';
}

/*-------------------------------------------------------------------------*/

CBlendBlock::CBlendBlock( const char* code, UInt64 oldAddress, UInt64 length, UInt32 sdnaIndex, UInt64 count, UInt64 dataOffset )
    : m_oldAddress( oldAddress )
    , m_length( length )
    , m_sdnaIndex( sdnaIndex )
    , m_count( count )
    , m_dataOffset( dataOffset )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_code[ i ] = code[ i ];
}

/*-------------------------------------------------------------------------*/

const char*
CBlendBlock::GetCode( void ) const
{GUCEF_TRACE;

    return m_code;
}

/*-------------------------------------------------------------------------*/

bool
CBlendBlock::HasCode( const char* code ) const
{GUCEF_TRACE;

    UInt32 i = 0;
    for ( ; i<4 && '\0' != code[ i ]; ++i )
        if ( m_code[ i ] != code[ i ] )
            return false;
    for ( ; i<4; ++i )
        if ( '\0' != m_code[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendBlock::IsIdBlock( void ) const
{GUCEF_TRACE;

    return '\0' != m_code[ 0 ] && '\0' != m_code[ 1 ] && '\0' == m_code[ 2 ] && '\0' == m_code[ 3 ];
}

/*-------------------------------------------------------------------------*/

UInt64 CBlendBlock::GetOldAddress( void ) const { GUCEF_TRACE; return m_oldAddress; }
UInt64 CBlendBlock::GetLength( void ) const { GUCEF_TRACE; return m_length; }
UInt32 CBlendBlock::GetSdnaIndex( void ) const { GUCEF_TRACE; return m_sdnaIndex; }
UInt64 CBlendBlock::GetCount( void ) const { GUCEF_TRACE; return m_count; }
UInt64 CBlendBlock::GetDataOffset( void ) const { GUCEF_TRACE; return m_dataOffset; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
