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

CPackageProviderManager::CPackageProviderManager( void )
    : m_providers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageProviderManager::~CPackageProviderManager()
{GUCEF_TRACE;

    m_providers.clear();
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::RegisterPackageProvider( CIPackageProvider* provider )
{GUCEF_TRACE;

    if ( GUCEF_NULL != provider )
    {
        m_providers[ provider->GetFeedType().Lowercase() ] = provider;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageProviderManager: Registered the provider for \"" + provider->GetFeedType() + "\" feeds" );
    }
}

/*-------------------------------------------------------------------------*/

void
CPackageProviderManager::UnregisterPackageProvider( CIPackageProvider* provider )
{GUCEF_TRACE;

    TStringToPackageProviderMap::iterator i = m_providers.begin();
    while ( i != m_providers.end() )
    {
        if ( (*i).second == provider )
        {
            m_providers.erase( i );
            return;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CIPackageProvider*
CPackageProviderManager::GetPackageProvider( const CORE::CString& feedType ) const
{GUCEF_TRACE;

    TStringToPackageProviderMap::const_iterator i = m_providers.find( feedType.Lowercase() );
    if ( i != m_providers.end() )
        return (*i).second;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
