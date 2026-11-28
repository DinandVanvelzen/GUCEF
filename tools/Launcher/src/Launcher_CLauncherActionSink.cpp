/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#include "gucefPRODMAN_CInstalledProduct.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

#include "Launcher_CLauncherActionSink.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherActionSink::CLauncherActionSink( PRODMAN::CProductManager* manager, PRODMAN::CInstalledProducts* installed, VFS::CVFS& vfs, const CLauncherSettings* settings )
    : PRODMANGUI::CProductManagerActionSink( manager )
    , m_manager( manager )
    , m_installed( installed )
    , m_coordinator( GUCEF_NULL )
    , m_vfs( &vfs )
    , m_settings( settings )
    , m_invoked( 0 )
    , m_playAccepted( 0 )
    , m_uriOpened( 0 )
    , m_lastPlayed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherActionSink::~CLauncherActionSink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLauncherActionSink::Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason )
{GUCEF_TRACE;

    ++m_invoked;
    if ( GUCEF_NULL == m_manager )
    {
        reason = "there is no product manager";
        return false;
    }

    if ( PRODMAN::CProductStatus::PRODUCTACTION_INSTALL == action && GUCEF_NULL != m_settings )
    {
        // where the player put this product, else the default place below the install base
        CORE::CString directory = m_settings->GetProductInstallRoot( productId );
        if ( !directory.IsNULLOrEmpty() )
            directory = CORE::RelativePath( CORE::ResolveVars( directory ) );
        return m_manager->Install( productId, m_settings->GetProductChannel( productId ), directory, reason );
    }

    const bool accepted = PRODMANGUI::CProductManagerActionSink::Invoke( productId, action, reason );
    if ( accepted && PRODMAN::CProductStatus::PRODUCTACTION_PLAY == action )
    {
        ++m_playAccepted;
        m_lastPlayed = productId;
    }
    return accepted;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherActionSink::OpenUri( const CORE::CString& uri, CORE::CString& reason )
{GUCEF_TRACE;

    const bool opened = PRODMANGUI::CProductManagerActionSink::OpenUri( uri, reason );
    if ( opened )
        ++m_uriOpened;
    return opened;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherActionSink::IsUninstallAllowed( const CORE::CString& productId, CORE::CString& reason ) const
{GUCEF_TRACE;

    PRODMAN::CProductStatus status;
    if ( GUCEF_NULL == m_manager || GUCEF_NULL == m_installed || !m_manager->GetStatus( productId, status ) )
    {
        reason = "the product is not known";
        return false;
    }
    PRODMAN::CInstalledProduct record;
    if ( !m_installed->Find( productId, record ) || ( !record.IsInstalled() && !record.GetStoreManaged() ) )
    {
        reason = "the product is not installed";
        return false;
    }
    if ( record.GetStoreManaged() || status.IsStoreManaged() )
    {
        reason = "a store manages this install";
        return false;
    }
    switch ( status.GetState() )
    {
        case PRODMAN::CProductStatus::PRODUCTSTATE_RUNNING :
            reason = "the product runs";
            return false;
        case PRODMAN::CProductStatus::PRODUCTSTATE_QUEUED :
        case PRODMAN::CProductStatus::PRODUCTSTATE_DOWNLOADING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_VERIFYING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_APPLYING :
        case PRODMAN::CProductStatus::PRODUCTSTATE_REPAIRING :
            reason = "the product is busy";
            return false;
        default :
            break;
    }
    CORE::CString::StringVector children;
    m_manager->GetChildProductIds( productId, children );
    for ( size_t i=0; i<children.size(); ++i )
    {
        PRODMAN::CInstalledProduct child;
        if ( m_installed->Find( children[ i ], child ) && child.IsInstalled() )
        {
            reason = "its add-on \"" + children[ i ] + "\" is installed: remove that first";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherActionSink::Uninstall( const CORE::CString& productId, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !IsUninstallAllowed( productId, reason ) )
        return false;
    PRODMAN::CInstalledProduct record;
    if ( !m_installed->Find( productId, record ) )
    {
        reason = "the product is not installed";
        return false;
    }

    const CORE::CString root = record.GetInstallRoot();
    if ( root.IsNULLOrEmpty() || !m_vfs->DirExists( root ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: The install of \"" << productId << "\" has no files at \"" << root << "\": only its record goes" );
    }
    else
    if ( !m_vfs->DeleteDir( root, true ) )
    {
        reason = "the files of the install cannot be removed";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: Cannot remove the install of \"" << productId << "\" at \"" << root << "\"" );
        return false;
    }
    if ( !m_installed->Remove( productId ) )
    {
        reason = "the record of the install cannot be removed";
        return false;
    }

    // the update target of the product read what is installed from the files that are gone: it is taken away and made again with an install
    if ( GUCEF_NULL != m_coordinator )
    {
        CORE::CString removeError;
        if ( !m_coordinator->RemoveTarget( productId, removeError ) )
        {
            // busy (a check of its release): it goes when it is idle, from Update()
            m_pendingTargetRemovals.push_back( productId );
            return true;
        }
    }

    // the model follows the registry on the next look; a catalogue that is taken again makes it look at once
    PRODMAN::CProductCatalogue catalogue;
    if ( m_manager->GetCatalogue( catalogue ) )
    {
        CORE::CString setReason;
        m_manager->SetCatalogue( catalogue, setReason );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Launcher: Uninstalled \"" << productId << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherActionSink::Update( void )
{GUCEF_TRACE;

    if ( m_pendingTargetRemovals.empty() || GUCEF_NULL == m_coordinator || GUCEF_NULL == m_manager )
        return;
    bool removed = false;
    for ( CORE::CString::StringVector::iterator i = m_pendingTargetRemovals.begin(); i != m_pendingTargetRemovals.end(); )
    {
        CORE::CString removeError;
        if ( m_coordinator->RemoveTarget( *i, removeError ) )
        {
            i = m_pendingTargetRemovals.erase( i );
            removed = true;
        }
        else
            ++i;
    }
    if ( removed )
    {
        PRODMAN::CProductCatalogue catalogue;
        if ( m_manager->GetCatalogue( catalogue ) )
        {
            CORE::CString setReason;
            m_manager->SetCatalogue( catalogue, setReason );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CLauncherActionSink::SetCoordinator( PRODMAN::CUpdateCoordinator* coordinator )
{GUCEF_TRACE;

    m_coordinator = coordinator;
}

/*-------------------------------------------------------------------------*/

UInt32
CLauncherActionSink::GetInvokedCount( void ) const
{GUCEF_TRACE;

    return m_invoked;
}

/*-------------------------------------------------------------------------*/

UInt32
CLauncherActionSink::GetPlayAcceptedCount( void ) const
{GUCEF_TRACE;

    return m_playAccepted;
}

/*-------------------------------------------------------------------------*/

UInt32
CLauncherActionSink::GetUriOpenedCount( void ) const
{GUCEF_TRACE;

    return m_uriOpened;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherActionSink::GetLastPlayedProduct( void ) const
{GUCEF_TRACE;

    return m_lastPlayed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

