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

#ifndef GUCEF_PHYSICS_CTPHYSICSSCENE2D_H
#define GUCEF_PHYSICS_CTPHYSICSSCENE2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSWORLD2D_H
#include "gucefPHYSICS_CTPhysicsWorld2D.h"
#define GUCEF_PHYSICS_CTPHYSICSWORLD2D_H
#endif /* GUCEF_PHYSICS_CTPHYSICSWORLD2D_H ? */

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
 *  High-level scene facade owning a native CTPhysicsWorld2D (design §26.2).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsScene2D
{
    public:

    typedef CTPhysicsWorld2D< T, TPosition > TWorld2D;
    typedef typename TWorld2D::TVector2 TVector2;
    typedef typename TWorld2D::TPosVector2 TPosVector2;
    typedef typename TWorld2D::TBodyDesc TBodyDesc;
    typedef typename TWorld2D::TJointDesc TJointDesc;
    typedef typename TWorld2D::TAreaEffector TAreaEffector;
    typedef typename TWorld2D::TRayHit TRayHit;

    CTPhysicsScene2D( void );
    ~CTPhysicsScene2D();

    const TWorld2D& GetWorld( void ) const { return m_world; }
    TWorld2D& GetWorldMutable( void ) { return m_world; }

    SPhysicsObjectId AddBody( const TBodyDesc& desc );
    bool RemoveBody( const SPhysicsObjectId& id );
    SPhysicsObjectId AddJoint( const TJointDesc& desc );
    UInt32 AddAreaEffector( const TAreaEffector& eff );

    void Step( const T& dt );
    bool RayCast( const TPosVector2& origin, const TVector2& dir, const T& maxDist, TRayHit& outHit, UInt64 layerMask = 0xFFFFFFFFFFFFFFFFULL ) const;
    void OverlapCircle( const TPosVector2& center, const T& radius, GUCEF::vector< SPhysicsObjectId >& outBodies, UInt64 layerMask = 0xFFFFFFFFFFFFFFFFULL ) const;
    UInt64 ComputeStateHash( void ) const;

    private:

    TWorld2D m_world;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsScene2D< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSCENE2D_H ? */
