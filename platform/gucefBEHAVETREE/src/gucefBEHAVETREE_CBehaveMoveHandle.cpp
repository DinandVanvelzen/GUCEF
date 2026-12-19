/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#include "gucefBEHAVETREE_CBehaveMoveHandle.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBehaveMoveHandle::CBehaveMoveHandle( void )
    : m_id( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveMoveHandle::CBehaveMoveHandle( const UInt32 id )
    : m_id( id )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CBehaveMoveHandle::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveHandle::SetId( const UInt32 id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveHandle::IsValid( void ) const
{GUCEF_TRACE;

    return 0 != m_id;
}

/*-------------------------------------------------------------------------*/

void
CBehaveMoveHandle::Clear( void )
{GUCEF_TRACE;

    m_id = 0;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveHandle::operator==( const CBehaveMoveHandle& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveMoveHandle::operator!=( const CBehaveMoveHandle& other ) const
{GUCEF_TRACE;

    return m_id != other.m_id;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
