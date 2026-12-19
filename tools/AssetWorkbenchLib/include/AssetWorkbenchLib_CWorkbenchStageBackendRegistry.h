/*
 *  AssetWorkbenchLib: the stage backends of the loaded cook targets, one per target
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CEVENT_H
#include "CEvent.h"
#define GUCEF_CORE_CEVENT_H
#endif /* GUCEF_CORE_CEVENT_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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

/**
 *  The stage backends of the loaded cook targets, keyed by CIWorkbenchStageBackend::GetCookTarget(). Backends of different
 *  targets coexist; a second backend for a target that has one is refused. The registry does not own the backends: a backend
 *  unregisters before it is destroyed.
 *
 *  Both events carry the cook target as TCloneableString and are sent on the thread that registers or unregisters. The lookups
 *  and the list may be used from any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchStageBackendRegistry : public CORE::CNotifier
{
    public:

    /** TCloneableString: the cook target of a backend that was registered; the backend can be found with TryGet() */
    static const CORE::CEvent BackendRegisteredEvent;

    /** TCloneableString: the cook target of a backend that is about to be unregistered; it can still be found with TryGet() while the event is handled, so the windows and stages made with it can be closed */
    static const CORE::CEvent BackendUnregisteringEvent;

    static void RegisterEvents( void );

    CWorkbenchStageBackendRegistry( void );

    virtual ~CWorkbenchStageBackendRegistry() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Adds a backend under its cook target. False, with an error in the log, for a backend without a cook target and for a target
     *  that has a backend already (also the same backend)
     */
    bool Register( CIWorkbenchStageBackend& backend );

    /** Removes a backend that is registered; false when this backend is not the one of its target */
    bool Unregister( CIWorkbenchStageBackend& backend );

    /** The backend of a cook target; NULL when there is none */
    CIWorkbenchStageBackend* TryGet( const CORE::CString& cookTarget ) const;

    /**
     *  The backend whose window backend made a window: the one whose GetWindowBackendName() is the property GRAPHICS_API of the
     *  window. NULL for a NULL window and for a window of no backend
     */
    CIWorkbenchStageBackend* TryGetForWindow( const GUI::TWindowContextPtr& window ) const;

    /**
     *  The backend that code without a window of its own uses: the one of the cook target "ogre" when it is registered, else the
     *  first that was registered. NULL when there is none
     */
    CIWorkbenchStageBackend* TryGetDefault( void ) const;

    /** The resource locations of the default backend; those of CNullStageResourceLocations without a backend */
    CIStageResourceLocations& GetDefaultResourceLocations( void ) const;

    /** The image decoder of the default backend; that of CNullStageImageDecoder without a backend */
    CIStageImageDecoder& GetDefaultImageDecoder( void ) const;

    UInt32 GetBackendCount( void ) const;

    /** The cook targets that have a backend, in the order they were registered */
    void GetTargets( CORE::CString::StringVector& targets ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchStageBackendRegistry( const CWorkbenchStageBackendRegistry& src );
    CWorkbenchStageBackendRegistry& operator=( const CWorkbenchStageBackendRegistry& src );

    typedef GUCEF::vector< CIWorkbenchStageBackend* > TBackendVector;

    private:

    TBackendVector m_backends;
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */
