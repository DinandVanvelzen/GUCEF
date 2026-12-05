/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#include "gucefCOM_CMcpProtocolRevisionRegistry.h"

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpProtocolRevisionRegistry::CMcpProtocolRevisionRegistry( void )
    : m_revisions()
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpProtocolRevisionRegistry::~CMcpProtocolRevisionRegistry()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevisionRegistry::Register( const CIMcpProtocolRevisionPtr& revision )
{GUCEF_TRACE;

    if ( revision.IsNULL() || revision->GetVersion().IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    m_revisions[ revision->GetVersion() ] = revision;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpProtocolRevisionRegistry::Unregister( const CORE::CString& version )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRevisionMap::iterator i = m_revisions.find( version );
    if ( i == m_revisions.end() )
        return false;
    m_revisions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

CIMcpProtocolRevisionPtr
CMcpProtocolRevisionRegistry::Find( const CORE::CString& version ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRevisionMap::const_iterator i = m_revisions.find( version );
    return i != m_revisions.end() ? (*i).second : CIMcpProtocolRevisionPtr();
}

/*-------------------------------------------------------------------------*/

void
CMcpProtocolRevisionRegistry::GetAll( TRevisionVector& revisions ) const
{GUCEF_TRACE;

    revisions.clear();
    MT::CScopeMutex lock( m_lock );
    // version strings are dates, so their order is the age of the revisions
    TRevisionMap::const_iterator i = m_revisions.end();
    while ( i != m_revisions.begin() )
    {
        --i;
        revisions.push_back( (*i).second );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
