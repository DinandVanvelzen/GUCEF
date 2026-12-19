/*
 *  AssetWorkbenchLib: the target windows that are open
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#include "AssetWorkbenchLib_CWorkbenchTargetWindowSet.h"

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

CWorkbenchTargetWindowSet::CWorkbenchTargetWindowSet( CWorkbenchStageBackendRegistry& registry, CAssetMounter& mounter )
    : CORE::CObserver()
    , m_registry( registry )
    , m_mounter( mounter )
    , m_windowSettings()
    , m_offscreen( false )
    , m_inputEnabled( true )
    , m_preferCooked( GUCEF_NULL )
    , m_cameraSource( GUCEF_NULL )
    , m_windows()
    , m_nextNumber( 1 )
{GUCEF_TRACE;

    CWorkbenchStageBackendRegistry::RegisterEvents();
    TEventCallback callback( this, &CWorkbenchTargetWindowSet::OnBackendUnregistering );
    SubscribeTo( &m_registry, CWorkbenchStageBackendRegistry::BackendUnregisteringEvent, callback );
}

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindowSet::~CWorkbenchTargetWindowSet()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    CloseAll();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen )
{GUCEF_TRACE;

    m_windowSettings = settings;
    m_offscreen = offscreen;
}

/*-------------------------------------------------------------------------*/

const GUI::CVideoSettings&
CWorkbenchTargetWindowSet::GetWindowSettings( void ) const
{GUCEF_TRACE;

    return m_windowSettings;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindowSet::IsOffscreen( void ) const
{GUCEF_TRACE;

    return m_offscreen;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::SetInputEnabled( bool enabled )
{GUCEF_TRACE;

    m_inputEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::SetPreferCookedFlag( const bool* preferCooked )
{GUCEF_TRACE;

    m_preferCooked = preferCooked;
    for ( size_t i=0; i<m_windows.size(); ++i )
        m_windows[ i ]->SetPreferCookedFlag( preferCooked );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::SetCameraSource( COrbitController* source )
{GUCEF_TRACE;

    m_cameraSource = source;
    for ( size_t i=0; i<m_windows.size(); ++i )
        m_windows[ i ]->SetCameraSource( source );
}

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindow*
CWorkbenchTargetWindowSet::Show( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CWorkbenchTargetWindow* window = GUCEF_NEW CWorkbenchTargetWindow( m_registry, m_mounter, "AssetWorkbench target window " + CORE::UInt32ToString( m_nextNumber ) );
    window->SetWindowSettings( m_windowSettings, m_offscreen );
    window->SetInputEnabled( m_inputEnabled );
    window->SetPreferCookedFlag( m_preferCooked );
    window->SetCameraSource( m_cameraSource );
    if ( !vfsPath.IsNULLOrEmpty() )
    {
        // the path is kept by the window: it is loaded as soon as the window is open
        CORE::CString ignored;
        window->ShowAsset( vfsPath, ignored );
    }
    if ( !window->Open( cookTarget, DefaultWidth, DefaultHeight, problem ) )
    {
        GUCEF_DELETE window;
        return GUCEF_NULL;
    }
    ++m_nextNumber;
    m_windows.push_back( window );
    if ( !vfsPath.IsNULLOrEmpty() && !window->IsAssetLoaded() )
        problem = "The cook target " + window->GetCookTarget() + " cannot show " + vfsPath + " (the log says why)";
    return window;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchTargetWindowSet::Close( CWorkbenchTargetWindow* window )
{GUCEF_TRACE;

    for ( TWindowVector::iterator i = m_windows.begin(); i != m_windows.end(); ++i )
    {
        if ( (*i) == window )
        {
            m_windows.erase( i );
            window->Close();
            GUCEF_DELETE window;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::CloseAll( void )
{GUCEF_TRACE;

    while ( !m_windows.empty() )
        Close( m_windows.back() );
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindowSet::CloseTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    UInt32 closed = 0;
    size_t i = 0;
    while ( i < m_windows.size() )
    {
        if ( m_windows[ i ]->GetCookTarget() == cookTarget )
        {
            Close( m_windows[ i ] );
            ++closed;
        }
        else
            ++i;
    }
    return closed;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindowSet::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_windows.size();
}

/*-------------------------------------------------------------------------*/

CWorkbenchTargetWindow*
CWorkbenchTargetWindowSet::GetWindow( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_windows.size() ? m_windows[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindowSet::GetCountForTarget( const CORE::CString& cookTarget ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_windows.size(); ++i )
        if ( m_windows[ i ]->IsOpen() && m_windows[ i ]->GetCookTarget() == cookTarget )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchTargetWindowSet::Update( void )
{GUCEF_TRACE;

    UInt32 changes = 0;
    size_t i = 0;
    while ( i < m_windows.size() )
    {
        CWorkbenchTargetWindow* window = m_windows[ i ];
        if ( window->IsCloseRequested() )
        {
            Close( window );
            ++changes;
            continue;
        }
        if ( !window->GetPendingTarget().IsNULLOrEmpty() )
        {
            CORE::CString problem;
            if ( !window->ApplyPendingSwitch( problem ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchTargetWindowSet: The window " << window->GetName() << " stays on " << window->GetCookTarget() << ": " << problem );
            ++changes;
        }
        ++i;
    }
    return changes;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchTargetWindowSet::OnBackendUnregistering( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* target = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL == target )
        return;
    const UInt32 closed = CloseTarget( target->GetData() );
    if ( closed > 0 )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchTargetWindowSet: Closed " << closed << " windows of the cook target " << target->GetData() << ", whose backend goes" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchTargetWindowSet::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchTargetWindowSet";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
