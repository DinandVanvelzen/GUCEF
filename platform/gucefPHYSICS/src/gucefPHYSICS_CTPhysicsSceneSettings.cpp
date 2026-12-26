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

#include "gucefPHYSICS_CTPhysicsSceneSettings.h"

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

template < typename T, typename TPosition >
CTPhysicsSceneSettings< T, TPosition >::CTPhysicsSceneSettings( void )
    : m_worldSettings()
    , m_backendOptions()
    , m_simulationSpace( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneSettings< T, TPosition >::CTPhysicsSceneSettings( const TWorldSettings& worldSettings,
                                                                TSpace* simulationSpace )
    : m_worldSettings( worldSettings )
    , m_backendOptions()
    , m_simulationSpace( simulationSpace )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneSettings< T, TPosition >::CTPhysicsSceneSettings( const CTPhysicsSceneSettings& src )
    : m_worldSettings( src.m_worldSettings )
    , m_backendOptions( src.m_backendOptions )
    , m_simulationSpace( src.m_simulationSpace )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneSettings< T, TPosition >::~CTPhysicsSceneSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

template < typename T, typename TPosition >
CTPhysicsSceneSettings< T, TPosition >&
CTPhysicsSceneSettings< T, TPosition >::operator=( const CTPhysicsSceneSettings& src )
{
    if ( this != &src )
    {
        m_worldSettings = src.m_worldSettings;
        m_backendOptions = src.m_backendOptions;
        m_simulationSpace = src.m_simulationSpace;
    }
    return *this;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPLICIT INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float32, Float32 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float32, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< Float64, Float64 >;
GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX CTPhysicsSceneSettings< MATH::TFixed32_32, MATH::TFixed32_32 >;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
