/*
 *  gucefVECTORGFX: the selected elements of a board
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

#include "gucefVECTORGFX_CBoardSelection.h"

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

CBoardSelection::CBoardSelection( void )
    : m_ids()
    , m_primary( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardSelection::~CBoardSelection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoardSelection::Clear( void )
{GUCEF_TRACE;

    if ( m_ids.empty() )
        return;
    m_ids.clear();
    m_primary = 0;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

void
CBoardSelection::Add( UInt64 id )
{GUCEF_TRACE;

    if ( 0 == id || ( !m_ids.insert( id ).second && m_primary == id ) )
        return;
    m_primary = id;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

void
CBoardSelection::Remove( UInt64 id )
{GUCEF_TRACE;

    if ( 0 == m_ids.erase( id ) )
        return;
    if ( m_primary == id )
        m_primary = m_ids.empty() ? 0 : *m_ids.begin();
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

void
CBoardSelection::Toggle( UInt64 id )
{GUCEF_TRACE;

    if ( Contains( id ) )
        Remove( id );
    else
        Add( id );
}

/*-------------------------------------------------------------------------*/

void
CBoardSelection::Set( UInt64 id )
{GUCEF_TRACE;

    if ( 1 == m_ids.size() && Contains( id ) )
        return;
    Clear();
    Add( id );
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelection::Contains( UInt64 id ) const
{GUCEF_TRACE;

    return m_ids.end() != m_ids.find( id );
}

/*-------------------------------------------------------------------------*/

const GUCEF::set< UInt64 >&
CBoardSelection::GetIds( void ) const
{GUCEF_TRACE;

    return m_ids;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardSelection::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

UInt64
CBoardSelection::GetPrimary( void ) const
{GUCEF_TRACE;

    return m_primary;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
