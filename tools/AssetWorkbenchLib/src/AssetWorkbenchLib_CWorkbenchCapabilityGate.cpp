/*
 *  AssetWorkbenchLib: which modes, display modes and tools a cook target offers, and the answers when it lacks one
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#define ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CANIMATORWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#include "AssetWorkbenchLib_CRiggingWorkspace.h"
#define ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CRIGGINGWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H
#include "AssetWorkbenchLib_CEffectsWorkspace.h"
#define ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H
#endif /* ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H ? */

#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"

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

bool
CWorkbenchCapabilityGate::Has( const CIWorkbenchStageBackend* backend, CStageCapabilities::ECapability capability )
{GUCEF_TRACE;

    return GUCEF_NULL == backend || backend->GetCapabilities().Has( capability );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchCapabilityGate::MakeNotAvailableMessage( const CORE::CString& what, const CORE::CString& target, CStageCapabilities::ECapability capability )
{GUCEF_TRACE;

    return what + " is not available for target " + target + ": it lacks " + CStageCapabilities::GetName( capability );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchCapabilityGate::MakeTargetNotLoadedMessage( const CORE::CString& target )
{GUCEF_TRACE;

    return "target " + target + " is not loaded in this workbench";
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::GetWorkspaceRequirement( const CORE::CString& workspaceId, CStageCapabilities::ECapability& capability )
{GUCEF_TRACE;

    if ( CAnimatorWorkspace::WorkspaceId == workspaceId || CRiggingWorkspace::WorkspaceId == workspaceId )
    {
        capability = CStageCapabilities::CAPABILITY_POSEEDITING;
        return true;
    }
    if ( CEffectsWorkspace::WorkspaceId == workspaceId )
    {
        capability = CStageCapabilities::CAPABILITY_EFFECTS;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::IsWorkspaceAvailable( const CIWorkbenchStageBackend* backend, const CORE::CString& workspaceId, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    CStageCapabilities::ECapability capability = CStageCapabilities::CAPABILITY_COUNT;
    if ( GUCEF_NULL == backend || !GetWorkspaceRequirement( workspaceId, capability ) || backend->GetCapabilities().Has( capability ) )
        return true;
    message = MakeNotAvailableMessage( "the mode " + workspaceId, backend->GetCookTarget(), capability );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::GetDisplayModeRequirement( EStageDisplayMode mode, CStageCapabilities::ECapability& capability )
{GUCEF_TRACE;

    if ( STAGEDISPLAYMODE_WEIGHT_COLOURS == mode )
    {
        capability = CStageCapabilities::CAPABILITY_SKINWEIGHTDISPLAY;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::IsDisplayModeAvailable( const CIWorkbenchStageBackend* backend, EStageDisplayMode mode, const CORE::CString& modeName, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    CStageCapabilities::ECapability capability = CStageCapabilities::CAPABILITY_COUNT;
    if ( GUCEF_NULL == backend || !GetDisplayModeRequirement( mode, capability ) || backend->GetCapabilities().Has( capability ) )
        return true;
    message = MakeNotAvailableMessage( "the display mode " + modeName, backend->GetCookTarget(), capability );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::GetToolRequirement( const CORE::CString& toolName, CStageCapabilities::ECapability& capability )
{GUCEF_TRACE;

    // the tools that pose a model on the stage or play a clip on it
    if ( "rig_edit" == toolName || "rig_pose_test" == toolName || "rig_undo" == toolName || "rig_redo" == toolName || "rig_save" == toolName ||
         "clip_preview" == toolName || "clip_edit" == toolName )
    {
        capability = CStageCapabilities::CAPABILITY_POSEEDITING;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchCapabilityGate::CheckToolCall( const CIWorkbenchStageBackend* mainBackend, const CWorkbenchStageBackendRegistry* registry, const CORE::CString& toolName,
                                         const CORE::CDataNode& arguments, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    const CIWorkbenchStageBackend* backend = mainBackend;
    const CORE::CString requested = arguments.GetAttributeValue( "cookTarget" ).AsString().Lowercase();
    if ( !requested.IsNULLOrEmpty() && ( GUCEF_NULL == mainBackend || requested != mainBackend->GetCookTarget() ) )
    {
        const CIWorkbenchStageBackend* found = GUCEF_NULL != registry ? registry->TryGet( requested ) : GUCEF_NULL;
        if ( GUCEF_NULL == found )
        {
            message = MakeTargetNotLoadedMessage( requested );
            return false;
        }
        message = "target " + requested + " has no window in this workbench: the main window shows " + ( GUCEF_NULL != mainBackend ? mainBackend->GetCookTarget() : CORE::CString( "no target" ) );
        return false;
    }
    CStageCapabilities::ECapability capability = CStageCapabilities::CAPABILITY_COUNT;
    if ( GUCEF_NULL == backend || !GetToolRequirement( toolName, capability ) || backend->GetCapabilities().Has( capability ) )
        return true;
    message = MakeNotAvailableMessage( "the tool " + toolName, backend->GetCookTarget(), capability );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
