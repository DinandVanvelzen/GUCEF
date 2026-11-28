/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#include "gucefPRODMAN_CUpdateRepositorySettings.h"
#define GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H ? */

#include "gucefPRODMAN_CFleetHubShareMounts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHubShareMounts::CFleetHubShareMounts( CFleetHubLink& link, VFS::CVFS* vfs )
    : CORE::CObservingNotifier()
    , CIRepositoryShareSource()
    , m_link( &link )
    , m_vfs( vfs )
    , m_lock()
    , m_shares()
    , m_mounts()
    , m_boundConnection( GUCEF_NULL )
    , m_started( false )
    , m_binds( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetHubShareMounts::~CFleetHubShareMounts()
{GUCEF_TRACE;

    Stop();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubShareMounts::GetMountPath( const CORE::CString& share )
{GUCEF_TRACE;

    return CUpdateRepositorySettings::GetHubShareMountPath( share );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubShareMounts::SetShares( const CORE::CString::StringVector& shares, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    MT::CScopeMutex lock( m_lock );
    if ( m_started )
    {
        error = "the shares of the hub cannot change while they are mounted";
        return false;
    }
    CORE::CString::StringSet seen;
    for ( size_t i=0; i<shares.size(); ++i )
    {
        if ( !CUpdateRepositorySettings::IsValidId( shares[ i ] ) )
        {
            error = "the share \"" + shares[ i ] + "\" of the hub is empty, too long or has spaces, control characters or path characters";
            return false;
        }
        if ( !seen.insert( shares[ i ] ).second )
        {
            error = "the share \"" + shares[ i ] + "\" of the hub is named twice";
            return false;
        }
    }
    m_shares = shares;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CFleetHubShareMounts::GetShares( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_shares;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubShareMounts::Start( CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_started )
            return true;
        if ( GUCEF_NULL == m_link )
        {
            error = "the link to the hub is gone";
            return false;
        }
        m_started = true;
    }

    TEventCallback onStarted( this, &CFleetHubShareMounts::OnConnectionStarted );
    SubscribeTo( m_link, CFleetHubLink::ConnectionStartedEvent, onStarted );
    TEventCallback onEnding( this, &CFleetHubShareMounts::OnConnectionEnding );
    SubscribeTo( m_link, CFleetHubLink::ConnectionEndingEvent, onEnding );
    TEventCallback onDestroyed( this, &CFleetHubShareMounts::OnLinkDestroyed );
    SubscribeTo( m_link, CORE::CNotifier::DestructionEvent, onDestroyed );

    // a link that runs has its connection already: the shares go on it now
    Bind();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::Stop( void )
{GUCEF_TRACE;

    CFleetHubLink* link = GUCEF_NULL;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_started )
            return;
        m_started = false;
        link = m_link;
    }
    if ( GUCEF_NULL != link )
        UnsubscribeFrom( link );
    Release();
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubShareMounts::IsStarted( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_started;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::OnConnectionStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Bind();
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::OnConnectionEnding( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::OnLinkDestroyed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the link ended its connection before it went (ConnectionEndingEvent); what is left goes too
    Release();
    MT::CScopeMutex lock( m_lock );
    m_link = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::Bind( void )
{GUCEF_TRACE;

    DRNUTILS::CRemoteServiceConnection* connection = GUCEF_NULL;
    CORE::CString::StringVector shares;
    CORE::CString slot;
    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_started || GUCEF_NULL == m_link )
            return;
        connection = m_link->GetConnection();
        if ( GUCEF_NULL == connection || connection == m_boundConnection )
            return;
        shares = m_shares;
        slot = m_link->GetSettings().credentials;
    }

    // shares that are still on a connection that is going are taken away first
    Release();

    TMountVector mounts;
    for ( size_t i=0; i<shares.size(); ++i )
    {
        DRNUTILS::CRemoteShareMountSettings settings;
        settings.service = slot;
        settings.share = shares[ i ];
        settings.mountPoint = GetMountPath( shares[ i ] );
        DRNUTILS::CRemoteShareMount* mount = GUCEF_NEW DRNUTILS::CRemoteShareMount( *connection, settings, m_vfs );
        CORE::CString error;
        if ( mount->Start( error ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubShareMounts: The share \"" << shares[ i ] << "\" of the hub is mounted at \"" << settings.mountPoint <<
                "\", online with the link" );
        }
        else
        {
            // the mount says FAILED with the reason, which the repositories that read the share are given
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetHubShareMounts: The share \"" << shares[ i ] << "\" of the hub cannot be mounted at \"" <<
                settings.mountPoint << "\": " << error );
        }
        mounts.push_back( mount );
    }

    MT::CScopeMutex lock( m_lock );
    m_mounts = mounts;
    m_boundConnection = connection;
    ++m_binds;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubShareMounts::Release( void )
{GUCEF_TRACE;

    TMountVector mounts;
    {
        MT::CScopeMutex lock( m_lock );
        mounts = m_mounts;
        m_mounts.clear();
        m_boundConnection = GUCEF_NULL;
    }
    for ( size_t i=0; i<mounts.size(); ++i )
    {
        mounts[ i ]->Stop();
        GUCEF_DELETE mounts[ i ];
    }
}

/*-------------------------------------------------------------------------*/

Int32
CFleetHubShareMounts::FindShareLocked( const CORE::CString& share ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_shares.size(); ++i )
        if ( m_shares[ i ] == share )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::TRemoteShareState
CFleetHubShareMounts::GetShareState( const CORE::CString& share ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const Int32 index = FindShareLocked( share );
    if ( index < 0 || (size_t) index >= m_mounts.size() )
        return DRNUTILS::REMOTESHARE_IDLE;
    return m_mounts[ index ]->GetState();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubShareMounts::GetShareError( const CORE::CString& share ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const Int32 index = FindShareLocked( share );
    if ( index < 0 || (size_t) index >= m_mounts.size() )
        return CORE::CString::Empty;
    return m_mounts[ index ]->GetLastError();
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubShareMounts::GetBindCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_binds;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubShareMounts::IsShareOnline( const CORE::CString& share, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    MT::CScopeMutex lock( m_lock );
    const Int32 index = FindShareLocked( share );
    if ( index < 0 )
    {
        reason = "the share \"" + share + "\" is not one of the shares of the hub this node mounts";
        return false;
    }
    if ( !m_started || GUCEF_NULL == m_link )
    {
        reason = "the shares of the hub are not mounted";
        return false;
    }
    const CORE::CString link = CORE::CString( "the link to the hub is " ) + CFleetHubLink::LinkStateToString( m_link->GetState() );
    if ( (size_t) index >= m_mounts.size() )
    {
        const CORE::CString linkError = m_link->GetLastError();
        reason = "there is no connection to the hub to mount the share on: " + link + ( linkError.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + linkError + ")" );
        return false;
    }
    const DRNUTILS::TRemoteShareState state = m_mounts[ index ]->GetState();
    if ( DRNUTILS::REMOTESHARE_ONLINE == state )
        return true;
    const CORE::CString mountError = m_mounts[ index ]->GetLastError();
    reason = CORE::CString( "the mount of the share is " ) + DRNUTILS::RemoteShareStateToString( state ) +
             ( mountError.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + mountError + ")" ) + ", " + link;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetHubShareMounts::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetHubShareMounts";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
