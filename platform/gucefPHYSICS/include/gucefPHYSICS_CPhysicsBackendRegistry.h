/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H
#define GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTGLOBALONREGISTRY_H
#include "gucefCORE_CTGlobalONRegistry.h"
#define GUCEF_CORE_CTGLOBALONREGISTRY_H
#endif /* GUCEF_CORE_CTGLOBALONREGISTRY_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSBACKEND_H
#include "gucefPHYSICS_CPhysicsBackend.h"
#define GUCEF_PHYSICS_CPHYSICSBACKEND_H
#endif /* GUCEF_PHYSICS_CPHYSICSBACKEND_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Thread-safe registry of physics backends by lower-case name (design §4.11, §15.2).
 *  The built-in backend ("builtin") is registered automatically by CPhysicsGlobal.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsBackendRegistry : public CORE::CTGlobalONRegistry< CPhysicsBackend, MT::CMutex >
{
    public:

    CPhysicsBackendRegistry( void );
    virtual ~CPhysicsBackendRegistry() GUCEF_VIRTUAL_OVERRIDE;

    bool RegisterBackend( const TPhysicsBackendPtr& backend, bool builtIn = false );
    bool UnregisterBackend( const CORE::CString& name );
    bool TryFindBackend( const CORE::CString& name, TPhysicsBackendPtr& outBackend ) const;
    TPhysicsBackendPtr GetDefaultBackend( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPhysicsBackendRegistry( const CPhysicsBackendRegistry& src );
    CPhysicsBackendRegistry& operator=( const CPhysicsBackendRegistry& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSBACKENDREGISTRY_H ? */
