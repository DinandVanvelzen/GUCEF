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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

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

class CWorkbenchStageBackendRegistry;

/**
 *  Chooses the cook target the main window opens on. The target comes from the command line (--cook-target), else from the
 *  settings member startCookTarget, else it is "ogre". A value that is not a cook target of the workbench ("ogre", "ogrenext";
 *  any letter case) is noted and ignored, and the next source is taken. When the backend of the target is not registered or not
 *  usable for the use, the first other registered backend that is usable is taken, with a note that names the reason (unless the
 *  caller does not want a fallback: a capture of one target is not made by another). When no backend is usable, Resolve() fails
 *  and GetProblem() says so.
 *
 *  The notes are lines for the report of the workbench, in the order they were found.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStartTargetResolver
{
    public:

    static const CORE::CString DefaultTarget;       /**< "ogre" */

    CWorkbenchStartTargetResolver( void );

    ~CWorkbenchStartTargetResolver();

    /** Whether the name is a cook target of the workbench: "ogre" or "ogrenext", in any letter case */
    static bool IsKnownTarget( const CORE::CString& target );

    /**
     *  Chooses the target. 'commandLineTarget' and 'settingsTarget' may be empty. False when no backend is usable for 'use' (with
     *  'allowFallback' false: when the backend of the requested target is not)
     */
    bool Resolve( const CWorkbenchStageBackendRegistry& registry, const CORE::CString& commandLineTarget, const CORE::CString& settingsTarget,
                  EStageUse use = STAGEUSE_WINDOWS, bool allowFallback = true );

    /** The cook target the window opens on, in lower case; empty before Resolve() and after a failure */
    const CORE::CString& GetTarget( void ) const;

    /** The backend of GetTarget(); NULL before Resolve() and after a failure */
    CIWorkbenchStageBackend* GetBackend( void ) const;

    /** The target that was asked for before the fallbacks: the command line, the settings or the default */
    const CORE::CString& GetRequestedTarget( void ) const;

    /** Whether the target is not the one that was asked for */
    bool IsFallback( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    /** Why Resolve() failed; empty otherwise */
    const CORE::CString& GetProblem( void ) const;

    private:

    CWorkbenchStartTargetResolver( const CWorkbenchStartTargetResolver& src );
    CWorkbenchStartTargetResolver& operator=( const CWorkbenchStartTargetResolver& src );

    private:

    CORE::CString m_target;
    CORE::CString m_requestedTarget;
    CIWorkbenchStageBackend* m_backend;
    CORE::CString::StringVector m_notes;
    CORE::CString m_problem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H ? */
