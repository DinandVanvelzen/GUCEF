/*
 *  AssetWorkbenchLib: the cook target the main window of the workbench opens on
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"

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

const CORE::CString CWorkbenchStartTargetResolver::DefaultTarget = "ogre";

/*-------------------------------------------------------------------------*/

CWorkbenchStartTargetResolver::CWorkbenchStartTargetResolver( void )
    : m_target()
    , m_requestedTarget()
    , m_backend( GUCEF_NULL )
    , m_notes()
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchStartTargetResolver::~CWorkbenchStartTargetResolver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStartTargetResolver::IsKnownTarget( const CORE::CString& target )
{GUCEF_TRACE;

    const CORE::CString lower = target.Lowercase();
    return "ogre" == lower || "ogrenext" == lower;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStartTargetResolver::Resolve( const CWorkbenchStageBackendRegistry& registry, const CORE::CString& commandLineTarget, const CORE::CString& settingsTarget,
                                        EStageUse use, bool allowFallback )
{GUCEF_TRACE;

    m_target.Clear();
    m_requestedTarget.Clear();
    m_backend = GUCEF_NULL;
    m_notes.clear();
    m_problem.Clear();

    // the command line goes over the settings, and a value that names no cook target is left out
    const CORE::CString commandLine = commandLineTarget.Trim( true ).Trim( false );
    const CORE::CString setting = settingsTarget.Trim( true ).Trim( false );
    if ( !commandLine.IsNULLOrEmpty() )
    {
        if ( IsKnownTarget( commandLine ) )
            m_requestedTarget = commandLine.Lowercase();
        else
            m_notes.push_back( "--cook-target " + commandLine + " is not a cook target of the workbench (ogre, ogrenext): it is ignored" );
    }
    if ( m_requestedTarget.IsNULLOrEmpty() && !setting.IsNULLOrEmpty() )
    {
        if ( IsKnownTarget( setting ) )
            m_requestedTarget = setting.Lowercase();
        else
            m_notes.push_back( "The setting startCookTarget names " + setting + ", which is not a cook target of the workbench (ogre, ogrenext): it is ignored" );
    }
    if ( m_requestedTarget.IsNULLOrEmpty() )
        m_requestedTarget = DefaultTarget;

    CORE::CString reason;
    CIWorkbenchStageBackend* backend = registry.TryGet( m_requestedTarget );
    if ( GUCEF_NULL != backend )
    {
        if ( backend->CheckUsable( use, reason ) )
        {
            m_target = m_requestedTarget;
            m_backend = backend;
            return true;
        }
        reason = "the backend " + backend->GetDisplayName() + " cannot be used for " + CORE::CString( STAGEUSE_WINDOWS == use ? "windows" : "captures" ) + ": " + reason;
    }
    else
        reason = "no stage backend is registered for it (is its stage plugin loaded?)";

    if ( !allowFallback )
    {
        m_problem = "The cook target " + m_requestedTarget + " cannot be used: " + reason;
        return false;
    }

    CORE::CString::StringVector targets;
    registry.GetTargets( targets );
    for ( size_t i=0; i<targets.size(); ++i )
    {
        if ( targets[ i ] == m_requestedTarget )
            continue;
        CIWorkbenchStageBackend* other = registry.TryGet( targets[ i ] );
        CORE::CString otherProblem;
        if ( GUCEF_NULL == other )
            continue;
        if ( !other->CheckUsable( use, otherProblem ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchStartTargetResolver: The backend of the cook target " << targets[ i ] << " cannot be used: " << otherProblem );
            continue;
        }
        m_target = targets[ i ];
        m_backend = other;
        m_notes.push_back( "The cook target " + m_requestedTarget + " cannot be shown, " + reason + ": the window opens on " + m_target );
        return true;
    }

    m_problem = "no stage backend is usable (AssetWorkbenchStageOGRE and AssetWorkbenchStageOGRENEXT did not load or lack their window and GUI plugins; see the log)";
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStartTargetResolver::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchStartTargetResolver::GetBackend( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStartTargetResolver::GetRequestedTarget( void ) const
{GUCEF_TRACE;

    return m_requestedTarget;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchStartTargetResolver::IsFallback( void ) const
{GUCEF_TRACE;

    return !m_target.IsNULLOrEmpty() && m_target != m_requestedTarget;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CWorkbenchStartTargetResolver::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchStartTargetResolver::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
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
