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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H
#define GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_GEOMETRY_CTGEOSPACE_H
#include "gucefGEOMETRY_CTGeoSpace.h"
#define GUCEF_GEOMETRY_CTGEOSPACE_H
#endif /* GUCEF_GEOMETRY_CTGEOSPACE_H ? */

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#include "gucefPHYSICS_CTPhysicsWorldSettings.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLDSETTINGS_H ? */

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
 *  Backend-neutral scene creation settings passed to CPhysicsBackend::CreateScene
 *  (design §4.11, §15.2). Wraps CTPhysicsWorldSettings plus backend-specific options
 *  and an optional caller-owned CGeoSpace simulation space.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsSceneSettings
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsWorldSettings< T > TWorldSettings;
    typedef GEOMETRY::CTGeoSpace< TPosition > TSpace;

    CTPhysicsSceneSettings( void );
    explicit CTPhysicsSceneSettings( const TWorldSettings& worldSettings, TSpace* simulationSpace = GUCEF_NULL );
    CTPhysicsSceneSettings( const CTPhysicsSceneSettings& src );
    ~CTPhysicsSceneSettings();

    CTPhysicsSceneSettings& operator=( const CTPhysicsSceneSettings& src );

    TWorldSettings m_worldSettings;
    CORE::CValueList m_backendOptions;
    TSpace* m_simulationSpace;          /**< runtime-only; scene creates its own root space if NULL */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSCENESETTINGS_H ? */
