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

#ifndef GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H
#define GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  Reference built-in physics backend registered as "builtin" in CPhysicsBackendRegistry
 *  (design §4.11, §15.1, §15.2). Supports all 4 numeric kind pairs, all 12 shapes, all 10
 *  joint types, and all portable capabilities.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CBuiltinPhysicsBackend : public CPhysicsBackend
{
    public:

    static const char* BackendName;

    CBuiltinPhysicsBackend( void );
    virtual ~CBuiltinPhysicsBackend() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float32, Float32 >& settings,
                                        CTPhysicsScene< Float32, Float32 >*& outScene ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float32, Float64 >& settings,
                                        CTPhysicsScene< Float32, Float64 >*& outScene ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float64, Float64 >& settings,
                                        CTPhysicsScene< Float64, Float64 >*& outScene ) GUCEF_VIRTUAL_OVERRIDE;
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >& settings,
                                        CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >*& outScene ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CBUILTINPHYSICSBACKEND_H ? */
