/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_SMOOTHINGFUNCTIONS_H
#include "gucefMATH_SmoothingFunctions.h"
#define GUCEF_MATH_SMOOTHINGFUNCTIONS_H
#endif /* GUCEF_MATH_SMOOTHINGFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CCHAINRESAMPLER_H
#include "gucefANIMATION_CChainResampler.h"
#define GUCEF_ANIMATION_CCHAINRESAMPLER_H
#endif /* GUCEF_ANIMATION_CCHAINRESAMPLER_H ? */

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#include "gucefANIMATION_CFullBodyIkSolver.h"
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBAKER_H
#include "gucefANIMATION_CClipBaker.h"
#define GUCEF_ANIMATION_CCLIPBAKER_H
#endif /* GUCEF_ANIMATION_CCLIPBAKER_H ? */

#ifndef GUCEF_ANIMATION_CROTATIONTRACK_H
#include "gucefANIMATION_CRotationTrack.h"
#define GUCEF_ANIMATION_CROTATIONTRACK_H
#endif /* GUCEF_ANIMATION_CROTATIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CVECTORTRACK_H
#include "gucefANIMATION_CVectorTrack.h"
#define GUCEF_ANIMATION_CVECTORTRACK_H
#endif /* GUCEF_ANIMATION_CVECTORTRACK_H ? */

#ifndef GUCEF_ANIMATION_CSCALARTRACK_H
#include "gucefANIMATION_CScalarTrack.h"
#define GUCEF_ANIMATION_CSCALARTRACK_H
#endif /* GUCEF_ANIMATION_CSCALARTRACK_H ? */

#include "gucefANIMATION_CChainRetargetProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef CProceduralSetup TSetup;
typedef GUCEF::vector< UInt32 > TUInt32Vector;
typedef GUCEF::vector< Int32 > TInt32Vector;
typedef GUCEF::vector< Float32 > TFloat32Vector;

static const Float32 kEpsilon = 1.0e-6f;

/** Steps per second of the speed planting springs */
static const Float32 kSpringStepRate = 240.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static TQuaternion
Mul( const TQuaternion& a, const TQuaternion& b )
{
    return ( a * b ).Normalized();
}

/*-------------------------------------------------------------------------*/

static TQuaternion
Inv( const TQuaternion& q )
{
    return q.Conjugate();
}

/*-------------------------------------------------------------------------*/

static TQuaternion
Blend( const TQuaternion& from, const TQuaternion& to, Float32 t )
{
    if ( t >= 1.0f )
        return to;
    if ( t <= 0.0f )
        return from;
    return TQuaternion::Slerp( from, to, t ).Normalized();
}

/*-------------------------------------------------------------------------*/

static TVector
BlendVector( const TVector& from, const TVector& to, Float32 t )
{
    return from + ( to - from ) * t;
}

/*-------------------------------------------------------------------------*/

static TVector
GetUpAxis( void )
{
    return MATH::CCoordinateSystem::GucefDefault().GetUp< Float32 >();
}

/*-------------------------------------------------------------------------*/

static TVector
GetForwardAxis( void )
{
    return MATH::CCoordinateSystem::GucefDefault().GetForward< Float32 >();
}

/*-------------------------------------------------------------------------*/

static Float32
SafeDivide( Float32 a, Float32 b )
{
    return fabsf( b ) > kEpsilon ? a / b : 0.0f;
}

/*-------------------------------------------------------------------------*/

static Float32
Ratio( Float32 numerator, Float32 denominator )
{
    return fabsf( denominator ) > kEpsilon ? numerator / denominator : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** The model transform of a bone from its parent in the model pose and its local transform */
static void
UpdateBoneModel( const Int32* parents, const CPose& local, CPose& model, UInt32 bone )
{
    const Int32 p = parents[ bone ];
    const TQuaternion localRotation = local.GetRotation( bone );
    const TVector localTranslation = local.GetTranslation( bone );
    const TVector localScale = local.GetScale( bone );
    if ( p < 0 )
    {
        model.SetRotation( bone, localRotation );
        model.SetTranslation( bone, localTranslation );
        model.SetScale( bone, localScale );
        return;
    }
    const TQuaternion parentRotation = model.GetRotation( static_cast< UInt32 >( p ) );
    const TVector parentPosition = model.GetTranslation( static_cast< UInt32 >( p ) );
    const TVector parentScale = model.GetScale( static_cast< UInt32 >( p ) );
    model.SetRotation( bone, Mul( parentRotation, localRotation ) );
    model.SetTranslation( bone, parentPosition + parentRotation.Rotate( TVector( parentScale.x * localTranslation.x,
                                                                                    parentScale.y * localTranslation.y,
                                                                                    parentScale.z * localTranslation.z ) ) );
    model.SetScale( bone, TVector( parentScale.x * localScale.x, parentScale.y * localScale.y, parentScale.z * localScale.z ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  Gives a bone a model space rotation and/or position by changing its local transform; the model transform of the
 *  bone is updated, those of the bones below it are not.
 */
static void
SetBoneGlobal( const Int32* parents, CPose& local, CPose& model, UInt32 bone, const TQuaternion* rotation, const TVector* position )
{
    const Int32 p = parents[ bone ];
    TQuaternion parentRotation;
    TVector parentPosition( 0.0f, 0.0f, 0.0f );
    TVector parentScale( 1.0f, 1.0f, 1.0f );
    if ( p >= 0 )
    {
        parentRotation = model.GetRotation( static_cast< UInt32 >( p ) );
        parentPosition = model.GetTranslation( static_cast< UInt32 >( p ) );
        parentScale = model.GetScale( static_cast< UInt32 >( p ) );
    }
    const TQuaternion parentInverse = Inv( parentRotation );
    if ( GUCEF_NULL != rotation )
        local.SetRotation( bone, Mul( parentInverse, *rotation ) );
    if ( GUCEF_NULL != position )
    {
        const TVector d = parentInverse.Rotate( *position - parentPosition );
        local.SetTranslation( bone, TVector( SafeDivide( d.x, parentScale.x ), SafeDivide( d.y, parentScale.y ), SafeDivide( d.z, parentScale.z ) ) );
    }
    UpdateBoneModel( parents, local, model, bone );
}

/*-------------------------------------------------------------------------*/

/** Where a fraction lies in a list of ascending fractions: the index below and the share towards the next */
static void
Locate( const TFloat32Vector& fractions, Float32 p, UInt32& index, Float32& share )
{
    const UInt32 n = static_cast< UInt32 >( fractions.size() );
    index = 0;
    share = 0.0f;
    if ( n < 2 )
        return;
    if ( p <= fractions[ 0 ] )
        return;
    if ( p >= fractions[ n - 1 ] )
    {
        index = n - 2;
        share = 1.0f;
        return;
    }
    UInt32 j = 0;
    while ( j + 2 < n && fractions[ j + 1 ] <= p )
        ++j;
    index = j;
    const Float32 span = fractions[ j + 1 ] - fractions[ j ];
    share = span > kEpsilon ? ( p - fractions[ j ] ) / span : 0.0f;
    share = share < 0.0f ? 0.0f : ( share > 1.0f ? 1.0f : share );
}

/*-------------------------------------------------------------------------*/

/** A point of a polyline of 'bones' (positions in 'pose') at a fraction of its length */
static TVector
PolylineAt( const CPose& pose, const TUInt32Vector& bones, const TFloat32Vector& fractions, Float32 p )
{
    UInt32 j = 0;
    Float32 share = 0.0f;
    Locate( fractions, p, j, share );
    const UInt32 j1 = bones.size() > 1 ? j + 1 : j;
    return BlendVector( pose.GetTranslation( bones[ j ] ), pose.GetTranslation( bones[ j1 ] ), share );
}

/*-------------------------------------------------------------------------*/

static Float32
PolylineLength( const CPose& pose, const TUInt32Vector& bones )
{
    Float32 length = 0.0f;
    for ( size_t i=1; i<bones.size(); ++i )
        length += ( pose.GetTranslation( bones[ i ] ) - pose.GetTranslation( bones[ i - 1 ] ) ).GetLength();
    return length;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
ReadEuler( const CORE::CDataNode& settings, const char* name )
{
    TVector degrees( 0.0f, 0.0f, 0.0f );
    TSetup::ReadVector3( settings, name, degrees, degrees );
    return CFullBodyIkSolver::FromEulerDegrees( degrees.x, degrees.y, degrees.z );
}

/*-------------------------------------------------------------------------*/

static TVector
ReadVector( const CORE::CDataNode& settings, const char* name, const TVector& fallback )
{
    TVector value = fallback;
    if ( !TSetup::ReadVector3( settings, name, fallback, value ) )
        return fallback;
    return value;
}

/*-------------------------------------------------------------------------*/

static Float32
ReadFloat( const CORE::CDataNode& settings, const char* name, Float32 fallback )
{
    Float32 value = fallback;
    if ( !TSetup::ReadNumber( settings, name, fallback, value ) )
        return fallback;
    return value;
}

/*-------------------------------------------------------------------------*/

static Float32
ClampUnit( Float32 value )
{
    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

/*-------------------------------------------------------------------------*/

/** The model space direction of an axis name: x, y, z, -x, -y, -z; false for another text */
static bool
ParseAxis( const CORE::CString& text, TVector& axis )
{
    if ( text.Equals( "x", false ) || text.Equals( "+x", false ) )
        axis = TVector( 1.0f, 0.0f, 0.0f );
    else
    if ( text.Equals( "-x", false ) )
        axis = TVector( -1.0f, 0.0f, 0.0f );
    else
    if ( text.Equals( "y", false ) || text.Equals( "+y", false ) )
        axis = TVector( 0.0f, 1.0f, 0.0f );
    else
    if ( text.Equals( "-y", false ) )
        axis = TVector( 0.0f, -1.0f, 0.0f );
    else
    if ( text.Equals( "z", false ) || text.Equals( "+z", false ) )
        axis = TVector( 0.0f, 0.0f, 1.0f );
    else
    if ( text.Equals( "-z", false ) )
        axis = TVector( 0.0f, 0.0f, -1.0f );
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The vector without its component along 'up', as a unit vector; false when nothing is left */
static bool
Horizontal( const TVector& v, const TVector& up, TVector& unit )
{
    const TVector h = v - up * v.Dot( up );
    const Float32 length = h.GetLength();
    if ( length < kEpsilon )
        return false;
    unit = h * ( 1.0f / length );
    return true;
}

/*-------------------------------------------------------------------------*/

/** One critically (or otherwise) damped step of a spring towards a goal, in fixed sub steps */
static void
StepSpring( TVector& position, TVector& velocity, const TVector& goal, Float32 stiffness, Float32 dampingRatio, Float32 dt )
{
    if ( !( stiffness > 0.0f ) )
    {
        position = goal;
        velocity = TVector( 0.0f, 0.0f, 0.0f );
        return;
    }
    if ( !( dt > 0.0f ) )
        return;
    const Float32 damping = dampingRatio * MATH::GetCriticalDamping( stiffness );
    UInt32 steps = static_cast< UInt32 >( ceilf( dt * kSpringStepRate ) );
    if ( steps < 1 )
        steps = 1;
    const Float32 h = dt / static_cast< Float32 >( steps );
    MATH::SSpringState< TVector > state( position );
    state.velocity = velocity;
    for ( UInt32 s=0; s<steps; ++s )
        MATH::SpringStep( state, goal, stiffness, damping, h );
    position = state.position;
    velocity = state.velocity;
}

enum ERotationMode
{
    ROTATIONMODE_INTERPOLATED = 0   ,
    ROTATIONMODE_ONETOONE           ,
    ROTATIONMODE_ONETOONEREVERSED   ,
    ROTATIONMODE_MATCHCHAIN         ,
    ROTATIONMODE_MATCHSCALEDCHAIN   ,
    ROTATIONMODE_COPYLOCAL          ,
    ROTATIONMODE_NONE
};

enum ETranslationMode
{
    TRANSLATIONMODE_NONE = 0            ,
    TRANSLATIONMODE_GLOBALLYSCALED      ,
    TRANSLATIONMODE_ABSOLUTE            ,
    TRANSLATIONMODE_STRETCHUNIFORMLY    ,
    TRANSLATIONMODE_STRETCHNONUNIFORMLY
};

enum EWarpDirection
{
    WARPDIRECTION_GOALS = 0 ,
    WARPDIRECTION_CHAIN     ,
    WARPDIRECTION_ROOTBONE
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What Bind() derives and what Retarget() reads, plus the state per instance */
class CChainRetargetProcessor::CImpl
{
    public:

    enum EOpKind
    {
        OPKIND_PELVIS = 0   ,
        OPKIND_FK           ,
        OPKIND_IK           ,
        OPKIND_RUNIK        ,
        OPKIND_PIN          ,
        OPKIND_POLE         ,
        OPKIND_SPEED        ,
        OPKIND_WARP
    };

    /** A mapped pair of chains */
    struct SPair
    {
        CORE::CString targetChain;
        CORE::CString goalName;             /**< goal of the target chain in the target rig, empty for none */
        TUInt32Vector sourceBones;          /**< skeleton bone indices, start to end */
        TUInt32Vector targetBones;
        TFloat32Vector sourceFractions;     /**< arc fractions in the retarget pose */
        TFloat32Vector targetFractions;
        Float32 sourceLength;
        Float32 targetLength;
        SPair( void ) : targetChain(), goalName(), sourceBones(), targetBones(), sourceFractions(), targetFractions(), sourceLength( 0.0f ), targetLength( 0.0f ) {}
    };

    /** The settings of a chain in a chain operation */
    struct SChain
    {
        Int32 pair;
        bool enabled;
        ERotationMode rotationMode;
        ETranslationMode translationMode;
        Float32 rotationAlpha;
        Float32 translationAlpha;
        Float32 blendToSource;
        Float32 blendToSourceTranslation;
        Float32 blendToSourceRotation;
        TVector blendToSourceWeights;
        TVector staticOffset;
        TVector staticLocalOffset;
        TQuaternion staticRotationOffset;
        Float32 scaleVertical;
        Float32 extension;
        Float32 alignAlpha;
        Float32 angularOffset;              /**< radians */
        bool maintainOffset;
        Float32 baseAngle;                  /**< pole vector: the angle between the chains in the retarget pose, radians */
        Int32 curve;                        /**< speed planting: index in the curve names */

        SChain( void )
            : pair( -1 ), enabled( true ), rotationMode( ROTATIONMODE_INTERPOLATED ), translationMode( TRANSLATIONMODE_NONE )
            , rotationAlpha( 1.0f ), translationAlpha( 1.0f ), blendToSource( 0.0f ), blendToSourceTranslation( 1.0f )
            , blendToSourceRotation( 0.0f ), blendToSourceWeights( 1.0f, 1.0f, 1.0f ), staticOffset( 0.0f, 0.0f, 0.0f )
            , staticLocalOffset( 0.0f, 0.0f, 0.0f ), staticRotationOffset(), scaleVertical( 1.0f ), extension( 1.0f )
            , alignAlpha( 1.0f ), angularOffset( 0.0f ), maintainOffset( false ), baseAngle( 0.0f ), curve( -1 )
        {}
    };

    struct SPin
    {
        UInt32 bone;                        /**< target bone */
        UInt32 pinTo;                       /**< bone of the pinned-to skeleton */
        TQuaternion offsetRotation;         /**< the pinTo to bone transform in the retarget pose */
        TVector offsetPosition;
        SPin( void ) : bone( 0 ), pinTo( 0 ), offsetRotation(), offsetPosition( 0.0f, 0.0f, 0.0f ) {}
    };

    typedef GUCEF::vector< SChain > TChainVector;
    typedef GUCEF::vector< SPin > TPinVector;
    typedef GUCEF::vector< UInt8 > TFlagVector;

    struct SOp
    {
        EOpKind kind;
        Int32 parent;                       /**< index of the operation it belongs to, -1 for none */
        bool enabled;

        // pelvisMotion
        Int32 sourceBone;
        Int32 targetBone;
        Float32 rotationAlpha;
        TQuaternion rotationOffset;
        Float32 translationAlpha;
        TVector translationOffset;
        Float32 blendToSourceTranslation;
        TVector blendWeights;
        Float32 scaleHorizontal;
        Float32 scaleVertical;
        Float32 affectIkHorizontal;
        Float32 affectIkVertical;

        // fkChains, ikChains, speedPlanting, alignPoleVector
        TChainVector chains;

        // runIkRig
        TFlagVector excluded;               /**< per pair */

        // pinBones
        bool pinToSource;
        TPinVector pins;

        // speedPlanting
        Float32 speedThreshold;
        Float32 stiffness;
        Float32 criticalDamping;

        // strideWarping
        EWarpDirection warpDirection;
        TVector forward;
        Int32 directionPair;
        Float32 warpForwards;
        Float32 sidewaysOffset;
        Float32 warpSplay;

        SOp( void )
            : kind( OPKIND_PELVIS ), parent( -1 ), enabled( true ), sourceBone( -1 ), targetBone( -1 ), rotationAlpha( 1.0f )
            , rotationOffset(), translationAlpha( 1.0f ), translationOffset( 0.0f, 0.0f, 0.0f ), blendToSourceTranslation( 0.0f )
            , blendWeights( 1.0f, 1.0f, 1.0f ), scaleHorizontal( 1.0f ), scaleVertical( 1.0f ), affectIkHorizontal( 1.0f )
            , affectIkVertical( 0.0f ), chains(), excluded(), pinToSource( false ), pins(), speedThreshold( 15.0f ), stiffness( 250.0f )
            , criticalDamping( 1.0f ), warpDirection( WARPDIRECTION_GOALS ), forward( 0.0f, 0.0f, 1.0f ), directionPair( -1 )
            , warpForwards( 1.0f ), sidewaysOffset( 0.0f ), warpSplay( 1.0f )
        {}
    };

    typedef GUCEF::vector< SOp > TOpVector;
    typedef GUCEF::vector< SPair > TPairVector;

    /** A skeleton with its retarget pose */
    struct SSide
    {
        TSkeletonDefinitionPtr skeleton;
        CPose retargetLocal;
        CModelSpacePose retargetModel;
        Int32 root;                         /**< the retarget root bone, -1 for none */
        TInt32Vector rigToSkeleton;
        SSide( void ) : skeleton(), retargetLocal(), retargetModel(), root( -1 ), rigToSkeleton() {}
    };

    /** A solver of the target rig as it is bound per instance */
    struct SSolverRef
    {
        CORE::CDataNode settings;
        TInt32Vector pairSlot;              /**< per pair the goal slot of its goal, -1 for none */
        UInt32 slotCount;
        SSolverRef( void ) : settings(), pairSlot(), slotCount( 0 ) {}
    };

    typedef GUCEF::vector< SSolverRef > TSolverRefVector;

    struct SGoalState
    {
        bool valid;
        TVector position;
        TQuaternion rotation;
        SGoalState( void ) : valid( false ), position( 0.0f, 0.0f, 0.0f ), rotation() {}
    };

    struct SSpringState
    {
        bool planted;
        bool active;                        /**< the spring is catching up with the goal */
        bool hasLast;
        TVector hold;
        TVector position;
        TVector velocity;
        TVector last;
        SSpringState( void ) : planted( false ), active( false ), hasLast( false ), hold( 0.0f, 0.0f, 0.0f ), position( 0.0f, 0.0f, 0.0f )
            , velocity( 0.0f, 0.0f, 0.0f ), last( 0.0f, 0.0f, 0.0f ) {}
    };

    /** What changes per retargeted pose and per instance */
    class SState
    {
        public:

        CPose local;
        CModelSpacePose model;
        CModelSpacePose sourceModel;
        GUCEF::vector< SGoalState > goals;
        GUCEF::vector< SSpringState > springs;
        GUCEF::vector< CFullBodyIkSolver* > solvers;
        GUCEF::vector< GUCEF::vector< CFullBodyIkSolver::SGoal > > solverGoals;

        SState( void ) : local(), model(), sourceModel(), goals(), springs(), solvers(), solverGoals() {}

        ~SState()
        {
            for ( size_t i=0; i<solvers.size(); ++i )
                GUCEF_DELETE solvers[ i ];
            solvers.clear();
        }

        private:

        SState( const SState& src );                /**< not implemented */
        SState& operator=( const SState& src );     /**< not implemented */
    };

    CImpl( void );

    bool Bind( const TSkeletonDefinitionPtr& source, const CIkRigDefinition& sourceRig, const TSkeletonDefinitionPtr& target,
               const CIkRigDefinition& targetRig, const CRetargeterDefinition& retargeter, CORE::CString::StringVector& problems );
    void Clear( void );
    void PrepareState( SState& state ) const;
    void ResetState( SState& state ) const;
    void Run( SState& state, const CPose& sourceLocal, const Float32* curves, Float32 dt, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool BakeClip( const CAnimationClip& source, Float32 sampleRate, CAnimationClip& target ) const;

    private:

    bool BuildRetargetPose( SSide& side, const CRetargeterDefinition::SPose& pose, const CORE::CString& label, CORE::CString::StringVector& problems ) const;
    void BuildPairs( const CIkRigDefinition& sourceRig, const CIkRigDefinition& targetRig, const CRetargeterDefinition& retargeter, CORE::CString::StringVector& problems );
    bool CompileOps( const CIkRigDefinition& sourceRig, const CIkRigDefinition& targetRig, const CRetargeterDefinition& retargeter, CORE::CString::StringVector& problems );
    void CompileChains( const CRetargeterDefinition::SOp& op, SOp& compiled, const CORE::CString& label, CORE::CString::StringVector& problems );
    void CompileSolvers( const CIkRigDefinition& targetRig, CORE::CString::StringVector& problems );
    Int32 FindPair( const CORE::CString& targetChain ) const;
    Int32 FindCurve( const CORE::CString& name );

    void Refresh( SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunPelvis( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunFkChains( const SOp& op, SState& state, const CPose& sourceLocal ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunIkChains( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunSpeedPlanting( const SOp& op, SState& state, const Float32* curves, Float32 dt ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunStrideWarping( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunIkRig( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunPinBones( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void RunPoleVectors( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void ComputeFkRotation( const SChain& chain, const SPair& pair, UInt32 i, SState& state, const CPose& sourceLocal,
                            UInt32 j, Float32 share, TQuaternion& rotation, bool& isLocal ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    public:

    SSide m_source;
    SSide m_target;
    TPairVector m_pairs;
    TOpVector m_ops;
    TSolverRefVector m_solvers;
    CORE::CString::StringVector m_curveNames;
    Float32 m_heightRatio;
    Float32 m_affectIkHorizontal;
    Float32 m_affectIkVertical;
    bool m_bound;
    bool m_stateful;
    SState m_state;
};

/*-------------------------------------------------------------------------*/

CChainRetargetProcessor::CImpl::CImpl( void )
    : m_source()
    , m_target()
    , m_pairs()
    , m_ops()
    , m_solvers()
    , m_curveNames()
    , m_heightRatio( 1.0f )
    , m_affectIkHorizontal( 1.0f )
    , m_affectIkVertical( 0.0f )
    , m_bound( false )
    , m_stateful( false )
    , m_state()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::Clear( void )
{GUCEF_TRACE;

    m_source = SSide();
    m_target = SSide();
    m_pairs.clear();
    m_ops.clear();
    m_solvers.clear();
    m_curveNames.clear();
    m_heightRatio = 1.0f;
    m_affectIkHorizontal = 1.0f;
    m_affectIkVertical = 0.0f;
    m_bound = false;
    m_stateful = false;
    for ( size_t i=0; i<m_state.solvers.size(); ++i )
        GUCEF_DELETE m_state.solvers[ i ];
    m_state.solvers.clear();
    m_state.solverGoals.clear();
    m_state.goals.clear();
    m_state.springs.clear();
}

/*-------------------------------------------------------------------------*/

Int32
CChainRetargetProcessor::CImpl::FindPair( const CORE::CString& targetChain ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_pairs.size(); ++i )
    {
        if ( m_pairs[ i ].targetChain == targetChain )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CChainRetargetProcessor::CImpl::FindCurve( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_curveNames.size(); ++i )
    {
        if ( m_curveNames[ i ] == name )
            return static_cast< Int32 >( i );
    }
    m_curveNames.push_back( name );
    return static_cast< Int32 >( m_curveNames.size() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::CImpl::BuildRetargetPose( SSide& side                                      ,
                                                   const CRetargeterDefinition::SPose& pose         ,
                                                   const CORE::CString& label                       ,
                                                   CORE::CString::StringVector& problems            ) const
{GUCEF_TRACE;

    const CSkeletonDefinition& skeleton = *side.skeleton;
    skeleton.GetBindPose( side.retargetLocal );
    GUCEF::map< CORE::CString, TQuaternion >::const_iterator i = pose.boneRotationOffsets.begin();
    while ( i != pose.boneRotationOffsets.end() )
    {
        const Int32 bone = skeleton.FindBone( (*i).first );
        if ( bone < 0 )
            problems.push_back( label + " retarget pose: the rotation offset of \"" + (*i).first + "\" is left out, the skeleton lacks the bone" );
        else
            side.retargetLocal.SetRotation( static_cast< UInt32 >( bone ), Mul( side.retargetLocal.GetRotation( static_cast< UInt32 >( bone ) ), (*i).second ) );
        ++i;
    }
    side.retargetModel.Reserve( skeleton.GetBoneCount() );
    CTransformHierarchySolver::LocalToModel( skeleton, side.retargetLocal, side.retargetModel );

    const TVector& offset = pose.rootTranslationOffset;
    if ( offset.GetLength() > 0.0f )
    {
        if ( side.root < 0 )
        {
            problems.push_back( label + " retarget pose: the root translation offset is left out, there is no retarget root bone" );
        }
        else
        {
            const UInt32 root = static_cast< UInt32 >( side.root );
            const TVector moved = side.retargetModel.GetTranslation( root ) + offset;
            SetBoneGlobal( skeleton.GetParentArray(), side.retargetLocal, side.retargetModel, root, GUCEF_NULL, &moved );
            CTransformHierarchySolver::LocalToModel( skeleton, side.retargetLocal, side.retargetModel );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::BuildPairs( const CIkRigDefinition& sourceRig            ,
                                            const CIkRigDefinition& targetRig            ,
                                            const CRetargeterDefinition& retargeter      ,
                                            CORE::CString::StringVector& problems        )
{GUCEF_TRACE;

    for ( size_t i=0; i<retargeter.chainMap.size(); ++i )
    {
        const CRetargeterDefinition::SChainPair& entry = retargeter.chainMap[ i ];
        const CIkRigDefinition::SChain* sourceChain = sourceRig.FindChain( entry.source );
        const CIkRigDefinition::SChain* targetChain = targetRig.FindChain( entry.target );
        if ( GUCEF_NULL == sourceChain || GUCEF_NULL == targetChain )
        {
            problems.push_back( "chain map: \"" + entry.source + "\" to \"" + entry.target + "\" is left out, the " +
                                CORE::CString( GUCEF_NULL == sourceChain ? "source rig lacks the first chain" : "target rig lacks the second chain" ) );
            continue;
        }
        CIkRigDefinition::TUInt32Vector sourceRigBones;
        CIkRigDefinition::TUInt32Vector targetRigBones;
        if ( !sourceRig.GetChainBones( *sourceChain, sourceRigBones ) || !targetRig.GetChainBones( *targetChain, targetRigBones ) )
        {
            problems.push_back( "chain map: \"" + entry.source + "\" to \"" + entry.target + "\" is left out, a chain does not run from its start to its end" );
            continue;
        }
        SPair pair;
        pair.targetChain = entry.target;
        pair.goalName = targetChain->goal;
        bool complete = true;
        for ( size_t b=0; b<sourceRigBones.size() && complete; ++b )
        {
            const Int32 bone = m_source.rigToSkeleton[ sourceRigBones[ b ] ];
            complete = bone >= 0;
            if ( complete )
                pair.sourceBones.push_back( static_cast< UInt32 >( bone ) );
        }
        for ( size_t b=0; b<targetRigBones.size() && complete; ++b )
        {
            const Int32 bone = m_target.rigToSkeleton[ targetRigBones[ b ] ];
            complete = bone >= 0;
            if ( complete )
                pair.targetBones.push_back( static_cast< UInt32 >( bone ) );
        }
        if ( !complete )
        {
            problems.push_back( "chain map: \"" + entry.source + "\" to \"" + entry.target + "\" is left out, a skeleton lacks a bone of a chain" );
            continue;
        }
        pair.sourceFractions.assign( pair.sourceBones.size(), 0.0f );
        pair.targetFractions.assign( pair.targetBones.size(), 0.0f );
        GUCEF::vector< TVector > positions;
        for ( size_t b=0; b<pair.sourceBones.size(); ++b )
            positions.push_back( m_source.retargetModel.GetTranslation( pair.sourceBones[ b ] ) );
        CChainResampler::ComputeArcFractions( &positions[ 0 ], static_cast< UInt32 >( positions.size() ), &pair.sourceFractions[ 0 ] );
        positions.clear();
        for ( size_t b=0; b<pair.targetBones.size(); ++b )
            positions.push_back( m_target.retargetModel.GetTranslation( pair.targetBones[ b ] ) );
        CChainResampler::ComputeArcFractions( &positions[ 0 ], static_cast< UInt32 >( positions.size() ), &pair.targetFractions[ 0 ] );
        pair.sourceLength = PolylineLength( m_source.retargetModel, pair.sourceBones );
        pair.targetLength = PolylineLength( m_target.retargetModel, pair.targetBones );
        m_pairs.push_back( pair );
    }
}

/*-------------------------------------------------------------------------*/

static ERotationMode
ReadRotationMode( const CORE::CString& text, bool& known )
{
    known = true;
    if ( text.IsNULLOrEmpty() || text.Equals( "interpolated", false ) )
        return ROTATIONMODE_INTERPOLATED;
    if ( text.Equals( "oneToOne", false ) )
        return ROTATIONMODE_ONETOONE;
    if ( text.Equals( "oneToOneReversed", false ) )
        return ROTATIONMODE_ONETOONEREVERSED;
    if ( text.Equals( "matchChain", false ) )
        return ROTATIONMODE_MATCHCHAIN;
    if ( text.Equals( "matchScaledChain", false ) )
        return ROTATIONMODE_MATCHSCALEDCHAIN;
    if ( text.Equals( "copyLocal", false ) )
        return ROTATIONMODE_COPYLOCAL;
    if ( text.Equals( "none", false ) )
        return ROTATIONMODE_NONE;
    known = false;
    return ROTATIONMODE_INTERPOLATED;
}

/*-------------------------------------------------------------------------*/

static ETranslationMode
ReadTranslationMode( const CORE::CString& text, bool& known )
{
    known = true;
    if ( text.IsNULLOrEmpty() || text.Equals( "none", false ) )
        return TRANSLATIONMODE_NONE;
    if ( text.Equals( "globallyScaled", false ) )
        return TRANSLATIONMODE_GLOBALLYSCALED;
    if ( text.Equals( "absolute", false ) )
        return TRANSLATIONMODE_ABSOLUTE;
    if ( text.Equals( "stretchBoneLengthUniformly", false ) )
        return TRANSLATIONMODE_STRETCHUNIFORMLY;
    if ( text.Equals( "stretchBoneLengthNonUniformly", false ) )
        return TRANSLATIONMODE_STRETCHNONUNIFORMLY;
    known = false;
    return TRANSLATIONMODE_NONE;
}

/*-------------------------------------------------------------------------*/

static const Float32 kDegreesToRadians = 3.14159265358979f / 180.0f;

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::CompileChains( const CRetargeterDefinition::SOp& op            ,
                                               SOp& compiled                                   ,
                                               const CORE::CString& label                      ,
                                               CORE::CString::StringVector& problems           )
{GUCEF_TRACE;

    const CORE::CDataNode* chains = op.settings.FindChild( "chains" );
    if ( GUCEF_NULL == chains )
        return;
    CORE::CDataNode::const_iterator i = chains->ConstBegin();
    while ( i != chains->ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        ++i;
        const CORE::CString name = TSetup::ReadText( node, "targetChain" );
        SChain chain;
        chain.pair = FindPair( name );
        if ( chain.pair < 0 )
        {
            problems.push_back( label + ": the chain \"" + name + "\" has no mapped source chain, left out" );
            continue;
        }
        bool known = true;
        chain.enabled = TSetup::ReadBool( node, "enableFK", TSetup::ReadBool( node, "enableIK", TSetup::ReadBool( node, "enabled", true ) ) );
        chain.rotationMode = ReadRotationMode( TSetup::ReadText( node, "rotationMode" ), known );
        if ( !known )
            problems.push_back( label + ": the rotation mode \"" + TSetup::ReadText( node, "rotationMode" ) + "\" of \"" + name + "\" is not known, interpolated is used" );
        chain.translationMode = ReadTranslationMode( TSetup::ReadText( node, "translationMode" ), known );
        if ( !known )
            problems.push_back( label + ": the translation mode \"" + TSetup::ReadText( node, "translationMode" ) + "\" of \"" + name + "\" is not known, none is used" );
        chain.rotationAlpha = ClampUnit( ReadFloat( node, "rotationAlpha", 1.0f ) );
        chain.translationAlpha = ClampUnit( ReadFloat( node, "translationAlpha", 1.0f ) );
        chain.blendToSource = ClampUnit( ReadFloat( node, "blendToSource", 0.0f ) );
        chain.blendToSourceTranslation = ClampUnit( ReadFloat( node, "blendToSourceTranslation", 1.0f ) );
        chain.blendToSourceRotation = ClampUnit( ReadFloat( node, "blendToSourceRotation", 0.0f ) );
        chain.blendToSourceWeights = ReadVector( node, "blendToSourceWeights", TVector( 1.0f, 1.0f, 1.0f ) );
        chain.staticOffset = ReadVector( node, "staticOffset", TVector( 0.0f, 0.0f, 0.0f ) );
        chain.staticLocalOffset = ReadVector( node, "staticLocalOffset", TVector( 0.0f, 0.0f, 0.0f ) );
        chain.staticRotationOffset = ReadEuler( node, "staticRotationOffset" );
        chain.scaleVertical = ReadFloat( node, "scaleVertical", 1.0f );
        chain.extension = ReadFloat( node, "extension", 1.0f );
        chain.alignAlpha = ClampUnit( ReadFloat( node, "alignAlpha", 1.0f ) );
        chain.angularOffset = ReadFloat( node, "staticAngularOffset", 0.0f ) * kDegreesToRadians;
        chain.maintainOffset = TSetup::ReadBool( node, "maintainOffset", false );
        const CORE::CString curve = TSetup::ReadText( node, "speedCurveName" );
        if ( OPKIND_SPEED == compiled.kind )
        {
            if ( curve.IsNULLOrEmpty() )
            {
                problems.push_back( label + ": the chain \"" + name + "\" names no speed curve, left out" );
                continue;
            }
            chain.curve = FindCurve( curve );
        }
        compiled.chains.push_back( chain );
    }
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::CImpl::CompileOps( const CIkRigDefinition& /*sourceRig*/       ,
                                            const CIkRigDefinition& /*targetRig*/       ,
                                            const CRetargeterDefinition& retargeter     ,
                                            CORE::CString::StringVector& problems       )
{GUCEF_TRACE;

    const CSkeletonDefinition& source = *m_source.skeleton;
    const CSkeletonDefinition& target = *m_target.skeleton;
    for ( size_t o=0; o<retargeter.ops.size(); ++o )
    {
        const CRetargeterDefinition::SOp& op = retargeter.ops[ o ];
        const CORE::CString label = "operation " + CORE::ToString( static_cast< UInt32 >( o ) ) + " (" + op.type + ( op.name.IsNULLOrEmpty() ? CORE::CString::Empty : " \"" + op.name + "\"" ) + ")";
        SOp compiled;
        compiled.enabled = op.enabled;
        compiled.parent = -1;
        if ( !op.parent.IsNULLOrEmpty() )
        {
            for ( size_t p=0; p<o; ++p )
            {
                if ( retargeter.ops[ p ].name == op.parent )
                    compiled.parent = static_cast< Int32 >( p );
            }
        }
        const CORE::CDataNode& settings = op.settings;
        if ( op.type == CRetargeterDefinition::TypePelvisMotion )
        {
            compiled.kind = OPKIND_PELVIS;
            const CORE::CString sourceName = TSetup::ReadText( settings, "sourcePelvisBone" );
            const CORE::CString targetName = TSetup::ReadText( settings, "targetPelvisBone" );
            compiled.sourceBone = sourceName.IsNULLOrEmpty() ? m_source.root : source.FindBone( sourceName );
            compiled.targetBone = targetName.IsNULLOrEmpty() ? m_target.root : target.FindBone( targetName );
            if ( compiled.sourceBone < 0 || compiled.targetBone < 0 )
            {
                problems.push_back( label + ": the pelvis bones are not bones of the skeletons, the operation is skipped" );
                compiled.enabled = false;
            }
            compiled.rotationAlpha = ClampUnit( ReadFloat( settings, "rotationAlpha", 1.0f ) );
            compiled.rotationOffset = ReadEuler( settings, "rotationOffset" );
            compiled.translationAlpha = ClampUnit( ReadFloat( settings, "translationAlpha", 1.0f ) );
            compiled.translationOffset = ReadVector( settings, "translationOffset", TVector( 0.0f, 0.0f, 0.0f ) );
            compiled.blendToSourceTranslation = ClampUnit( ReadFloat( settings, "blendToSourceTranslation", 0.0f ) );
            compiled.blendWeights = ReadVector( settings, "blendToSourceTranslationWeights", TVector( 1.0f, 1.0f, 1.0f ) );
            compiled.scaleHorizontal = ReadFloat( settings, "scaleHorizontal", 1.0f );
            compiled.scaleVertical = ReadFloat( settings, "scaleVertical", 1.0f );
            compiled.affectIkHorizontal = ClampUnit( ReadFloat( settings, "affectIKHorizontal", 1.0f ) );
            compiled.affectIkVertical = ClampUnit( ReadFloat( settings, "affectIKVertical", 0.0f ) );
            if ( compiled.enabled )
            {
                m_affectIkHorizontal = compiled.affectIkHorizontal;
                m_affectIkVertical = compiled.affectIkVertical;
            }
        }
        else
        if ( op.type == CRetargeterDefinition::TypeFkChains )
        {
            compiled.kind = OPKIND_FK;
            CompileChains( op, compiled, label, problems );
        }
        else
        if ( op.type == CRetargeterDefinition::TypeIkChains )
        {
            compiled.kind = OPKIND_IK;
            CompileChains( op, compiled, label, problems );
        }
        else
        if ( op.type == CRetargeterDefinition::TypeAlignPoleVector )
        {
            compiled.kind = OPKIND_POLE;
            CompileChains( op, compiled, label, problems );
            for ( size_t c=0; c<compiled.chains.size(); ++c )
            {
                SChain& chain = compiled.chains[ c ];
                const SPair& pair = m_pairs[ chain.pair ];
                if ( pair.targetBones.size() < 3 || pair.sourceBones.size() < 3 )
                {
                    problems.push_back( label + ": the chain \"" + pair.targetChain + "\" has less than 3 bones in a skeleton, it cannot be aligned" );
                    chain.enabled = false;
                    continue;
                }
                if ( chain.maintainOffset )
                {
                    // the angle between the bend directions of the two chains in the retarget pose
                    const UInt32 sMid = pair.sourceBones[ ( pair.sourceBones.size() - 1 ) / 2 ];
                    const UInt32 tMid = pair.targetBones[ ( pair.targetBones.size() - 1 ) / 2 ];
                    const TVector axis = ( m_target.retargetModel.GetTranslation( pair.targetBones.back() ) - m_target.retargetModel.GetTranslation( pair.targetBones.front() ) );
                    const Float32 axisLength = axis.GetLength();
                    if ( axisLength > kEpsilon )
                    {
                        const TVector unit = axis * ( 1.0f / axisLength );
                        TVector poleT;
                        TVector poleS;
                        const TVector tStart = m_target.retargetModel.GetTranslation( pair.targetBones.front() );
                        const TVector sStart = m_source.retargetModel.GetTranslation( pair.sourceBones.front() );
                        const TVector tRel = m_target.retargetModel.GetTranslation( tMid ) - tStart;
                        const TVector sRel = m_source.retargetModel.GetTranslation( sMid ) - sStart;
                        const TVector tPerp = tRel - unit * tRel.Dot( unit );
                        const TVector sPerp = sRel - unit * sRel.Dot( unit );
                        if ( tPerp.GetLength() > kEpsilon && sPerp.GetLength() > kEpsilon )
                        {
                            poleT = tPerp.Normalized();
                            poleS = sPerp.Normalized();
                            chain.baseAngle = TVector::SignedAngle( poleT, poleS, MATH::CTDirectionVector3D< Float32 >( unit ) ).GetValue();
                        }
                    }
                }
            }
        }
        else
        if ( op.type == CRetargeterDefinition::TypeSpeedPlanting )
        {
            compiled.kind = OPKIND_SPEED;
            compiled.speedThreshold = ReadFloat( settings, "speedThreshold", 15.0f );
            compiled.stiffness = ReadFloat( settings, "stiffness", 250.0f );
            compiled.criticalDamping = ReadFloat( settings, "criticalDamping", 1.0f );
            CompileChains( op, compiled, label, problems );
            if ( compiled.enabled && !compiled.chains.empty() )
                m_stateful = true;
        }
        else
        if ( op.type == CRetargeterDefinition::TypeStrideWarping )
        {
            compiled.kind = OPKIND_WARP;
            const CORE::CString directionSourceText = TSetup::ReadText( settings, "directionSource" );
            if ( directionSourceText.IsNULLOrEmpty() || directionSourceText.Equals( "goals", false ) )
                compiled.warpDirection = WARPDIRECTION_GOALS;
            else
            if ( directionSourceText.Equals( "chain", false ) )
                compiled.warpDirection = WARPDIRECTION_CHAIN;
            else
            if ( directionSourceText.Equals( "rootBone", false ) )
                compiled.warpDirection = WARPDIRECTION_ROOTBONE;
            else
                problems.push_back( label + ": the direction source \"" + directionSourceText + "\" is not known, goals is used" );
            compiled.forward = GetForwardAxis();
            const CORE::CString axisText = TSetup::ReadText( settings, "forwardDirection" );
            if ( !axisText.IsNULLOrEmpty() && !ParseAxis( axisText, compiled.forward ) )
                problems.push_back( label + ": the forward direction \"" + axisText + "\" is not an axis, the default is used" );
            const CORE::CString directionChain = TSetup::ReadText( settings, "directionChain" );
            compiled.directionPair = directionChain.IsNULLOrEmpty() ? -1 : FindPair( directionChain );
            if ( WARPDIRECTION_CHAIN == compiled.warpDirection && compiled.directionPair < 0 )
            {
                problems.push_back( label + ": the direction chain is not a mapped chain, the operation is skipped" );
                compiled.enabled = false;
            }
            compiled.warpForwards = ReadFloat( settings, "warpForwards", 1.0f );
            compiled.sidewaysOffset = ReadFloat( settings, "sidewaysOffset", 0.0f );
            compiled.warpSplay = ReadFloat( settings, "warpSplay", 1.0f );
        }
        else
        if ( op.type == CRetargeterDefinition::TypeRunIkRig )
        {
            compiled.kind = OPKIND_RUNIK;
            compiled.excluded.assign( m_pairs.size(), 0 );
            CORE::CString::StringVector names;
            TSetup::ReadTextList( settings, "excludedGoals", names );
            for ( size_t n=0; n<names.size(); ++n )
            {
                for ( size_t p=0; p<m_pairs.size(); ++p )
                {
                    if ( m_pairs[ p ].goalName == names[ n ] )
                        compiled.excluded[ p ] = 1;
                }
            }
        }
        else
        if ( op.type == CRetargeterDefinition::TypePinBones )
        {
            compiled.kind = OPKIND_PIN;
            compiled.pinToSource = TSetup::ReadText( settings, "pinTo" ).Equals( "source", false );
            const bool maintain = TSetup::ReadBool( settings, "maintainOffset", false );
            const CSkeletonDefinition& pinToSkeleton = compiled.pinToSource ? source : target;
            const SSide& pinToSide = compiled.pinToSource ? m_source : m_target;
            const CORE::CDataNode* bones = settings.FindChild( "bones" );
            if ( GUCEF_NULL != bones )
            {
                CORE::CDataNode::const_iterator b = bones->ConstBegin();
                while ( b != bones->ConstEnd() )
                {
                    const CORE::CDataNode& node = *(*b);
                    ++b;
                    const CORE::CString boneName = TSetup::ReadText( node, "bone" );
                    const CORE::CString pinToName = TSetup::ReadText( node, "pinToBone" );
                    const Int32 bone = target.FindBone( boneName );
                    const Int32 pinTo = pinToSkeleton.FindBone( pinToName );
                    if ( bone < 0 || pinTo < 0 )
                    {
                        problems.push_back( label + ": the pin of \"" + boneName + "\" to \"" + pinToName + "\" is left out, a skeleton lacks a bone" );
                        continue;
                    }
                    SPin pin;
                    pin.bone = static_cast< UInt32 >( bone );
                    pin.pinTo = static_cast< UInt32 >( pinTo );
                    if ( maintain )
                    {
                        const TQuaternion pinToRotation = pinToSide.retargetModel.GetRotation( pin.pinTo );
                        const TQuaternion inverse = Inv( pinToRotation );
                        pin.offsetRotation = Mul( inverse, m_target.retargetModel.GetRotation( pin.bone ) );
                        pin.offsetPosition = inverse.Rotate( m_target.retargetModel.GetTranslation( pin.bone ) - pinToSide.retargetModel.GetTranslation( pin.pinTo ) );
                    }
                    else
                    {
                        pin.offsetRotation = TQuaternion();
                        pin.offsetPosition = TVector( 0.0f, 0.0f, 0.0f );
                    }
                    compiled.pins.push_back( pin );
                }
            }
        }
        else
        {
            problems.push_back( label + ": the operation type is not supported, the operation is skipped" );
            compiled.enabled = false;
        }
        m_ops.push_back( compiled );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::CompileSolvers( const CIkRigDefinition& targetRig, CORE::CString::StringVector& problems )
{GUCEF_TRACE;

    for ( size_t s=0; s<targetRig.solvers.size(); ++s )
    {
        const CORE::CDataNode& node = targetRig.solvers[ s ];
        if ( !CIkRigDefinition::IsSolverEnabled( node ) )
            continue;
        const CORE::CString type = TSetup::ReadText( node, "type" );
        if ( type != CIkRigDefinition::FullBodyIkSolverType )
        {
            problems.push_back( "target rig: the solver of type \"" + type + "\" is not supported, it does not run" );
            continue;
        }
        CFullBodyIkSolver probe;
        CORE::CString problem;
        if ( !probe.Bind( *m_target.skeleton, node, problem ) )
        {
            problems.push_back( "target rig: the fullBodyIK solver cannot be bound: " + problem );
            continue;
        }
        for ( size_t w=0; w<probe.GetBindWarnings().size(); ++w )
            problems.push_back( "target rig: " + probe.GetBindWarnings()[ w ] );
        SSolverRef ref;
        ref.settings = node;
        ref.slotCount = probe.GetGoalSlotCount();
        for ( size_t p=0; p<m_pairs.size(); ++p )
            ref.pairSlot.push_back( m_pairs[ p ].goalName.IsNULLOrEmpty() ? -1 : probe.FindGoalSlot( m_pairs[ p ].goalName ) );
        m_solvers.push_back( ref );
    }
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::CImpl::Bind( const TSkeletonDefinitionPtr& source       ,
                                      const CIkRigDefinition& sourceRig          ,
                                      const TSkeletonDefinitionPtr& target       ,
                                      const CIkRigDefinition& targetRig          ,
                                      const CRetargeterDefinition& retargeter    ,
                                      CORE::CString::StringVector& problems      )
{GUCEF_TRACE;

    Clear();
    if ( source.IsNULL() || target.IsNULL() || 0 == source->GetBoneCount() || 0 == target->GetBoneCount() )
    {
        problems.push_back( "a skeleton is missing or has no bones" );
        return false;
    }
    CORE::CString problem;
    if ( !sourceRig.Validate( problem ) )
    {
        problems.push_back( "the source rig is not valid: " + problem );
        return false;
    }
    if ( !targetRig.Validate( problem ) )
    {
        problems.push_back( "the target rig is not valid: " + problem );
        return false;
    }
    if ( !retargeter.Validate( problem ) )
    {
        problems.push_back( "the retargeter is not valid: " + problem );
        return false;
    }

    m_source.skeleton = source;
    m_target.skeleton = target;
    CORE::CString::StringVector mapProblems;
    sourceRig.MapToSkeleton( *source, m_source.rigToSkeleton, mapProblems );
    for ( size_t i=0; i<mapProblems.size(); ++i )
        problems.push_back( "source rig: " + mapProblems[ i ] );
    mapProblems.clear();
    targetRig.MapToSkeleton( *target, m_target.rigToSkeleton, mapProblems );
    for ( size_t i=0; i<mapProblems.size(); ++i )
        problems.push_back( "target rig: " + mapProblems[ i ] );
    bool sourceShared = false;
    for ( size_t i=0; i<m_source.rigToSkeleton.size() && !sourceShared; ++i )
        sourceShared = m_source.rigToSkeleton[ i ] >= 0;
    bool targetShared = false;
    for ( size_t i=0; i<m_target.rigToSkeleton.size() && !targetShared; ++i )
        targetShared = m_target.rigToSkeleton[ i ] >= 0;
    if ( !sourceShared || !targetShared )
    {
        problems.push_back( sourceShared ? "the target skeleton shares no bone with the target rig" : "the source skeleton shares no bone with the source rig" );
        Clear();
        return false;
    }

    // the retarget root: the rig's, else the pelvis of the first pelvis motion operation
    CORE::CString sourceRootName = sourceRig.retargetRoot;
    CORE::CString targetRootName = targetRig.retargetRoot;
    for ( size_t o=0; o<retargeter.ops.size(); ++o )
    {
        if ( retargeter.ops[ o ].type == CRetargeterDefinition::TypePelvisMotion )
        {
            if ( sourceRootName.IsNULLOrEmpty() )
                sourceRootName = TSetup::ReadText( retargeter.ops[ o ].settings, "sourcePelvisBone" );
            if ( targetRootName.IsNULLOrEmpty() )
                targetRootName = TSetup::ReadText( retargeter.ops[ o ].settings, "targetPelvisBone" );
            break;
        }
    }
    m_source.root = sourceRootName.IsNULLOrEmpty() ? -1 : source->FindBone( sourceRootName );
    m_target.root = targetRootName.IsNULLOrEmpty() ? -1 : target->FindBone( targetRootName );

    BuildRetargetPose( m_source, retargeter.sourcePose, "source", problems );
    BuildRetargetPose( m_target, retargeter.targetPose, "target", problems );

    // the ratio of the heights of the two roots in the retarget pose
    m_heightRatio = 1.0f;
    if ( m_source.root >= 0 && m_target.root >= 0 )
    {
        const TVector up = GetUpAxis();
        m_heightRatio = Ratio( m_target.retargetModel.GetTranslation( static_cast< UInt32 >( m_target.root ) ).Dot( up ),
                               m_source.retargetModel.GetTranslation( static_cast< UInt32 >( m_source.root ) ).Dot( up ) );
        if ( !( m_heightRatio > 0.0f ) )
            m_heightRatio = 1.0f;
    }

    BuildPairs( sourceRig, targetRig, retargeter, problems );
    CompileOps( sourceRig, targetRig, retargeter, problems );
    CompileSolvers( targetRig, problems );
    m_bound = true;
    PrepareState( m_state );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::PrepareState( SState& state ) const
{GUCEF_TRACE;

    state.local.Reserve( m_target.skeleton->GetBoneCount() );
    state.model.Reserve( m_target.skeleton->GetBoneCount() );
    state.sourceModel.Reserve( m_source.skeleton->GetBoneCount() );
    state.goals.assign( m_pairs.size(), SGoalState() );
    state.springs.assign( m_pairs.size(), SSpringState() );
    for ( size_t i=0; i<state.solvers.size(); ++i )
        GUCEF_DELETE state.solvers[ i ];
    state.solvers.clear();
    state.solverGoals.clear();
    for ( size_t s=0; s<m_solvers.size(); ++s )
    {
        CFullBodyIkSolver* solver = GUCEF_NEW CFullBodyIkSolver();
        CORE::CString problem;
        solver->Bind( *m_target.skeleton, m_solvers[ s ].settings, problem );
        state.solvers.push_back( solver );
        state.solverGoals.push_back( GUCEF::vector< CFullBodyIkSolver::SGoal >( m_solvers[ s ].slotCount ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::ResetState( SState& state ) const
{GUCEF_TRACE;

    state.goals.assign( m_pairs.size(), SGoalState() );
    state.springs.assign( m_pairs.size(), SSpringState() );
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::Refresh( SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CTransformHierarchySolver::LocalToModel( *m_target.skeleton, state.local, state.model );
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunPelvis( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 sourceBone = static_cast< UInt32 >( op.sourceBone );
    const UInt32 targetBone = static_cast< UInt32 >( op.targetBone );
    const TVector up = GetUpAxis();

    const TVector sourcePosition = state.sourceModel.GetTranslation( sourceBone );
    const TQuaternion sourceRotation = state.sourceModel.GetRotation( sourceBone );
    const TVector sourceRetargetPosition = m_source.retargetModel.GetTranslation( sourceBone );
    const TQuaternion sourceRetargetRotation = m_source.retargetModel.GetRotation( sourceBone );
    const TVector targetRetargetPosition = m_target.retargetModel.GetTranslation( targetBone );
    const TQuaternion targetRetargetRotation = m_target.retargetModel.GetRotation( targetBone );
    const TVector currentPosition = state.model.GetTranslation( targetBone );
    const TQuaternion currentRotation = state.model.GetRotation( targetBone );

    // translation: the movement of the source pelvis, scaled to the target
    const Float32 ratio = Ratio( targetRetargetPosition.Dot( up ), sourceRetargetPosition.Dot( up ) );
    const TVector delta = sourcePosition - sourceRetargetPosition;
    const Float32 vertical = delta.Dot( up );
    const TVector horizontal = delta - up * vertical;
    TVector position = targetRetargetPosition + horizontal * ( ( ratio > 0.0f ? ratio : 1.0f ) * op.scaleHorizontal ) +
                       up * ( vertical * ( ratio > 0.0f ? ratio : 1.0f ) * op.scaleVertical ) + op.translationOffset;
    if ( op.blendToSourceTranslation > 0.0f )
    {
        position = TVector( position.x + ( sourcePosition.x - position.x ) * op.blendToSourceTranslation * op.blendWeights.x,
                            position.y + ( sourcePosition.y - position.y ) * op.blendToSourceTranslation * op.blendWeights.y,
                            position.z + ( sourcePosition.z - position.z ) * op.blendToSourceTranslation * op.blendWeights.z );
    }
    position = BlendVector( currentPosition, position, op.translationAlpha );

    // rotation: the rotation of the source pelvis relative to its retarget rotation
    TQuaternion rotation = Mul( Mul( sourceRotation, Inv( sourceRetargetRotation ) ), targetRetargetRotation );
    rotation = Mul( rotation, op.rotationOffset );
    rotation = Blend( currentRotation, rotation, op.rotationAlpha );

    SetBoneGlobal( m_target.skeleton->GetParentArray(), state.local, state.model, targetBone, &rotation, &position );
    Refresh( state );
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::ComputeFkRotation( const SChain& chain                   ,
                                                   const SPair& pair                     ,
                                                   UInt32 i                              ,
                                                   SState& state                         ,
                                                   const CPose& sourceLocal              ,
                                                   UInt32 j                              ,
                                                   Float32 share                         ,
                                                   TQuaternion& rotation                 ,
                                                   bool& isLocal                         ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 sn = static_cast< UInt32 >( pair.sourceBones.size() );
    const UInt32 tn = static_cast< UInt32 >( pair.targetBones.size() );
    const UInt32 bone = pair.targetBones[ i ];
    const TQuaternion targetRetargetRotation = m_target.retargetModel.GetRotation( bone );
    isLocal = false;
    rotation = state.model.GetRotation( bone );

    Int32 partner = -1;
    switch ( chain.rotationMode )
    {
        case ROTATIONMODE_ONETOONE:
        case ROTATIONMODE_COPYLOCAL:
        {
            partner = i < sn ? static_cast< Int32 >( i ) : -1;
            break;
        }
        case ROTATIONMODE_ONETOONEREVERSED:
        {
            const Int32 fromEnd = static_cast< Int32 >( tn - 1 - i );
            partner = fromEnd < static_cast< Int32 >( sn ) ? static_cast< Int32 >( sn - 1 - fromEnd ) : -1;
            break;
        }
        default:
            break;
    }

    switch ( chain.rotationMode )
    {
        case ROTATIONMODE_INTERPOLATED:
        {
            const UInt32 j1 = sn > 1 ? j + 1 : j;
            const TQuaternion current = Blend( state.sourceModel.GetRotation( pair.sourceBones[ j ] ), state.sourceModel.GetRotation( pair.sourceBones[ j1 ] ), share );
            const TQuaternion initial = Blend( m_source.retargetModel.GetRotation( pair.sourceBones[ j ] ), m_source.retargetModel.GetRotation( pair.sourceBones[ j1 ] ), share );
            rotation = Mul( Mul( current, Inv( initial ) ), targetRetargetRotation );
            break;
        }
        case ROTATIONMODE_ONETOONE:
        case ROTATIONMODE_ONETOONEREVERSED:
        {
            if ( partner >= 0 )
            {
                const UInt32 sb = pair.sourceBones[ partner ];
                rotation = Mul( Mul( state.sourceModel.GetRotation( sb ), Inv( m_source.retargetModel.GetRotation( sb ) ) ), targetRetargetRotation );
            }
            else
                rotation = targetRetargetRotation;
            break;
        }
        case ROTATIONMODE_COPYLOCAL:
        {
            if ( partner >= 0 )
            {
                rotation = sourceLocal.GetRotation( pair.sourceBones[ partner ] );
                isLocal = true;
            }
            break;
        }
        case ROTATIONMODE_MATCHCHAIN:
        case ROTATIONMODE_MATCHSCALEDCHAIN:
        {
            if ( i + 1 < tn && sn > 1 )
            {
                // the bone aims along the source chain between the fractions of the bone and of the next
                const Float32 p0 = pair.targetFractions[ i ];
                const Float32 p1 = pair.targetFractions[ i + 1 ];
                const TVector now = PolylineAt( state.sourceModel, pair.sourceBones, pair.sourceFractions, p1 ) - PolylineAt( state.sourceModel, pair.sourceBones, pair.sourceFractions, p0 );
                const TVector rest = PolylineAt( m_source.retargetModel, pair.sourceBones, pair.sourceFractions, p1 ) - PolylineAt( m_source.retargetModel, pair.sourceBones, pair.sourceFractions, p0 );
                if ( now.GetLength() > kEpsilon && rest.GetLength() > kEpsilon )
                {
                    rotation = Mul( TSetup::FromTo( rest.Normalized(), now.Normalized() ), targetRetargetRotation );
                    break;
                }
            }
            // the last bone, and chains of a single bone: the rotation of the source at that place
            const UInt32 j1 = sn > 1 ? j + 1 : j;
            const TQuaternion current = Blend( state.sourceModel.GetRotation( pair.sourceBones[ j ] ), state.sourceModel.GetRotation( pair.sourceBones[ j1 ] ), share );
            const TQuaternion initial = Blend( m_source.retargetModel.GetRotation( pair.sourceBones[ j ] ), m_source.retargetModel.GetRotation( pair.sourceBones[ j1 ] ), share );
            rotation = Mul( Mul( current, Inv( initial ) ), targetRetargetRotation );
            break;
        }
        case ROTATIONMODE_NONE:
        default:
            rotation = targetRetargetRotation;
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunFkChains( const SOp& op, SState& state, const CPose& sourceLocal ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32* parents = m_target.skeleton->GetParentArray();
    for ( size_t c=0; c<op.chains.size(); ++c )
    {
        const SChain& chain = op.chains[ c ];
        if ( !chain.enabled )
            continue;
        const SPair& pair = m_pairs[ chain.pair ];
        const UInt32 tn = static_cast< UInt32 >( pair.targetBones.size() );
        const UInt32 sn = static_cast< UInt32 >( pair.sourceBones.size() );

        // the stretch of the whole source chain
        Float32 uniformStretch = 1.0f;
        if ( TRANSLATIONMODE_STRETCHUNIFORMLY == chain.translationMode )
            uniformStretch = Ratio( PolylineLength( state.sourceModel, pair.sourceBones ), pair.sourceLength );

        for ( UInt32 i=0; i<tn; ++i )
        {
            const UInt32 bone = pair.targetBones[ i ];
            UInt32 j = 0;
            Float32 share = 0.0f;
            Locate( pair.sourceFractions, pair.targetFractions[ i ], j, share );
            const UInt32 j1 = sn > 1 ? j + 1 : j;

            if ( chain.rotationMode != ROTATIONMODE_NONE )
            {
                TQuaternion rotation;
                bool isLocal = false;
                ComputeFkRotation( chain, pair, i, state, sourceLocal, j, share, rotation, isLocal );
                if ( isLocal )
                {
                    const TQuaternion current = state.local.GetRotation( bone );
                    state.local.SetRotation( bone, Blend( current, rotation, chain.rotationAlpha ) );
                    UpdateBoneModel( parents, state.local, state.model, bone );
                }
                else
                {
                    rotation = Blend( state.model.GetRotation( bone ), rotation, chain.rotationAlpha );
                    SetBoneGlobal( parents, state.local, state.model, bone, &rotation, GUCEF_NULL );
                }
            }

            switch ( chain.translationMode )
            {
                case TRANSLATIONMODE_GLOBALLYSCALED:
                case TRANSLATIONMODE_ABSOLUTE:
                {
                    const TVector sourcePosition = BlendVector( state.sourceModel.GetTranslation( pair.sourceBones[ j ] ), state.sourceModel.GetTranslation( pair.sourceBones[ j1 ] ), share );
                    TVector desired = sourcePosition;
                    if ( TRANSLATIONMODE_GLOBALLYSCALED == chain.translationMode )
                    {
                        const TVector sourceRetarget = BlendVector( m_source.retargetModel.GetTranslation( pair.sourceBones[ j ] ), m_source.retargetModel.GetTranslation( pair.sourceBones[ j1 ] ), share );
                        desired = m_target.retargetModel.GetTranslation( bone ) + ( sourcePosition - sourceRetarget ) * m_heightRatio;
                    }
                    desired = BlendVector( state.model.GetTranslation( bone ), desired, chain.translationAlpha );
                    SetBoneGlobal( parents, state.local, state.model, bone, GUCEF_NULL, &desired );
                    break;
                }
                case TRANSLATIONMODE_STRETCHUNIFORMLY:
                case TRANSLATIONMODE_STRETCHNONUNIFORMLY:
                {
                    if ( 0 == i )
                        break;
                    Float32 stretch = uniformStretch;
                    if ( TRANSLATIONMODE_STRETCHNONUNIFORMLY == chain.translationMode )
                    {
                        const Float32 p0 = pair.targetFractions[ i - 1 ];
                        const Float32 p1 = pair.targetFractions[ i ];
                        const Float32 now = ( PolylineAt( state.sourceModel, pair.sourceBones, pair.sourceFractions, p1 ) - PolylineAt( state.sourceModel, pair.sourceBones, pair.sourceFractions, p0 ) ).GetLength();
                        const Float32 rest = ( PolylineAt( m_source.retargetModel, pair.sourceBones, pair.sourceFractions, p1 ) - PolylineAt( m_source.retargetModel, pair.sourceBones, pair.sourceFractions, p0 ) ).GetLength();
                        stretch = Ratio( now, rest );
                    }
                    stretch = 1.0f + ( stretch - 1.0f ) * chain.translationAlpha;
                    state.local.SetTranslation( bone, m_target.retargetLocal.GetTranslation( bone ) * stretch );
                    UpdateBoneModel( parents, state.local, state.model, bone );
                    break;
                }
                case TRANSLATIONMODE_NONE:
                default:
                    break;
            }
        }
        Refresh( state );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunIkChains( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const TVector up = GetUpAxis();
    for ( size_t c=0; c<op.chains.size(); ++c )
    {
        const SChain& chain = op.chains[ c ];
        if ( !chain.enabled )
            continue;
        const SPair& pair = m_pairs[ chain.pair ];
        if ( pair.goalName.IsNULLOrEmpty() )
            continue;
        const UInt32 sourceStart = pair.sourceBones.front();
        const UInt32 sourceEnd = pair.sourceBones.back();
        const UInt32 targetStart = pair.targetBones.front();
        const UInt32 targetEnd = pair.targetBones.back();

        const TVector sourceStartPosition = state.sourceModel.GetTranslation( sourceStart );
        const TVector sourceEndPosition = state.sourceModel.GetTranslation( sourceEnd );
        const TQuaternion sourceEndRotation = state.sourceModel.GetRotation( sourceEnd );
        const TVector sourceEndRetarget = m_source.retargetModel.GetTranslation( sourceEnd );
        const TQuaternion sourceEndRetargetRotation = m_source.retargetModel.GetRotation( sourceEnd );
        const TVector targetStartPosition = state.model.GetTranslation( targetStart );
        const TVector targetEndRetarget = m_target.retargetModel.GetTranslation( targetEnd );
        const TQuaternion targetEndRetargetRotation = m_target.retargetModel.GetRotation( targetEnd );

        const Float32 scale = Ratio( pair.targetLength, pair.sourceLength ) * chain.extension;
        const TVector fromStart = sourceEndPosition - sourceStartPosition;
        const TVector fromRetarget = sourceEndPosition - sourceEndRetarget;

        // the goal relative to the start of the target chain, and the goal relative to where the end was in the retarget pose
        const TVector relative = targetStartPosition + fromStart * scale + up * ( fromStart.Dot( up ) * scale * ( chain.scaleVertical - 1.0f ) );
        const TVector absolute = targetEndRetarget + fromRetarget * scale + up * ( fromRetarget.Dot( up ) * scale * ( chain.scaleVertical - 1.0f ) );
        const Float32 relativeVertical = relative.Dot( up );
        const Float32 absoluteVertical = absolute.Dot( up );
        const TVector relativeHorizontal = relative - up * relativeVertical;
        const TVector absoluteHorizontal = absolute - up * absoluteVertical;
        TVector position = ( absoluteHorizontal + ( relativeHorizontal - absoluteHorizontal ) * m_affectIkHorizontal ) +
                           up * ( absoluteVertical + ( relativeVertical - absoluteVertical ) * m_affectIkVertical );

        TQuaternion rotation = Mul( Mul( sourceEndRotation, Inv( sourceEndRetargetRotation ) ), targetEndRetargetRotation );
        rotation = Mul( rotation, chain.staticRotationOffset );

        position = position + chain.staticOffset + rotation.Rotate( chain.staticLocalOffset );

        if ( chain.blendToSource > 0.0f )
        {
            const Float32 t = chain.blendToSource * chain.blendToSourceTranslation;
            position = TVector( position.x + ( sourceEndPosition.x - position.x ) * t * chain.blendToSourceWeights.x,
                                position.y + ( sourceEndPosition.y - position.y ) * t * chain.blendToSourceWeights.y,
                                position.z + ( sourceEndPosition.z - position.z ) * t * chain.blendToSourceWeights.z );
            rotation = Blend( rotation, sourceEndRotation, chain.blendToSource * chain.blendToSourceRotation );
        }

        SGoalState& goal = state.goals[ chain.pair ];
        goal.valid = true;
        goal.position = position;
        goal.rotation = rotation;
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunSpeedPlanting( const SOp& op, SState& state, const Float32* curves, Float32 dt ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t c=0; c<op.chains.size(); ++c )
    {
        const SChain& chain = op.chains[ c ];
        SGoalState& goal = state.goals[ chain.pair ];
        if ( !chain.enabled || !goal.valid )
            continue;
        SSpringState& spring = state.springs[ chain.pair ];
        const bool plant = GUCEF_NULL != curves && chain.curve >= 0 && curves[ chain.curve ] < op.speedThreshold;
        if ( plant )
        {
            if ( !spring.planted )
            {
                spring.planted = true;
                spring.active = false;
                spring.hold = spring.hasLast ? spring.last : goal.position;
                spring.velocity = TVector( 0.0f, 0.0f, 0.0f );
            }
            goal.position = spring.hold;
        }
        else
        {
            if ( spring.planted )
            {
                spring.planted = false;
                spring.active = true;
                spring.position = spring.hold;
                spring.velocity = TVector( 0.0f, 0.0f, 0.0f );
            }
            if ( spring.active )
            {
                StepSpring( spring.position, spring.velocity, goal.position, op.stiffness, op.criticalDamping, dt );
                if ( ( goal.position - spring.position ).GetLength() < 1.0e-4f && spring.velocity.GetLength() < 1.0e-3f )
                    spring.active = false;
                else
                    goal.position = spring.position;
            }
        }
        spring.last = goal.position;
        spring.hasLast = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunStrideWarping( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_target.root < 0 )
        return;
    const TVector up = GetUpAxis();
    const UInt32 root = static_cast< UInt32 >( m_target.root );
    TVector direction = op.forward;
    if ( WARPDIRECTION_ROOTBONE == op.warpDirection )
        direction = state.model.GetRotation( root ).Rotate( op.forward );
    else
    if ( WARPDIRECTION_CHAIN == op.warpDirection && op.directionPair >= 0 )
    {
        const SPair& pair = m_pairs[ op.directionPair ];
        direction = state.model.GetTranslation( pair.targetBones.back() ) - state.model.GetTranslation( pair.targetBones.front() );
    }
    TVector forward;
    if ( !Horizontal( direction, up, forward ) )
        return;
    const TVector side = up.Cross( forward );
    const TVector origin = state.model.GetTranslation( root );
    for ( size_t p=0; p<state.goals.size(); ++p )
    {
        SGoalState& goal = state.goals[ p ];
        if ( !goal.valid )
            continue;
        const TVector relative = goal.position - origin;
        const Float32 along = relative.Dot( forward );
        const Float32 across = relative.Dot( side );
        const Float32 sign = across > kEpsilon ? 1.0f : ( across < -kEpsilon ? -1.0f : 0.0f );
        goal.position = goal.position + forward * ( along * ( op.warpForwards - 1.0f ) ) +
                        side * ( across * ( op.warpSplay - 1.0f ) + sign * op.sidewaysOffset );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunIkRig( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( size_t s=0; s<m_solvers.size() && s<state.solvers.size(); ++s )
    {
        CFullBodyIkSolver& solver = *state.solvers[ s ];
        if ( !solver.IsBound() )
            continue;
        const SSolverRef& ref = m_solvers[ s ];
        GUCEF::vector< CFullBodyIkSolver::SGoal >& goals = state.solverGoals[ s ];
        for ( UInt32 slot=0; slot<ref.slotCount; ++slot )
            solver.GetGoalDefaults( slot, goals[ slot ] );
        bool any = false;
        for ( size_t p=0; p<m_pairs.size(); ++p )
        {
            const Int32 slot = ref.pairSlot[ p ];
            if ( slot < 0 || !state.goals[ p ].valid || ( p < op.excluded.size() && 0 != op.excluded[ p ] ) )
                continue;
            CFullBodyIkSolver::SGoal& goal = goals[ slot ];
            goal.position = state.goals[ p ].position;
            goal.rotation = state.goals[ p ].rotation;
            goal.enabled = true;
            any = true;
        }
        if ( any && ref.slotCount > 0 )
            solver.Solve( state.model, state.local, &goals[ 0 ], ref.slotCount );
    }
    Refresh( state );
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunPinBones( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32* parents = m_target.skeleton->GetParentArray();
    const CPose& pinToModel = op.pinToSource ? static_cast< const CPose& >( state.sourceModel ) : static_cast< const CPose& >( state.model );
    for ( size_t i=0; i<op.pins.size(); ++i )
    {
        const SPin& pin = op.pins[ i ];
        const TQuaternion rotation = Mul( pinToModel.GetRotation( pin.pinTo ), pin.offsetRotation );
        const TVector position = pinToModel.GetTranslation( pin.pinTo ) + pinToModel.GetRotation( pin.pinTo ).Rotate( pin.offsetPosition );
        SetBoneGlobal( parents, state.local, state.model, pin.bone, &rotation, &position );
        // the model transforms of the bones below depend on the pinned bone
        Refresh( state );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::RunPoleVectors( const SOp& op, SState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32* parents = m_target.skeleton->GetParentArray();
    for ( size_t c=0; c<op.chains.size(); ++c )
    {
        const SChain& chain = op.chains[ c ];
        if ( !chain.enabled )
            continue;
        const SPair& pair = m_pairs[ chain.pair ];
        const UInt32 tStart = pair.targetBones.front();
        const UInt32 tEnd = pair.targetBones.back();
        const UInt32 tMid = pair.targetBones[ ( pair.targetBones.size() - 1 ) / 2 ];
        const UInt32 sStart = pair.sourceBones.front();
        const UInt32 sEnd = pair.sourceBones.back();
        const UInt32 sMid = pair.sourceBones[ ( pair.sourceBones.size() - 1 ) / 2 ];

        const TVector origin = state.model.GetTranslation( tStart );
        const TVector axisVector = state.model.GetTranslation( tEnd ) - origin;
        const Float32 axisLength = axisVector.GetLength();
        if ( axisLength < kEpsilon )
            continue;
        const TVector axis = axisVector * ( 1.0f / axisLength );
        const TVector targetRelative = state.model.GetTranslation( tMid ) - origin;
        const TVector sourceRelative = state.sourceModel.GetTranslation( sMid ) - state.sourceModel.GetTranslation( sStart );
        const TVector targetPerpendicular = targetRelative - axis * targetRelative.Dot( axis );
        const TVector sourcePerpendicular = sourceRelative - axis * sourceRelative.Dot( axis );
        if ( targetPerpendicular.GetLength() < kEpsilon || sourcePerpendicular.GetLength() < kEpsilon )
            continue;
        const TVector poleTarget = targetPerpendicular.Normalized();
        const TVector poleSource = sourcePerpendicular.Normalized();
        Float32 angle = TVector::SignedAngle( poleTarget, poleSource, MATH::CTDirectionVector3D< Float32 >( axis ) ).GetValue();
        angle = ( angle - ( chain.maintainOffset ? chain.baseAngle : 0.0f ) ) * chain.alignAlpha + chain.angularOffset;
        (void) sEnd;

        const TQuaternion turn = TSetup::AxisAngle( axis, angle );
        const TQuaternion endRotation = state.model.GetRotation( tEnd );
        const TQuaternion startRotation = Mul( turn, state.model.GetRotation( tStart ) );
        SetBoneGlobal( parents, state.local, state.model, tStart, &startRotation, GUCEF_NULL );
        Refresh( state );
        // the end of the chain keeps its orientation: the goal rotation belongs to the IK
        SetBoneGlobal( parents, state.local, state.model, tEnd, &endRotation, GUCEF_NULL );
        Refresh( state );
    }
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::CImpl::Run( SState& state, const CPose& sourceLocal, const Float32* curves, Float32 dt, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_bound || sourceLocal.GetBoneCount() != m_source.skeleton->GetBoneCount() || out.GetBoneCount() != m_target.skeleton->GetBoneCount() ||
         state.local.GetBoneCount() != m_target.skeleton->GetBoneCount() )
        return;

    state.local.CopyFrom( m_target.retargetLocal );
    state.model.CopyFrom( m_target.retargetModel );
    CTransformHierarchySolver::LocalToModel( *m_source.skeleton, sourceLocal, state.sourceModel );
    for ( size_t g=0; g<state.goals.size(); ++g )
        state.goals[ g ].valid = false;

    for ( size_t o=0; o<m_ops.size(); ++o )
    {
        const SOp& op = m_ops[ o ];
        bool enabled = op.enabled;
        for ( Int32 parent = op.parent; parent >= 0 && enabled; parent = m_ops[ parent ].parent )
            enabled = m_ops[ parent ].enabled;
        if ( !enabled )
            continue;
        switch ( op.kind )
        {
            case OPKIND_PELVIS:     RunPelvis( op, state ); break;
            case OPKIND_FK:         RunFkChains( op, state, sourceLocal ); break;
            case OPKIND_IK:         RunIkChains( op, state ); break;
            case OPKIND_SPEED:      RunSpeedPlanting( op, state, curves, dt ); break;
            case OPKIND_WARP:       RunStrideWarping( op, state ); break;
            case OPKIND_RUNIK:      RunIkRig( op, state ); break;
            case OPKIND_PIN:        RunPinBones( op, state ); break;
            case OPKIND_POLE:       RunPoleVectors( op, state ); break;
            default: break;
        }
    }

    out.CopyFrom( state.local );
    UInt8* flags = out.GetFlagArray();
    for ( UInt32 i=0; i<out.GetBoneCount(); ++i )
        flags[ i ] = static_cast< UInt8 >( flags[ i ] | CPose::POSEFLAG_WRITTEN );
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::CImpl::BakeClip( const CAnimationClip& source, Float32 sampleRate, CAnimationClip& target ) const
{GUCEF_TRACE;

    if ( !m_bound || !( sampleRate > 0.0f ) || ANIMATIONCLIPSPACE_SKELETON != source.GetInfo().space )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ChainRetargetProcessor: Cannot bake clip \"" << source.GetInfo().name << "\": the processor is not bound, the rate is not positive or the clip is not a skeleton space clip" );
        return false;
    }
    CORE::CString why;
    if ( !source.Validate( &why ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ChainRetargetProcessor: Cannot bake clip \"" << source.GetInfo().name << "\": " << why );
        return false;
    }

    CORE::CTSharedPtr< CAnimationClip, MT::CMutex > copy( GUCEF_NEW CAnimationClip( source ) );
    CClipBinding binding;
    if ( !binding.Bind( TAnimationClipPtr( copy ), m_source.skeleton ) )
        return false;
    CClipBinding::SState clipState;
    binding.PrepareState( clipState );
    SState state;
    PrepareState( state );

    const UInt32 trackCount = source.GetTrackCount();
    TFloat32Vector scalars( trackCount, 0.0f );
    // the entry of the clip that carries each speed curve, -1 for none
    TInt32Vector curveEntries( m_curveNames.size(), -1 );
    for ( size_t k=0; k<m_curveNames.size(); ++k )
    {
        for ( UInt32 e=0; e<trackCount; ++e )
        {
            const CAnimationClip::STrackEntry& entry = source.GetTrackEntry( e );
            if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel && entry.target == m_curveNames[ k ] )
                curveEntries[ k ] = static_cast< Int32 >( e );
        }
    }
    TFloat32Vector curves( m_curveNames.size(), 0.0f );

    const Float32 duration = source.GetInfo().duration;
    UInt32 samples = static_cast< UInt32 >( ceilf( duration * sampleRate - 1.0e-3f ) ) + 1;
    if ( duration <= 0.0f || samples < 1 )
        samples = 1;
    const UInt32 boneCount = m_target.skeleton->GetBoneCount();
    GUCEF::vector< TQuaternion > rotations( static_cast< size_t >( samples ) * boneCount );
    GUCEF::vector< TVector > translations( static_cast< size_t >( samples ) * boneCount );
    TFloat32Vector times( samples, 0.0f );

    CPose sourcePose( m_source.skeleton->GetBoneCount() );
    CPose targetPose( boneCount );
    const Float32 dt = 1.0f / sampleRate;
    for ( UInt32 n=0; n<samples; ++n )
    {
        const Float32 time = static_cast< Float32 >( n ) / sampleRate;
        times[ n ] = time < duration ? time : duration;
        binding.Sample( times[ n ], clipState, sourcePose, trackCount > 0 ? &scalars[ 0 ] : GUCEF_NULL );
        for ( size_t k=0; k<curves.size(); ++k )
            curves[ k ] = curveEntries[ k ] >= 0 ? scalars[ curveEntries[ k ] ] : 1.0e30f;
        Run( state, sourcePose, curves.empty() ? GUCEF_NULL : &curves[ 0 ], n == 0 ? 0.0f : dt, targetPose );
        for ( UInt32 b=0; b<boneCount; ++b )
        {
            rotations[ static_cast< size_t >( n ) * boneCount + b ] = targetPose.GetRotation( b );
            translations[ static_cast< size_t >( n ) * boneCount + b ] = targetPose.GetTranslation( b );
        }
    }

    if ( !CClipBaker::CopyAllButTracks( source, target ) )
        return false;
    CAnimationClipInfo& info = target.GetInfo();
    info.space = ANIMATIONCLIPSPACE_SKELETON;
    info.profileId = CORE::CString::Empty;
    info.skeletonId = m_target.skeleton->GetId();
    info.skeletonHash = m_target.skeleton->GetContentHash();

    GUCEF::vector< TQuaternion > boneRotations( samples );
    GUCEF::vector< TVector > boneTranslations( samples );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        bool rotationConstant = true;
        bool translationConstant = true;
        for ( UInt32 n=0; n<samples; ++n )
        {
            boneRotations[ n ] = rotations[ static_cast< size_t >( n ) * boneCount + b ];
            boneTranslations[ n ] = translations[ static_cast< size_t >( n ) * boneCount + b ];
            if ( n > 0 )
            {
                const TQuaternion& p = boneRotations[ 0 ];
                const TQuaternion& q = boneRotations[ n ];
                if ( fabsf( p.x * q.x + p.y * q.y + p.z * q.z + p.w * q.w ) < 0.9999999f )
                    rotationConstant = false;
                if ( ( boneTranslations[ n ] - boneTranslations[ 0 ] ).GetLength() > 1.0e-7f )
                    translationConstant = false;
            }
        }
        // the rotation track makes its keys continuous itself
        const CORE::CString& name = m_target.skeleton->GetBone( b ).name;
        CRotationTrack rotation;
        CVectorTrack translation;
        const bool rotationSet = rotationConstant || 1 == samples ? rotation.SetConstant( boneRotations[ 0 ] ) : rotation.SetKeyedLinear( &times[ 0 ], &boneRotations[ 0 ], samples );
        const bool translationSet = translationConstant || 1 == samples ? translation.SetConstant( boneTranslations[ 0 ] ) : translation.SetKeyedLinear( &times[ 0 ], &boneTranslations[ 0 ], samples );
        if ( !rotationSet || !translationSet || !target.AddRotationTrack( name, rotation ) || !target.AddTranslationTrack( name, translation ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ChainRetargetProcessor: Cannot write the tracks of bone \"" << name << "\"" );
            return false;
        }
    }
    // the scalar curves are not about bones of the source: they are carried over
    for ( UInt32 e=0; e<trackCount; ++e )
    {
        const CAnimationClip::STrackEntry& entry = source.GetTrackEntry( e );
        if ( ANIMATIONTRACKCHANNEL_SCALAR == entry.channel && !target.AddScalarTrack( entry.target, *source.GetScalarTrack( e ) ) )
            return false;
    }
    return target.Validate( &why );
}

/*-------------------------------------------------------------------------*/

CChainRetargetProcessor::CChainRetargetProcessor( void )
    : m_impl( GUCEF_NEW CImpl() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChainRetargetProcessor::~CChainRetargetProcessor()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::Bind( const TSkeletonDefinitionPtr& source         ,
                               const CIkRigDefinition& sourceRig            ,
                               const TSkeletonDefinitionPtr& target         ,
                               const CIkRigDefinition& targetRig            ,
                               const CRetargeterDefinition& retargeter      ,
                               CORE::CString::StringVector& problems        )
{GUCEF_TRACE;

    return m_impl->Bind( source, sourceRig, target, targetRig, retargeter, problems );
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::IsBound( void ) const
{GUCEF_TRACE;

    return m_impl->m_bound;
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::Reset( void )
{GUCEF_TRACE;

    if ( m_impl->m_bound )
        m_impl->ResetState( m_impl->m_state );
}

/*-------------------------------------------------------------------------*/

const TSkeletonDefinitionPtr&
CChainRetargetProcessor::GetSourceSkeleton( void ) const
{GUCEF_TRACE;

    return m_impl->m_source.skeleton;
}

/*-------------------------------------------------------------------------*/

const TSkeletonDefinitionPtr&
CChainRetargetProcessor::GetTargetSkeleton( void ) const
{GUCEF_TRACE;

    return m_impl->m_target.skeleton;
}

/*-------------------------------------------------------------------------*/

UInt32
CChainRetargetProcessor::GetSpeedCurveCount( void ) const
{GUCEF_TRACE;

    return static_cast< UInt32 >( m_impl->m_curveNames.size() );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CChainRetargetProcessor::GetSpeedCurveName( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_impl->m_curveNames.size() ? m_impl->m_curveNames[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::IsStateful( void ) const
{GUCEF_TRACE;

    return m_impl->m_stateful;
}

/*-------------------------------------------------------------------------*/

void
CChainRetargetProcessor::Retarget( const CPose& sourceLocal, const Float32* sourceCurves, Float32 dt, CPose& targetLocal ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_impl->Run( m_impl->m_state, sourceLocal, sourceCurves, dt, targetLocal );
}

/*-------------------------------------------------------------------------*/

bool
CChainRetargetProcessor::BakeClip( const CAnimationClip& source, Float32 sampleRate, CAnimationClip& target ) const
{GUCEF_TRACE;

    return m_impl->BakeClip( source, sampleRate, target );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
