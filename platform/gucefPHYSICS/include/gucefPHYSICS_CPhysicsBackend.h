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

#ifndef GUCEF_PHYSICS_CPHYSICSBACKEND_H
#define GUCEF_PHYSICS_CPHYSICSBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H
#include "gucefPHYSICS_CTPhysicsSceneSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H
#include "gucefPHYSICS_CPhysicsBackendCapabilities.h"
#define GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H
#endif /* GUCEF_PHYSICS_CPHYSICSBACKENDCAPABILITIES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T, typename TPosition > class GUCEF_PHYSICS_TEMPLATE_FORWARD CTPhysicsScene;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Abstract physics backend factory registered in CPhysicsBackendRegistry
 *  (design §4.11, §15.2). Implemented by CBuiltinPhysicsBackend ("builtin")
 *  and optional backend plugins ("jolt", "box2d").
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsBackend
{
    public:

    CPhysicsBackend( void );
    virtual ~CPhysicsBackend();

    virtual CORE::CString GetName( void ) const = 0;
    virtual CORE::CString GetDescription( void ) const;
    virtual void GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const = 0;

    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float32, Float32 >& settings,
                                        CTPhysicsScene< Float32, Float32 >*& outScene ) = 0;
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float32, Float64 >& settings,
                                        CTPhysicsScene< Float32, Float64 >*& outScene );
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float64, Float64 >& settings,
                                        CTPhysicsScene< Float64, Float64 >*& outScene );
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >& settings,
                                        CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >*& outScene );

    virtual void DestroyScene( CTPhysicsScene< Float32, Float32 >* scene );
    virtual void DestroyScene( CTPhysicsScene< Float32, Float64 >* scene );
    virtual void DestroyScene( CTPhysicsScene< Float64, Float64 >* scene );
    virtual void DestroyScene( CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >* scene );
};

typedef CORE::CTSharedPtr< CPhysicsBackend, MT::CMutex > TPhysicsBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSBACKEND_H ? */
