/*
 *  AssetWorkbenchLib: the stage of a shell, made and given back through the backend of its window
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#include "AssetWorkbenchLib_CWorkbenchStageOwner.h"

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

CWorkbenchStageOwner::CWorkbenchStageOwner( CIWorkbenchStageBackend* backend, const CORE::CString& stageName )
    : m_backend( backend )
    , m_stage( GUCEF_NULL )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_backend )
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        if ( GUCEF_NULL != global )
        {
            CWorkbenchStageBackendRegistry& registry = global->GetStageBackendRegistry();
            m_backend = registry.TryGet( ASSETSTORE::CAssetTargetTable::DefaultTargetId );
            if ( GUCEF_NULL == m_backend )
            {
                CORE::CString::StringVector targets;
                registry.GetTargets( targets );
                if ( !targets.empty() )
                    m_backend = registry.TryGet( targets[ 0 ] );
            }
        }
    }
    if ( GUCEF_NULL == m_backend )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchStageOwner: There is no stage backend for the stage " << stageName );
        return;
    }
    m_stage = m_backend->CreateStage( stageName );
}

/*-------------------------------------------------------------------------*/

CWorkbenchStageOwner::~CWorkbenchStageOwner()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_backend && GUCEF_NULL != m_stage )
        m_backend->DestroyStage( m_stage );
    m_stage = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStageBackend*
CWorkbenchStageOwner::GetBackend( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

CIWorkbenchStage*
CWorkbenchStageOwner::GetStage( void ) const
{GUCEF_TRACE;

    return m_stage;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
