/*
 *  gucefGUPPACK: the key providers of an application, by name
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

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#include "gucefGUPPACK_IGupPackKeyProvider.h"
#define GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H ? */

#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackKeyProviderRegistry::CGupPackKeyProviderRegistry( void )
    : m_lock()
    , m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackKeyProviderRegistry::~CGupPackKeyProviderRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackKeyProviderRegistry&
CGupPackKeyProviderRegistry::Instance( void )
{GUCEF_TRACE;

    return CGupPackGlobal::Instance().GetKeyProviderRegistry();
}

/*-------------------------------------------------------------------------*/

void
CGupPackKeyProviderRegistry::Register( const CORE::CString& name, IGupPackKeyProvider* provider )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || GUCEF_NULL == provider )
        return;
    MT::CScopeMutex lock( m_lock );
    m_entries.push_back( std::pair< CORE::CString, IGupPackKeyProvider* >( name, provider ) );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackKeyProviderRegistry::Unregister( const CORE::CString& name, IGupPackKeyProvider* provider )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=m_entries.size(); i>0; --i )
    {
        if ( m_entries[ i-1 ].first == name && m_entries[ i-1 ].second == provider )
        {
            m_entries.erase( m_entries.begin() + ( i-1 ) );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

IGupPackKeyProvider*
CGupPackKeyProviderRegistry::Find( const CORE::CString& name ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=m_entries.size(); i>0; --i )
        if ( m_entries[ i-1 ].first == name )
            return m_entries[ i-1 ].second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGupPackKeyProviderRegistry::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_entries.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
