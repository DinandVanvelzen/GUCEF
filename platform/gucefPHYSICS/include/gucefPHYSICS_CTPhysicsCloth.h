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

#ifndef GUCEF_PHYSICS_CTPHYSICSCLOTH_H
#define GUCEF_PHYSICS_CTPHYSICSCLOTH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#include "gucefPHYSICS_CTDeformableSolver.h"
#define GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#endif /* GUCEF_PHYSICS_CTDEFORMABLESOLVER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H
#include "gucefPHYSICS_SPhysicsClothDesc.h"
#define GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSCLOTHDESC_H ? */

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

template < typename T, typename TPosition > class CTPhysicsWorld;
template < typename T, typename TPosition > class CTPhysicsForceFieldManager;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Sub-stepped XPBD cloth solver with structural/shear distance edges,
 *  isometric dihedral bending, long-range tethers, backstop spheres,
 *  aerodynamic wind drag/lift, analytic rigid proxy collisions, and
 *  spatial-hash self-collision (design §23.2).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsCloth
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef SPhysicsClothDesc< T > TDesc;
    typedef SPhysicsDeformableColliderProxy< T > TColliderProxy;
    typedef SPhysicsSkinTargetVertex< T > TSkinTarget;
    typedef CTDeformableSolver< T, TPosition > TSolver;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsForceFieldManager< T, TPosition > TForceFieldManager;

    CTPhysicsCloth( void );
    ~CTPhysicsCloth();

    void Clear( void );

    void SetDesc( const TDesc& desc ) { m_desc = desc; }
    const TDesc& GetDesc( void ) const { return m_desc; }

    void InitializeGrid( UInt32 cols,
                         UInt32 rows,
                         const T& spacingX,
                         const T& spacingZ,
                         const TVector3& origin,
                         const T& massPerVertex );

    void InitializeMesh( const GUCEF::vector< TVector3 >& vertices,
                         const GUCEF::vector< T >& invMasses,
                         const GUCEF::vector< UInt32 >& triangleIndices );

    void PinVertex( UInt32 vertexIdx, bool pinned );
    void BuildTethersFromPinnedVertices( void );
    void SetSkinTargets( const GUCEF::vector< TSkinTarget >& targets );
    void SetConstantWind( const TVector3& wind ) { m_constantWind = wind; }
    const TVector3& GetConstantWind( void ) const { return m_constantWind; }

    void AddColliderProxy( const TColliderProxy& proxy );
    void ClearColliderProxies( void );

    void Step( const T& dt,
               TWorld* world = GUCEF_NULL,
               const TForceFieldManager* forceFields = GUCEF_NULL );

    UInt32 GetVertexCount( void ) const { return static_cast< UInt32 >( m_positions.size() ); }
    UInt32 GetTriangleCount( void ) const { return static_cast< UInt32 >( m_triangles.size() / 3U ); }
    UInt32 GetDistanceConstraintCount( void ) const { return static_cast< UInt32 >( m_distanceConstraints.size() ); }
    UInt32 GetBendConstraintCount( void ) const { return static_cast< UInt32 >( m_bendConstraints.size() ); }
    UInt32 GetTetherConstraintCount( void ) const { return static_cast< UInt32 >( m_tetherConstraints.size() ); }
    UInt32 GetDistanceColorCount( void ) const { return m_distanceColorCount; }
    UInt32 GetBendColorCount( void ) const { return m_bendColorCount; }
    UInt32 GetSelfCollisionContactCount( void ) const { return m_lastSelfCollisionCount; }

    TVector3 GetVertexPosition( UInt32 vertexIdx ) const;
    void SetVertexPosition( UInt32 vertexIdx, const TVector3& pos );
    TVector3 GetVertexVelocity( UInt32 vertexIdx ) const;

    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: compact XPBD distance constraint record
    struct SDistanceConstraint
    {
        UInt32 i0;
        UInt32 i1;
        T restLen;
        T compliance;
        T lambda;
        UInt32 color;
    };

    // GUCEF_STRUCT_JUSTIFIED: compact XPBD dihedral bend constraint record
    struct SBendConstraint
    {
        UInt32 i0;
        UInt32 i1;
        UInt32 i2;
        UInt32 i3;
        T restAngle;
        T compliance;
        T lambda;
        UInt32 color;
    };

    // GUCEF_STRUCT_JUSTIFIED: long-range tether constraint linking unpinned vertex to anchor
    struct STetherConstraint
    {
        UInt32 anchorIdx;
        UInt32 vertexIdx;
        T maxDist;
    };

    // GUCEF_STRUCT_JUSTIFIED: internal edge record used to extract shared-edge dihedral bends
    struct SSharedEdge
    {
        UInt32 a;
        UInt32 b;
        UInt32 opp;
    };

    void BuildConstraintsFromTriangles( void );
    void BuildConstraintColors( void );
    bool AreVerticesAdjacent( UInt32 a, UInt32 b ) const;
    void SolveSelfCollisions( const T& thickness );

    TDesc m_desc;
    TVector3 m_constantWind;
    TSolver m_solver;

    GUCEF::vector< TVector3 > m_positions;
    GUCEF::vector< TVector3 > m_prevPositions;
    GUCEF::vector< TVector3 > m_velocities;
    GUCEF::vector< T > m_invMasses;
    GUCEF::vector< T > m_restInvMasses;
    GUCEF::vector< UInt32 > m_triangles;
    GUCEF::vector< TSkinTarget > m_skinTargets;
    GUCEF::vector< TColliderProxy > m_colliders;

    GUCEF::vector< SDistanceConstraint > m_distanceConstraints;
    GUCEF::vector< SBendConstraint > m_bendConstraints;
    GUCEF::vector< STetherConstraint > m_tetherConstraints;
    GUCEF::vector< UInt32 > m_distanceOrder;
    GUCEF::vector< UInt32 > m_bendOrder;
    UInt32 m_distanceColorCount;
    UInt32 m_bendColorCount;

    GUCEF::vector< Int32 > m_hashCellHead;
    GUCEF::vector< Int32 > m_hashNext;
    GUCEF::vector< UInt64 > m_edgeSetKeys;
    UInt32 m_lastSelfCollisionCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsCloth< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSCLOTH_H ? */
