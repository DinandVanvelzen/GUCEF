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

#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CFullBodyIkSolver.h"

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

const char* const CFullBodyIkSolver::TypeName = "fullBodyIK";

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;
typedef CProceduralSetup TSetup;

static const Float32 kPi = 3.14159265358979f;
static const Float32 kDegreesToRadians = kPi / 180.0f;
static const Float32 kRadiansToDegrees = 180.0f / kPi;

/** Two bone directions closer than this many radians are straight */
static const Float32 kStraightAngle = 2.0f * kDegreesToRadians;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float32
Clamp( Float32 value, Float32 low, Float32 high )
{
    return value < low ? low : ( value > high ? high : value );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
Multiply( const TQuaternion& a, const TQuaternion& b )
{
    return ( a * b ).Normalized();
}

/*-------------------------------------------------------------------------*/

static bool
ReadLimitType( const CORE::CDataNode& settings, const char* name, CFullBodyIkSolver::TLimitType& type, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString text = TSetup::ReadText( settings, name );
    if ( text.IsNULLOrEmpty() || text.Equals( "free", false ) )
        type = CFullBodyIkSolver::LIMITTYPE_FREE;
    else
    if ( text.Equals( "limited", false ) )
        type = CFullBodyIkSolver::LIMITTYPE_LIMITED;
    else
    if ( text.Equals( "locked", false ) )
        type = CFullBodyIkSolver::LIMITTYPE_LOCKED;
    else
    {
        problem = "the limit type \"" + text + "\" of \"" + CORE::CString( name ) + "\" is not free, limited or locked";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFullBodyIkSolver::SGoal::SGoal( void )
    : bone( -1 )
    , position()
    , rotation()
    , strengthAlpha( 1.0f )
    , pullChainAlpha( 1.0f )
    , pinRotation( 1.0f )
    , chainDepth( 0 )
    , enabled( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** What the solver keeps between Bind() and Solve(), and the scratch that Solve() works in */
class CFullBodyIkSolver::CImpl
{
    public:

    struct SBody
    {
        Int32 bone;                         /**< skeleton bone */
        Int32 parent;                       /**< body index of the parent bone, -1 for the root */
        UInt32 childStart;                  /**< into m_childList */
        UInt32 childCount;
        Float32 mass;
        Float32 invMass;
        Float32 rotationStiffness;
        Float32 positionStiffness;
        TLimitType limit[ 3 ];
        Float32 minAngle[ 3 ];              /**< radians */
        Float32 maxAngle[ 3 ];
        bool hasLimits;
        bool usePreferredAngles;
        Float32 preferred[ 3 ];             /**< radians */

        SBody( void );
    };

    struct SSlot
    {
        CORE::CString name;
        Int32 bone;                         /**< -1 for a slot that was left out */
        Int32 body;
        Float32 strengthAlpha;
        Float32 pullChainAlpha;
        Float32 pinRotation;
        UInt32 chainDepth;

        SSlot( void ) : name(), bone( -1 ), body( -1 ), strengthAlpha( 1.0f ), pullChainAlpha( 1.0f ), pinRotation( 1.0f ), chainDepth( 0 ) {}
    };

    typedef GUCEF::vector< SBody > TBodyVector;
    typedef GUCEF::vector< SSlot > TSlotVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< TVector > TVectorVector;
    typedef GUCEF::vector< TQuaternion > TQuaternionVector;

    CImpl( void );

    bool Bind( const CSkeletonDefinition& skeleton, const CORE::CDataNode& settings, CORE::CString& problem );
    void Solve( CModelSpacePose& model, CPose& local, const SGoal* goals, UInt32 goalCount );

    private:

    bool ReadSettings( const CORE::CDataNode& settings, CORE::CString& problem );
    bool ReadGoals( const CORE::CDataNode& settings, CORE::CString& problem );
    bool ReadBoneSettings( const CORE::CDataNode& settings, CORE::CString& problem );
    void ReadBoneLimits( SBody& body, const CORE::CDataNode& node );
    void Allocate( void );

    TQuaternion ApplyLimits( UInt32 b, const TQuaternion& local ) const;
    void ForwardKinematics( void );
    void PullGoals( void );
    void ConstrainUp( void );
    void ConstrainDown( Float32 overRelaxation );
    void ApplyRotationStiffness( void );
    void Fit( const SGoal* goals );
    void PrePull( const SGoal* goals, UInt32 goalCount );

    public:

    // bound data
    const CSkeletonDefinition* m_skeleton;
    UInt32 m_boneCount;
    CORE::CString::StringVector m_warnings;

    // settings
    CORE::CString m_rootName;
    UInt32 m_iterations;
    UInt32 m_subIterations;
    Float32 m_massMultiplier;
    bool m_allowStretch;
    Float32 m_globalPullChainAlpha;
    Float32 m_maxAngle;                     /**< radians */
    Float32 m_overRelaxation;
    TRootBehavior m_rootBehavior;
    Float32 m_prePullRotationAlpha;
    Float32 m_prePullRotationAxis[ 3 ];
    Float32 m_prePullPositionAlpha;
    Float32 m_prePullPositionAxis[ 3 ];

    TBodyVector m_bodies;                   /**< parent first, ascending bone index; the root is body 0 */
    TInt32Vector m_bodyOfBone;
    TUInt32Vector m_childList;
    TUInt32Vector m_bodyBones;
    TUInt32Vector m_updatedBones;
    TSlotVector m_slots;
    CModelSpacePose m_bindModel;
    Int32 m_rootParentBone;

    // scratch of Solve(), one entry per body
    TVectorVector m_inPos;
    TQuaternionVector m_inRot;
    TQuaternionVector m_inLocalRot;
    TVectorVector m_inLocalPos;
    TVectorVector m_offset;                 /**< position relative to the parent, in the frame of the parent in the input pose */
    TFloat32Vector m_length;
    TVectorVector m_x;                      /**< positions being solved */
    TVectorVector m_fk;                     /**< positions from the local rotations */
    TQuaternionVector m_world;
    TQuaternionVector m_carry;              /**< world rotation times the inverse of the input world rotation */
    TQuaternionVector m_localRot;
    TQuaternionVector m_prevLocalRot;
    TFloat32Vector m_stretch;
    TFloat32Vector m_hardness;
    TInt32Vector m_activeGoal;              /**< index in the goals of this solve that drives the body, -1 for none */
    TQuaternionVector m_goalRotation;
    TVectorVector m_goalPosition;
    TFloat32Vector m_goalStrength;
    TFloat32Vector m_goalPull;
    TFloat32Vector m_goalPin;
    TUInt32Vector m_goalDepth;
    TQuaternionVector m_rootRotation;       /**< world rotation of the root, 1 entry */
    TQuaternion m_rootParentRotation;
    TVector m_rootParentPosition;
    TVector m_rootParentScale;
};

/*-------------------------------------------------------------------------*/

CFullBodyIkSolver::CImpl::SBody::SBody( void )
    : bone( -1 )
    , parent( -1 )
    , childStart( 0 )
    , childCount( 0 )
    , mass( 1.0f )
    , invMass( 1.0f )
    , rotationStiffness( 0.0f )
    , positionStiffness( 0.0f )
    , hasLimits( false )
    , usePreferredAngles( false )
{GUCEF_TRACE;

    for ( int i=0; i<3; ++i )
    {
        limit[ i ] = LIMITTYPE_FREE;
        minAngle[ i ] = 0.0f;
        maxAngle[ i ] = 0.0f;
        preferred[ i ] = 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

CFullBodyIkSolver::CImpl::CImpl( void )
    : m_skeleton( GUCEF_NULL )
    , m_boneCount( 0 )
    , m_warnings()
    , m_rootName()
    , m_iterations( 20 )
    , m_subIterations( 0 )
    , m_massMultiplier( 1.0f )
    , m_allowStretch( false )
    , m_globalPullChainAlpha( 1.0f )
    , m_maxAngle( 30.0f * kDegreesToRadians )
    , m_overRelaxation( 1.3f )
    , m_rootBehavior( ROOTBEHAVIOR_PINTOINPUT )
    , m_prePullRotationAlpha( 0.0f )
    , m_prePullPositionAlpha( 1.0f )
    , m_bodies()
    , m_bodyOfBone()
    , m_childList()
    , m_bodyBones()
    , m_updatedBones()
    , m_slots()
    , m_bindModel()
    , m_rootParentBone( -1 )
{GUCEF_TRACE;

    for ( int i=0; i<3; ++i )
    {
        m_prePullRotationAxis[ i ] = 1.0f;
        m_prePullPositionAxis[ i ] = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::CImpl::ReadSettings( const CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    Float32 iterations = 20.0f, subIterations = 0.0f, maxAngleDegrees = 30.0f;
    if ( !TSetup::ReadNumber( settings, "iterations", 20.0f, iterations )                      ||
         !TSetup::ReadNumber( settings, "subIterations", 0.0f, subIterations )                 ||
         !TSetup::ReadNumber( settings, "massMultiplier", 1.0f, m_massMultiplier )             ||
         !TSetup::ReadNumber( settings, "globalPullChainAlpha", 1.0f, m_globalPullChainAlpha ) ||
         !TSetup::ReadNumber( settings, "maxAngle", 30.0f, maxAngleDegrees )                   ||
         !TSetup::ReadNumber( settings, "overRelaxation", 1.3f, m_overRelaxation )             )
    {
        problem = "a numeric setting is not a finite number";
        return false;
    }
    if ( iterations < 0.0f || subIterations < 0.0f || !( m_massMultiplier > 0.0f ) || m_globalPullChainAlpha < 0.0f ||
         maxAngleDegrees <= 0.0f || !( m_overRelaxation > 0.0f ) || m_overRelaxation >= 2.0f )
    {
        problem = "iterations, subIterations, massMultiplier, globalPullChainAlpha, maxAngle or overRelaxation is out of range";
        return false;
    }
    m_iterations = static_cast< UInt32 >( iterations );
    m_subIterations = static_cast< UInt32 >( subIterations );
    m_maxAngle = maxAngleDegrees * kDegreesToRadians;
    m_allowStretch = TSetup::ReadBool( settings, "allowStretch", false );
    m_rootName = TSetup::ReadText( settings, "rootBone" );

    const CORE::CString behavior = TSetup::ReadText( settings, "rootBehavior" );
    if ( behavior.IsNULLOrEmpty() || behavior.Equals( "pinToInput", false ) )
        m_rootBehavior = ROOTBEHAVIOR_PINTOINPUT;
    else
    if ( behavior.Equals( "prePull", false ) )
        m_rootBehavior = ROOTBEHAVIOR_PREPULL;
    else
    if ( behavior.Equals( "free", false ) )
        m_rootBehavior = ROOTBEHAVIOR_FREE;
    else
    {
        problem = "the rootBehavior \"" + behavior + "\" is not pinToInput, prePull or free";
        return false;
    }

    const CORE::CDataNode* prePull = settings.FindChild( "prePull" );
    if ( GUCEF_NULL != prePull )
    {
        if ( !TSetup::ReadNumber( *prePull, "rotationAlpha", 0.0f, m_prePullRotationAlpha )   ||
             !TSetup::ReadNumber( *prePull, "rotationAlphaX", 1.0f, m_prePullRotationAxis[ 0 ] ) ||
             !TSetup::ReadNumber( *prePull, "rotationAlphaY", 1.0f, m_prePullRotationAxis[ 1 ] ) ||
             !TSetup::ReadNumber( *prePull, "rotationAlphaZ", 1.0f, m_prePullRotationAxis[ 2 ] ) ||
             !TSetup::ReadNumber( *prePull, "positionAlpha", 1.0f, m_prePullPositionAlpha )    ||
             !TSetup::ReadNumber( *prePull, "positionAlphaX", 1.0f, m_prePullPositionAxis[ 0 ] ) ||
             !TSetup::ReadNumber( *prePull, "positionAlphaY", 1.0f, m_prePullPositionAxis[ 1 ] ) ||
             !TSetup::ReadNumber( *prePull, "positionAlphaZ", 1.0f, m_prePullPositionAxis[ 2 ] ) )
        {
            problem = "a prePull setting is not a finite number";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::CImpl::ReadGoals( const CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    m_slots.clear();
    const CORE::CDataNode* goals = settings.FindChild( "goals" );
    if ( GUCEF_NULL == goals )
        return true;
    CORE::CDataNode::const_iterator i = goals->ConstBegin();
    while ( i != goals->ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        SSlot slot;
        const CORE::CString boneName = TSetup::ReadText( node, "bone" );
        slot.name = TSetup::ReadText( node, "goal" );
        if ( slot.name.IsNULLOrEmpty() )
            slot.name = boneName;
        Float32 depth = 0.0f;
        if ( !TSetup::ReadNumber( node, "chainDepth", 0.0f, depth )                      ||
             !TSetup::ReadNumber( node, "strengthAlpha", 1.0f, slot.strengthAlpha )      ||
             !TSetup::ReadNumber( node, "pullChainAlpha", 1.0f, slot.pullChainAlpha )    ||
             !TSetup::ReadNumber( node, "pinRotation", 1.0f, slot.pinRotation )          ||
             depth < 0.0f )
        {
            problem = "goal \"" + slot.name + "\" has an invalid number";
            return false;
        }
        slot.chainDepth = static_cast< UInt32 >( depth );
        slot.bone = m_skeleton->FindBone( boneName );
        if ( slot.bone < 0 )
            m_warnings.push_back( "goal \"" + slot.name + "\" drives \"" + boneName + "\", which is not a bone of the skeleton: left out" );
        m_slots.push_back( slot );
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::CImpl::ReadBoneLimits( SBody& body, const CORE::CDataNode& node )
{GUCEF_TRACE;

    static const char* const typeNames[ 3 ] = { "x", "y", "z" };
    static const char* const minNames[ 3 ] = { "minX", "minY", "minZ" };
    static const char* const maxNames[ 3 ] = { "maxX", "maxY", "maxZ" };
    body.hasLimits = false;
    for ( int axis=0; axis<3; ++axis )
    {
        CORE::CString problem;
        if ( !ReadLimitType( node, typeNames[ axis ], body.limit[ axis ], problem ) )
        {
            m_warnings.push_back( problem + ": the axis is free" );
            body.limit[ axis ] = LIMITTYPE_FREE;
        }
        Float32 low = 0.0f, high = 0.0f;
        TSetup::ReadNumber( node, minNames[ axis ], 0.0f, low );
        TSetup::ReadNumber( node, maxNames[ axis ], 0.0f, high );
        if ( low > high )
        {
            const Float32 swap = low;
            low = high;
            high = swap;
        }
        body.minAngle[ axis ] = low * kDegreesToRadians;
        body.maxAngle[ axis ] = high * kDegreesToRadians;
        if ( LIMITTYPE_FREE != body.limit[ axis ] )
            body.hasLimits = true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::CImpl::ReadBoneSettings( const CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNode* bones = settings.FindChild( "bones" );
    if ( GUCEF_NULL == bones )
        return true;
    CORE::CDataNode::const_iterator i = bones->ConstBegin();
    while ( i != bones->ConstEnd() )
    {
        const CORE::CDataNode& node = *(*i);
        const CORE::CString boneName = TSetup::ReadText( node, "bone" );
        const Int32 bone = m_skeleton->FindBone( boneName );
        const Int32 body = bone >= 0 ? m_bodyOfBone[ bone ] : -1;
        if ( body < 0 )
        {
            m_warnings.push_back( "the settings of bone \"" + boneName + "\" are left out: it is not a bone at or below the root that leads to a goal" );
            ++i;
            continue;
        }
        SBody& target = m_bodies[ body ];
        if ( !TSetup::ReadNumber( node, "rotationStiffness", 0.0f, target.rotationStiffness ) ||
             !TSetup::ReadNumber( node, "positionStiffness", 0.0f, target.positionStiffness ) )
        {
            problem = "the stiffness of bone \"" + boneName + "\" is not a finite number";
            return false;
        }
        target.rotationStiffness = Clamp( target.rotationStiffness, 0.0f, 1.0f );
        target.positionStiffness = Clamp( target.positionStiffness, 0.0f, 1.0f );
        ReadBoneLimits( target, node );
        target.usePreferredAngles = TSetup::ReadBool( node, "usePreferredAngles", false );
        TVector preferred;
        if ( !TSetup::ReadVector3( node, "preferredAngles", TVector(), preferred ) )
        {
            problem = "the preferredAngles of bone \"" + boneName + "\" are not three finite numbers";
            return false;
        }
        target.preferred[ 0 ] = preferred.x * kDegreesToRadians;
        target.preferred[ 1 ] = preferred.y * kDegreesToRadians;
        target.preferred[ 2 ] = preferred.z * kDegreesToRadians;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::CImpl::Allocate( void )
{GUCEF_TRACE;

    const size_t n = m_bodies.size();
    m_inPos.assign( n, TVector() );
    m_inRot.assign( n, TQuaternion() );
    m_inLocalRot.assign( n, TQuaternion() );
    m_inLocalPos.assign( n, TVector() );
    m_offset.assign( n, TVector() );
    m_length.assign( n, 0.0f );
    m_x.assign( n, TVector() );
    m_fk.assign( n, TVector() );
    m_world.assign( n, TQuaternion() );
    m_carry.assign( n, TQuaternion() );
    m_localRot.assign( n, TQuaternion() );
    m_prevLocalRot.assign( n, TQuaternion() );
    m_stretch.assign( n, 1.0f );
    m_hardness.assign( n, 0.0f );
    m_activeGoal.assign( n, -1 );
    m_rootRotation.assign( 1, TQuaternion() );
    // the goals of a solve: one per slot is the common case; Solve() takes up to this many and ignores the rest
    const size_t goalCapacity = m_slots.size() > n ? m_slots.size() : n;
    m_goalRotation.assign( goalCapacity, TQuaternion() );
    m_goalPosition.assign( goalCapacity, TVector() );
    m_goalStrength.assign( goalCapacity, 0.0f );
    m_goalPull.assign( goalCapacity, 0.0f );
    m_goalPin.assign( goalCapacity, 0.0f );
    m_goalDepth.assign( goalCapacity, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::CImpl::Bind( const CSkeletonDefinition& skeleton, const CORE::CDataNode& settings, CORE::CString& problem )
{GUCEF_TRACE;

    m_skeleton = GUCEF_NULL;
    m_warnings.clear();
    m_bodies.clear();
    m_childList.clear();
    m_bodyBones.clear();
    m_updatedBones.clear();
    m_slots.clear();
    m_boneCount = skeleton.GetBoneCount();
    m_skeleton = &skeleton;

    if ( !ReadSettings( settings, problem ) )
    {
        m_skeleton = GUCEF_NULL;
        return false;
    }
    const Int32 root = skeleton.FindBone( m_rootName );
    if ( root < 0 )
    {
        problem = "the root bone \"" + m_rootName + "\" is not a bone of the skeleton";
        m_skeleton = GUCEF_NULL;
        return false;
    }
    if ( !ReadGoals( settings, problem ) )
    {
        m_skeleton = GUCEF_NULL;
        return false;
    }

    // the bodies: the bones on the paths from the root to the bones of the goals
    const Int32* parents = skeleton.GetParentArray();
    GUCEF::vector< UInt8 > isBody( m_boneCount, 0 );
    UInt32 goalsLeft = 0;
    for ( size_t s=0; s<m_slots.size(); ++s )
    {
        SSlot& slot = m_slots[ s ];
        if ( slot.bone < 0 )
            continue;
        Int32 bone = slot.bone;
        while ( bone > root )
            bone = parents[ bone ];
        if ( bone != root )
        {
            m_warnings.push_back( "goal \"" + slot.name + "\" drives a bone that is not below the root bone \"" + m_rootName + "\": left out" );
            slot.bone = -1;
            continue;
        }
        for ( bone = slot.bone; bone >= root && 0 == isBody[ bone ]; bone = parents[ bone ] )
        {
            isBody[ bone ] = 1;
            if ( bone == root )
                break;
        }
        isBody[ root ] = 1;
        ++goalsLeft;
    }
    if ( 0 == goalsLeft )
    {
        problem = "none of the goals drives a bone at or below the root bone \"" + m_rootName + "\"";
        m_skeleton = GUCEF_NULL;
        return false;
    }

    m_bodyOfBone.assign( m_boneCount, -1 );
    for ( UInt32 bone=0; bone<m_boneCount; ++bone )
    {
        if ( 0 != isBody[ bone ] )
        {
            m_bodyOfBone[ bone ] = static_cast< Int32 >( m_bodies.size() );
            SBody body;
            body.bone = static_cast< Int32 >( bone );
            body.parent = bone == static_cast< UInt32 >( root ) ? -1 : m_bodyOfBone[ parents[ bone ] ];
            m_bodies.push_back( body );
            m_bodyBones.push_back( bone );
        }
    }
    for ( size_t s=0; s<m_slots.size(); ++s )
        m_slots[ s ].body = m_slots[ s ].bone >= 0 ? m_bodyOfBone[ m_slots[ s ].bone ] : -1;

    // children and the mass: a body weighs as much as the bodies at and below it
    GUCEF::vector< UInt32 > subtree( m_bodies.size(), 1 );
    for ( size_t b=m_bodies.size(); b>1; --b )
        subtree[ m_bodies[ b - 1 ].parent ] += subtree[ b - 1 ];
    for ( size_t b=0; b<m_bodies.size(); ++b )
    {
        m_bodies[ b ].mass = m_massMultiplier * static_cast< Float32 >( subtree[ b ] );
        m_bodies[ b ].invMass = 1.0f / m_bodies[ b ].mass;
        m_bodies[ b ].childStart = static_cast< UInt32 >( m_childList.size() );
        for ( size_t c=b+1; c<m_bodies.size(); ++c )
        {
            if ( m_bodies[ c ].parent == static_cast< Int32 >( b ) )
            {
                m_childList.push_back( static_cast< UInt32 >( c ) );
                ++m_bodies[ b ].childCount;
            }
        }
    }

    // the bones whose model transform changes: the root and everything below it
    GUCEF::vector< UInt8 > isBelow( m_boneCount, 0 );
    isBelow[ root ] = 1;
    m_updatedBones.push_back( static_cast< UInt32 >( root ) );
    for ( UInt32 bone=static_cast< UInt32 >( root ) + 1; bone<m_boneCount; ++bone )
    {
        if ( parents[ bone ] >= 0 && 0 != isBelow[ parents[ bone ] ] )
        {
            isBelow[ bone ] = 1;
            m_updatedBones.push_back( bone );
        }
    }
    m_rootParentBone = parents[ root ];

    if ( !ReadBoneSettings( settings, problem ) )
    {
        m_skeleton = GUCEF_NULL;
        return false;
    }
    TSetup::GetBindModelPose( skeleton, m_bindModel );
    Allocate();
    return true;
}

/*-------------------------------------------------------------------------*/

CFullBodyIkSolver::CFullBodyIkSolver( void )
    : m_impl( GUCEF_NEW CImpl() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFullBodyIkSolver::~CFullBodyIkSolver()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::Bind( const CSkeletonDefinition& skeleton, const CORE::CDataNode& solverSettings, CORE::CString& problem )
{GUCEF_TRACE;

    return m_impl->Bind( skeleton, solverSettings, problem );
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::IsBound( void ) const
{
    return GUCEF_NULL != m_impl->m_skeleton;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CFullBodyIkSolver::GetBindWarnings( void ) const
{
    return m_impl->m_warnings;
}

/*-------------------------------------------------------------------------*/

Int32
CFullBodyIkSolver::FindGoalSlot( const CORE::CString& goalName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_impl->m_slots.size(); ++i )
    {
        if ( m_impl->m_slots[ i ].name == goalName )
            return static_cast< Int32 >( i );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CFullBodyIkSolver::GetGoalSlotCount( void ) const
{
    return static_cast< UInt32 >( m_impl->m_slots.size() );
}

/*-------------------------------------------------------------------------*/

bool
CFullBodyIkSolver::GetGoalDefaults( UInt32 slot, SGoal& goal ) const
{GUCEF_TRACE;

    if ( slot >= m_impl->m_slots.size() )
        return false;
    const CImpl::SSlot& definition = m_impl->m_slots[ slot ];
    SGoal result;
    result.bone = definition.bone;
    result.strengthAlpha = definition.strengthAlpha;
    result.pullChainAlpha = definition.pullChainAlpha;
    result.pinRotation = definition.pinRotation;
    result.chainDepth = definition.chainDepth;
    if ( definition.bone >= 0 )
    {
        result.position = m_impl->m_bindModel.GetTranslation( static_cast< UInt32 >( definition.bone ) );
        result.rotation = m_impl->m_bindModel.GetRotation( static_cast< UInt32 >( definition.bone ) );
    }
    goal = result;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CFullBodyIkSolver::GetRootBone( void ) const
{
    return m_impl->m_bodies.empty() || GUCEF_NULL == m_impl->m_skeleton ? -1 : m_impl->m_bodies[ 0 ].bone;
}

/*-------------------------------------------------------------------------*/

const UInt32*
CFullBodyIkSolver::GetBodyBones( UInt32& count ) const
{
    count = static_cast< UInt32 >( m_impl->m_bodyBones.size() );
    return m_impl->m_bodyBones.empty() ? GUCEF_NULL : &m_impl->m_bodyBones[ 0 ];
}

/*-------------------------------------------------------------------------*/

const UInt32*
CFullBodyIkSolver::GetUpdatedBones( UInt32& count ) const
{
    count = static_cast< UInt32 >( m_impl->m_updatedBones.size() );
    return m_impl->m_updatedBones.empty() ? GUCEF_NULL : &m_impl->m_updatedBones[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::ToEulerDegrees( const TQuaternion& rotation, Float32& x, Float32& y, Float32& z ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const MATH::CTEulerAngles< Float32 > euler = MATH::CTEulerAngles< Float32 >::FromQuaternion( rotation.Normalized(), MATH::EULERORDER_XYZ, MATH::EULERFRAME_INTRINSIC );
    x = euler.first.GetValue() * kRadiansToDegrees;
    y = euler.second.GetValue() * kRadiansToDegrees;
    z = euler.third.GetValue() * kRadiansToDegrees;
}

/*-------------------------------------------------------------------------*/

TQuaternion
CFullBodyIkSolver::FromEulerDegrees( Float32 x, Float32 y, Float32 z ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const TQuaternion qx = TSetup::AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), x * kDegreesToRadians );
    const TQuaternion qy = TSetup::AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), y * kDegreesToRadians );
    const TQuaternion qz = TSetup::AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), z * kDegreesToRadians );
    return Multiply( Multiply( qx, qy ), qz );
}

/*-------------------------------------------------------------------------*/

TQuaternion
CFullBodyIkSolver::CImpl::ApplyLimits( UInt32 b, const TQuaternion& local ) const
{
    const SBody& body = m_bodies[ b ];
    if ( !body.hasLimits )
        return local;
    const TQuaternion delta = Multiply( m_inLocalRot[ b ].Conjugate(), local );
    Float32 angles[ 3 ];
    ToEulerDegrees( delta, angles[ 0 ], angles[ 1 ], angles[ 2 ] );
    for ( int axis=0; axis<3; ++axis )
    {
        const Float32 radians = angles[ axis ] * kDegreesToRadians;
        if ( LIMITTYPE_LOCKED == body.limit[ axis ] )
            angles[ axis ] = 0.0f;
        else
        if ( LIMITTYPE_LIMITED == body.limit[ axis ] )
            angles[ axis ] = Clamp( radians, body.minAngle[ axis ], body.maxAngle[ axis ] ) * kRadiansToDegrees;
    }
    return Multiply( m_inLocalRot[ b ], FromEulerDegrees( angles[ 0 ], angles[ 1 ], angles[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

/** World rotations and joint positions from the local rotations, the stretch and the position of the root */
void
CFullBodyIkSolver::CImpl::ForwardKinematics( void )
{
    const size_t n = m_bodies.size();
    m_world[ 0 ] = m_rootRotation[ 0 ];
    m_fk[ 0 ] = m_x[ 0 ];
    for ( size_t b=1; b<n; ++b )
    {
        const size_t p = static_cast< size_t >( m_bodies[ b ].parent );
        m_world[ b ] = Multiply( m_world[ p ], m_localRot[ b ] );
        m_fk[ b ] = m_fk[ p ] + m_world[ p ].Rotate( m_offset[ b ] ) * m_stretch[ b ];
    }
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::CImpl::PullGoals( void )
{
    const size_t n = m_bodies.size();
    for ( size_t b=0; b<n; ++b )
    {
        const Int32 g = m_activeGoal[ b ];
        if ( g < 0 )
            continue;
        const Float32 strength = m_goalStrength[ g ];
        if ( !( strength > 0.0f ) )
            continue;
        const TVector delta = ( m_goalPosition[ g ] - m_x[ b ] ) * strength;
        m_x[ b ] += delta;

        // the bones above follow, less and less towards the root
        const Float32 pull = m_goalPull[ g ] * m_globalPullChainAlpha;
        if ( !( pull > 0.0f ) )
            continue;
        UInt32 depth = 0;
        for ( Int32 p = m_bodies[ b ].parent; p >= 0; p = m_bodies[ p ].parent )
            ++depth;
        if ( m_goalDepth[ g ] > 0 && m_goalDepth[ g ] < depth )
            depth = m_goalDepth[ g ];
        UInt32 k = 1;
        for ( Int32 p = m_bodies[ b ].parent; p >= 0 && k <= depth; p = m_bodies[ p ].parent, ++k )
        {
            if ( 0 == p && ROOTBEHAVIOR_FREE != m_rootBehavior )
                break;
            const Float32 weight = pull * static_cast< Float32 >( depth - k + 1 ) / static_cast< Float32 >( depth + 1 );
            m_x[ p ] += delta * weight;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** One distance constraint between a body and its parent, with the weights of the two ends */
static void
ProjectDistance( TVector& child, TVector& parent, Float32 length, Float32 weightChild, Float32 weightParent, Float32 factor, Float32 childStiffness, Float32 parentStiffness, bool onlyShorten )
{
    const TVector d = child - parent;
    const Float32 current = d.GetLength();
    if ( current < 1.0e-9f || ( onlyShorten && current >= length ) )
        return;
    const Float32 total = weightChild + weightParent;
    if ( !( total > 0.0f ) )
        return;
    const TVector correction = d * ( ( current - length ) / current * factor );
    child -= correction * ( weightChild / total * ( 1.0f - childStiffness ) );
    parent += correction * ( weightParent / total * ( 1.0f - parentStiffness ) );
}

/*-------------------------------------------------------------------------*/

/** From the goals to the root: the bodies with a goal are pulled to it and hardly move */
void
CFullBodyIkSolver::CImpl::ConstrainUp( void )
{
    const bool rootPinned = ROOTBEHAVIOR_FREE != m_rootBehavior;
    for ( size_t b=m_bodies.size(); b>1; --b )
    {
        const size_t c = b - 1;
        const size_t p = static_cast< size_t >( m_bodies[ c ].parent );
        const Float32 weightChild = m_bodies[ c ].invMass * ( 1.0f - m_hardness[ c ] );
        const Float32 weightParent = ( 0 == p && rootPinned ) ? 0.0f : m_bodies[ p ].invMass * ( 1.0f - m_hardness[ p ] );
        ProjectDistance( m_x[ c ], m_x[ p ], m_length[ c ], weightChild, weightParent, m_overRelaxation, m_bodies[ c ].positionStiffness, m_bodies[ p ].positionStiffness, m_allowStretch );
    }
}

/*-------------------------------------------------------------------------*/

/** From the root to the goals, the root held when it is pinned */
void
CFullBodyIkSolver::CImpl::ConstrainDown( Float32 overRelaxation )
{
    const bool rootPinned = ROOTBEHAVIOR_FREE != m_rootBehavior;
    for ( size_t c=1; c<m_bodies.size(); ++c )
    {
        const size_t p = static_cast< size_t >( m_bodies[ c ].parent );
        const Float32 weightParent = ( 0 == p && rootPinned ) ? 0.0f : m_bodies[ p ].invMass;
        ProjectDistance( m_x[ c ], m_x[ p ], m_length[ c ], m_bodies[ c ].invMass, weightParent, overRelaxation, m_bodies[ c ].positionStiffness, m_bodies[ p ].positionStiffness, m_allowStretch );
    }
}

/*-------------------------------------------------------------------------*/

/** A body with rotation stiffness keeps the direction it had in the input pose relative to its parent, as far as the parent turned */
void
CFullBodyIkSolver::CImpl::ApplyRotationStiffness( void )
{
    for ( size_t b=1; b<m_bodies.size(); ++b )
    {
        const Float32 stiffness = m_bodies[ b ].rotationStiffness;
        if ( !( stiffness > 0.0f ) )
            continue;
        const size_t p = static_cast< size_t >( m_bodies[ b ].parent );
        TQuaternion parentTurn;
        if ( m_bodies[ p ].parent >= 0 )
        {
            const size_t g = static_cast< size_t >( m_bodies[ p ].parent );
            const TVector inDir = TSetup::Unit( m_inPos[ p ] - m_inPos[ g ], TVector( 0.0f, 1.0f, 0.0f ) );
            const TVector nowDir = TSetup::Unit( m_x[ p ] - m_x[ g ], inDir );
            parentTurn = TSetup::FromTo( inDir, nowDir );
        }
        const TVector kept = m_x[ p ] + parentTurn.Rotate( m_inPos[ b ] - m_inPos[ p ] );
        m_x[ b ] += ( kept - m_x[ b ] ) * stiffness;
    }
}

/*-------------------------------------------------------------------------*/

/** Turns the solved positions into local rotations, with the limits, and positions from those */
void
CFullBodyIkSolver::CImpl::Fit( const SGoal* /*goals*/ )
{
    const size_t n = m_bodies.size();
    m_fk[ 0 ] = m_x[ 0 ];
    for ( size_t b=0; b<n; ++b )
    {
        const SBody& body = m_bodies[ b ];
        TQuaternion parentWorld = m_rootParentRotation;
        TQuaternion parentCarry;
        if ( b > 0 )
        {
            const size_t p = static_cast< size_t >( body.parent );
            parentWorld = m_world[ p ];
            parentCarry = m_carry[ p ];
            if ( m_allowStretch && m_length[ b ] > 1.0e-9f )
                m_stretch[ b ] = Clamp( ( m_x[ b ] - m_x[ p ] ).GetLength() / m_length[ b ], 0.05f, 20.0f );
            m_fk[ b ] = m_fk[ p ] + parentWorld.Rotate( m_offset[ b ] ) * m_stretch[ b ];
        }

        TQuaternion world;
        if ( 0 == b && ROOTBEHAVIOR_FREE != m_rootBehavior )
            world = m_rootRotation[ 0 ];
        else
        {
            // the rotation of the input pose, carried by the parent, turned the least that points the bone to its children
            TQuaternion carry = parentCarry;
            if ( body.childCount > 0 )
            {
                const size_t c1 = m_childList[ body.childStart ];
                const TVector a1 = m_inPos[ c1 ] - m_inPos[ b ];
                const TVector t1 = m_x[ c1 ] - m_fk[ b ];
                if ( a1.GetSquaredLength() > 1.0e-14f && t1.GetSquaredLength() > 1.0e-14f )
                {
                    const TVector u1 = TSetup::Unit( t1, TVector( 0.0f, 1.0f, 0.0f ) );
                    carry = Multiply( TSetup::FromTo( TSetup::Unit( carry.Rotate( a1 ), u1 ), u1 ), carry );
                    if ( body.childCount > 1 )
                    {
                        const size_t c2 = m_childList[ body.childStart + 1 ];
                        const TVector a2 = carry.Rotate( m_inPos[ c2 ] - m_inPos[ b ] );
                        const TVector t2 = m_x[ c2 ] - m_fk[ b ];
                        const TVector pa = a2 - u1 * a2.Dot( u1 );
                        const TVector pt = t2 - u1 * t2.Dot( u1 );
                        if ( pa.GetSquaredLength() > 1.0e-12f && pt.GetSquaredLength() > 1.0e-12f )
                            carry = Multiply( TSetup::FromTo( TSetup::Unit( pa, u1 ), TSetup::Unit( pt, u1 ) ), carry );
                    }
                }
            }
            world = Multiply( carry, m_inRot[ b ] );
        }

        TQuaternion local = Multiply( parentWorld.Conjugate(), world );
        if ( b > 0 || ROOTBEHAVIOR_FREE == m_rootBehavior )
        {
            // the goal rotation
            const Int32 g = m_activeGoal[ b ];
            if ( g >= 0 && m_goalPin[ g ] > 0.0f )
                local = Multiply( parentWorld.Conjugate(), TSetup::Nlerp( Multiply( parentWorld, local ), m_goalRotation[ g ], Clamp( m_goalPin[ g ], 0.0f, 1.0f ) ) );
            // at most MaxAngle per iteration
            const TQuaternion before = m_prevLocalRot[ b ];
            local = Multiply( before, TSetup::ClampAngle( Multiply( before.Conjugate(), local ), m_maxAngle ) );
            local = ApplyLimits( static_cast< UInt32 >( b ), local );
            m_localRot[ b ] = local;
            m_prevLocalRot[ b ] = local;
            world = Multiply( parentWorld, local );
        }
        m_world[ b ] = world;
        m_carry[ b ] = Multiply( world, m_inRot[ b ].Conjugate() );
    }
    for ( size_t b=0; b<n; ++b )
        m_x[ b ] = m_fk[ b ];
}

/*-------------------------------------------------------------------------*/

/** The root is moved and turned to where the goals are on average, and then held there */
void
CFullBodyIkSolver::CImpl::PrePull( const SGoal* /*goals*/, UInt32 /*goalCount*/ )
{
    Float32 total = 0.0f;
    TVector delta;
    for ( size_t b=0; b<m_bodies.size(); ++b )
    {
        const Int32 g = m_activeGoal[ b ];
        if ( g < 0 || !( m_goalStrength[ g ] > 0.0f ) )
            continue;
        const Float32 weight = m_goalStrength[ g ];
        delta += ( m_goalPosition[ g ] - m_inPos[ b ] ) * weight;
        total += weight;
    }
    if ( !( total > 0.0f ) )
        return;
    delta = delta * ( m_prePullPositionAlpha / total );
    delta = TVector( delta.x * m_prePullPositionAxis[ 0 ], delta.y * m_prePullPositionAxis[ 1 ], delta.z * m_prePullPositionAxis[ 2 ] );
    m_x[ 0 ] = m_inPos[ 0 ] + delta;

    if ( m_prePullRotationAlpha > 0.0f )
    {
        // the average turn that brings the goal bones, seen from the root, onto the goals
        TQuaternion sum = TQuaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f );
        for ( size_t b=1; b<m_bodies.size(); ++b )
        {
            const Int32 g = m_activeGoal[ b ];
            if ( g < 0 || !( m_goalStrength[ g ] > 0.0f ) )
                continue;
            const TVector from = m_inPos[ b ] - m_inPos[ 0 ];
            const TVector to = m_goalPosition[ g ] - m_x[ 0 ];
            if ( from.GetSquaredLength() < 1.0e-12f || to.GetSquaredLength() < 1.0e-12f )
                continue;
            const TQuaternion turn = TSetup::FromTo( TSetup::Unit( from, TVector( 0.0f, 1.0f, 0.0f ) ), TSetup::Unit( to, TVector( 0.0f, 1.0f, 0.0f ) ) );
            const Float32 sign = turn.w < 0.0f ? -1.0f : 1.0f;
            const Float32 weight = m_goalStrength[ g ] * sign;
            sum = TQuaternion::FromXYZW( sum.x + turn.x * weight, sum.y + turn.y * weight, sum.z + turn.z * weight, sum.w + turn.w * weight );
        }
        if ( sum.GetLength() > 1.0e-6f )
        {
            TQuaternion average = sum.Normalized();
            if ( average.w < 0.0f )
                average = TQuaternion::FromXYZW( -average.x, -average.y, -average.z, -average.w );
            if ( average.GetVectorPart().GetLength() > 1.0e-8f )
            {
                MATH::CTDirectionVector3D< Float32 > averageAxis;
                MATH::CTRadian< Float32 > averageAngle;
                average.ToAxisAngle( averageAxis, averageAngle );
                const Float32 angle = averageAngle.GetValue() * m_prePullRotationAlpha;
                const TVector axis( averageAxis.AsVector().x * m_prePullRotationAxis[ 0 ], averageAxis.AsVector().y * m_prePullRotationAxis[ 1 ], averageAxis.AsVector().z * m_prePullRotationAxis[ 2 ] );
                const Float32 axisLength = axis.GetLength();
                if ( axisLength > 1.0e-8f )
                {
                    const TQuaternion turn = TSetup::AxisAngle( axis / axisLength, angle * axisLength );
                    m_rootRotation[ 0 ] = Multiply( turn, m_inRot[ 0 ] );
                    m_localRot[ 0 ] = Multiply( m_rootParentRotation.Conjugate(), m_rootRotation[ 0 ] );
                    m_prevLocalRot[ 0 ] = m_localRot[ 0 ];
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::CImpl::Solve( CModelSpacePose& model, CPose& local, const SGoal* goals, UInt32 goalCount )
{
    if ( GUCEF_NULL == m_skeleton || local.GetBoneCount() != m_boneCount || model.GetBoneCount() != m_boneCount )
        return;
    const size_t n = m_bodies.size();

    // the input pose
    for ( size_t b=0; b<n; ++b )
    {
        const UInt32 bone = static_cast< UInt32 >( m_bodies[ b ].bone );
        m_inPos[ b ] = model.GetTranslation( bone );
        m_inRot[ b ] = model.GetRotation( bone );
        m_inLocalRot[ b ] = local.GetRotation( bone );
        m_inLocalPos[ b ] = local.GetTranslation( bone );
        m_localRot[ b ] = m_inLocalRot[ b ];
        m_prevLocalRot[ b ] = m_inLocalRot[ b ];
        m_stretch[ b ] = 1.0f;
        m_hardness[ b ] = 0.0f;
        m_activeGoal[ b ] = -1;
    }
    for ( size_t b=1; b<n; ++b )
    {
        const size_t p = static_cast< size_t >( m_bodies[ b ].parent );
        const TVector d = m_inPos[ b ] - m_inPos[ p ];
        m_offset[ b ] = m_inRot[ p ].Conjugate().Rotate( d );
        m_length[ b ] = d.GetLength();
    }
    m_rootParentBone = m_skeleton->GetParentArray()[ m_bodies[ 0 ].bone ];
    m_rootParentRotation = TQuaternion();
    m_rootParentPosition = TVector();
    m_rootParentScale = TVector( 1.0f, 1.0f, 1.0f );
    if ( m_rootParentBone >= 0 )
    {
        m_rootParentRotation = model.GetRotation( static_cast< UInt32 >( m_rootParentBone ) );
        m_rootParentPosition = model.GetTranslation( static_cast< UInt32 >( m_rootParentBone ) );
        m_rootParentScale = model.GetScale( static_cast< UInt32 >( m_rootParentBone ) );
    }

    // the goals: copied, so that the order of Solve() does not depend on the caller's array
    const UInt32 capacity = static_cast< UInt32 >( m_goalStrength.size() );
    UInt32 used = 0;
    for ( UInt32 g=0; g<goalCount && used<capacity; ++g )
    {
        const SGoal& goal = goals[ g ];
        if ( !goal.enabled || goal.bone < 0 || static_cast< UInt32 >( goal.bone ) >= m_boneCount )
            continue;
        const Int32 body = m_bodyOfBone[ goal.bone ];
        if ( body < 0 )
            continue;
        m_goalPosition[ used ] = goal.position;
        m_goalRotation[ used ] = goal.rotation.Normalized();
        m_goalStrength[ used ] = Clamp( goal.strengthAlpha, 0.0f, 1.0f );
        m_goalPull[ used ] = Clamp( goal.pullChainAlpha, 0.0f, 1.0f );
        m_goalPin[ used ] = Clamp( goal.pinRotation, 0.0f, 1.0f );
        m_goalDepth[ used ] = goal.chainDepth;
        m_activeGoal[ body ] = static_cast< Int32 >( used );
        m_hardness[ body ] = m_goalStrength[ used ];
        ++used;
    }
    bool anyGoal = false;
    for ( size_t b=0; b<n; ++b )
        anyGoal = anyGoal || m_activeGoal[ b ] >= 0;
    if ( !anyGoal )
        return;

    // the start: the input pose, with the preferred angles on bones that are in line, and the root as the root behavior says
    m_x[ 0 ] = m_inPos[ 0 ];
    m_rootRotation[ 0 ] = m_inRot[ 0 ];
    for ( size_t b=1; b<n; ++b )
    {
        const SBody& body = m_bodies[ b ];
        if ( !body.usePreferredAngles || 0 == body.childCount )
            continue;
        const size_t p = static_cast< size_t >( body.parent );
        const TVector in = TSetup::Unit( m_inPos[ b ] - m_inPos[ p ], TVector( 0.0f, 1.0f, 0.0f ) );
        const TVector out = TSetup::Unit( m_inPos[ m_childList[ body.childStart ] ] - m_inPos[ b ], in );
        if ( TSetup::GetAngle( TSetup::FromTo( in, out ) ) < kStraightAngle )
        {
            const TQuaternion preferred = FromEulerDegrees( body.preferred[ 0 ] * kRadiansToDegrees, body.preferred[ 1 ] * kRadiansToDegrees, body.preferred[ 2 ] * kRadiansToDegrees );
            m_localRot[ b ] = ApplyLimits( static_cast< UInt32 >( b ), Multiply( m_inLocalRot[ b ], preferred ) );
            m_prevLocalRot[ b ] = m_localRot[ b ];
        }
    }
    if ( ROOTBEHAVIOR_PREPULL == m_rootBehavior )
        PrePull( goals, goalCount );
    ForwardKinematics();
    for ( size_t b=0; b<n; ++b )
    {
        m_x[ b ] = m_fk[ b ];
        m_carry[ b ] = Multiply( m_world[ b ], m_inRot[ b ].Conjugate() );
    }

    // the iterations
    for ( UInt32 it=0; it<m_iterations; ++it )
    {
        PullGoals();
        for ( UInt32 sweep=0; sweep<=m_subIterations; ++sweep )
        {
            ConstrainUp();
            ConstrainDown( sweep == m_subIterations ? 1.0f : m_overRelaxation );
        }
        ApplyRotationStiffness();
        Fit( goals );

        bool reached = true;
        for ( size_t b=0; b<n && reached; ++b )
        {
            const Int32 g = m_activeGoal[ b ];
            if ( g >= 0 && m_goalStrength[ g ] > 0.0f )
                reached = ( m_goalPosition[ g ] - m_x[ b ] ).GetSquaredLength() < 1.0e-12f;
        }
        if ( reached )
            break;
    }

    // the result
    for ( size_t b=0; b<n; ++b )
    {
        const UInt32 bone = static_cast< UInt32 >( m_bodies[ b ].bone );
        if ( 0 == b && ROOTBEHAVIOR_PINTOINPUT == m_rootBehavior )
            continue;
        local.SetRotation( bone, m_localRot[ b ] );
        if ( m_allowStretch && b > 0 )
            local.SetTranslation( bone, m_inLocalPos[ b ] * m_stretch[ b ] );
        local.SetFlags( bone, local.GetFlags( bone ) | CPose::POSEFLAG_WRITTEN );
    }
    if ( ROOTBEHAVIOR_PINTOINPUT != m_rootBehavior )
    {
        const TVector offset = m_x[ 0 ] - m_rootParentPosition;
        const TVector inParent = m_rootParentRotation.Conjugate().Rotate( offset );
        local.SetTranslation( static_cast< UInt32 >( m_bodies[ 0 ].bone ),
                              TVector( m_rootParentScale.x != 0.0f ? inParent.x / m_rootParentScale.x : inParent.x   ,
                                       m_rootParentScale.y != 0.0f ? inParent.y / m_rootParentScale.y : inParent.y   ,
                                       m_rootParentScale.z != 0.0f ? inParent.z / m_rootParentScale.z : inParent.z   ) );
    }
    TSetup::UpdateModel( *m_skeleton, &m_updatedBones[ 0 ], static_cast< UInt32 >( m_updatedBones.size() ), local, model );
}

/*-------------------------------------------------------------------------*/

void
CFullBodyIkSolver::Solve( CModelSpacePose& model, CPose& local, const SGoal* goals, UInt32 goalCount ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_impl->Solve( model, local, goals, goalCount );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
