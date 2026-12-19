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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#include "AssetWorkbenchLib_CStageCapabilities.h"
#define ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPABILITIES_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#include "AssetWorkbenchLib_EStageDisplayMode.h"
#define ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIWorkbenchStageBackend;
class CWorkbenchStageBackendRegistry;

/**
 *  The capability rules of the user interface and of the tools, per cook target. A workspace (mode), a display mode and a tool
 *  that needs a capability of the stage is offered, shown enabled or run only for a target whose backend has it. The functions
 *  take the backend of the window the request is for; a NULL backend stands for a window without a line (a test host) and
 *  offers everything.
 *
 *  Answers name the target and the capability by the name of the flag (CStageCapabilities::GetName()), so a person or an agent
 *  sees what the target lacks.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchCapabilityGate
{
    public:

    /** Whether the backend has the capability; true for a NULL backend */
    static bool Has( const CIWorkbenchStageBackend* backend, CStageCapabilities::ECapability capability );

    /** The capability that the workspace with this id needs. False for a workspace that needs none (and for an unknown id) */
    static bool GetWorkspaceRequirement( const CORE::CString& workspaceId, CStageCapabilities::ECapability& capability );

    /** Whether the backend offers the workspace; 'message' says what the target lacks when not and is empty otherwise */
    static bool IsWorkspaceAvailable( const CIWorkbenchStageBackend* backend, const CORE::CString& workspaceId, CORE::CString& message );

    /** The capability that a display mode of the stage needs. False for a mode that needs none */
    static bool GetDisplayModeRequirement( EStageDisplayMode mode, CStageCapabilities::ECapability& capability );

    /**
     *  Whether the backend offers the display mode; 'message' says what the target lacks when not, with 'modeName' as the name of the
     *  mode, and is empty otherwise
     */
    static bool IsDisplayModeAvailable( const CIWorkbenchStageBackend* backend, EStageDisplayMode mode, const CORE::CString& modeName, CORE::CString& message );

    /** The capability that a tool of the session tool set needs. False for a tool that needs none */
    static bool GetToolRequirement( const CORE::CString& toolName, CStageCapabilities::ECapability& capability );

    /**
     *  Whether a call of a session tool can run for the target it is for. The target is the optional argument "cookTarget" of the
     *  call, else the one of 'mainBackend', the backend of the main window. A target that is not registered in 'registry', or that
     *  has no window in this workbench (it is not the one of 'mainBackend'), is refused; so is a tool that needs a capability the
     *  target lacks. 'message' says why. A NULL 'registry' accepts the target of 'mainBackend' only
     */
    static bool CheckToolCall( const CIWorkbenchStageBackend* mainBackend, const CWorkbenchStageBackendRegistry* registry, const CORE::CString& toolName,
                               const CORE::CDataNode& arguments, CORE::CString& message );

    /** "<what> is not available for target <target>: it lacks <flag name>" */
    static CORE::CString MakeNotAvailableMessage( const CORE::CString& what, const CORE::CString& target, CStageCapabilities::ECapability capability );

    /** "target <target> is not loaded in this workbench" */
    static CORE::CString MakeTargetNotLoadedMessage( const CORE::CString& target );

    private:

    CWorkbenchCapabilityGate( void );
    ~CWorkbenchCapabilityGate();
    CWorkbenchCapabilityGate( const CWorkbenchCapabilityGate& src );
    CWorkbenchCapabilityGate& operator=( const CWorkbenchCapabilityGate& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */
