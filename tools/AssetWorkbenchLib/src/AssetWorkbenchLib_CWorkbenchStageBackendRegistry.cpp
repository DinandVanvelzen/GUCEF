/*
 *  AssetWorkbenchLib: the stage backends of the loaded cook targets, one per target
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CNullStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CNULLSTAGERESOURCELOCATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CNullStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H ? */

#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchStageBackendRegistry::BackendRegisteredEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchStageBackendRegistry::BackendRegisteredEvent";
const CORE::CEvent CWorkbenchStageBackendRegistry::BackendUnregisteringEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchStageBackendRegistry::BackendUnregisteringEvent";

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageBackendRegistry::RegisterEvents( void )
{GUCEF_TRACE;

    BackendRegisteredEvent.Initialize();
    BackendUnregisteringEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchStageBackendRegistry::CWorkbenchStageBackendRegistry( void )
    : CORE::CNotifier()
    , m_backends()
    , m_lock()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchStageBackendRegistry::~CWorkbenchStageBackendRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageBackendRegistry::Register( CIWorkbenchStageBackend& backend )
{GUCEF_TRACE;

    const CORE::CString cookTarget = backend.GetCookTarget();
    if ( cookTarget.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStageBackendRegistry: A stage backend without a cook target is not registered" );
        return false;
    }

    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_backends.size(); ++i )
        {
            if ( m_backends[ i ]->GetCookTarget() == cookTarget )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStageBackendRegistry: The cook target " << cookTarget <<
                                 " has a stage backend already: a second backend for it is not registered" );
                return false;
            }
        }
        m_backends.push_back( &backend );
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStageBackendRegistry: The stage backend for the cook target " << cookTarget << " is registered" );
    CORE::TCloneableString eventData( cookTarget );
    NotifyObservers( BackendRegisteredEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStageBackendRegistry::Unregister( CIWorkbenchStageBackend& backend )
{GUCEF_TRACE;

    const CORE::CString cookTarget = backend.GetCookTarget();
    if ( TryGet( cookTarget ) != &backend )
        return false;

    // the backend is still found while the observers close what they made with it
    CORE::TCloneableString eventData( cookTarget );
    NotifyObservers( BackendUnregisteringEvent, &eventData );

    MT::CScopeMutex lock( m_lock );
    for ( TBackendVector::iterator i = m_backends.begin(); i != m_backends.end(); ++i )
    {
        if ( *i == &backend )
        {
            m_backends.erase( i );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStageBackendRegistry: The stage backend for the cook target " << cookTarget << " is unregistered" );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchStageBackendRegistry::TryGet( const CORE::CString& cookTarget ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_backends.size(); ++i )
        if ( m_backends[ i ]->GetCookTarget() == cookTarget )
            return m_backends[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchStageBackendRegistry::TryGetDefault( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_backends.size(); ++i )
        if ( "ogre" == m_backends[ i ]->GetCookTarget() )
            return m_backends[ i ];
    return m_backends.empty() ? GUCEF_NULL : m_backends[ 0 ];
}

/*-------------------------------------------------------------------------*/

CIStageResourceLocations&
CWorkbenchStageBackendRegistry::GetDefaultResourceLocations( void ) const
{GUCEF_TRACE;

    CIWorkbenchStageBackend* backend = TryGetDefault();
    return GUCEF_NULL != backend ? backend->GetResourceLocations() : CNullStageResourceLocations::GetInstance();
}

/*-------------------------------------------------------------------------*/

CIStageImageDecoder&
CWorkbenchStageBackendRegistry::GetDefaultImageDecoder( void ) const
{GUCEF_TRACE;

    CIWorkbenchStageBackend* backend = TryGetDefault();
    return GUCEF_NULL != backend ? backend->GetImageDecoder() : CNullStageImageDecoder::GetInstance();
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchStageBackendRegistry::TryGetForWindow( const GUI::TWindowContextPtr& window ) const
{GUCEF_TRACE;

    if ( window.IsNULL() )
        return GUCEF_NULL;
    const CORE::CString graphicsApi = window->GetProperty( "GRAPHICS_API" );
    if ( graphicsApi.IsNULLOrEmpty() )
        return GUCEF_NULL;
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_backends.size(); ++i )
        if ( m_backends[ i ]->GetWindowBackendName() == graphicsApi )
            return m_backends[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchStageBackendRegistry::GetBackendCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_backends.size();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchStageBackendRegistry::GetTargets( CORE::CString::StringVector& targets ) const
{GUCEF_TRACE;

    targets.clear();
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_backends.size(); ++i )
        targets.push_back( m_backends[ i ]->GetCookTarget() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStageBackendRegistry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchStageBackendRegistry";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
