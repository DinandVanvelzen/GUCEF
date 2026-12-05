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

#include <algorithm>
#include <math.h>

#include "gucefANIMATION_CRigStructureMatcher.h"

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

/* confidences of structural evidence */
static const Float32 LimbConfidence = 0.85f;
static const Float32 HipsWithLegsConfidence = 0.85f;
static const Float32 HipsWithoutLegsConfidence = 0.7f;
static const Float32 FootConfidence = 0.8f;
static const Float32 ToesConfidence = 0.7f;
static const Float32 ShoulderConfidence = 0.75f;
static const Float32 SpineConfidence = 0.75f;
static const Float32 ChestConfidence = 0.8f;
static const Float32 SpreadSpineConfidence = 0.6f;
static const Float32 NeckConfidence = 0.75f;
static const Float32 HeadConfidence = 0.8f;
static const Float32 UnsureHeadConfidence = 0.6f;
static const Float32 FaceConfidence = 0.6f;
static const Float32 EyeConfidence = 0.7f;
static const Float32 ThumbConfidence = 0.65f;
static const Float32 FingerConfidence = 0.6f;
static const Float32 UnsureFingerConfidence = 0.5f;
static const Float32 ChainConfidence = 0.75f;
static const Float32 RootConfidence = 0.6f;
static const Float32 SerpentBodyConfidence = 0.7f;
static const Float32 SerpentHeadConfidence = 0.5f;
static const Float32 AmbiguityFactor = 0.9f;

/* a child whose subtree reaches this share of the largest one splits a limb (the fingers of a hand) */
static const Float32 SplitShare = 0.5f;

/* a second free limb with this share of the reach of the first makes the arms ambiguous */
static const Float32 RivalLimbShare = 0.8f;

/* a first leg bone this much closer to the middle plane than the second is a shoulder or hip bone */
static const Float32 InnerBoneShare = 0.6f;

/* a jaw or beak: forward of the head joint by this cosine, and short against the height */
static const Float32 FaceForwardCosine = 0.5f;
static const Float32 FaceReachShare = 0.25f;

/* a tail does not leave upwards by more than this cosine */
static const Float32 TailUpCosine = 0.5f;

static const char* const SideNames[ 2 ] = { "Left", "Right" };
static const char* const FingerNames[ 4 ] = { "Index", "Middle", "Ring", "Little" };
static const char* const PhalanxNames[ 3 ] = { "Proximal", "Intermediate", "Distal" };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef CSkeletonTopologyAnalyzer::SAnalysis TAnalysis;

/*-------------------------------------------------------------------------*/

static inline UInt32
ReasonBit( TMappingConfidenceReason reason )
{GUCEF_TRACE;

    return 1u << static_cast< UInt32 >( reason );
}

/*-------------------------------------------------------------------------*/

static const UInt32 StructureReasons = ( 1u << MAPPINGREASON_TOPOLOGY ) | ( 1u << MAPPINGREASON_GEOMETRY );
static const UInt32 LimbReasons = StructureReasons | ( 1u << MAPPINGREASON_SYMMETRY );

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{GUCEF_TRACE;

    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

/** The cosine of the angle between 'v' and the unit vector 'axis', 0 for a zero 'v' */
static Float32
CosineTo( const TVector& v, const TVector& axis )
{GUCEF_TRACE;

    const Float32 length = v.GetLength();
    return length > 0.0f ? v.Dot( axis ) / length : 0.0f;
}

/*-------------------------------------------------------------------------*/

/** How far the subtree of 'child' reaches from the joint of 'from' */
static Float32
ReachFrom( const TAnalysis& a, UInt32 from, UInt32 child )
{GUCEF_TRACE;

    return Distance( a.positions[ from ], a.positions[ child ] ) + a.reaches[ child ];
}

/*-------------------------------------------------------------------------*/

/** The length from the joint of path[ i ] to the next joint of the path, or towards its children at the end */
static Float32
SegmentAlong( const TAnalysis& a, const CRigStructureMatcher::TUInt32Vector& path, size_t i )
{GUCEF_TRACE;

    if ( i + 1 < path.size() )
        return Distance( a.positions[ path[ i ] ], a.positions[ path[ i + 1 ] ] );
    return a.GetSegmentLength( path[ i ] );
}

/*-------------------------------------------------------------------------*/

static UInt32
TopAncestor( const TAnalysis& a, UInt32 bone )
{GUCEF_TRACE;

    UInt32 b = bone;
    while ( a.parents[ b ] >= 0 )
        b = static_cast< UInt32 >( a.parents[ b ] );
    return b;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

struct CRigStructureMatcher::SLimb
{
    UInt32 roots[ 2 ];              /**< left, right */
    UInt32 attach;                  /**< the bone of the middle they hang on */
    TUInt32Vector paths[ 2 ];       /**< per side the main path: the child of the largest reach, up to a split or an end */
    Float32 reach;
    bool grounded;

    SLimb( void ) : attach( 0 ), reach( 0.0f ), grounded( false ) { roots[ 0 ] = roots[ 1 ] = 0; }
};

/*-------------------------------------------------------------------------*/

struct CRigStructureMatcher::SState
{
    const TAnalysis& a;
    const CRigProfile& profile;
    const CRigNameMatcher::SOptions& options;
    CRigNameMatcher::SResult& result;
    TFlagVector usable;
    TFlagVector taken;
    GUCEF::vector< SLimb > limbs;

    SState( const TAnalysis& analysis, const CRigProfile& p, const CRigNameMatcher::SOptions& o, CRigNameMatcher::SResult& r )
        : a( analysis ), profile( p ), options( o ), result( r ), usable(), taken(), limbs()
    {}

    bool IsFree( UInt32 bone ) const
    {
        return bone < usable.size() && 0 != usable[ bone ] && 0 == taken[ bone ];
    }

    /** Gives the bones to the role when the role exists, has none yet, and the bones are free */
    bool Assign( const CORE::CString& roleId, const TUInt32Vector& bones, Float32 confidence, UInt32 reasons )
    {
        const Int32 role = profile.FindRole( roleId );
        if ( role < 0 || bones.empty() || ( options.onlyRole >= 0 && options.onlyRole != role ) || GUCEF_NULL != result.FindRole( static_cast< UInt32 >( role ) ) )
            return false;
        const CRigRole& definition = profile.GetRole( static_cast< UInt32 >( role ) );
        TUInt32Vector list = bones;
        if ( ROLEKIND_CHAIN == definition.kind )
        {
            if ( list.size() > definition.chainMaximum )
                list.resize( definition.chainMaximum );
            if ( list.size() < definition.chainMinimum )
                return false;
        }
        else
        {
            list.resize( 1 );
        }
        for ( size_t i=0; i<list.size(); ++i )
        {
            if ( !IsFree( list[ i ] ) )
                return false;
        }
        CRigNameMatcher::SRoleMatch match;
        match.role = static_cast< UInt32 >( role );
        match.bones = list;
        match.confidence = confidence > 1.0f ? 1.0f : confidence;
        match.reasons = reasons;
        result.matches.push_back( match );
        for ( size_t i=0; i<list.size(); ++i )
            taken[ list[ i ] ] = 1;
        return true;
    }

    bool Assign( const CORE::CString& roleId, UInt32 bone, Float32 confidence, UInt32 reasons )
    {
        return Assign( roleId, TUInt32Vector( 1, bone ), confidence, reasons );
    }
};

/*-------------------------------------------------------------------------*/

CRigStructureMatcher::SSettings::SSettings( void )
    : limbReach( 0.15f )
    , groundShare( 0.12f )
    , uprightCosine( 0.77f )
    , serpentShare( 0.5f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigStructureMatcher::CRigStructureMatcher( void )
    : m_settings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigStructureMatcher::SSettings&
CRigStructureMatcher::GetSettings( void )
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CRigStructureMatcher::SSettings&
CRigStructureMatcher::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

CRigStructureMatcher::EBodyPlan
CRigStructureMatcher::GetBodyPlan( const CRigProfile& profile )
{GUCEF_TRACE;

    if ( profile.FindRole( "Hips" ) >= 0 && profile.FindRole( "LeftUpperArm" ) >= 0 && profile.FindRole( "LeftUpperLeg" ) >= 0 )
        return BODYPLAN_HUMANOID;
    if ( profile.FindRole( "LeftFrontUpperLeg" ) >= 0 && profile.FindRole( "LeftHindUpperLeg" ) >= 0 )
        return BODYPLAN_QUADRUPED;
    if ( profile.FindRole( "LeftWingUpper" ) >= 0 && profile.FindRole( "LeftUpperLeg" ) >= 0 )
        return BODYPLAN_BIRD;
    const Int32 body = profile.FindRole( "Body" );
    if ( body >= 0 && ROLEKIND_CHAIN == profile.GetRole( static_cast< UInt32 >( body ) ).kind )
        return BODYPLAN_SERPENT;
    return BODYPLAN_NONE;
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::FindLimbs( SState& state ) const
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    if ( !a.hasGeometry )
        return;
    const UInt32 boneCount = a.GetBoneCount();
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        const Int32 mirror = a.mirrors[ b ];
        const Int32 parent = a.parents[ b ];
        if ( mirror < 0 || ROLESIDE_LEFT != a.sides[ b ] || parent < 0 || a.parents[ mirror ] != parent || a.mirrors[ parent ] >= 0 )
            continue;
        if ( !state.IsFree( b ) || !state.IsFree( static_cast< UInt32 >( mirror ) ) )
            continue;

        SLimb limb;
        limb.roots[ 0 ] = b;
        limb.roots[ 1 ] = static_cast< UInt32 >( mirror );
        limb.attach = static_cast< UInt32 >( parent );
        limb.reach = ReachFrom( a, limb.attach, b );
        if ( limb.reach < m_settings.limbReach * a.height )
            continue;
        const Float32 ground = m_settings.groundShare * a.height;
        limb.grounded = a.subtreeLowest[ b ] <= ground || a.subtreeLowest[ mirror ] <= ground;

        for ( UInt32 s=0; s<2; ++s )
        {
            UInt32 bone = limb.roots[ s ];
            while ( true )
            {
                limb.paths[ s ].push_back( bone );
                const TUInt32Vector& below = a.children[ bone ];
                if ( below.empty() )
                    break;
                Float32 best = -1.0f;
                Float32 second = -1.0f;
                UInt32 next = below[ 0 ];
                for ( size_t c=0; c<below.size(); ++c )
                {
                    const Float32 reach = ReachFrom( a, bone, below[ c ] );
                    if ( reach > best )
                    {
                        second = best;
                        best = reach;
                        next = below[ c ];
                    }
                    else
                    if ( reach > second )
                    {
                        second = reach;
                    }
                }
                if ( below.size() > 1 && second >= SplitShare * best )
                    break;
                bone = next;
            }
        }
        state.limbs.push_back( limb );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The run from 'start' along only children up to a branch or an end, and which bone of it is the head: the branch
 *  bone, or before an end joint. 'head' is -1 for an empty run; 'sure' false when two bones could be the head.
 */
static void
FollowToHead( const TAnalysis& a, UInt32 start, CRigStructureMatcher::TUInt32Vector& run, Int32& head, bool& sure )
{GUCEF_TRACE;

    run.clear();
    UInt32 bone = start;
    run.push_back( bone );
    while ( 1 == a.children[ bone ].size() )
    {
        bone = a.children[ bone ][ 0 ];
        run.push_back( bone );
    }
    sure = true;
    const Int32 count = static_cast< Int32 >( run.size() );
    if ( !a.children[ bone ].empty() || 1 == count )
        head = count - 1;
    else
    if ( count >= 3 )
        head = count - 2;
    else
    {
        head = count - 1;
        sure = false;
    }
}

/*-------------------------------------------------------------------------*/

/** The child of 'bone', not in 'skip', with the largest reach; -1 for none */
static Int32
LargestChild( const TAnalysis& a, UInt32 bone, const CRigStructureMatcher::TUInt32Vector& skip )
{GUCEF_TRACE;

    Int32 best = -1;
    Float32 bestReach = -1.0f;
    const CRigStructureMatcher::TUInt32Vector& below = a.children[ bone ];
    for ( size_t c=0; c<below.size(); ++c )
    {
        if ( std::find( skip.begin(), skip.end(), below[ c ] ) != skip.end() )
            continue;
        const Float32 reach = ReachFrom( a, bone, below[ c ] );
        if ( reach > bestReach )
        {
            bestReach = reach;
            best = static_cast< Int32 >( below[ c ] );
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** A short child of the head forward of its joint: a jaw or a beak; -1 for none */
static Int32
FindFaceBone( const TAnalysis& a, UInt32 head, const CRigStructureMatcher::TUInt32Vector& skip )
{GUCEF_TRACE;

    Int32 best = -1;
    Float32 bestCosine = FaceForwardCosine;
    const CRigStructureMatcher::TUInt32Vector& below = a.children[ head ];
    for ( size_t c=0; c<below.size(); ++c )
    {
        const UInt32 child = below[ c ];
        if ( a.mirrors[ child ] >= 0 || std::find( skip.begin(), skip.end(), child ) != skip.end() )
            continue;
        const TVector offset = a.positions[ child ] - a.positions[ head ];
        const Float32 cosine = CosineTo( offset, a.forward );
        if ( cosine > bestCosine && ReachFrom( a, head, child ) < FaceReachShare * a.height )
        {
            bestCosine = cosine;
            best = static_cast< Int32 >( child );
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** The longest run of only children from a child of 'bone' that does not leave upwards; empty for none */
void
CRigStructureMatcher::LongestRunBelow( const SState& state, UInt32 bone, const TUInt32Vector& skip, TUInt32Vector& best )
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    best.clear();
    Float32 bestLength = 0.0f;
    CRigStructureMatcher::TUInt32Vector run;
    const CRigStructureMatcher::TUInt32Vector& below = a.children[ bone ];
    for ( size_t c=0; c<below.size(); ++c )
    {
        UInt32 b = below[ c ];
        if ( !state.IsFree( b ) || std::find( skip.begin(), skip.end(), b ) != skip.end() )
            continue;
        run.clear();
        run.push_back( b );
        while ( 1 == a.children[ b ].size() && state.IsFree( a.children[ b ][ 0 ] ) )
        {
            b = a.children[ b ][ 0 ];
            run.push_back( b );
        }
        const TVector direction = a.positions[ run.back() ] - a.positions[ bone ];
        if ( a.hasGeometry && CosineTo( direction, a.up ) > TailUpCosine )
            continue;
        const Float32 length = direction.GetLength();
        if ( run.size() > best.size() || ( run.size() == best.size() && length > bestLength ) )
        {
            best = run;
            bestLength = length;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::MatchHumanoid( SState& state ) const
{GUCEF_TRACE;

    const TAnalysis& a = state.a;

    // arms: the free limb pair of the largest reach
    Int32 armsIndex = -1;
    for ( size_t i=0; i<state.limbs.size(); ++i )
    {
        if ( !state.limbs[ i ].grounded && ( armsIndex < 0 || state.limbs[ i ].reach > state.limbs[ armsIndex ].reach ) )
            armsIndex = static_cast< Int32 >( i );
    }
    if ( armsIndex < 0 )
        return;
    const SLimb& arms = state.limbs[ armsIndex ];
    bool armsAmbiguous = false;
    for ( size_t i=0; i<state.limbs.size(); ++i )
    {
        if ( static_cast< Int32 >( i ) != armsIndex && !state.limbs[ i ].grounded && state.limbs[ i ].reach >= RivalLimbShare * arms.reach )
            armsAmbiguous = true;
    }

    // legs: the grounded pair hanging lowest above the arms
    Int32 legsIndex = -1;
    for ( size_t i=0; i<state.limbs.size(); ++i )
    {
        const SLimb& limb = state.limbs[ i ];
        if ( limb.grounded && a.IsInSubtree( arms.attach, limb.attach ) && limb.attach != arms.attach &&
             ( legsIndex < 0 || a.heights[ limb.attach ] < a.heights[ state.limbs[ legsIndex ].attach ] ) )
            legsIndex = static_cast< Int32 >( i );
    }

    // hips: where the legs hang, else the first branch point below the arms
    UInt32 hips = arms.attach;
    if ( legsIndex >= 0 )
    {
        hips = state.limbs[ legsIndex ].attach;
        const TVector spine = a.positions[ arms.attach ] - a.positions[ hips ];
        if ( CosineTo( spine, a.up ) < m_settings.uprightCosine )
            return;
    }
    else
    {
        Int32 b = a.parents[ arms.attach ];
        while ( b >= 0 )
        {
            hips = static_cast< UInt32 >( b );
            if ( a.children[ b ].size() > 1 )
                break;
            b = a.parents[ b ];
        }
    }
    state.Assign( "Hips", hips, legsIndex >= 0 ? HipsWithLegsConfidence : HipsWithoutLegsConfidence, legsIndex >= 0 ? LimbReasons : StructureReasons );

    // spine: the bones from above the hips up to the arms
    TUInt32Vector spine;
    a.GetPathBelow( hips, arms.attach, spine );
    const size_t n = spine.size();
    if ( n > 0 )
        state.Assign( "Spine", spine[ 0 ], SpineConfidence, StructureReasons );
    if ( 2 == n || 3 == n )
        state.Assign( "Chest", spine[ 1 ], ChestConfidence, StructureReasons );
    if ( 3 == n )
        state.Assign( "UpperChest", spine[ 2 ], ChestConfidence, StructureReasons );
    if ( n >= 4 )
    {
        state.Assign( "Chest", spine[ ( n - 1 ) / 2 ], SpreadSpineConfidence, StructureReasons | ReasonBit( MAPPINGREASON_AMBIGUOUS ) );
        state.Assign( "UpperChest", spine[ n - 1 ], SpineConfidence, StructureReasons );
    }

    // neck and head: the run above the arms that reaches highest
    TUInt32Vector skip;
    skip.push_back( arms.roots[ 0 ] );
    skip.push_back( arms.roots[ 1 ] );
    Int32 top = -1;
    for ( size_t c=0; c<a.children[ arms.attach ].size(); ++c )
    {
        const UInt32 child = a.children[ arms.attach ][ c ];
        if ( std::find( skip.begin(), skip.end(), child ) == skip.end() && a.subtreeHighest[ child ] > a.heights[ arms.attach ] &&
             ( top < 0 || a.subtreeHighest[ child ] > a.subtreeHighest[ top ] ) )
            top = static_cast< Int32 >( child );
    }
    if ( top >= 0 )
    {
        TUInt32Vector run;
        Int32 head = -1;
        bool sure = true;
        FollowToHead( a, static_cast< UInt32 >( top ), run, head, sure );
        if ( head >= 1 )
            state.Assign( "Neck", run[ 0 ], NeckConfidence, StructureReasons );
        if ( head >= 0 )
        {
            const UInt32 headBone = run[ head ];
            state.Assign( "Head", headBone, sure ? HeadConfidence : UnsureHeadConfidence, StructureReasons | ( sure ? 0u : ReasonBit( MAPPINGREASON_AMBIGUOUS ) ) );
            for ( size_t c=0; c<a.children[ headBone ].size(); ++c )
            {
                const UInt32 eye = a.children[ headBone ][ c ];
                const Int32 other = a.mirrors[ eye ];
                if ( other >= 0 && ROLESIDE_LEFT == a.sides[ eye ] && a.parents[ other ] == static_cast< Int32 >( headBone ) )
                {
                    if ( state.Assign( "LeftEye", eye, EyeConfidence, LimbReasons ) )
                        state.Assign( "RightEye", static_cast< UInt32 >( other ), EyeConfidence, LimbReasons );
                }
            }
            const Int32 jaw = FindFaceBone( a, headBone, TUInt32Vector() );
            if ( jaw >= 0 )
                state.Assign( "Jaw", static_cast< UInt32 >( jaw ), FaceConfidence, StructureReasons );
        }
    }

    // arms: a shoulder, the two longest consecutive segments, the hand, the fingers
    const Float32 armFactor = armsAmbiguous ? AmbiguityFactor : 1.0f;
    const UInt32 armReasons = LimbReasons | ( armsAmbiguous ? ReasonBit( MAPPINGREASON_AMBIGUOUS ) : 0u );
    for ( UInt32 s=0; s<2; ++s )
    {
        const TUInt32Vector& path = arms.paths[ s ];
        const CORE::CString side( SideNames[ s ] );
        if ( path.size() < 2 )
            continue;
        size_t upper = 0;
        if ( path.size() >= 3 )
        {
            Float32 longest = -1.0f;
            for ( size_t i=0; i+2<path.size(); ++i )
            {
                const Float32 both = SegmentAlong( a, path, i ) + SegmentAlong( a, path, i + 1 );
                if ( both > longest )
                {
                    longest = both;
                    upper = i;
                }
            }
        }
        if ( upper >= 1 )
            state.Assign( side + "Shoulder", path[ upper - 1 ], ShoulderConfidence * armFactor, armReasons );
        state.Assign( side + "UpperArm", path[ upper ], LimbConfidence * armFactor, armReasons );
        state.Assign( side + "LowerArm", path[ upper + 1 ], LimbConfidence * armFactor, armReasons );
        if ( upper + 2 >= path.size() )
            continue;
        state.Assign( side + "Hand", path[ upper + 2 ], LimbConfidence * armFactor, armReasons );

        // fingers: the sub-chains where the arm splits
        const UInt32 palm = path.back();
        const TUInt32Vector& below = a.children[ palm ];
        if ( below.size() < 2 )
            continue;
        GUCEF::vector< TUInt32Vector > fingers;
        GUCEF::vector< Float32 > forwardness;
        for ( size_t c=0; c<below.size(); ++c )
        {
            if ( !state.IsFree( below[ c ] ) )
                continue;
            TUInt32Vector finger( 1, below[ c ] );
            while ( 1 == a.children[ finger.back() ].size() )
                finger.push_back( a.children[ finger.back() ][ 0 ] );
            TVector mean;
            for ( size_t i=0; i<finger.size(); ++i )
                mean += a.positions[ finger[ i ] ];
            mean = mean / static_cast< Float32 >( finger.size() );
            fingers.push_back( finger );
            forwardness.push_back( ( mean - a.positions[ palm ] ).Dot( a.forward ) );
        }
        if ( fingers.size() < 2 )
            continue;
        GUCEF::vector< size_t > order;
        for ( size_t i=0; i<fingers.size(); ++i )
            order.push_back( i );
        for ( size_t i=0; i<order.size(); ++i )
        {
            for ( size_t j=i+1; j<order.size(); ++j )
            {
                if ( forwardness[ order[ j ] ] > forwardness[ order[ i ] ] )
                    std::swap( order[ i ], order[ j ] );
            }
        }
        const bool fullHand = 5 == fingers.size();
        for ( size_t f=0; f<order.size() && f<5; ++f )
        {
            const TUInt32Vector& finger = fingers[ order[ f ] ];
            const CORE::CString name = side + ( 0 == f ? CORE::CString( "Thumb" ) : CORE::CString( FingerNames[ f - 1 ] ) );
            Float32 confidence = 0 == f ? ThumbConfidence : ( fullHand ? FingerConfidence : UnsureFingerConfidence );
            UInt32 reasons = LimbReasons;
            confidence *= armFactor;
            reasons |= armReasons;
            size_t start = 0;
            if ( finger.size() >= 4 && a.children[ finger.back() ].empty() )
                start = finger.size() - 4;
            for ( size_t p=0; p<3 && start+p<finger.size(); ++p )
                state.Assign( name + PhalanxNames[ p ], finger[ start + p ], confidence, reasons );
        }
    }

    // legs: the foot is the first joint near the ground
    if ( legsIndex < 0 )
        return;
    const SLimb& legs = state.limbs[ legsIndex ];
    const Float32 ground = m_settings.groundShare * a.height;
    for ( UInt32 s=0; s<2; ++s )
    {
        const TUInt32Vector& path = legs.paths[ s ];
        const CORE::CString side( SideNames[ s ] );
        size_t foot = 0;
        while ( foot < path.size() && a.heights[ path[ foot ] ] > ground )
            ++foot;
        if ( foot >= path.size() || 0 == foot )
            continue;
        if ( foot >= 2 )
            state.Assign( side + "UpperLeg", path[ foot - 2 ], LimbConfidence, LimbReasons );
        state.Assign( side + ( foot >= 2 ? "LowerLeg" : "UpperLeg" ), path[ foot - 1 ], LimbConfidence, LimbReasons );
        state.Assign( side + "Foot", path[ foot ], FootConfidence, LimbReasons );
        if ( foot + 1 < path.size() )
            state.Assign( side + "Toes", path[ foot + 1 ], ToesConfidence, LimbReasons );
    }
}

/*-------------------------------------------------------------------------*/

/** Assigns neck chain, head and the face bone from the run that starts at 'start' */
void
CRigStructureMatcher::MatchNeckAndHead( SState& state, UInt32 start, const char* faceRole, const char* earRole )
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    CRigStructureMatcher::TUInt32Vector run;
    Int32 head = -1;
    bool sure = true;
    FollowToHead( a, start, run, head, sure );
    if ( head < 0 )
        return;
    if ( head >= 1 )
        state.Assign( "Neck", CRigStructureMatcher::TUInt32Vector( run.begin(), run.begin() + head ), NeckConfidence, StructureReasons );
    const UInt32 headBone = run[ head ];
    if ( !state.Assign( "Head", headBone, sure ? HeadConfidence : UnsureHeadConfidence, StructureReasons | ( sure ? 0u : ReasonBit( MAPPINGREASON_AMBIGUOUS ) ) ) )
        return;
    const Int32 face = FindFaceBone( a, headBone, CRigStructureMatcher::TUInt32Vector() );
    if ( face >= 0 )
        state.Assign( faceRole, static_cast< UInt32 >( face ), FaceConfidence, StructureReasons );
    if ( GUCEF_NULL == earRole )
        return;
    for ( size_t c=0; c<a.children[ headBone ].size(); ++c )
    {
        const UInt32 ear = a.children[ headBone ][ c ];
        const Int32 other = a.mirrors[ ear ];
        if ( other >= 0 && ROLESIDE_LEFT == a.sides[ ear ] && a.parents[ other ] == static_cast< Int32 >( headBone ) )
        {
            if ( state.Assign( CORE::CString( "Left" ) + earRole, ear, EyeConfidence, LimbReasons ) )
                state.Assign( CORE::CString( "Right" ) + earRole, static_cast< UInt32 >( other ), EyeConfidence, LimbReasons );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::MatchQuadruped( SState& state ) const
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    Int32 front = -1;
    Int32 hind = -1;
    for ( size_t i=0; i<state.limbs.size(); ++i )
    {
        if ( !state.limbs[ i ].grounded )
            continue;
        const Float32 along = a.positions[ state.limbs[ i ].attach ].Dot( a.forward );
        if ( front < 0 || along > a.positions[ state.limbs[ front ].attach ].Dot( a.forward ) )
            front = static_cast< Int32 >( i );
        if ( hind < 0 || along < a.positions[ state.limbs[ hind ].attach ].Dot( a.forward ) )
            hind = static_cast< Int32 >( i );
    }
    if ( front < 0 || front == hind )
        return;
    const SLimb& frontLegs = state.limbs[ front ];
    const SLimb& hindLegs = state.limbs[ hind ];
    const UInt32 hips = hindLegs.attach;
    const UInt32 chest = frontLegs.attach;
    if ( hips == chest || !a.IsInSubtree( chest, hips ) )
        return;

    const UInt32 root = TopAncestor( a, hips );
    if ( root != hips )
        state.Assign( "Root", root, RootConfidence, StructureReasons );
    state.Assign( "Hips", hips, HipsWithLegsConfidence, LimbReasons );
    TUInt32Vector spine;
    a.GetPathBelow( hips, chest, spine );
    spine.pop_back();
    if ( !spine.empty() )
        state.Assign( "Spine", spine, ChainConfidence, StructureReasons );
    state.Assign( "Chest", chest, ChestConfidence, LimbReasons );

    TUInt32Vector skip;
    skip.push_back( frontLegs.roots[ 0 ] );
    skip.push_back( frontLegs.roots[ 1 ] );
    const Int32 neck = LargestChild( a, chest, skip );
    if ( neck >= 0 )
        MatchNeckAndHead( state, static_cast< UInt32 >( neck ), "Jaw", "Ear" );

    skip.clear();
    skip.push_back( hindLegs.roots[ 0 ] );
    skip.push_back( hindLegs.roots[ 1 ] );
    if ( !spine.empty() )
        skip.push_back( spine[ 0 ] );
    else
        skip.push_back( chest );
    TUInt32Vector tail;
    LongestRunBelow( state, hips, skip, tail );
    if ( !tail.empty() )
        state.Assign( "Tail", tail, ChainConfidence, StructureReasons );

    const Float32 ground = m_settings.groundShare * a.height;
    for ( UInt32 pair=0; pair<2; ++pair )
    {
        const SLimb& legs = 0 == pair ? frontLegs : hindLegs;
        const CORE::CString end( 0 == pair ? "Front" : "Hind" );
        for ( UInt32 s=0; s<2; ++s )
        {
            const TUInt32Vector& path = legs.paths[ s ];
            const CORE::CString prefix = CORE::CString( SideNames[ s ] ) + end;
            size_t first = 0;
            if ( path.size() >= 4 && fabsf( a.GetLateral( a.positions[ path[ 0 ] ] ) ) < InnerBoneShare * fabsf( a.GetLateral( a.positions[ path[ 1 ] ] ) ) )
            {
                if ( 0 == pair )
                    state.Assign( prefix + "Shoulder", path[ 0 ], ShoulderConfidence, LimbReasons );
                first = 1;
            }
            static const char* const legRoles[ 4 ] = { "UpperLeg", "LowerLeg", "Foot", "Toe" };
            for ( size_t i=0; i<4 && first+i<path.size(); ++i )
            {
                // a toe only when it is on the ground
                if ( 3 == i && a.heights[ path[ first + i ] ] > ground )
                    break;
                state.Assign( prefix + legRoles[ i ], path[ first + i ], 3 == i ? ToesConfidence : LimbConfidence, LimbReasons );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::MatchBird( SState& state ) const
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    Int32 legsIndex = -1;
    Int32 wingsIndex = -1;
    for ( size_t i=0; i<state.limbs.size(); ++i )
    {
        const SLimb& limb = state.limbs[ i ];
        if ( limb.grounded )
        {
            if ( legsIndex < 0 || a.heights[ limb.attach ] < a.heights[ state.limbs[ legsIndex ].attach ] )
                legsIndex = static_cast< Int32 >( i );
        }
        else
        if ( wingsIndex < 0 || limb.reach > state.limbs[ wingsIndex ].reach )
        {
            wingsIndex = static_cast< Int32 >( i );
        }
    }
    if ( legsIndex < 0 || wingsIndex < 0 )
        return;
    const SLimb& legs = state.limbs[ legsIndex ];
    const SLimb& wings = state.limbs[ wingsIndex ];
    const UInt32 hips = legs.attach;
    if ( hips == wings.attach || !a.IsInSubtree( wings.attach, hips ) )
        return;
    if ( CosineTo( a.positions[ wings.attach ] - a.positions[ hips ], a.up ) >= m_settings.uprightCosine )
        return;

    const UInt32 root = TopAncestor( a, hips );
    if ( root != hips )
        state.Assign( "Root", root, RootConfidence, StructureReasons );
    state.Assign( "Hips", hips, HipsWithLegsConfidence, LimbReasons );
    TUInt32Vector spine;
    a.GetPathBelow( hips, wings.attach, spine );
    state.Assign( "Spine", spine, ChainConfidence, StructureReasons );

    TUInt32Vector skip;
    skip.push_back( wings.roots[ 0 ] );
    skip.push_back( wings.roots[ 1 ] );
    const Int32 neck = LargestChild( a, wings.attach, skip );
    if ( neck >= 0 )
        MatchNeckAndHead( state, static_cast< UInt32 >( neck ), "Beak", GUCEF_NULL );

    skip.clear();
    skip.push_back( legs.roots[ 0 ] );
    skip.push_back( legs.roots[ 1 ] );
    skip.push_back( spine[ 0 ] );
    TUInt32Vector tail;
    LongestRunBelow( state, hips, skip, tail );
    if ( !tail.empty() )
        state.Assign( "Tail", tail, ChainConfidence, StructureReasons );

    const Float32 ground = m_settings.groundShare * a.height;
    for ( UInt32 s=0; s<2; ++s )
    {
        const CORE::CString side( SideNames[ s ] );
        const TUInt32Vector& wing = wings.paths[ s ];
        static const char* const wingRoles[ 3 ] = { "WingUpper", "WingLower", "WingHand" };
        for ( size_t i=0; i<3 && i<wing.size(); ++i )
            state.Assign( side + wingRoles[ i ], wing[ i ], LimbConfidence, LimbReasons );

        const TUInt32Vector& leg = legs.paths[ s ];
        size_t foot = 0;
        while ( foot < leg.size() && a.heights[ leg[ foot ] ] > ground )
            ++foot;
        if ( foot >= leg.size() || 0 == foot )
            continue;
        if ( foot >= 2 )
            state.Assign( side + "UpperLeg", leg[ foot - 2 ], LimbConfidence, LimbReasons );
        state.Assign( side + ( foot >= 2 ? "LowerLeg" : "UpperLeg" ), leg[ foot - 1 ], LimbConfidence, LimbReasons );
        state.Assign( side + "Foot", leg[ foot ], FootConfidence, LimbReasons );
        if ( foot + 1 < leg.size() )
            state.Assign( side + "Toes", leg[ foot + 1 ], ToesConfidence, LimbReasons );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::MatchSerpent( SState& state ) const
{GUCEF_TRACE;

    const TAnalysis& a = state.a;
    if ( !state.limbs.empty() )
        return;
    UInt32 free = 0;
    for ( UInt32 b=0; b<a.GetBoneCount(); ++b )
    {
        if ( state.IsFree( b ) )
            ++free;
    }

    // the longest unbranched chain holds most of the bones
    Int32 longest = -1;
    for ( size_t c=0; c<a.chains.size(); ++c )
    {
        if ( longest < 0 || a.chains[ c ].bones.size() > a.chains[ longest ].bones.size() )
            longest = static_cast< Int32 >( c );
    }
    if ( longest < 0 )
        return;
    const CSkeletonTopologyAnalyzer::SChain& chain = a.chains[ longest ];
    if ( chain.bones.size() < 2 || static_cast< Float32 >( chain.bones.size() ) < m_settings.serpentShare * static_cast< Float32 >( free ) )
        return;

    TUInt32Vector body = chain.bones;
    UInt32 root = 0;
    if ( chain.parent >= 0 )
    {
        root = static_cast< UInt32 >( chain.parent );
    }
    else
    {
        root = body[ 0 ];
        body.erase( body.begin() );
    }
    state.Assign( "Root", root, RootConfidence, StructureReasons );
    if ( !state.Assign( "Body", body, SerpentBodyConfidence, StructureReasons ) )
        return;

    // the head: another run from the root
    TUInt32Vector skip( 1, body[ 0 ] );
    const Int32 other = LargestChild( a, root, skip );
    if ( other < 0 )
        return;
    TUInt32Vector run;
    Int32 head = -1;
    bool sure = true;
    FollowToHead( a, static_cast< UInt32 >( other ), run, head, sure );
    if ( head < 0 )
        return;
    if ( head >= 1 )
        state.Assign( "Neck", TUInt32Vector( run.begin(), run.begin() + head ), SerpentHeadConfidence, ReasonBit( MAPPINGREASON_TOPOLOGY ) );
    state.Assign( "Head", run[ head ], SerpentHeadConfidence, ReasonBit( MAPPINGREASON_TOPOLOGY ) );
}

/*-------------------------------------------------------------------------*/

void
CRigStructureMatcher::MatchTail( SState& state ) const
{GUCEF_TRACE;

    const CRigRole& role = state.profile.GetRole( static_cast< UInt32 >( state.options.onlyRole ) );
    if ( ROLEKIND_CHAIN != role.kind || state.options.belowBone < 0 )
        return;
    TUInt32Vector tail;
    LongestRunBelow( state, static_cast< UInt32 >( state.options.belowBone ), TUInt32Vector(), tail );
    if ( !tail.empty() )
        state.Assign( role.id, tail, ChainConfidence, StructureReasons );
}

/*-------------------------------------------------------------------------*/

bool
CRigStructureMatcher::Match( const CSkeletonTopologyAnalyzer::SAnalysis& analysis ,
                             const CRigProfile& profile                           ,
                             const CRigNameMatcher::SOptions& options             ,
                             CRigNameMatcher::SResult& result                     ) const
{GUCEF_TRACE;

    result = CRigNameMatcher::SResult();
    const UInt32 boneCount = analysis.GetBoneCount();
    if ( !profile.IsFinalized() || analysis.reaches.size() != boneCount || options.belowBone >= static_cast< Int32 >( boneCount ) ||
         options.onlyRole >= static_cast< Int32 >( profile.GetRoleCount() ) ||
         ( GUCEF_NULL != options.excludedBones && options.excludedBones->size() != boneCount ) )
        return false;
    if ( 0 == boneCount )
        return true;

    SState state( analysis, profile, options, result );
    state.usable.resize( boneCount, 1 );
    state.taken.resize( boneCount, 0 );
    for ( UInt32 b=0; b<boneCount; ++b )
    {
        if ( GUCEF_NULL != options.excludedBones && 0 != (*options.excludedBones)[ b ] )
            state.usable[ b ] = 0;
        if ( options.belowBone >= 0 && ( b == static_cast< UInt32 >( options.belowBone ) || !analysis.IsInSubtree( b, static_cast< UInt32 >( options.belowBone ) ) ) )
            state.usable[ b ] = 0;
    }

    if ( options.onlyRole >= 0 && ROLEKIND_CHAIN == profile.GetRole( static_cast< UInt32 >( options.onlyRole ) ).kind )
    {
        MatchTail( state );
    }
    else
    {
        FindLimbs( state );
        switch ( GetBodyPlan( profile ) )
        {
            case BODYPLAN_HUMANOID: MatchHumanoid( state ); break;
            case BODYPLAN_QUADRUPED: MatchQuadruped( state ); break;
            case BODYPLAN_BIRD: MatchBird( state ); break;
            case BODYPLAN_SERPENT: MatchSerpent( state ); break;
            default: break;
        }
    }

    // in the order of the roles of the profile
    for ( size_t i=0; i<result.matches.size(); ++i )
    {
        for ( size_t j=i+1; j<result.matches.size(); ++j )
        {
            if ( result.matches[ j ].role < result.matches[ i ].role )
                std::swap( result.matches[ i ], result.matches[ j ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
