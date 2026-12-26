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

#ifndef GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H
#include "gucefPHYSICS_CTBuiltinPhysicsScene.h"
#define GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H
#endif /* GUCEF_PHYSICS_CTBUILTINPHYSICSSCENE_H ? */

#include "gucefPHYSICS_CBuiltinPhysicsBackend.h"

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

const char* CBuiltinPhysicsBackend::BackendName = "builtin";

/*-------------------------------------------------------------------------*/

CBuiltinPhysicsBackend::CBuiltinPhysicsBackend( void )
    : CPhysicsBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBuiltinPhysicsBackend::~CBuiltinPhysicsBackend()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBuiltinPhysicsBackend::GetName( void ) const
{
    return CORE::CString( BackendName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBuiltinPhysicsBackend::GetDescription( void ) const
{
    return CORE::CString( "GUCEF built-in deterministic rigid-body physics backend" );
}

/*-------------------------------------------------------------------------*/

void
CBuiltinPhysicsBackend::GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const
{
    capabilities.Clear();
    capabilities.m_supportedKindPairs = PHYSICSKINDPAIR_ALL;
    capabilities.m_supports3D = true;
    capabilities.m_supports2D = true;
    capabilities.m_determinismF32 = PHYSICSDETERMINISM_SAME_BINARY;
    capabilities.m_determinismF64 = PHYSICSDETERMINISM_SAME_BINARY;
    capabilities.m_determinismFixed = PHYSICSDETERMINISM_BITEXACT;

    for ( UInt32 s = static_cast< UInt32 >( PHYSICSSHAPE_SPHERE ); s < static_cast< UInt32 >( PHYSICSSHAPE_COUNT ); ++s )
        capabilities.m_supportedShapeMask |= ( 1U << s );
    for ( UInt32 j = static_cast< UInt32 >( PHYSICSJOINT_FIXED ); j < static_cast< UInt32 >( PHYSICSJOINT_COUNT ); ++j )
        capabilities.m_supportedJointMask |= ( 1U << j );

    capabilities.m_featureFlags = PHYSICSFEATURE_ALL;
    capabilities.m_maxLayers = 64U;
    capabilities.m_supportsMultithreading = true;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CBuiltinPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< Float32, Float32 >& settings,
                                     CTPhysicsScene< Float32, Float32 >*& outScene )
{
    // GUCEF_ALLOC_JUSTIFIED: caller releases scene via DestroyScene
    outScene = GUCEF_NEW CTBuiltinPhysicsScene< Float32, Float32 >( this, settings );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CBuiltinPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< Float32, Float64 >& settings,
                                     CTPhysicsScene< Float32, Float64 >*& outScene )
{
    // GUCEF_ALLOC_JUSTIFIED: caller releases scene via DestroyScene
    outScene = GUCEF_NEW CTBuiltinPhysicsScene< Float32, Float64 >( this, settings );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CBuiltinPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< Float64, Float64 >& settings,
                                     CTPhysicsScene< Float64, Float64 >*& outScene )
{
    // GUCEF_ALLOC_JUSTIFIED: caller releases scene via DestroyScene
    outScene = GUCEF_NEW CTBuiltinPhysicsScene< Float64, Float64 >( this, settings );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CBuiltinPhysicsBackend::CreateScene( const CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >& settings,
                                     CTPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >*& outScene )
{
    // GUCEF_ALLOC_JUSTIFIED: caller releases scene via DestroyScene
    outScene = GUCEF_NEW CTBuiltinPhysicsScene< MATH::TFixed32_32, MATH::TFixed32_32 >( this, settings );
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
