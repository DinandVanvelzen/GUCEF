/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefProjectGen_CPackageProviderManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackageProviderLease::CPackageProviderLease( void )
    : m_manager( GUCEF_NULL )
    , m_provider( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageProviderLease::CPackageProviderLease( const CPackageProviderManager* manager, CIPackageProvider* provider )
    : m_manager( manager )
    , m_provider( provider )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageProviderLease::CPackageProviderLease( const CPackageProviderLease& src )
    : m_manager( src.m_manager )
    , m_provider( src.m_provider )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_manager && GUCEF_NULL != m_provider )
        m_manager->AddLease( m_provider );
}

/*-------------------------------------------------------------------------*/

CPackageProviderLease&
CPackageProviderLease::operator=( const CPackageProviderLease& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        // the new lease is taken before the old one ends: the same provider is never without a lease in between
        if ( GUCEF_NULL != src.m_manager && GUCEF_NULL != src.m_provider )
            src.m_manager->AddLease( src.m_provider );
        Release();
        m_manager = src.m_manager;
        m_provider = src.m_provider;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CPackageProviderLease::~CPackageProviderLease()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderLease::Release( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_manager && GUCEF_NULL != m_provider )
        m_manager->EndLease( m_provider );
    m_manager = GUCEF_NULL;
    m_provider = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIPackageProvider*
CPackageProviderLease::operator->( void ) const
{GUCEF_TRACE;

    return m_provider;
}

/*-------------------------------------------------------------------------*/

CIPackageProvider&
CPackageProviderLease::operator*( void ) const
{GUCEF_TRACE;

    return *m_provider;
}

/*-------------------------------------------------------------------------*/

CIPackageProvider*
CPackageProviderLease::GetPointer( void ) const
{GUCEF_TRACE;

    return m_provider;
}

/*-------------------------------------------------------------------------*/

bool
CPackageProviderLease::IsNULL( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_provider;
}

/*-------------------------------------------------------------------------*/

CPackageProviderManager::CPackageProviderManager( void )
    : m_lock()
    , m_providers()
    , m_leaseCounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageProviderManager::~CPackageProviderManager()
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_leaseCounts.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageProviderManager: Destroyed while " + CORE::ToString( (UInt32) m_leaseCounts.size() ) + " provider(s) are leased" );
    }
    m_providers.clear();
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::RegisterPackageProvider( CIPackageProvider* provider )
{GUCEF_TRACE;

    if ( GUCEF_NULL == provider )
        return;

    const CORE::CString feedType = provider->GetFeedType();
    {
        MT::CScopeMutex lock( m_lock );
        m_providers[ feedType.Lowercase() ] = provider;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageProviderManager: Registered the provider for \"" + feedType + "\" feeds" );
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::UnregisterPackageProvider( CIPackageProvider* provider )
{GUCEF_TRACE;

    if ( GUCEF_NULL == provider )
        return;

    {
        MT::CScopeMutex lock( m_lock );
        TStringToPackageProviderMap::iterator i = m_providers.begin();
        while ( i != m_providers.end() )
        {
            if ( (*i).second == provider )
                m_providers.erase( i++ );
            else
                ++i;
        }
    }

    // No new lease can be had: the ones that are out end once their users are done with the provider
    UInt32 waitedMs = 0;
    for (;;)
    {
        UInt32 leases = 0;
        {
            MT::CScopeMutex lock( m_lock );
            TLeaseCountMap::const_iterator n = m_leaseCounts.find( provider );
            if ( n == m_leaseCounts.end() )
                return;
            leases = (*n).second;
        }
        if ( waitedMs > 0 && 0 == waitedMs % 5000 )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageProviderManager: Unregistering a provider waits for " + CORE::ToString( leases ) + " use(s) of it to end" );
        }
        MT::PrecisionDelay( 5 );
        waitedMs += 5;
    }
}

/*-------------------------------------------------------------------------*/

CPackageProviderLease
CPackageProviderManager::GetPackageProvider( const CORE::CString& feedType ) const
{GUCEF_TRACE;

    const CORE::CString key = feedType.Lowercase();

    MT::CScopeMutex lock( m_lock );
    TStringToPackageProviderMap::const_iterator i = m_providers.find( key );
    if ( i == m_providers.end() || GUCEF_NULL == (*i).second )
        return CPackageProviderLease();

    ++m_leaseCounts[ (*i).second ];
    return CPackageProviderLease( this, (*i).second );
}

/*-------------------------------------------------------------------------*/

UInt32
CPackageProviderManager::GetLeaseCount( const CIPackageProvider* provider ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TLeaseCountMap::const_iterator n = m_leaseCounts.find( provider );
    return n == m_leaseCounts.end() ? 0 : (*n).second;
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::AddLease( const CIPackageProvider* provider ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_leaseCounts[ provider ];
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::EndLease( const CIPackageProvider* provider ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TLeaseCountMap::iterator n = m_leaseCounts.find( provider );
    if ( n == m_leaseCounts.end() )
        return;
    if ( (*n).second <= 1 )
        m_leaseCounts.erase( n );
    else
        --(*n).second;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
