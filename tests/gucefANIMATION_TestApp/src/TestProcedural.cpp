/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAllocationCounter.h"
#include "TestAnimationSupport.h"
#include "TestRigSupport.h"

#include "TestProcedural.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    return CProceduralSetup::AxisAngle( axis.Normalized(), radians );
}

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{
    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

/** The largest angle between the rotations of two poses, over every bone */
static Float32
LargestDifference( const CPose& a, const CPose& b )
{
    Float32 largest = 0.0f;
    for ( UInt32 i=0; i<a.GetBoneCount() && i<b.GetBoneCount(); ++i )
    {
        const TQuaternion& p = a.GetRotation( i );
        const TQuaternion& q = b.GetRotation( i );
        const Float32 dot = fabsf( p.x * q.x + p.y * q.y + p.z * q.z + p.w * q.w );
        const Float32 angle = 2.0f * acosf( dot < 1.0f ? dot : 1.0f );
        const Float32 moved = Distance( a.GetTranslation( i ), b.GetTranslation( i ) );
        largest = angle > largest ? angle : largest;
        largest = moved > largest ? moved : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

/** The model pose of a local pose, sized to the skeleton first */
static bool
ToModel( const CSkeletonDefinition& skeleton, const CPose& local, CModelSpacePose& model )
{
    if ( model.GetBoneCount() != skeleton.GetBoneCount() )
        model.Reserve( skeleton.GetBoneCount() );
    return CTransformHierarchySolver::LocalToModel( skeleton, local, model );
}

/*-------------------------------------------------------------------------*/

/** Whether two poses are equal bit for bit in their rotations and translations */
static bool
BitEqual( const CPose& a, const CPose& b )
{
    if ( a.GetBoneCount() != b.GetBoneCount() )
        return false;
    for ( UInt32 i=0; i<a.GetBoneCount(); ++i )
    {
        const TQuaternion& p = a.GetRotation( i );
        const TQuaternion& q = b.GetRotation( i );
        const TVector s = a.GetTranslation( i );
        const TVector t = b.GetTranslation( i );
        if ( p.x != q.x || p.y != q.y || p.z != q.z || p.w != q.w || s.x != t.x || s.y != t.y || s.z != t.z )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The largest distance of a bone from its bind place over one cycle of a bound generator, from 64 samples */
static Float32
LargestTravel( const CIProceduralClipGenerator& generator, const CSkeletonDefinition& skeleton, UInt32 bone )
{
    CModelSpacePose bind;
    CModelSpacePose model;
    CPose pose( skeleton.GetBoneCount() );
    if ( !CProceduralSetup::GetBindModelPose( skeleton, bind ) )
        return -1.0f;
    Float32 largest = 0.0f;
    for ( UInt32 f=0; f<64; ++f )
    {
        generator.EvaluateAt( generator.GetDuration() * f / 64.0, pose );
        if ( !ToModel( skeleton, pose, model ) )
            return -1.0f;
        const Float32 travel = Distance( model.GetTranslation( bone ), bind.GetTranslation( bone ) );
        largest = travel > largest ? travel : largest;
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

/** A leg: hip at 1 m, knee slightly forward, ankle on the ground, toe in front; a spine with neck and head above */
static TSkeletonDefinitionPtr
MakeLegAndSpine( void )
{
    CTestRig rig;
    rig.AddAt( "pelvis", "", TVector( 0.0f, 1.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "thigh", "pelvis", TVector( 0.1f, 1.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "shin", "thigh", TVector( 0.1f, 0.5f, 0.05f ), TQuaternion() );
    rig.AddAt( "ankle", "shin", TVector( 0.1f, 0.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "toe", "ankle", TVector( 0.1f, 0.0f, 0.15f ), TQuaternion() );
    rig.AddAt( "spine", "pelvis", TVector( 0.0f, 1.2f, 0.0f ), TQuaternion() );
    rig.AddAt( "neck", "spine", TVector( 0.0f, 1.6f, 0.0f ), TQuaternion() );
    rig.AddAt( "head", "neck", TVector( 0.0f, 1.75f, 0.0f ), TQuaternion() );
    rig.AddAt( "headTop", "head", TVector( 0.0f, 1.95f, 0.0f ), TQuaternion() );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/leg" ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A horizontal tail of 'count' bones along -Z from a root at 0.5 m */
static TSkeletonDefinitionPtr
MakeTail( UInt32 count, Float32 spacing )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 0.5f, 0.0f ), TQuaternion() );
    CORE::CString parent = "root";
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString name = "tail" + CORE::ToString( i );
        rig.AddAt( name, parent, TVector( 0.0f, 0.5f, -spacing * static_cast< Float32 >( i ) ), TQuaternion() );
        parent = name;
    }
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/tail" ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

static void
TailNames( UInt32 count, CORE::CString::StringVector& names )
{
    names.clear();
    for ( UInt32 i=0; i<count; ++i )
        names.push_back( "tail" + CORE::ToString( i ) );
}

/*-------------------------------------------------------------------------*/

/** Settings as the JSON codec reads them, from JSON text: the object that holds the first member of the text */
static bool
ParseSettings( const char* json, CORE::CDataNode& settings )
{
    const CORE::CString text( json );
    const CORE::CString first = text.SubstrToChar( '"', true ).Length() < text.Length() ?
                                text.CutChars( text.SubstrToChar( '"', true ).Length() + 1, true ).SubstrToChar( '"', true ) : CORE::CString();
    CORE::CDataNode tree;
    if ( first.IsNULLOrEmpty() || !ParseJsonText( text, tree ) )
        return false;
    const CORE::CDataNode* holder = FindNodeWithMember( tree, first.C_String() );
    if ( GUCEF_NULL == holder )
        return false;
    settings.Copy( *holder );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A flat ground at a height, for foot placement */
class CFlatGround : public CIAnimationGroundProbe
{
    public:

    Float32 height;
    mutable UInt32 calls;

    CFlatGround( void ) : CIAnimationGroundProbe(), height( 0.0f ), calls( 0 ) {}

    virtual bool ProbeGround( const TVector& origin, Float32 maxDistance, TVector& point, TVector& normal ) const GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        if ( origin.y - height > maxDistance || origin.y < height )
            return false;
        point = TVector( origin.x, height, origin.z );
        normal = TVector( 0.0f, 1.0f, 0.0f );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static bool
ReadGraphBuffer( const CORE::CDynamicBuffer& buffer, CAnimationGraphDefinition& graph, CORE::CString& problem )
{
    CORE::CDynamicBufferAccess access( buffer );
    return CAnimationJsonCodec().ReadGraph( access, graph, &problem );
}

/*-------------------------------------------------------------------------*/

static TAnimationGraphDefinitionPtr
ReadGraphText( const char* text, CORE::CString& problem )
{
    CORE::CString source( text );
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( source.ByteSize() - 1, source.C_String() );
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    const TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    if ( !ReadGraphBuffer( buffer, *graph, problem ) )
        return TAnimationGraphDefinitionPtr();
    return graphPtr;
}

/*-------------------------------------------------------------------------*/

/** A humanoid upper body of generic names on a serpent tail of nine bones, with the rig mapping the auto mapper proposes */
static TSkeletonDefinitionPtr
MakeSerpentHumanoid( TRigMappingPtr& mappingPtr, CORE::CString::StringVector& tail, TTestRoleMap& roles )
{
    STestBodyOptions options;
    options.legs = false;
    options.fingers = false;
    options.tail = 9;
    options.armDrop = 40.0f;
    CTestRig rig;
    AddTestBody( rig, options, roles, &tail );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/serpent-humanoid" ) )
        return TSkeletonDefinitionPtr();
    CRigMappingProposal proposal;
    if ( !CRigAutoMapper( CAnimationGlobal::Instance()->GetRigProfileRegistry() ).Propose( *skeleton, proposal ) )
        return TSkeletonDefinitionPtr();
    CRigMapping* mapping = GUCEF_NEW CRigMapping( proposal.mapping );
    mappingPtr = Share( mapping );
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A clip that nods the chest and swings the right arm of a humanoid mapping, in skeleton space */
static TAnimationClipPtr
MakeUpperBodyClip( const CSkeletonDefinition& skeleton, const TTestRoleMap& roles )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = "idle-upper";
    clip->GetInfo().duration = 2.0f;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = true;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    const char* const bones[ 2 ] = { "Chest", "RightUpperArm" };
    for ( UInt32 b=0; b<2; ++b )
    {
        TTestRoleMap::const_iterator i = roles.find( bones[ b ] );
        if ( i == roles.end() )
            return TAnimationClipPtr();
        const Int32 bone = skeleton.FindBone( (*i).second );
        if ( bone < 0 )
            return TAnimationClipPtr();
        const TQuaternion bind = skeleton.GetBone( (UInt32) bone ).bindLocal.rotation;
        GUCEF::vector< TQuaternion > values( 61 );
        for ( UInt32 f=0; f<61; ++f )
            values[ f ] = bind * AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 0.3f * sinf( Pi * static_cast< Float32 >( f ) / 30.0f ) );
        CRotationTrack track;
        if ( !track.SetUniform( 30.0f, &values[ 0 ], 61 ) || !clip->AddRotationTrack( (*i).second, track ) )
            return TAnimationClipPtr();
    }
    return clipPtr;
}

/*-------------------------------------------------------------------------*/

static TAnimationGraphDefinitionPtr
LoadSerpentExample( const TAnimationClipPtr& upperClip, CORE::CString& problem )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer data;
    if ( !vfs.MountModuleData( "gucefANIMATION" ) || !vfs.LoadFile( data, "gucefANIMATION/animgraphs/serpent-humanoid.example.animgraph.json" ) )
    {
        problem = "the serpent example graph is not in the data files of the module";
        return TAnimationGraphDefinitionPtr();
    }
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    const TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    if ( !ReadGraphBuffer( data, *graph, problem ) )
        return TAnimationGraphDefinitionPtr();
    graph->SetClip( "clips/humanoid/idle-upper.gucanim", upperClip );
    return graphPtr;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformProceduralTests( void )
{GUCEF_TRACE;

    const bool json = LoadJsonCodecForTests();

    GUCEF_TESTFW_TESTCASE( "Procedural: The registries hold the built-in modifiers, generators and node kinds and refuse unknown types" )
    try
    {
        CAnimationGlobal& global = *CAnimationGlobal::Instance();
        CPoseModifierRegistry& modifiers = global.GetPoseModifierRegistry();
        CProceduralClipGeneratorRegistry& generators = global.GetProceduralClipGeneratorRegistry();
        ASSERT_TRUE( modifiers.IsRegistered( "twoBoneIk" ) && modifiers.IsRegistered( "lookAt" ) &&
                     modifiers.IsRegistered( "breathing" ) && modifiers.IsRegistered( "springChain" ) );
        ASSERT_TRUE( generators.IsRegistered( "serpentSlither" ) && generators.IsRegistered( "quadrupedGait" ) &&
                     generators.IsRegistered( "breathing" ) && generators.IsRegistered( "sway" ) );
        ASSERT_TRUE( global.GetGraphNodeRegistry().IsRegistered( "modifier" ) && global.GetGraphNodeRegistry().IsRegistered( "procedural" ) );
        ASSERT_TRUE( modifiers.Create( "noSuchModifier" ).IsNULL() );
        CORE::CString problem;
        CORE::CDataNode empty;
        ASSERT_TRUE( modifiers.CreateConfigured( "lookAt", empty, problem ).IsNULL() && !problem.IsNULLOrEmpty() );
        CPoseModifierRegistry::TProductPtr modifier = modifiers.Create( "breathing" );
        ASSERT_TRUE( !modifier.IsNULL() && modifier->GetClassTypeName() == "GUCEF::ANIMATION::CBreathingModifier" );

        // a plugin type replaces nothing and goes again
        CORE::CTFactory< CIPoseModifier, CBreathingModifier, MT::CMutex > factory;
        ASSERT_TRUE( modifiers.RegisterType( "pluginBreathing", factory ) && modifiers.IsRegistered( "pluginBreathing" ) );
        modifiers.UnregisterType( "pluginBreathing" );
        ASSERT_FALSE( modifiers.IsRegistered( "pluginBreathing" ) );

        // the settings survive SaveConfig
        if ( json )
        {
            CORE::CDataNode settings;
            ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\" ], \"rate\": 20 }", settings ) );
            ASSERT_TRUE( modifier->LoadConfig( settings ) );
            CORE::CDataNode saved;
            ASSERT_TRUE( modifier->SaveConfig( saved ) );
            ASSERT_TRUE( 20.0f == saved.GetAttributeValueOrChildValueByName( "rate" ).AsFloat32( 0.0f, true ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Two-bone IK hits reachable targets, extends towards unreachable ones and bends towards the pole" )
    try
    {
        const TVector a( 0.0f, 1.0f, 0.0f );
        const TVector b( 0.0f, 0.5f, 0.05f );
        const TVector c( 0.0f, 0.0f, 0.0f );
        UInt32 state = 7;
        Float32 worst = 0.0f;
        for ( UInt32 i=0; i<200; ++i )
        {
            // targets within reach, away from the fully folded and the fully extended chain
            state = state * 1664525U + 1013904223U;
            const Float32 u = static_cast< Float32 >( ( state >> 8 ) & 0xFFFF ) / 65535.0f;
            state = state * 1664525U + 1013904223U;
            const Float32 v = static_cast< Float32 >( ( state >> 8 ) & 0xFFFF ) / 65535.0f;
            state = state * 1664525U + 1013904223U;
            const Float32 w = static_cast< Float32 >( ( state >> 8 ) & 0xFFFF ) / 65535.0f;
            const TVector direction = TVector( 2.0f * u - 1.0f, -0.2f - v, 2.0f * w - 1.0f ).Normalized();
            const Float32 reach = 0.15f + 0.8f * u;
            const TVector target = a + direction * reach;
            CTwoBoneIkSolver::SResult result;
            ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, target, GUCEF_NULL, 0.0f, result ) && result.reachable );
            // the rotations carry the bones there
            const TVector mid = a + result.upperDelta.Rotate( b - a );
            const TVector end = mid + result.midDelta.Rotate( c - b );
            const Float32 miss = Distance( end, target );
            worst = miss > worst ? miss : worst;
            ASSERT_TRUE( fabsf( Distance( mid, a ) - Distance( b, a ) ) < 1.0e-5f );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: two-bone IK, worst miss of 200 reachable targets " << worst << " m" );
        ASSERT_TRUE( worst < 1.0e-4f );

        // unreachable: fully extended towards the target
        const TVector far( 2.0f, -1.0f, 1.0f );
        CTwoBoneIkSolver::SResult result;
        ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, far, GUCEF_NULL, 0.0f, result ) && !result.reachable );
        const Float32 reach = Distance( a, b ) + Distance( b, c );
        ASSERT_TRUE( fabsf( Distance( result.endPosition, a ) - reach ) < 1.0e-3f );
        ASSERT_TRUE( ( result.endPosition - a ).Normalized().Dot( ( far - a ).Normalized() ) > 0.99999f );
        ASSERT_TRUE( ( result.midPosition - a ).Normalized().Dot( ( far - a ).Normalized() ) > 0.9999f );

        // soft reach stops short near full extension
        const TVector near = a + ( far - a ).Normalized() * ( reach * 0.99f );
        ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, near, GUCEF_NULL, 0.1f, result ) && Distance( result.endPosition, a ) < reach * 0.99f );

        // the pole decides the side of the knee
        const TVector target( 0.0f, 0.3f, 0.0f );
        const TVector front( 0.0f, 0.6f, 1.0f );
        const TVector back( 0.0f, 0.6f, -1.0f );
        const TVector side( 1.0f, 0.6f, 0.0f );
        ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, target, &front, 0.0f, result ) && result.midPosition.z > 0.1f && Distance( result.endPosition, target ) < 1.0e-4f );
        ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, target, &back, 0.0f, result ) && result.midPosition.z < -0.1f && Distance( result.endPosition, target ) < 1.0e-4f );
        ASSERT_TRUE( CTwoBoneIkSolver::Solve( a, b, c, target, &side, 0.0f, result ) && result.midPosition.x > 0.1f && fabsf( result.midPosition.z ) < 1.0e-3f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: The twoBoneIk modifier places the ankle on a target and, in foot mode, on the ground of the probe" )
    try
    {
        ASSERT_TRUE( json );
        const TSkeletonDefinitionPtr skeleton = MakeLegAndSpine();
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt32 ankle = (UInt32) skeleton->FindBone( "ankle" );
        const UInt32 toe = (UInt32) skeleton->FindBone( "toe" );
        CAnimationParameterBlock parameters;
        CAnimationParameterBlock::SParameterInfo info;
        info.name = "footTarget";
        info.type = ANIMATIONPARAMETERTYPE_VECTOR3;
        const UInt32 targetIndex = parameters.AddParameter( info );

        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"upper\": \"thigh\", \"lower\": \"shin\", \"end\": \"ankle\", \"target\": \"footTarget\", \"poleOffset\": [ 0, 0, 1 ] }", settings ) );
        CTwoBoneIkModifier ik;
        CORE::CString problem;
        ASSERT_TRUE( ik.LoadConfig( settings ) && ik.BindParameters( parameters, problem ) && ik.Bind( *skeleton, GUCEF_NULL, problem ) );
        CPose local;
        skeleton->GetBindPose( local );
        CModelSpacePose model;
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        const TQuaternion footBefore = model.GetRotation( ankle );
        const TVector target( 0.25f, 0.3f, 0.2f );
        parameters.SetVector3( targetIndex, target.x, target.y, target.z );
        ik.Update( 0.016f, parameters );
        ik.Apply( local, model, 1.0f );
        CModelSpacePose check;
        ASSERT_TRUE( ToModel( *skeleton, local, check ) );
        ASSERT_TRUE( Distance( check.GetTranslation( ankle ), target ) < 1.0e-4f );
        ASSERT_TRUE( check.GetRotation( ankle ).EqualsRotation( footBefore, MATH::CTRadian< Float32 >( 1.0e-3f ) ) );
        ASSERT_TRUE( 0 != ( local.GetFlags( ankle ) & CPose::POSEFLAG_WRITTEN ) );

        // half the weight: half way in rotation
        skeleton->GetBindPose( local );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        ik.Apply( local, model, 0.5f );
        ASSERT_TRUE( ToModel( *skeleton, local, check ) );
        const Float32 halfMiss = Distance( check.GetTranslation( ankle ), target );
        ASSERT_TRUE( halfMiss > 1.0e-3f && halfMiss < Distance( TVector( 0.1f, 0.0f, 0.0f ), target ) );

        // foot mode: the ankle onto ground 0.2 m up, the hips lowered for ground out of reach
        CORE::CDataNode footSettings;
        ASSERT_TRUE( ParseSettings( "{ \"upper\": \"thigh\", \"lower\": \"shin\", \"end\": \"ankle\", \"foot\": true, \"hips\": \"pelvis\", \"maxHipDrop\": 0.3 }", footSettings ) );
        CTwoBoneIkModifier foot;
        ASSERT_TRUE( foot.LoadConfig( footSettings ) && foot.BindParameters( parameters, problem ) && foot.Bind( *skeleton, GUCEF_NULL, problem ) );
        CFlatGround ground;
        ground.height = 0.2f;
        foot.SetGroundProbe( &ground );
        skeleton->GetBindPose( local );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        foot.Apply( local, model, 1.0f );
        ASSERT_TRUE( ToModel( *skeleton, local, check ) );
        ASSERT_TRUE( fabsf( check.GetTranslation( ankle ).y - 0.2f ) < 1.0e-4f && ground.calls > 0 );
        ASSERT_TRUE( fabsf( check.GetTranslation( toe ).y - 0.2f ) < 1.0e-3f );
        ground.height = -0.1f;
        skeleton->GetBindPose( local );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        foot.Apply( local, model, 1.0f );
        ASSERT_TRUE( ToModel( *skeleton, local, check ) );
        ASSERT_TRUE( fabsf( check.GetTranslation( ankle ).y + 0.1f ) < 2.0e-3f && check.GetTranslation( 0 ).y < 0.95f );

        // no probe: nothing changes
        foot.SetGroundProbe( GUCEF_NULL );
        CPose untouched;
        skeleton->GetBindPose( local );
        skeleton->GetBindPose( untouched );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        foot.Apply( local, model, 1.0f );
        ASSERT_TRUE( BitEqual( local, untouched ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Look-at turns the head onto the target, spreads the turn by weight and fades out beyond its angle" )
    try
    {
        ASSERT_TRUE( json );
        const TSkeletonDefinitionPtr skeleton = MakeLegAndSpine();
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt32 spine = (UInt32) skeleton->FindBone( "spine" );
        const UInt32 head = (UInt32) skeleton->FindBone( "head" );
        CAnimationParameterBlock parameters;
        CAnimationParameterBlock::SParameterInfo info;
        info.name = "aimTarget";
        info.type = ANIMATIONPARAMETERTYPE_VECTOR3;
        const UInt32 targetIndex = parameters.AddParameter( info );

        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"target\": \"aimTarget\", \"chain\": [ \"spine\", \"neck\", \"head\" ], \"weights\": [ 0.2, 0.3, 0.5 ], \"maxAngle\": 100, \"fadeAngle\": 20 }", settings ) );
        CLookAtModifier look;
        CORE::CString problem;
        ASSERT_TRUE( look.LoadConfig( settings ) && look.BindParameters( parameters, problem ) && look.Bind( *skeleton, GUCEF_NULL, problem ) );
        ASSERT_FALSE( look.IsStateful() );

        // a target 60 degrees to the left at head height
        const TVector headPosition( 0.0f, 1.75f, 0.0f );
        const TVector target = headPosition + TVector( sinf( Pi / 3.0f ), 0.0f, cosf( Pi / 3.0f ) ) * 2.0f;
        parameters.SetVector3( targetIndex, target.x, target.y, target.z );
        CPose local;
        CModelSpacePose model;
        CModelSpacePose check;
        skeleton->GetBindPose( local );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        look.Update( 0.016f, parameters );
        look.Apply( local, model, 1.0f );
        ASSERT_TRUE( ToModel( *skeleton, local, check ) );
        const TVector facing = check.GetRotation( head ).Rotate( TVector( 0.0f, 0.0f, 1.0f ) );
        const TVector wanted = ( target - check.GetTranslation( head ) ).Normalized();
        ASSERT_TRUE( facing.Dot( wanted ) > 0.99999f );
        // the spine took its share: 0.2 of 60 degrees
        const Float32 spineAngle = CProceduralSetup::GetAngle( local.GetRotation( spine ) );
        ASSERT_TRUE( fabsf( spineAngle - 0.2f * Pi / 3.0f ) < 0.02f );

        // a target behind is beyond the angle and its fade: no change
        parameters.SetVector3( targetIndex, 0.0f, 1.75f, -3.0f );
        look.Update( 0.016f, parameters );
        CPose bind;
        skeleton->GetBindPose( local );
        skeleton->GetBindPose( bind );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        look.Apply( local, model, 1.0f );
        ASSERT_TRUE( BitEqual( local, bind ) );

        // the largest turn per bone holds
        CORE::CDataNode limited;
        ASSERT_TRUE( ParseSettings( "{ \"target\": \"aimTarget\", \"chain\": [ \"head\" ], \"maxBoneAngle\": 10 }", limited ) );
        CLookAtModifier small;
        ASSERT_TRUE( small.LoadConfig( limited ) && small.BindParameters( parameters, problem ) && small.Bind( *skeleton, GUCEF_NULL, problem ) );
        parameters.SetVector3( targetIndex, target.x, target.y, target.z );
        small.Update( 0.016f, parameters );
        skeleton->GetBindPose( local );
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, model ) );
        small.Apply( local, model, 1.0f );
        ASSERT_TRUE( fabsf( CProceduralSetup::GetAngle( local.GetRotation( head ) ) - 10.0f * Pi / 180.0f ) < 1.0e-3f );

        // a smoothed look-at is stateful
        CORE::CDataNode smooth;
        ASSERT_TRUE( ParseSettings( "{ \"target\": \"aimTarget\", \"chain\": [ \"head\" ], \"smoothTime\": 0.2 }", smooth ) );
        CLookAtModifier follower;
        ASSERT_TRUE( follower.LoadConfig( smooth ) && follower.IsStateful() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Breathing offsets follow the cycle and do not depend on how the time is split" )
    try
    {
        ASSERT_TRUE( json );
        const TSkeletonDefinitionPtr skeleton = MakeLegAndSpine();
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt32 spine = (UInt32) skeleton->FindBone( "spine" );
        CAnimationParameterBlock parameters;
        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ], \"rate\": 15, \"depth\": 4, \"scaleDepth\": 0.02, \"phaseDelay\": 0 }", settings ) );
        CBreathingModifier a;
        CBreathingModifier b;
        CORE::CString problem;
        ASSERT_TRUE( a.LoadConfig( settings ) && a.Bind( *skeleton, GUCEF_NULL, problem ) );
        ASSERT_TRUE( b.LoadConfig( settings ) && b.Bind( *skeleton, GUCEF_NULL, problem ) );
        // a quarter cycle (1 s at 15 per minute) at the top of the sine
        for ( UInt32 i=0; i<60; ++i )
            a.Update( 1.0f / 60.0f, parameters );
        b.Update( 0.3f, parameters );
        b.Update( 0.7f, parameters );
        CPose pa, pb;
        CModelSpacePose model;
        skeleton->GetBindPose( pa );
        skeleton->GetBindPose( pb );
        a.Apply( pa, model, 1.0f );
        b.Apply( pb, model, 1.0f );
        ASSERT_TRUE( LargestDifference( pa, pb ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( CProceduralSetup::GetAngle( pa.GetRotation( spine ) ) - 4.0f * Pi / 180.0f ) < 1.0e-3f );
        ASSERT_TRUE( fabsf( pa.GetScale( spine ).x - 1.02f ) < 1.0e-4f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: The slither is pure in t, travels from head to tail and moves the root at f lambda L (1 - slip)" )
    try
    {
        ASSERT_TRUE( json );
        const UInt32 count = 12;
        const TSkeletonDefinitionPtr skeleton = MakeTail( count, 0.1f );
        ASSERT_TRUE( !skeleton.IsNULL() );
        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"tail0\", \"tail1\", \"tail2\", \"tail3\", \"tail4\", \"tail5\", \"tail6\", \"tail7\", \"tail8\", \"tail9\", \"tail10\", \"tail11\" ],"
                                    "  \"frequency\": 1.25, \"wavelength\": 0.6, \"amplitude\": 120, \"slip\": 0.25, \"verticalLift\": 0.2 }", settings ) );
        CSerpentSlitherGenerator slither;
        CSerpentSlitherGenerator other;
        CORE::CString problem;
        ASSERT_TRUE( slither.LoadConfig( settings ) && slither.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
        ASSERT_TRUE( other.LoadConfig( settings ) && other.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
        ASSERT_TRUE( fabsf( slither.GetChainLength() - 1.1f ) < 1.0e-5f );

        // pure: the same t gives the same pose whatever came before and on another generator
        CPose a( skeleton->GetBoneCount() ), b( skeleton->GetBoneCount() );
        slither.EvaluateAt( 0.37, a );
        slither.EvaluateAt( 12.0, b );
        other.EvaluateAt( 3.0, b );
        other.EvaluateAt( 0.37, b );
        ASSERT_TRUE( BitEqual( a, b ) );
        ASSERT_TRUE( 0 != ( a.GetFlags( (UInt32) skeleton->FindBone( "tail3" ) ) & CPose::POSEFLAG_WRITTEN ) );
        ASSERT_TRUE( 0 == ( a.GetFlags( (UInt32) skeleton->FindBone( "root" ) ) & CPose::POSEFLAG_WRITTEN ) );
        // periodic
        slither.EvaluateAt( 0.37 + slither.GetDuration() * 3.0, b );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-4f );

        // the tail tip sways sideways, little up and down
        CModelSpacePose model;
        Float32 largestX = 0.0f;
        const UInt32 tip = (UInt32) skeleton->FindBone( "tail11" );
        for ( UInt32 f=0; f<40; ++f )
        {
            slither.EvaluateAt( 0.02 * f, a );
            ASSERT_TRUE( ToModel( *skeleton, a, model ) );
            largestX = fabsf( model.GetTranslation( tip ).x ) > largestX ? fabsf( model.GetTranslation( tip ).x ) : largestX;
        }
        ASSERT_TRUE( largestX > 0.1f );

        // the wave travels towards the tail: a joint further down reaches the phase of one before it later
        const UInt32 j3 = (UInt32) skeleton->FindBone( "tail3" );
        const UInt32 j6 = (UInt32) skeleton->FindBone( "tail6" );
        Float64 peak3 = -1.0, peak6 = -1.0;
        Float32 best3 = -1.0f, best6 = -1.0f;
        for ( UInt32 f=0; f<800; ++f )
        {
            const Float64 t = 0.001 * f;
            slither.EvaluateAt( t, a );
            const TVector side3 = a.GetRotation( j3 ).Rotate( TVector( 0.0f, 0.0f, -1.0f ) );
            const TVector side6 = a.GetRotation( j6 ).Rotate( TVector( 0.0f, 0.0f, -1.0f ) );
            if ( side3.x > best3 ) { best3 = side3.x; peak3 = t; }
            if ( side6.x > best6 ) { best6 = side6.x; peak6 = t; }
        }
        // three joints apart: 0.3 / 1.1 of the chain, the wave covers 0.6 chain lengths per 0.8 s
        const Float64 expectedLag = ( 0.3 / 1.1 ) / 0.6 / 1.25;
        ASSERT_TRUE( fabs( ( peak6 - peak3 ) - expectedLag ) < 0.01 );

        // root motion
        const SRootMotionSample motion = slither.GetRootMotion( 1.0, 3.5 );
        const Float32 expected = 1.25f * 0.6f * 1.1f * ( 1.0f - 0.25f ) * 2.5f;
        ASSERT_TRUE( fabsf( motion.z - expected ) < 1.0e-4f && 0.0f == motion.x && 0.0f == motion.yaw );

        // baked: one looping cycle with the chain tracks and the root motion
        CAnimationClip clip;
        ASSERT_TRUE( slither.Generate( skeleton.GetPointerAlways(), GUCEF_NULL, GUCEF_NULL, clip ) );
        ASSERT_TRUE( clip.GetInfo().loop && fabsf( clip.GetInfo().duration - 0.8f ) < 1.0e-6f );
        ASSERT_TRUE( !clip.GetRootMotion().IsEmpty() && fabsf( clip.GetRootMotion().Sample( 0.8f ).z - 1.25f * 0.6f * 1.1f * 0.75f * 0.8f ) < 1.0e-4f );
        CClipBinding* binding = GUCEF_NEW CClipBinding();
        const TClipBindingPtr bindingPtr( Share( binding ) );
        CAnimationClip* shared = GUCEF_NEW CAnimationClip( clip );
        ASSERT_TRUE( binding->Bind( Share( shared ), skeleton ) );
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( bindingPtr ) );
        player.SetRootMotionMode( ROOTMOTIONMODE_IN_PLACE );
        player.SetTime( 0.4 );
        ASSERT_TRUE( player.Evaluate( b ) );
        slither.EvaluateAt( 0.4, a );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-3f );

        // a chain from the rig mapping
        CRigMapping* mapping = GUCEF_NEW CRigMapping();
        const TRigMappingPtr mappingPtr = Share( mapping );
        CRigMapping::SBinding& serpent = mapping->GetOrAddBinding( "serpent" );
        TailNames( count, serpent.chains[ "Body" ] );
        CSerpentSlitherGenerator mapped;
        CORE::CDataNode none;
        ASSERT_TRUE( mapped.LoadConfig( none ) && mapped.Bind( *skeleton, GUCEF_NULL, mapping, problem ) && count == mapped.GetChain().size() );
        ASSERT_FALSE( mapped.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Quadruped gaits lift each foot at the phase offset of the gait table and keep it on the ground in stance" )
    try
    {
        CTestRig rig;
        TTestRoleMap roles;
        AddTestQuadrupedBody( rig, roles );
        CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
        ASSERT_TRUE( rig.Build( *skeleton, "test/quadruped" ) );
        CRigMapping* mapping = GUCEF_NEW CRigMapping();
        const TRigMappingPtr mappingPtr = Share( mapping );
        CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "quadruped" );
        for ( TTestRoleMap::const_iterator i = roles.begin(); i != roles.end(); ++i )
        {
            if ( (*i).first.HasChar( '#' ) < 0 )
                binding.roles[ (*i).first ] = (*i).second;
        }
        CPose pose( skeleton->GetBoneCount() );
        CModelSpacePose model;
        CModelSpacePose bind;
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, bind ) );

        const char* const gaits[] = { "walk", "trot", "pace", "canter", "gallop" };
        for ( UInt32 g=0; g<5; ++g )
        {
            CORE::CDataNode settings;
            settings.SetAttribute( "gait", gaits[ g ] );
            settings.SetAttribute( "liftHeight", 0.05f );
            settings.SetAttribute( "speed", 0.6f );
            settings.SetAttribute( "frequency", 1.0f );
            settings.SetAttribute( "bob", 0.0f );
            settings.SetAttribute( "pitch", 0.0f );
            CQuadrupedGaitGenerator gait;
            CORE::CString problem;
            ASSERT_TRUE( gait.LoadConfig( settings ) && gait.Bind( *skeleton, GUCEF_NULL, mapping, problem ) );
            Float32 table[ 4 ];
            Float32 duty = 0.0f;
            ASSERT_TRUE( CQuadrupedGaitGenerator::GetGait( gaits[ g ], table, duty ) && duty == gait.GetDutyFactor() );
            for ( UInt32 l=0; l<4; ++l )
            {
                ASSERT_TRUE( table[ l ] == gait.GetPhaseOffset( l ) );
                const UInt32 foot = (UInt32) gait.GetFootBone( l );
                const Float32 groundY = bind.GetTranslation( foot ).y;

                // mid swing: the foot at its highest
                Float64 t = static_cast< Float64 >( duty + 0.5f * ( 1.0f - duty ) - table[ l ] );
                t -= floor( t );
                gait.EvaluateAt( t, pose );
                ASSERT_TRUE( ToModel( *skeleton, pose, model ) );
                ASSERT_TRUE( fabsf( model.GetTranslation( foot ).y - ( groundY + 0.05f ) ) < 1.0e-3f );

                // mid stance: on the ground, at the place of the bind pose
                t = static_cast< Float64 >( 0.5f * duty - table[ l ] );
                t -= floor( t );
                gait.EvaluateAt( t, pose );
                ASSERT_TRUE( ToModel( *skeleton, pose, model ) );
                ASSERT_TRUE( Distance( model.GetTranslation( foot ), bind.GetTranslation( foot ) ) < 1.0e-3f );
            }
            const SRootMotionSample motion = gait.GetRootMotion( 0.0, 2.0 );
            ASSERT_TRUE( fabsf( motion.z - 1.2f ) < 1.0e-5f );
        }
        CQuadrupedGaitGenerator unknown;
        CORE::CDataNode bad;
        bad.SetAttribute( "gait", "hop" );
        ASSERT_FALSE( unknown.LoadConfig( bad ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: The spring chain is stable for steps from 1/240 to 1/15 s, lags behind motion and settles on the animated pose" )
    try
    {
        ASSERT_TRUE( json );
        const UInt32 count = 8;
        const TSkeletonDefinitionPtr skeleton = MakeTail( count, 0.12f );
        ASSERT_TRUE( !skeleton.IsNULL() );
        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"tail0\", \"tail1\", \"tail2\", \"tail3\", \"tail4\", \"tail5\", \"tail6\", \"tail7\" ],"
                                    "  \"stiffness\": [ 300, 60 ], \"dampingRatio\": 0.5, \"maxAngle\": 50 }", settings ) );
        const UInt32 root = (UInt32) skeleton->FindBone( "root" );
        const UInt32 tip = (UInt32) skeleton->FindBone( "tail7" );
        const Float32 steps[] = { 1.0f / 240.0f, 1.0f / 120.0f, 1.0f / 60.0f, 1.0f / 30.0f, 1.0f / 15.0f };
        CAnimationParameterBlock parameters;
        for ( UInt32 s=0; s<5; ++s )
        {
            CSpringChainModifier spring;
            CORE::CString problem;
            ASSERT_TRUE( spring.LoadConfig( settings ) && spring.Bind( *skeleton, GUCEF_NULL, problem ) && spring.IsStateful() );
            CPose local, animated;
            CModelSpacePose model, check, reference;
            const Float32 dt = steps[ s ];
            Float32 largestLag = 0.0f;
            bool finite = true;

            // the root swings for 6 s
            for ( Float32 t=0.0f; t<6.0f; t+=dt )
            {
                skeleton->GetBindPose( local );
                local.SetRotation( root, AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 0.6f * sinf( 2.0f * Pi * 0.7f * t ) ) );
                animated = local;
                ASSERT_TRUE( ToModel( *skeleton, local, model ) );
                spring.Update( dt, parameters );
                spring.Apply( local, model, 1.0f );
                ASSERT_TRUE( ToModel( *skeleton, local, check ) );
                ASSERT_TRUE( ToModel( *skeleton, animated, reference ) );
                const TVector p = check.GetTranslation( tip );
                finite = finite && p.x == p.x && fabsf( p.x ) < 10.0f && fabsf( p.z ) < 10.0f;
                const Float32 lag = Distance( p, reference.GetTranslation( tip ) );
                largestLag = lag > largestLag ? lag : largestLag;
            }
            ASSERT_TRUE( finite );
            ASSERT_TRUE( largestLag > 0.01f && largestLag < 1.0f );

            // then still for 6 s: back onto the animated pose
            skeleton->GetBindPose( animated );
            for ( Float32 t=0.0f; t<6.0f; t+=dt )
            {
                local = animated;
                ASSERT_TRUE( ToModel( *skeleton, local, model ) );
                spring.Update( dt, parameters );
                spring.Apply( local, model, 1.0f );
            }
            const Float32 rest = LargestDifference( local, animated );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: spring chain at dt " << dt << ": largest lag " << largestLag << ", rest difference " << rest );
            ASSERT_TRUE( rest < 1.0e-3f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Modifier and procedural nodes, post modifiers of layers and EvaluateAt in graphs" )
    try
    {
        ASSERT_TRUE( json );
        const UInt32 count = 8;
        const TSkeletonDefinitionPtr skeleton = MakeTail( count, 0.12f );
        ASSERT_TRUE( !skeleton.IsNULL() );
        const char* const pureText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"parameters\": [ { \"name\": \"speed\", \"type\": \"float\", \"default\": 1.0 } ],\n"
            "  \"root\": \"layers\", \"nodes\": [\n"
            "    { \"id\": \"wave\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\",\n"
            "      \"settings\": { \"bones\": [ \"tail0\", \"tail1\", \"tail2\", \"tail3\", \"tail4\", \"tail5\", \"tail6\", \"tail7\" ], \"frequency\": 0.9 } },\n"
            "    { \"id\": \"breath\", \"kind\": \"modifier\", \"type\": \"breathing\", \"settings\": { \"bones\": [ \"root\" ] } },\n"
            "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"wave\", \"post\": [ \"breath\" ] } ] }\n";
        CORE::CString problem;
        const TAnimationGraphDefinitionPtr pure = ReadGraphText( pureText, problem );
        ASSERT_TRUE( !pure.IsNULL() );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( pure, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_FALSE( instance.IsHistoryDependent() );

        // EvaluateAt of a pure graph equals ticking in any split
        CAnimationParameterBlock parameters = instance.GetParameters();
        CPose a( skeleton->GetBoneCount() ), b( skeleton->GetBoneCount() );
        ASSERT_TRUE( instance.EvaluateAt( 1.3, parameters, a ) );
        instance.Reset();
        for ( UInt32 i=0; i<13; ++i )
            instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( b ) );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-4f );
        // the procedural node moved the root at the slither speed
        const CSerpentSlitherGenerator* wave = static_cast< const CSerpentSlitherGenerator* >( static_cast< CProceduralNode* >( instance.FindNode( "wave" ) )->GetGenerator() );
        ASSERT_TRUE( fabsf( instance.GetRootMotion().GetTotal().z - wave->GetForwardSpeed() * 1.3f ) < 1.0e-3f );
        // the breathing post modifier ran on the root
        ASSERT_TRUE( CProceduralSetup::GetAngle( b.GetRotation( 0 ) ) > 1.0e-3f );

        // a stateful graph: a spring after the wave
        const char* const springText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"parameters\": [ { \"name\": \"speed\", \"type\": \"float\", \"default\": 1.0 } ],\n"
            "  \"root\": \"spring\", \"nodes\": [\n"
            "    { \"id\": \"wave\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"speedParam\": \"speed\",\n"
            "      \"settings\": { \"bones\": [ \"tail0\", \"tail1\", \"tail2\", \"tail3\" ], \"frequency\": 1.5 } },\n"
            "    { \"id\": \"spring\", \"kind\": \"modifier\", \"type\": \"springChain\", \"input\": \"wave\",\n"
            "      \"settings\": { \"bones\": [ \"tail3\", \"tail4\", \"tail5\", \"tail6\", \"tail7\" ], \"stiffness\": [ 120 ] } } ] }\n";
        const TAnimationGraphDefinitionPtr stateful = ReadGraphText( springText, problem );
        ASSERT_TRUE( !stateful.IsNULL() );
        CAnimationGraphInstance springy;
        ASSERT_TRUE( springy.Instantiate( stateful, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( springy.IsHistoryDependent() );
        CAnimationParameterBlock springParameters = springy.GetParameters();
        springParameters.SetFloat( "speed", 1.2f );
        ASSERT_TRUE( springy.EvaluateAt( 2.0, springParameters, a ) );
        // other updates in between do not matter
        springy.Update( 0.37f );
        springy.Update( 0.05f );
        ASSERT_TRUE( springy.EvaluateAt( 2.0, springParameters, b ) );
        ASSERT_TRUE( BitEqual( a, b ) );
        // it equals ticking in steps of 1/120 s
        springy.Reset();
        springy.GetParameters().SetFloat( "speed", 1.2f );
        for ( UInt32 i=0; i<240; ++i )
            springy.Update( 1.0f / 120.0f );
        ASSERT_TRUE( springy.Evaluate( b ) );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-4f );
        // the parameter block of the instance itself is refused: Reset() would overwrite it first
        ASSERT_FALSE( springy.EvaluateAt( 2.0, springy.GetParameters(), b ) );

        // invalid graphs are refused with the path of the node
        const char* const bad[] = {
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"m\", \"nodes\": [ { \"id\": \"m\", \"kind\": \"modifier\", \"type\": \"twist\" } ] }",
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"p\", \"nodes\": [ { \"id\": \"p\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"settings\": { \"frequency\": -1 } } ] }",
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"m\", \"nodes\": [ { \"id\": \"m\", \"kind\": \"modifier\", \"type\": \"lookAt\", \"settings\": { \"target\": \"nothing\", \"chain\": [ \"head\" ] } } ] }" };
        const char* const expected[] = { "nodes[0] 'm': settings: unknown type", "nodes[0] 'p': settings:", "nodes[0] 'm': settings: the parameter \"nothing\"" };
        for ( UInt32 i=0; i<3; ++i )
        {
            problem.Clear();
            ASSERT_TRUE( ReadGraphText( bad[ i ], problem ).IsNULL() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: refused as expected: " << problem );
            ASSERT_TRUE( problem.HasSubstr( expected[ i ] ) >= 0 );
        }
        // a post entry that is not an input-less modifier fails at instantiation
        const char* const postText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"layers\", \"nodes\": [\n"
            "    { \"id\": \"wave\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"settings\": { \"bones\": [ \"tail0\", \"tail1\" ] } },\n"
            "    { \"id\": \"wave2\", \"kind\": \"procedural\", \"generator\": \"serpentSlither\", \"settings\": { \"bones\": [ \"tail2\", \"tail3\" ] } },\n"
            "    { \"id\": \"layers\", \"kind\": \"layer\", \"base\": \"wave\", \"post\": [ \"wave2\" ] } ] }\n";
        const TAnimationGraphDefinitionPtr wrongPost = ReadGraphText( postText, problem );
        ASSERT_TRUE( !wrongPost.IsNULL() );
        CAnimationGraphInstance refused;
        ASSERT_FALSE( refused.Instantiate( wrongPost, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( problem.HasSubstr( "post: \"wave2\" is not a modifier node" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: The serpent example graph slithers the tail of a humanoid on a serpent body, idle and moving, without allocating once warm" )
    try
    {
        ASSERT_TRUE( json );
        TRigMappingPtr mapping;
        CORE::CString::StringVector tail;
        TTestRoleMap roles;
        const TSkeletonDefinitionPtr skeleton = MakeSerpentHumanoid( mapping, tail, roles );
        ASSERT_TRUE( !skeleton.IsNULL() && 9 == tail.size() );
        const TAnimationClipPtr upperClip = MakeUpperBodyClip( *skeleton, roles );
        ASSERT_TRUE( !upperClip.IsNULL() );
        CORE::CString problem;
        const TAnimationGraphDefinitionPtr graph = LoadSerpentExample( upperClip, problem );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: serpent example: " << problem );
        ASSERT_TRUE( !graph.IsNULL() );

        const UInt32 InstanceCount = 20;
        CAnimationGraphInstance instances[ InstanceCount ];
        CAnimationBindingCache bindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        for ( UInt32 n=0; n<InstanceCount; ++n )
        {
            ASSERT_TRUE( instances[ n ].Instantiate( graph, skeleton, mapping, &bindings, &problem ) );
        }
        CAnimationGraphInstance& first = instances[ 0 ];
        ASSERT_TRUE( first.IsHistoryDependent() );
        CFlatGround ground;
        first.SetGroundProbe( &ground );

        const UInt32 tip = (UInt32) skeleton->FindBone( tail.back() );
        const UInt32 chest = (UInt32) skeleton->FindBone( roles[ "Chest" ] );
        CPose bindPose;
        skeleton->GetBindPose( bindPose );
        CModelSpacePose bindModel;
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *skeleton, bindModel ) );
        CPose pose( skeleton->GetBoneCount() );
        CModelSpacePose model;

        // idle: the tail sways a little, the chest follows the upper body clip, no root motion
        Float32 idleSway = 0.0f;
        for ( UInt32 i=0; i<240; ++i )
        {
            first.Update( 1.0f / 60.0f );
            ASSERT_TRUE( first.Evaluate( pose ) );
            ASSERT_TRUE( ToModel( *skeleton, pose, model ) );
            const Float32 x = fabsf( model.GetTranslation( tip ).x - bindModel.GetTranslation( tip ).x );
            idleSway = x > idleSway ? x : idleSway;
        }
        ASSERT_TRUE( idleSway > 0.01f );
        ASSERT_TRUE( fabsf( first.GetRootMotion().GetTotal().z ) < 1.0e-6f );
        ASSERT_TRUE( LargestDifference( pose, bindPose ) > 0.05f );
        ASSERT_TRUE( CProceduralSetup::GetAngle( pose.GetRotation( chest ).Conjugate() * bindPose.GetRotation( chest ) ) > 0.01f );

        // moving: a wider slither and forward root motion
        CAnimationParameterBlock& parameters = first.GetParameters();
        parameters.SetFloat( "speed", 1.5f );
        parameters.SetFloat( "moving", 1.0f );
        parameters.SetFloat( "look", 1.0f );
        parameters.SetVector3( "lookTarget", 1.0f, 1.6f, 2.0f );
        const SRootMotionSample before = first.GetRootMotion().GetTotal();
        Float32 movingSway = 0.0f;
        for ( UInt32 i=0; i<240; ++i )
        {
            first.Update( 1.0f / 60.0f );
            ASSERT_TRUE( first.Evaluate( pose ) );
            ASSERT_TRUE( ToModel( *skeleton, pose, model ) );
            const Float32 x = fabsf( model.GetTranslation( tip ).x - bindModel.GetTranslation( tip ).x );
            movingSway = x > movingSway ? x : movingSway;
        }
        const Float32 travelled = first.GetRootMotion().GetTotal().z - before.z;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: serpent example: tail tip sway idle " << idleSway << ", moving " << movingSway << ", travelled " << travelled << " in 4 s" );
        ASSERT_TRUE( movingSway > idleSway && travelled > 0.5f );

        // deterministic capture
        CAnimationParameterBlock capture = first.GetParameters();
        CPose c1( skeleton->GetBoneCount() ), c2( skeleton->GetBoneCount() );
        ASSERT_TRUE( first.EvaluateAt( 1.75, capture, c1 ) );
        ASSERT_TRUE( instances[ 1 ].EvaluateAt( 1.75, capture, c2 ) );
        ASSERT_TRUE( BitEqual( c1, c2 ) );

        // allocation free once warm: 1000 updates of all instances, and a capture
        UInt32 allocations = 0;
        bool ok = true;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<1000; ++i )
            {
                const Float32 t = static_cast< Float32 >( i ) * 0.01f;
                for ( UInt32 n=0; n<InstanceCount; ++n )
                {
                    CAnimationGraphInstance& instance = instances[ n ];
                    CAnimationParameterBlock& p = instance.GetParameters();
                    const Float32 speed = 1.5f + 1.5f * sinf( 0.3f * t + static_cast< Float32 >( n ) );
                    p.SetFloat( 0, speed );
                    p.SetFloat( 1, speed > 1.0f ? 1.0f : speed );
                    p.SetFloat( 3, 0.5f + 0.5f * sinf( t ) );
                    p.SetVector3( 4, sinf( t ), 1.6f, 2.0f );
                    instance.Update( 1.0f / 60.0f );
                    ok = instance.Evaluate( pose ) && ok;
                    ok = instance.DispatchEvents() && ok;
                }
            }
            ok = first.EvaluateAt( 0.5, capture, pose ) && ok;
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Procedural test: serpent example: " << allocations << " allocations in 1000 updates of " << InstanceCount << " instances and a capture" );
        ASSERT_TRUE( ok );
        ASSERT_TRUE( 0 == allocations );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: The breathing and sway generators are pure in t, loop over their cycle, find their default bones through the rig mapping, refuse bad settings and bake looping clips without allocating once warm" )
    try
    {
        ASSERT_TRUE( json );
        const TSkeletonDefinitionPtr skeleton = MakeLegAndSpine();
        ASSERT_TRUE( !skeleton.IsNULL() );
        const UInt32 spine = (UInt32) skeleton->FindBone( "spine" );
        const UInt32 neck = (UInt32) skeleton->FindBone( "neck" );
        CProceduralClipGeneratorRegistry& generators = CAnimationGlobal::Instance()->GetProceduralClipGeneratorRegistry();
        CORE::CString problem;

        // breathing: the modifier's turn at the top of the cycle, the same pose a cycle later, scale baked as a track
        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ], \"rate\": 15, \"depth\": 4, \"scaleDepth\": 0.02, \"phaseDelay\": 0 }", settings ) );
        CProceduralClipGeneratorRegistry::TProductPtr breathing = generators.CreateConfigured( "breathing", settings, problem );
        ASSERT_TRUE( !breathing.IsNULL() && breathing->Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
        ASSERT_TRUE( fabs( breathing->GetDuration() - 4.0 ) < 1.0e-9 );
        CPose a( skeleton->GetBoneCount() ), b( skeleton->GetBoneCount() );
        breathing->EvaluateAt( 1.0, a );
        ASSERT_TRUE( fabsf( CProceduralSetup::GetAngle( a.GetRotation( spine ) ) - 4.0f * Pi / 180.0f ) < 1.0e-3f );
        ASSERT_TRUE( fabsf( a.GetScale( spine ).x - 1.02f ) < 1.0e-4f );
        ASSERT_TRUE( 0 != ( a.GetFlags( neck ) & CPose::POSEFLAG_WRITTEN ) && 0 == ( a.GetFlags( (UInt32) skeleton->FindBone( "thigh" ) ) & CPose::POSEFLAG_WRITTEN ) );
        breathing->EvaluateAt( 9.0, b );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-4f );
        breathing->EvaluateAt( 2.5, b );
        breathing->EvaluateAt( 1.0, b );
        ASSERT_TRUE( BitEqual( a, b ) );
        CAnimationClip clip;
        ASSERT_TRUE( breathing->Generate( skeleton.GetPointerAlways(), GUCEF_NULL, GUCEF_NULL, clip, 30.0f, 2 ) );
        ASSERT_TRUE( clip.GetInfo().loop && fabsf( clip.GetInfo().duration - 8.0f ) < 1.0e-5f );
        ASSERT_TRUE( clip.FindTrack( "spine", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 && clip.FindTrack( "spine", ANIMATIONTRACKCHANNEL_SCALE ) >= 0 );
        ASSERT_TRUE( clip.FindTrack( "thigh", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 );
        ASSERT_FALSE( breathing->Generate( skeleton.GetPointerAlways(), GUCEF_NULL, GUCEF_NULL, clip, 30.0f, 0 ) );
        CORE::CDataNode saved;
        ASSERT_TRUE( breathing->SaveConfig( saved ) && 15.0f == saved.GetAttributeValueOrChildValueByName( "rate" ).AsFloat32( 0.0f, true ) );

        // the default bones come from the roles of the mapping; parameters and a rate of 0 are refused
        CRigMapping mapping;
        CRigMapping::SBinding& humanoid = mapping.GetOrAddBinding( "humanoid" );
        humanoid.roles[ "Spine" ] = "spine";
        humanoid.roles[ "Neck" ] = "neck";
        humanoid.partial = true;
        CBreathingGenerator byRole;
        CORE::CDataNode none;
        ASSERT_TRUE( byRole.LoadConfig( none ) && byRole.Bind( *skeleton, GUCEF_NULL, &mapping, problem ) );
        ASSERT_TRUE( 1 == byRole.GetBoneNames().size() && "spine" == byRole.GetBoneNames()[ 0 ] );
        ASSERT_FALSE( byRole.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "Chest" ) >= 0 );
        CORE::CDataNode refused;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\" ], \"rateParam\": \"breath\" }", refused ) );
        ASSERT_FALSE( byRole.LoadConfig( refused ) );
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\" ], \"rate\": 0 }", refused ) );
        ASSERT_FALSE( byRole.LoadConfig( refused ) );

        // sway: the first bone at the peak a quarter cycle in, the second later by the delay, the figure eight at twice the rate
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ], \"frequency\": 0.5, \"amplitude\": 6, \"phaseDelay\": 0.1,"
                                    "  \"secondaryAmplitude\": 2 }", settings ) );
        CProceduralClipGeneratorRegistry::TProductPtr sway = generators.CreateConfigured( "sway", settings, problem );
        ASSERT_TRUE( !sway.IsNULL() && sway->Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
        ASSERT_TRUE( fabs( sway->GetDuration() - 2.0 ) < 1.0e-9 );
        sway->EvaluateAt( 0.5, a );
        const TQuaternion bindSpine = skeleton->GetBone( spine ).bindLocal.rotation;
        const TQuaternion turn = bindSpine.Conjugate() * a.GetRotation( spine );
        // at the peak of the main axis the secondary axis, at twice the rate, is back at 0
        ASSERT_TRUE( fabsf( CProceduralSetup::GetAngle( turn ) - 6.0f * Pi / 180.0f ) < 1.0e-3f );
        ASSERT_TRUE( fabsf( turn.Rotate( TVector( 0.0f, 1.0f, 0.0f ) ).x ) > 0.09f );
        sway->EvaluateAt( 0.5 + 0.1 * 2.0, b );
        const TQuaternion neckTurn = skeleton->GetBone( neck ).bindLocal.rotation.Conjugate() * b.GetRotation( neck );
        ASSERT_TRUE( fabsf( CProceduralSetup::GetAngle( neckTurn ) - 6.0f * Pi / 180.0f ) < 1.0e-3f );
        sway->EvaluateAt( 0.5 + 2.0 * 3.0, b );
        ASSERT_TRUE( LargestDifference( a, b ) < 1.0e-4f );
        ASSERT_TRUE( sway->Generate( skeleton.GetPointerAlways(), GUCEF_NULL, GUCEF_NULL, clip ) );
        ASSERT_TRUE( clip.GetInfo().loop && fabsf( clip.GetInfo().duration - 2.0f ) < 1.0e-5f && clip.FindTrack( "neck", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );
        CSwayGenerator swayByRole;
        ASSERT_TRUE( swayByRole.LoadConfig( none ) && swayByRole.Bind( *skeleton, GUCEF_NULL, &mapping, problem ) && 2 == swayByRole.GetBones().size() );
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\" ], \"frequency\": -1 }", refused ) );
        ASSERT_FALSE( swayByRole.LoadConfig( refused ) );
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ], \"weights\": [ 1 ] }", refused ) );
        ASSERT_TRUE( swayByRole.LoadConfig( refused ) );
        ASSERT_FALSE( swayByRole.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );

        // EvaluateAt allocates nothing once warm
        bool ok = true;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 f=0; f<100; ++f )
            {
                breathing->EvaluateAt( 0.05 * f, a );
                sway->EvaluateAt( 0.05 * f, b );
            }
            if ( 1 == pass )
                ok = 0 == StopCountingAllocations();
        }
        ASSERT_TRUE( ok );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Procedural: Without an amplitude the slither, sway and breathing fit their motion to the bound bones (the tail tip swings 0.15 of the chain length "
                           "whatever its length and bone count, tapering towards the root), an amplitude that is given stays as given, and the gait sizes follow the leg length" )
    try
    {
        ASSERT_TRUE( json );
        CORE::CString problem;
        const UInt32 counts[ 3 ] = { 4, 9, 16 };
        const Float32 spacings[ 3 ] = { 0.4f, 0.1f, 0.03f };
        for ( UInt32 c=0; c<3; ++c )
        {
            const TSkeletonDefinitionPtr skeleton = MakeTail( counts[ c ], spacings[ c ] );
            ASSERT_TRUE( !skeleton.IsNULL() );
            CORE::CDataNode settings;
            CORE::CString::StringVector names;
            TailNames( counts[ c ], names );
            settings.SetValuesOfChildByName( "bones", names );
            CSerpentSlitherGenerator slither;
            ASSERT_TRUE( slither.LoadConfig( settings ) && slither.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
            const Float32 length = slither.GetChainLength();
            const UInt32 tip = (UInt32) skeleton->FindBone( names.back() );
            const UInt32 middle = (UInt32) skeleton->FindBone( names[ ( names.size() - 1 ) / 2 ] );
            const Float32 tipTravel = LargestTravel( slither, *skeleton, tip );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestProcedural: a tail of " << counts[ c ] << " bones, " << length << " long: fitted amplitude " << slither.GetBoundAmplitude() <<
                       ", the tip swings " << tipTravel / length << " of the chain length, the middle " << LargestTravel( slither, *skeleton, middle ) / length );
            ASSERT_TRUE( tipTravel > 0.13f * length && tipTravel < 0.17f * length );
            ASSERT_TRUE( LargestTravel( slither, *skeleton, middle ) < 0.75f * tipTravel );
            // no joint turns more than the limit of the fit
            CPose pose( skeleton->GetBoneCount() );
            Float32 largestTurn = 0.0f;
            for ( UInt32 f=0; f<64; ++f )
            {
                slither.EvaluateAt( slither.GetDuration() * f / 64.0, pose );
                for ( size_t n=0; n<names.size(); ++n )
                {
                    const UInt32 bone = (UInt32) skeleton->FindBone( names[ n ] );
                    const Float32 turn = CProceduralSetup::GetAngle( skeleton->GetBone( bone ).bindLocal.rotation.Conjugate() * pose.GetRotation( bone ) );
                    largestTurn = turn > largestTurn ? turn : largestTurn;
                }
            }
            ASSERT_TRUE( largestTurn <= 45.0f * Pi / 180.0f + 1.0e-3f );
            // the fitted amplitude is in the bound settings; given back as the amplitude it makes the same motion
            CORE::CDataNode bound;
            ASSERT_TRUE( slither.SaveBoundConfig( bound ) );
            const Float32 fitted = bound.GetAttributeValueOrChildValueByName( "amplitude" ).AsFloat32( 0.0f, true );
            ASSERT_TRUE( fabsf( fitted - slither.GetBoundAmplitude() ) < 1.0e-3f );
            CORE::CDataNode saved;
            ASSERT_TRUE( slither.SaveConfig( saved ) && saved.GetAttributeValueOrChildValueByName( "amplitude" ).IsNULLOrEmpty() );
            CSerpentSlitherGenerator again;
            ASSERT_TRUE( again.LoadConfig( bound ) && again.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
            ASSERT_TRUE( fabsf( LargestTravel( again, *skeleton, tip ) - tipTravel ) < 0.01f * length );
            // a given amplitude is authoritative
            settings.SetAttribute( "amplitude", 30.0f );
            CSerpentSlitherGenerator given;
            ASSERT_TRUE( given.LoadConfig( settings ) && given.Bind( *skeleton, GUCEF_NULL, GUCEF_NULL, problem ) );
            ASSERT_TRUE( fabsf( given.GetBoundAmplitude() - 30.0f ) < 1.0e-4f );
            ASSERT_TRUE( given.SaveBoundConfig( bound ) && fabsf( bound.GetAttributeValueOrChildValueByName( "amplitude" ).AsFloat32( 0.0f, true ) - 30.0f ) < 1.0e-4f );
            ASSERT_TRUE( LargestTravel( given, *skeleton, tip ) < 0.5f * tipTravel );
        }
        CORE::CDataNode refused;
        ASSERT_TRUE( ParseSettings( "{ \"tipSwing\": 0 }", refused ) );
        CSerpentSlitherGenerator bad;
        ASSERT_FALSE( bad.LoadConfig( refused ) );

        // sway and breathing: the end of the last bone travels the share of the span, a given amplitude or depth stays
        const TSkeletonDefinitionPtr body = MakeLegAndSpine();
        ASSERT_TRUE( !body.IsNULL() );
        const UInt32 spine = (UInt32) body->FindBone( "spine" );
        const UInt32 head = (UInt32) body->FindBone( "head" );
        CModelSpacePose bind;
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *body, bind ) );
        const Float32 span = ( bind.GetTranslation( head ) - bind.GetTranslation( spine ) ).GetLength();
        CORE::CDataNode settings;
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ] }", settings ) );
        CSwayGenerator sway;
        ASSERT_TRUE( sway.LoadConfig( settings ) && sway.Bind( *body, GUCEF_NULL, GUCEF_NULL, problem ) );
        const Float32 swayTravel = LargestTravel( sway, *body, head );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestProcedural: sway amplitude " << sway.GetBoundAmplitude() << ", the head travels " << swayTravel / span << " of the span" );
        ASSERT_TRUE( swayTravel > 0.07f * span && swayTravel < 0.09f * span && sway.GetBoundAmplitude() <= 15.0f + 1.0e-3f );
        CBreathingGenerator breathing;
        ASSERT_TRUE( breathing.LoadConfig( settings ) && breathing.Bind( *body, GUCEF_NULL, GUCEF_NULL, problem ) );
        const Float32 breathTravel = LargestTravel( breathing, *body, head );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestProcedural: breathing depth " << breathing.GetBoundDepth() << ", the head travels " << breathTravel / span << " of the span" );
        ASSERT_TRUE( breathTravel > 0.025f * span && breathTravel < 0.035f * span && breathing.GetBoundDepth() <= 8.0f + 1.0e-3f );
        CORE::CDataNode bound;
        ASSERT_TRUE( breathing.SaveBoundConfig( bound ) && fabsf( bound.GetAttributeValueOrChildValueByName( "depth" ).AsFloat32( 0.0f, true ) - breathing.GetBoundDepth() ) < 1.0e-3f );
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\", \"neck\" ], \"amplitude\": 1, \"depth\": 1 }", settings ) );
        ASSERT_TRUE( sway.LoadConfig( settings ) && sway.Bind( *body, GUCEF_NULL, GUCEF_NULL, problem ) && fabsf( sway.GetBoundAmplitude() - 1.0f ) < 1.0e-5f );
        ASSERT_TRUE( breathing.LoadConfig( settings ) && breathing.Bind( *body, GUCEF_NULL, GUCEF_NULL, problem ) && fabsf( breathing.GetBoundDepth() - 1.0f ) < 1.0e-5f );
        ASSERT_TRUE( ParseSettings( "{ \"bones\": [ \"spine\" ], \"rise\": 2 }", refused ) );
        ASSERT_FALSE( breathing.LoadConfig( refused ) );

        // gait: stride, lift and bob follow the leg length when left out
        CTestRig rig;
        TTestRoleMap roles;
        AddTestQuadrupedBody( rig, roles );
        CSkeletonDefinition* quadruped = GUCEF_NEW CSkeletonDefinition();
        const TSkeletonDefinitionPtr quadrupedPtr = Share( quadruped );
        ASSERT_TRUE( rig.Build( *quadruped, "test/quadruped" ) );
        CRigMapping mapping;
        CRigMapping::SBinding& binding = mapping.GetOrAddBinding( "quadruped" );
        for ( TTestRoleMap::const_iterator i = roles.begin(); i != roles.end(); ++i )
        {
            if ( (*i).first.HasChar( '#' ) < 0 )
                binding.roles[ (*i).first ] = (*i).second;
        }
        CQuadrupedGaitGenerator gait;
        CORE::CDataNode none;
        ASSERT_TRUE( gait.LoadConfig( none ) && gait.Bind( *quadruped, GUCEF_NULL, &mapping, problem ) );
        CModelSpacePose quadrupedBind;
        ASSERT_TRUE( CProceduralSetup::GetBindModelPose( *quadruped, quadrupedBind ) );
        const char* const legs[ 4 ] = { "LeftFront", "RightFront", "LeftHind", "RightHind" };
        Float32 legLength = 0.0f;
        for ( UInt32 l=0; l<4; ++l )
        {
            const UInt32 upper = (UInt32) CProceduralSetup::ResolveBone( CORE::CString( "quadruped." ) + legs[ l ] + "UpperLeg", *quadruped, &mapping );
            const UInt32 lower = (UInt32) CProceduralSetup::ResolveBone( CORE::CString( "quadruped." ) + legs[ l ] + "LowerLeg", *quadruped, &mapping );
            const UInt32 foot = (UInt32) gait.GetFootBone( l );
            legLength += 0.25f * ( Distance( quadrupedBind.GetTranslation( upper ), quadrupedBind.GetTranslation( lower ) ) +
                                   Distance( quadrupedBind.GetTranslation( lower ), quadrupedBind.GetTranslation( foot ) ) );
        }
        ASSERT_TRUE( legLength > 0.0f );
        ASSERT_TRUE( fabsf( gait.GetSpeed() - 1.2f * legLength ) < 1.0e-4f && fabsf( gait.GetLiftHeight() - 0.08f * legLength ) < 1.0e-5f && fabsf( gait.GetBob() - 0.02f * legLength ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( gait.GetRootMotion( 0.0, 1.0 ).z - 1.2f * legLength ) < 1.0e-4f );
        ASSERT_TRUE( gait.SaveBoundConfig( bound ) && fabsf( bound.GetAttributeValueOrChildValueByName( "speed" ).AsFloat32( 0.0f, true ) - gait.GetSpeed() ) < 1.0e-5f );
        CORE::CDataNode given;
        given.SetAttribute( "speed", 0.5f );
        ASSERT_TRUE( gait.LoadConfig( given ) && gait.Bind( *quadruped, GUCEF_NULL, &mapping, problem ) && 0.5f == gait.GetSpeed() && fabsf( gait.GetBob() - 0.02f * legLength ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
