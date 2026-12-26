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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENE_H
#include "gucefPHYSICS_CTPhysicsScene.h"
#define GUCEF_PHYSICS_CTPHYSICSSCENE_H
#endif /* GUCEF_PHYSICS_CTPHYSICSSCENE_H ? */

#include "gucefPHYSICS_CPhysicsBackend.h"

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

CPhysicsBackend::CPhysicsBackend( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsBackend::~CPhysicsBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhysicsBackend::GetDescription( void ) const
{
    return GetName();
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< Float32, Float64 >& settings,
                              CTPhysicsScene< Float32, Float64 >*& outScene )
{
    (void) settings;
    outScene = GUCEF_NULL;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< Float64, Float64 >& settings,
                              CTPhysicsScene< Float64, Float64 >*& outScene )
{
    (void) settings;
    outScene = GUCEF_NULL;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >& settings,
                              CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >*& outScene )
{
    (void) settings;
    outScene = GUCEF_NULL;
    return PHYSICSRESULT_UNSUPPORTED;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsBackend::DestroyScene( CTPhysicsScene< Float32, Float32 >* scene )
{
    // GUCEF_ALLOC_JUSTIFIED: default scene destruction matching CreateScene allocation
    GUCEF_DELETE scene;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsBackend::DestroyScene( CTPhysicsScene< Float32, Float64 >* scene )
{
    // GUCEF_ALLOC_JUSTIFIED: default scene destruction matching CreateScene allocation
    GUCEF_DELETE scene;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsBackend::DestroyScene( CTPhysicsScene< Float64, Float64 >* scene )
{
    // GUCEF_ALLOC_JUSTIFIED: default scene destruction matching CreateScene allocation
    GUCEF_DELETE scene;
}

/*-------------------------------------------------------------------------*/

void
CPhysicsBackend::DestroyScene( CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >* scene )
{
    // GUCEF_ALLOC_JUSTIFIED: default scene destruction matching CreateScene allocation
    GUCEF_DELETE scene;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
