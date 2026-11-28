/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_CORE_BROWSERLAUNCHER_H
#include "gucefCORE_BrowserLauncher.h"
#define GUCEF_CORE_BROWSERLAUNCHER_H
#endif /* GUCEF_CORE_BROWSERLAUNCHER_H ? */

#ifndef GUCEF_CORE_FILEMANAGERLAUNCHER_H
#include "gucefCORE_FileManagerLauncher.h"
#define GUCEF_CORE_FILEMANAGERLAUNCHER_H
#endif /* GUCEF_CORE_FILEMANAGERLAUNCHER_H ? */

#ifndef GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#include "gucefPRODMAN_CStoreLaunchPlan.h"
#define GUCEF_PRODMAN_CSTORELAUNCHPLAN_H
#endif /* GUCEF_PRODMAN_CSTORELAUNCHPLAN_H ? */

#include "gucefPRODMANGUI_CProductManagerActionSink.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductManagerActionSink::CProductManagerActionSink( void )
    : CIProductActionSink()
    , m_manager( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductManagerActionSink::CProductManagerActionSink( PRODMAN::CProductManager* manager )
    : CIProductActionSink()
    , m_manager( manager )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductManagerActionSink::~CProductManagerActionSink()
{GUCEF_TRACE;

    m_manager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductManagerActionSink::SetManager( PRODMAN::CProductManager* manager )
{GUCEF_TRACE;

    m_manager = manager;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductManager*
CProductManagerActionSink::GetManager( void ) const
{GUCEF_TRACE;

    return m_manager;
}

/*-------------------------------------------------------------------------*/

bool
CProductManagerActionSink::OpenUri( const CORE::CString& uri, CORE::CString& reason )
{GUCEF_TRACE;

    if ( CORE::OpenUrlInSystemBrowser( uri ) )
        return true;
    reason = "The address could not be opened";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductManagerActionSink::OpenFolder( const CORE::CString& productId, const CORE::CString& folder, CORE::CString& reason )
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
    {
        reason = "The folder of the product is not known";
        return false;
    }
    if ( CORE::ShowPathInFileManager( folder ) )
        return true;
    reason = "The folder could not be shown in the file manager";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductManagerActionSink::Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_manager )
    {
        reason = "No product manager is set";
        return false;
    }

    switch ( action )
    {
        case PRODMAN::CProductStatus::PRODUCTACTION_INSTALL:
            return m_manager->Install( productId, CORE::CString::Empty, CORE::CString::Empty, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_UPDATE:
            return m_manager->UpdateProduct( productId, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_PLAY:
        {
            PRODMAN::CStoreLaunchPlan plan;
            if ( !m_manager->Play( productId, plan, reason ) )
                return false;
            if ( plan.GetKind() == PRODMAN::CStoreLaunchPlan::KindStoreUri && !plan.GetUri().IsNULLOrEmpty() )
                return OpenUri( plan.GetUri(), reason );
            return true;
        }

        case PRODMAN::CProductStatus::PRODUCTACTION_PAUSE:
            return m_manager->Pause( productId, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_RESUME:
            return m_manager->Resume( productId, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_RETRY:
            return m_manager->Retry( productId, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_REPAIR:
            return m_manager->Repair( productId, reason );

        case PRODMAN::CProductStatus::PRODUCTACTION_BUY:
        {
            CORE::CString openUri;
            if ( !m_manager->Buy( productId, openUri, reason ) )
                return false;
            if ( !openUri.IsNULLOrEmpty() )
                return OpenUri( openUri, reason );
            return true;
        }

        default:
        {
            reason = "The action is not known";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
