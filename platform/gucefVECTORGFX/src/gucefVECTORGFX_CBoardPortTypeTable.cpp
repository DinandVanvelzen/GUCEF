/*
 *  gucefVECTORGFX: the port types of a board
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

#include "gucefVECTORGFX_CBoardPortTypeTable.h"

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

CBoardPortTypeTable::CBoardPortTypeTable( void )
    : m_common( GUCEF_NULL )
    , m_types()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardPortTypeTable::~CBoardPortTypeTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardPortTypeTable::SetCommon( const CBoardPortTypeTable* common )
{GUCEF_TRACE;

    m_common = common;
}

/*-------------------------------------------------------------------------*/

void
CBoardPortTypeTable::Register( const CBoardPortType& type )
{GUCEF_TRACE;

    m_types.push_back( type );
}

/*-------------------------------------------------------------------------*/

const CBoardPortType*
CBoardPortTypeTable::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=m_types.size(); i>0; --i )
        if ( m_types[ i-1 ].GetId() == id )
            return &m_types[ i-1 ];
    return GUCEF_NULL != m_common ? m_common->Find( id ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBoardPortTypeTable::Fits( const CORE::CString& outputTypeId, const CORE::CString& inputTypeId ) const
{GUCEF_TRACE;

    if ( outputTypeId == inputTypeId )
        return true;
    const CBoardPortType* input = Find( inputTypeId );
    if ( GUCEF_NULL != input )
        for ( size_t i=0; i<input->GetAcceptsTypes().size(); ++i )
            if ( input->GetAcceptsTypes()[ i ] == outputTypeId )
                return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
