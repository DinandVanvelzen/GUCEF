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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H
#define GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_CTGEOSPACE_H
#include "gucefGEOMETRY_CTGeoSpace.h"
#define GUCEF_GEOMETRY_CTGEOSPACE_H
#endif /* GUCEF_GEOMETRY_CTGEOSPACE_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#include "gucefPHYSICS_SPhysicsObjectId.h"
#define GUCEF_PHYSICS_SPHYSICSOBJECTID_H
#endif /* GUCEF_PHYSICS_SPHYSICSOBJECTID_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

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
 *  Reusable CGeoSpace node sync helper shared by built-in and plugin scenes
 *  (design §4.11, §15.2). Bulk-reads body transforms through CTPhysicsScene::GetTransforms
 *  and writes them to bound CGeoSpace nodes.
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsSceneNodeSync
{
    public:

    typedef T TValue;
    typedef TPosition TPositionValue;
    typedef CTPhysicsScene< T, TPosition > TScene;
    typedef GEOMETRY::CTGeoSpace< TPosition > TSpace;
    typedef MATH::CTTransform3D< T, TPosition > TTransform;

    CTPhysicsSceneNodeSync( void );
    CTPhysicsSceneNodeSync( const CTPhysicsSceneNodeSync& src );
    ~CTPhysicsSceneNodeSync();

    CTPhysicsSceneNodeSync& operator=( const CTPhysicsSceneNodeSync& src );

    bool RegisterBinding( const SPhysicsObjectId& bodyId, TSpace* node );
    bool UnregisterBinding( const SPhysicsObjectId& bodyId );
    void Clear( void );

    UInt32 GetBindingCount( void ) const { return static_cast< UInt32 >( m_bodyIds.size() ); }

    /** Bulk-copies transforms from scene into all bound non-NULL CGeoSpace nodes */
    UInt32 SyncOut( const TScene& scene );

    private:

    GUCEF::vector< SPhysicsObjectId > m_bodyIds;
    GUCEF::vector< TSpace* > m_nodes;
    GUCEF::vector< TTransform > m_scratchTransforms;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSceneNodeSync< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSCENENODESYNC_H ? */
