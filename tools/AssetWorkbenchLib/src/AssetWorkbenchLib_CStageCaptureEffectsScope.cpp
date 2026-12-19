/*
 *  AssetWorkbenchLib: the capture effects of a stage for the length of a capture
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

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#include "AssetWorkbenchLib_CIStageCaptureEffects.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H ? */

#include "AssetWorkbenchLib_CStageCaptureEffectsScope.h"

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

CStageCaptureEffectsScope::CStageCaptureEffectsScope( CIWorkbenchStageBackend& backend, CIWorkbenchStage& stage )
    : m_backend( backend )
    , m_effects( backend.CreateCaptureEffects( stage ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStageCaptureEffectsScope::~CStageCaptureEffectsScope()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_effects )
        m_backend.DestroyCaptureEffects( m_effects );
    m_effects = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CStageCaptureEffectsScope::RunSceneParticles( CSceneView& scene )
{GUCEF_TRACE;

    return GUCEF_NULL != m_effects && m_effects->RunSceneParticles( scene );
}

/*-------------------------------------------------------------------------*/

bool
CStageCaptureEffectsScope::ShowParticleScript( const CORE::CString& group, const CORE::CString& relativePath, COrbitController& controller )
{GUCEF_TRACE;

    return GUCEF_NULL != m_effects && m_effects->ShowParticleScript( group, relativePath, controller );
}

/*-------------------------------------------------------------------------*/

bool
CStageCaptureEffectsScope::ShowEffect( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& vfsPath, bool withSound, COrbitController& controller )
{GUCEF_TRACE;

    return GUCEF_NULL != m_effects && m_effects->ShowEffect( group, relativePath, vfsPath, withSound, controller );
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
