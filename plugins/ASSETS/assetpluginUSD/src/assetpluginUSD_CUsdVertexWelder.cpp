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

#include <string.h>

#include "assetpluginUSD_CUsdVertexWelder.h"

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

CUsdVertexWelder::CUsdVertexWelder( UInt32 tupleSize )
    : m_tupleSize( tupleSize )
    , m_tuples()
    , m_next()
    , m_heads()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CUsdVertexWelder::Hash( const UInt32* tuple ) const
{GUCEF_TRACE;

    UInt64 hash = 1469598103934665603ULL;
    for ( UInt32 i=0; i<m_tupleSize; ++i )
    {
        hash ^= tuple[ i ];
        hash *= 1099511628211ULL;
    }
    return hash;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdVertexWelder::GetOrAdd( const UInt32* tuple, bool& added )
{GUCEF_TRACE;

    const UInt64 hash = Hash( tuple );
    GUCEF::map< UInt64, Int32 >::iterator head = m_heads.find( hash );
    Int32 candidate = head == m_heads.end() ? -1 : (*head).second;
    while ( candidate >= 0 )
    {
        if ( 0 == memcmp( &m_tuples[ (size_t) candidate * m_tupleSize ], tuple, m_tupleSize * sizeof( UInt32 ) ) )
        {
            added = false;
            return (UInt32) candidate;
        }
        candidate = m_next[ candidate ];
    }
    const Int32 index = (Int32) m_next.size();
    m_tuples.insert( m_tuples.end(), tuple, tuple + m_tupleSize );
    m_next.push_back( head == m_heads.end() ? -1 : (*head).second );
    m_heads[ hash ] = index;
    added = true;
    return (UInt32) index;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdVertexWelder::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_next.size();
}

/*-------------------------------------------------------------------------*/

const UInt32*
CUsdVertexWelder::GetTuple( UInt32 index ) const
{GUCEF_TRACE;

    return &m_tuples[ (size_t) index * m_tupleSize ];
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
