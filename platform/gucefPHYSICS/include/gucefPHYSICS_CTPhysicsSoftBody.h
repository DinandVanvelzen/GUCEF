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

#ifndef GUCEF_PHYSICS_CTPHYSICSSOFTBODY_H
#define GUCEF_PHYSICS_CTPHYSICSSOFTBODY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#include "gucefPHYSICS_CTDeformableSolver.h"
#define GUCEF_PHYSICS_CTDEFORMABLESOLVER_H
#endif /* GUCEF_PHYSICS_CTDEFORMABLESOLVER_H ? */

#ifndef GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H
#include "gucefPHYSICS_SPhysicsSoftBodyDesc.h"
#define GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H
#endif /* GUCEF_PHYSICS_SPHYSICSSOFTBODYDESC_H ? */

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
 *  Tetrahedral FEM soft-body solver supporting Neo-Hookean and St. Venant-Kirchhoff
 *  constitutive models, volume preservation, rotation-invariant plastic yield,
 *  vertex-disjoint colouring, and two-way rigid-body coupling (design §23.4).
 */
template < typename T, typename TPosition = T >
class GUCEF_PHYSICS_TEMPLATE_PUBLIC CTPhysicsSoftBody
{
    public:

    typedef CTPhysicsKindTraits< T > TKind;
    typedef MATH::CTNumericTraits< T > TMathTraits;
    typedef MATH::CTVector3D< T > TVector3;
    typedef MATH::CTVector3D< TPosition > TPosVector3;
    typedef SPhysicsSoftBodyDesc< T > TDesc;
    typedef SPhysicsDeformableColliderProxy< T > TColliderProxy;
    typedef CTDeformableSolver< T, TPosition > TSolver;
    typedef CTPhysicsWorld< T, TPosition > TWorld;
    typedef CTPhysicsForceFieldManager< T, TPosition > TForceFieldManager;

    CTPhysicsSoftBody( void );
    ~CTPhysicsSoftBody();

    void Clear( void );

    void SetDesc( const TDesc& desc ) { m_desc = desc; }
    const TDesc& GetDesc( void ) const { return m_desc; }

    void InitializeTetBox( const TVector3& halfExtents,
                           const TVector3& origin,
                           const T& totalMass );

    void InitializeTetMesh( const GUCEF::vector< TVector3 >& vertices,
                            const GUCEF::vector< T >& invMasses,
                            const GUCEF::vector< UInt32 >& tetIndices );

    void PinVertex( UInt32 vertexIdx, bool pinned );
    void AddColliderProxy( const TColliderProxy& proxy );
    void ClearColliderProxies( void );

    void Step( const T& dt,
               TWorld* world = GUCEF_NULL,
               const TForceFieldManager* forceFields = GUCEF_NULL );

    UInt32 GetVertexCount( void ) const { return static_cast< UInt32 >( m_positions.size() ); }
    UInt32 GetTetCount( void ) const { return static_cast< UInt32 >( m_tets.size() ); }
    UInt32 GetTetColorCount( void ) const { return m_tetColorCount; }

    TVector3 GetVertexPosition( UInt32 vertexIdx ) const;
    void SetVertexPosition( UInt32 vertexIdx, const TVector3& pos );
    TVector3 GetVertexVelocity( UInt32 vertexIdx ) const;
    void SetVertexVelocity( UInt32 vertexIdx, const TVector3& vel );

    T GetRestTotalVolume( void ) const { return m_restTotalVolume; }
    T ComputeTotalVolume( void ) const;
    TVector3 ComputeCenterOfMass( void ) const;
    TVector3 ComputeTotalLinearMomentum( void ) const;
    T GetTetPlasticAmount( UInt32 tetIdx ) const;

    UInt64 ComputeStateHash( void ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: compact column-major 3x3 matrix for FEM deformation gradients
    struct SMat3
    {
        TVector3 c0;
        TVector3 c1;
        TVector3 c2;

        static SMat3 Identity( void );
        static SMat3 FromColumns( const TVector3& a, const TVector3& b, const TVector3& c );
        static SMat3 Mul( const SMat3& a, const SMat3& b );
        static SMat3 MulTransposeB( const SMat3& a, const SMat3& b );
        static SMat3 MulTransposeA( const SMat3& a, const SMat3& b );
        static SMat3 Scale( const SMat3& a, const T& s );
        static SMat3 Add( const SMat3& a, const SMat3& b );
        static T Det( const SMat3& m );
        static SMat3 Cofactor( const SMat3& m );
        static bool Inverse( const SMat3& m, SMat3& outInv );
        static T FrobNormSq( const SMat3& m );
        static T Trace( const SMat3& m );
    };

    // GUCEF_STRUCT_JUSTIFIED: per-tetrahedron FEM rest data and Lagrange multipliers
    struct STetRecord
    {
        UInt32 v[ 4 ];
        SMat3 dmInv;
        SMat3 fpInv;
        T restVolume;
        T lambdaDev;
        T lambdaHyd;
        T plasticAmount;
        UInt32 color;
    };

    void BuildTetColors( void );
    void SolveTetNeoHookean( STetRecord& tet, const T& mu, const T& lambdaLame, const T& dt );
    void SolveTetStvk( STetRecord& tet, const T& mu, const T& lambdaLame, const T& dt );
    void UpdateTetPlasticity( STetRecord& tet );
    void ApplyTetGradientStep( STetRecord& tet,
                               const TVector3& g0,
                               const TVector3& g1,
                               const TVector3& g2,
                               const TVector3& g3,
                               const T& constraintVal,
                               const T& alphaTilde,
                               T& lambdaInOut,
                               const T& maxVertDisp );

    TDesc m_desc;
    TSolver m_solver;

    GUCEF::vector< TVector3 > m_positions;
    GUCEF::vector< TVector3 > m_prevPositions;
    GUCEF::vector< TVector3 > m_velocities;
    GUCEF::vector< T > m_invMasses;
    GUCEF::vector< T > m_restInvMasses;
    GUCEF::vector< STetRecord > m_tets;
    GUCEF::vector< UInt32 > m_tetOrder;
    GUCEF::vector< TColliderProxy > m_colliders;
    UInt32 m_tetColorCount;
    T m_restTotalVolume;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float32, Float32 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float32, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< Float64, Float64 >;
GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX CTPhysicsSoftBody< MATH::TFixed32_32, MATH::TFixed32_32 >;
#endif /* GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSSOFTBODY_H ? */
