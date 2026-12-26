/*
 *  gucefVECTORGFX: the live states of a board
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

#include "gucefVECTORGFX_CBoardStateTypeTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoardStateTypeTable::CBoardStateTypeTable( void )
    : m_common( GUCEF_NULL )
    , m_types()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardStateTypeTable::~CBoardStateTypeTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardStateTypeTable::SetCommon( const CBoardStateTypeTable* common )
{GUCEF_TRACE;

    m_common = common;
}

/*-------------------------------------------------------------------------*/

void
CBoardStateTypeTable::Register( const CBoardStateType& type )
{GUCEF_TRACE;

    m_types.push_back( type );
}

/*-------------------------------------------------------------------------*/

const CBoardStateType*
CBoardStateTypeTable::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=m_types.size(); i>0; --i )
        if ( m_types[ i-1 ].GetId() == id )
            return &m_types[ i-1 ];
    return GUCEF_NULL != m_common ? m_common->Find( id ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
