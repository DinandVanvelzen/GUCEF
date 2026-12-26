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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPHYSICS_CPhysicsBackendRegistry.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsBackendRegistry::CPhysicsBackendRegistry( void )
    : CORE::CTGlobalONRegistry< CPhysicsBackend, MT::CMutex >()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsBackendRegistry::~CPhysicsBackendRegistry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendRegistry::RegisterBackend( const TPhysicsBackendPtr& backend, bool builtIn )
{
    if ( backend.IsNULL() )
        return false;
    const CORE::CString key = backend->GetName().Lowercase();
    if ( key.IsNULLOrEmpty() )
        return false;
    if ( builtIn )
        return TryRegisterBuiltIn( key, backend );
    return TryRegister( key, backend );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendRegistry::UnregisterBackend( const CORE::CString& name )
{
    return TryUnregister( name.Lowercase() );
}

/*-------------------------------------------------------------------------*/

bool
CPhysicsBackendRegistry::TryFindBackend( const CORE::CString& name, TPhysicsBackendPtr& outBackend ) const
{
    TRegisteredObjPtr found;
    if ( TryLookup( name.Lowercase(), found ) )
    {
        outBackend = TPhysicsBackendPtr( found );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TPhysicsBackendPtr
CPhysicsBackendRegistry::GetDefaultBackend( void ) const
{
    TRegisteredObjPtr found;
    if ( TryLookup( "builtin", found ) )
        return TPhysicsBackendPtr( found );

    TRegisteredObjPtrVector all;
    GetRegisteredObjs( all );
    if ( !all.empty() )
        return TPhysicsBackendPtr( all[ 0 ] );
    return TPhysicsBackendPtr();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhysicsBackendRegistry::GetClassTypeName( void ) const
{
    static const CORE::CString typeName( "GUCEF::PHYSICS::CPhysicsBackendRegistry" );
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
