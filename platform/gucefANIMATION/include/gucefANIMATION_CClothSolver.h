/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_CCLOTHSOLVER_H
#define GUCEF_ANIMATION_CCLOTHSOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLOTHDEFINITION_H
#include "gucefANIMATION_CClothDefinition.h"
#define GUCEF_ANIMATION_CCLOTHDEFINITION_H
#endif /* GUCEF_ANIMATION_CCLOTHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H
#include "gucefANIMATION_CClothColliderSet.h"
#define GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H
#endif /* GUCEF_ANIMATION_CCLOTHCOLLIDERSET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The simulation of a garment by extended position based dynamics (XPBD) in world space. The simulation vertices
 *  follow the skin kinematically (the targets); the free ones move under gravity and the constraints and are limited
 *  by the targets. A step of 'dt' seconds is split in ceil( dt * solverFrequency ) substeps, each with
 *  'solverIterations' passes over the constraints in a fixed order, so equal inputs give equal results.
 *
 *  The constraints, per substep and iteration in this order: edge stretch (compliance from the edge stiffness; with a
 *  2D pattern the rest length is the pattern length and the stiffness runs from warp, along the pattern X axis, to
 *  weft, along its Y axis), bending (the distance of the two vertices opposite an interior edge), long range tethers
 *  (the distance to an anchor may not pass its rest length times tetherScale), maximum distance (a sphere around the
 *  target), backstop (a sphere of backstopRadius behind the target, backstopDistance along the inverted target
 *  normal, that the vertex stays out of), collision with the CClothColliderSet at collisionThickness, and self
 *  collision (vertices that are not near each other in the rest state keep selfCollisionThickness apart).
 *  The prediction applies gravity, drag and lift, damping, and the anim drive (a share of the way to the target).
 *  Friction reduces the sliding of a vertex that was pushed out of a collider.
 *
 *  The parameters of the definition, a value per vertex through the weight map or the value 'low' (the ones marked
 *  global use 'low' only). The parameters that are not in the definition have the default:
 *  - gravityScale (1), edgeStiffness (1), edgeStiffnessWeft (the value of edgeStiffness), bendingStiffness (0.5),
 *    tetherStiffness (1), animDrive (0, 1 makes the vertex kinematic), drag (0), lift (0);
 *    stiffness runs from 0 (compliance MaxCompliance) to 1 (rigid);
 *  - tetherScale (1), maxDistance (not limited; a vertex with the value 0 is kinematic), backstopDistance (0),
 *    backstopRadius (0: no backstop);
 *  - global: gravity (9.80665 scene units per second squared, towards -Y), damping (0.01 per second), friction (0.2),
 *    collisionThickness (0), selfCollisionThickness (0: off), selfCollisionStiffness (1), linearVelocityScale (1) and
 *    angularVelocityScale (1) (the share of the motion of the world transform that is felt as inertia: 0 carries the
 *    garment along), solverFrequency (60), solverIterations (4), sleepThreshold (0: never; a speed in scene
 *    units per second under which the solver sleeps until the targets move).
 *  Drag and lift act on the velocity relative to the wind along the vertex normal n: acceleration -drag * vn * n and
 *  lift * vn * ( vrel - vn * n ) with vn = n . vrel.
 *
 *  Bind() once; Reset() puts the garment on the targets of a pose; Step() per frame; ResolveRender() gives the render
 *  vertices. One owner thread at a time.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CClothSolver
{
    public:

    typedef MATH::TFloat32Vector3D TVector;
    typedef MATH::TFloat32Quaternion TQuaternion;
    typedef GUCEF::vector< TVector > TVectorVector;
    typedef GUCEF::vector< Float32 > TFloatVector;

    static const Float32 MaxCompliance;

    CClothSolver( void );

    /** Binds the definition (which must outlive the solver and stay unchanged) to the skeleton the cloth skins on; false, with the problem, when it cannot */
    bool Bind( const CClothDefinition& definition, const CSkeletonDefinition& skeleton, CORE::CString& problem );

    /** The garment on the targets of the pose, at rest, awake */
    void Reset( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world );

    /** Advances the simulation by 'dt' seconds towards the pose under the world transform */
    void Step( Float32 dt, const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world );

    /** The velocity of the air in world space (default none) */
    void SetWind( const TVector& wind );

    CClothColliderSet& GetColliders( void );

    UInt32 GetSimVertexCount( void ) const;

    /** World space, one per simulation vertex */
    const TVectorVector& GetSimPositions( void ) const;

    const TVectorVector& GetSimNormals( void ) const;

    /** The positions the skin gives the simulation vertices at the last Step(), world space */
    const TVectorVector& GetTargets( void ) const;

    bool IsAsleep( void ) const;

    /** The number of substeps of the last Step() */
    UInt32 GetLastSubstepCount( void ) const;

    /**
     *  The render vertices in model space (positions and normals, 3 floats each): vertices that the mapping
     *  follows to the simulation take its state, the others and the share a proxy leaves keep 'skinnedPositions' and
     *  'skinnedNormals' (the skinned render mesh, model space; the normals may be empty, then the simulation normals are used).
     */
    bool ResolveRender( const TFloatVector& skinnedPositions, const TFloatVector& skinnedNormals, TFloatVector& outPositions, TFloatVector& outNormals ) const;

    bool ResolveRender( const TFloatVector& skinnedPositions, TFloatVector& outPositions, TFloatVector& outNormals ) const;

    private:

    CClothSolver( const CClothSolver& src );                    /**< not implemented */
    CClothSolver& operator=( const CClothSolver& src );         /**< not implemented */

    class SEdge
    {
        public:

        UInt32 a;
        UInt32 b;
        Float32 restLength;
        Float32 weftShare;              /**< 0 along the pattern X axis, 1 along Y */
        Float32 compliance;
    };

    class SBend
    {
        public:

        UInt32 a;
        UInt32 b;
        Float32 restLength;
        Float32 compliance;
    };

    typedef GUCEF::vector< SEdge > TEdgeVector;
    typedef GUCEF::vector< SBend > TBendVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** A vertex in a cell of the grid of the self collision */
    class SCellRecord
    {
        public:

        UInt64 cell;
        UInt32 vertex;
    };

    typedef GUCEF::vector< SCellRecord > TCellRecordVector;

    Float32 GetValue( const char* name, Float32 fallback, UInt32 vertex ) const;
    Float32 GetGlobal( const char* name, Float32 fallback ) const;
    bool HasParameter( const char* name ) const;
    void BuildConstraints( void );
    void ComputeTargets( const CModelSpacePose& pose, const MATH::TFloat32Transform3D& world, TVectorVector& targets ) const;
    void ComputeNormals( const TVectorVector& positions, TVectorVector& normals, TVectorVector& triangleNormals ) const;
    void CarryWithWorld( const MATH::TFloat32Transform3D& world );
    void Substep( Float32 dt, Float32 blend );
    void SelfCollide( Float32 thickness, Float32 stiffness );
    TVector ToModel( const TVector& world ) const;

    private:

    const CClothDefinition* m_definition;
    CClothColliderSet m_colliders;
    TVectorVector m_positions;
    TVectorVector m_previous;           /**< at the start of the substep */
    TVectorVector m_velocities;
    TVectorVector m_targetsBefore;
    TVectorVector m_targets;
    TVectorVector m_targetNormals;
    TVectorVector m_normals;
    TVectorVector m_triangleNormals;
    TVectorVector m_restLocal;          /**< per influence the rest position in the frame of its bone */
    TUInt32Vector m_bones;              /**< per influence the skeleton bone, -1 as UInt32 max */
    TFloatVector m_weights;
    TEdgeVector m_edges;
    TBendVector m_bends;
    TFloatVector m_kinematic;           /**< per vertex 1 when it follows the target */
    TFloatVector m_inverseMass;
    TFloatVector m_maxDistance;
    TFloatVector m_animDrive;
    TFloatVector m_gravityScale;
    TFloatVector m_drag;
    TFloatVector m_lift;
    TFloatVector m_backstopDistance;
    TFloatVector m_backstopRadius;
    TFloatVector m_tetherCompliance;
    TFloatVector m_tetherScale;
    TFloatVector m_edgeLambda;
    TFloatVector m_bendLambda;
    TCellRecordVector m_cellRecords;
    TUInt32Vector m_contact;            /**< per vertex 1 when a collider pushed it in this substep */
    TVectorVector m_contactNormals;
    MATH::TFloat32Transform3D m_world;
    TVector m_wind;
    UInt32 m_influences;
    UInt32 m_lastSubsteps;
    UInt32 m_stillSteps;
    bool m_hasMaxDistance;
    bool m_isAsleep;
    bool m_isReset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCLOTHSOLVER_H ? */
