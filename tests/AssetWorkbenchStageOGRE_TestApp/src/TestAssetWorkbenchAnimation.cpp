/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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
#include <stdlib.h>

#include <Ogre.h>
#include <OgreMeshSerializer.h>
#include <OgreSkeletonSerializer.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "gucefANIMATION.h"
#include "AssetWorkbenchLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"

#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#include "TestAssetWorkbenchAnimation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
AnimMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avanim";
}

CORE::CString
AnimPath( const CORE::CString& relative )
{
    return "/" + AnimMount() + "/" + relative;
}

/** The workbench in a window of the tests with the test model (a skeleton of three bones and the clip Wave) mounted */
class CAnimationFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    explicit CAnimationFixture( const CORE::CString& name, const CORE::CString& extraFolder = CORE::CString::Empty )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = extraFolder.IsNULLOrEmpty() ? MakeCleanTestDir( name ) : extraFolder;
        if ( extraFolder.IsNULLOrEmpty() && !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) )
            return;
        if ( !mounter.Mount( AnimMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CAnimationFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            shell->Update( 5 );
            window->RenderFrame( &pixels );
        }
        return pixels;
    }

    bool WaitWhileBusy( void )
    {
        for ( UInt32 i=0; i<2000 && shell->IsBusy(); ++i )
        {
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        Frames( 1 );
        return !shell->IsBusy();
    }

    /** Shows the pose at a time of the time line, paused */
    void ShowTime( UInt32 timeInMs )
    {
        shell->GetTimeline()->Pause();
        shell->GetTimeline()->SetTime( timeInMs );
        Frames( 1 );
    }
};

/** Counts the notifications of one event */
class CEventCounter : public CORE::CObserver
{
    public:

    UInt32 count;
    CORE::CString lastText;

    CEventCounter( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), lastText(), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCounter() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id != m_id )
            return;
        ++count;
        const CORE::TCloneableString* text = dynamic_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != text )
            lastText = text->GetData();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString typeName = "CEventCounter";
        return typeName;
    }

    private:

    CORE::CEvent m_id;
};

/** The local rotations of the Ogre bones of the entity */
void
ReadBoneRotations( Ogre::Entity* entity, GUCEF::vector< Ogre::Quaternion >& rotations )
{
    rotations.clear();
    if ( GUCEF_NULL == entity || GUCEF_NULL == entity->getSkeleton() )
        return;
    Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
    for ( unsigned short b=0; b<skeleton->getNumBones(); ++b )
        rotations.push_back( skeleton->getBone( b )->getOrientation() );
}

/** The angle in degrees a bone of the entity is turned from its bind orientation */
Float32
BoneTurn( Ogre::Entity* entity, const CORE::CString& bone )
{
    if ( GUCEF_NULL == entity || GUCEF_NULL == entity->getSkeleton() || !entity->getSkeleton()->hasBone( bone.STL_String() ) )
        return -1.0f;
    const Ogre::Bone* b = entity->getSkeleton()->getBone( bone.STL_String() );
    Float32 dot = fabsf( b->getOrientation().Dot( b->getInitialOrientation() ) );
    dot = dot > 1.0f ? 1.0f : dot;
    return 2.0f * acosf( dot ) * 57.29578f;
}

/** The keys of the track of a target and channel of the clip being authored, -1 without the track */
Int32
KeyCount( const CClipAuthoring& authoring, const CORE::CString& target, ANIMATION::TAnimationTrackChannel channel = ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION )
{
    const Int32 track = authoring.GetEditor().FindTrack( target, channel );
    return track < 0 ? -1 : (Int32) authoring.GetEditor().GetTrack( (UInt32) track ).keys.size();
}

/** The layout lint of a form of the 3D view at the sizes of the window: the findings of warning level and above */
UInt32
LintForm( CAnimationFixture& fixture, GUI::CFormEx* form, const char* title )
{
    const Int32 widths[] = { 1000, 1600, 3440 };
    const Int32 heights[] = { 700, 900, 1440 };
    UInt32 problems = 0;
    for ( UInt32 size=0; size<3; ++size )
    {
        fixture.context->SetLogicalResolution( widths[ size ], heights[ size ] );
        fixture.Frames( 3 );
        GUI::CLayoutLintOptions options;
        options.root = GUCEF_NULL != form ? form->GetRootWidget() : GUCEF_NULL;
        GUI::TLayoutLintFindingVector findings;
        GUI::CLayoutLint lint;
        lint.Run( *fixture.context, options, findings );
        const UInt32 found = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
        if ( 0 != found )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Animation lint " << title << " at " << widths[ size ] << "x" << heights[ size ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
        problems += found;
    }
    fixture.context->SetLogicalResolution( 0, 0 );
    fixture.Frames( 2 );
    return problems;
}

/**
 *  A grid of 5 x 5 vertices in the plane z = 0 with the poses Smile (the bottom row rises, the corners most) and Blink (the top row
 *  drops to the middle) and the pose animations Blink (one second, the pose 0 to 1) and Smile (two seconds, 0 to 1)
 */
Ogre::MeshPtr
BuildMorphProp( const char* name, const char* skeletonName = GUCEF_NULL )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, Ogre::RGN_DEFAULT );
    Ogre::SubMesh* sub = mesh->createSubMesh();
    sub->useSharedVertices = false;
    sub->setMaterialName( "BaseWhite" );
    sub->vertexData = OGRE_NEW Ogre::VertexData();
    sub->vertexData->vertexCount = 25;
    sub->vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    sub->vertexData->vertexDeclaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    float vertices[ 25 * 6 ];
    for ( UInt32 r=0; r<5; ++r )
    {
        for ( UInt32 c=0; c<5; ++c )
        {
            float* v = vertices + ( r * 5 + c ) * 6;
            v[ 0 ] = -1.0f + 0.5f * (float) c; v[ 1 ] = -1.0f + 0.5f * (float) r; v[ 2 ] = 0.0f;
            v[ 3 ] = 0.0f; v[ 4 ] = 0.0f; v[ 5 ] = 1.0f;
        }
    }
    Ogre::HardwareVertexBufferSharedPtr buffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 24, 25, Ogre::HBU_GPU_ONLY, true );
    buffer->writeData( 0, sizeof( vertices ), vertices, true );
    sub->vertexData->vertexBufferBinding->setBinding( 0, buffer );
    Ogre::uint16 indices[ 16 * 6 ];
    UInt32 i = 0;
    for ( UInt32 r=0; r<4; ++r )
    {
        for ( UInt32 c=0; c<4; ++c )
        {
            const Ogre::uint16 a = (Ogre::uint16) ( r * 5 + c );
            indices[ i++ ] = a; indices[ i++ ] = (Ogre::uint16) ( a + 1 ); indices[ i++ ] = (Ogre::uint16) ( a + 6 );
            indices[ i++ ] = a; indices[ i++ ] = (Ogre::uint16) ( a + 6 ); indices[ i++ ] = (Ogre::uint16) ( a + 5 );
        }
    }
    sub->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 16 * 6, Ogre::HBU_GPU_ONLY, true );
    sub->indexData->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
    sub->indexData->indexCount = 16 * 6;
    mesh->_setBounds( Ogre::AxisAlignedBox( -1.0f, -1.0f, -0.5f, 1.0f, 1.0f, 0.5f ) );
    mesh->_setBoundingSphereRadius( 1.5f );

    Ogre::Pose* smile = mesh->createPose( 1, "Smile" );
    for ( UInt32 c=0; c<5; ++c )
        smile->addVertex( c, Ogre::Vector3( 0.0f, 0 == c || 4 == c ? 0.7f : 0.3f, 0.0f ) );
    Ogre::Pose* blink = mesh->createPose( 1, "Blink" );
    for ( UInt32 c=0; c<5; ++c )
        blink->addVertex( 20 + c, Ogre::Vector3( 0.0f, -0.8f, 0.0f ) );
    Ogre::Animation* blinking = mesh->createAnimation( "Blink", 1.0f );
    Ogre::VertexAnimationTrack* blinkTrack = blinking->createVertexTrack( 1, Ogre::VAT_POSE );
    blinkTrack->createVertexPoseKeyFrame( 0.0f )->addPoseReference( 1, 0.0f );
    blinkTrack->createVertexPoseKeyFrame( 1.0f )->addPoseReference( 1, 1.0f );
    Ogre::Animation* smiling = mesh->createAnimation( "Smile", 2.0f );
    Ogre::VertexAnimationTrack* smileTrack = smiling->createVertexTrack( 1, Ogre::VAT_POSE );
    smileTrack->createVertexPoseKeyFrame( 0.0f )->addPoseReference( 0, 0.0f );
    smileTrack->createVertexPoseKeyFrame( 2.0f )->addPoseReference( 0, 1.0f );
    if ( GUCEF_NULL != skeletonName )
    {
        // one bone that holds every vertex
        Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( skeletonName, Ogre::RGN_DEFAULT, true );
        skeleton->createBone( "root", 0 );
        skeleton->setBindingPose();
        for ( UInt32 v=0; v<25; ++v )
        {
            Ogre::VertexBoneAssignment assignment;
            assignment.vertexIndex = v;
            assignment.boneIndex = 0;
            assignment.weight = 1.0f;
            sub->addBoneAssignment( assignment );
        }
        mesh->_notifySkeleton( skeleton );
        mesh->_compileBoneAssignments();
    }
    mesh->load();
    return mesh;
}

/** Writes the prop as a .mesh file (with a .skeleton for 'skinned') and lets go of the mesh in Ogre, so that the workbench reads it from the file */
bool
WriteMorphProp( const CORE::CString& folder, bool skinned = false )
{
    const CORE::CString name = skinned ? "morphskin" : "morph";
    const CORE::CString skeletonName = name + ".skeleton";
    Ogre::MeshPtr mesh = BuildMorphProp( ( name + "Prop" ).C_String(), skinned ? skeletonName.C_String() : GUCEF_NULL );
    Ogre::MeshSerializer serializer;
    serializer.exportMesh( mesh.get(), ( folder + "/" + name + ".mesh" ).STL_String() );
    if ( skinned )
    {
        Ogre::SkeletonSerializer skeletonWriter;
        skeletonWriter.exportSkeleton( mesh->getSkeleton().get(), ( folder + "/" + skeletonName ).STL_String() );
        Ogre::SkeletonManager::getSingleton().remove( mesh->getSkeleton() );
    }
    Ogre::MeshManager::getSingleton().remove( mesh );
    return CORE::FileExists( folder + "/" + name + ".mesh" ) && ( !skinned || CORE::FileExists( folder + "/" + skeletonName ) );
}

/** The weight of the morph target of a name in the applier of the model view, -1 for a name it does not have */
Float32
MorphWeightOf( const CModelView& view, const char* name )
{
    const Int32 index = view.GetMorphApplier().FindWeight( name );
    return index < 0 ? -1.0f : view.GetMorphApplier().GetWeight( (UInt32) index );
}

/** How many pixels two pictures of the same size differ in */
UInt32
CountDifferingPixels( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{
    if ( a.IsNULL() || b.IsNULL() || a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() )
        return 0;
    const UInt8* x = static_cast< const UInt8* >( a->GetDataPtr() );
    const UInt8* y = static_cast< const UInt8* >( b->GetDataPtr() );
    const UInt32 pixels = a->GetWidthInPixels() * a->GetHeightInPixels();
    UInt32 count = 0;
    for ( UInt32 p=0; p<pixels; ++p )
        if ( abs( (Int32) x[ p*4 ] - (Int32) y[ p*4 ] ) + abs( (Int32) x[ p*4+1 ] - (Int32) y[ p*4+1 ] ) + abs( (Int32) x[ p*4+2 ] - (Int32) y[ p*4+2 ] ) > 24 )
            ++count;
    return count;
}

/** The largest angle in degrees between the rotations of two readings */
Float32
LargestTurn( const GUCEF::vector< Ogre::Quaternion >& a, const GUCEF::vector< Ogre::Quaternion >& b )
{
    Float32 largest = 0.0f;
    for ( size_t i=0; i<a.size() && i<b.size(); ++i )
    {
        Float32 dot = fabsf( a[ i ].Dot( b[ i ] ) );
        dot = dot > 1.0f ? 1.0f : dot;
        const Float32 angle = 2.0f * acosf( dot ) * 57.29578f;
        largest = angle > largest ? angle : largest;
    }
    return largest;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestModelClipPlayback( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the Ogre clip of a model plays through gucefANIMATION and animpluginOGRE, scrubbing gives the same pose at the same time, and no selection gives the bind pose back" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_clip" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CModelAnimator& animator = shell.GetModelView().GetAnimator();
        ASSERT_TRUE( animator.IsAttached() && TestGltfSkeletonBoneCount == animator.GetSkeleton()->GetBoneCount() );
        ASSERT_TRUE( !animator.GetSources().empty() && "Wave" == animator.GetSources()[ 0 ].name && CModelAnimator::SOURCEKIND_MODEL_CLIP == animator.GetSources()[ 0 ].kind );
        // the clip of the model starts selected
        ASSERT_TRUE( 0 == animator.GetSelected() && 0 == shell.GetTimeline()->GetSelectedClip() );

        GUCEF::vector< Ogre::Quaternion > bind, halfway, second, again;
        Ogre::Entity* entity = OgreEntityOf( shell.GetModelView() );
        fixture.ShowTime( 0 );
        ReadBoneRotations( entity, bind );
        fixture.ShowTime( 1000 );
        ReadBoneRotations( entity, halfway );
        fixture.ShowTime( 1500 );
        ReadBoneRotations( entity, second );
        fixture.ShowTime( 1000 );
        ReadBoneRotations( entity, again );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: Wave turns a bone by " << LargestTurn( bind, halfway ) << " degrees at 1 s" );
        ASSERT_TRUE( LargestTurn( bind, halfway ) > 5.0f );
        ASSERT_TRUE( LargestTurn( halfway, second ) > 1.0f );
        ASSERT_TRUE( LargestTurn( halfway, again ) < 1.0e-3f );
        ASSERT_TRUE( fabs( animator.GetTime() - 1.0 ) < 1.0e-6 );

        // nothing selected: the bones are Ogre's again, in their bind pose
        CORE::CString problem;
        ASSERT_TRUE( shell.GetAnimation()->Play( "none", problem ) && -1 == animator.GetSelected() );
        fixture.Frames( 1 );
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        for ( unsigned short b=0; b<skeleton->getNumBones(); ++b )
            ASSERT_TRUE( skeleton->getBone( b )->getOrientation().equals( skeleton->getBone( b )->getInitialOrientation(), Ogre::Radian( 1.0e-4f ) ) );
        ASSERT_FALSE( shell.GetAnimation()->Play( "moonwalk", problem ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStageModelJoints( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the joints of a model are read and set in the four spaces through the stage model interface and agree with the bones of the engine, a joint posed by hand moves the skinning matrices of itself and below it, the pose of a clip is applied through the interface, and the joints are given back" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_joints" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CIStageModel& model = shell.GetModelView().GetStageModel();
        const ANIMATION::TSkeletonDefinitionPtr definition = model.GetSkeletonDefinition();
        ASSERT_TRUE( !definition.IsNULL() && TestGltfSkeletonBoneCount == definition->GetBoneCount() );

        // the clips of the model
        GUCEF::vector< ANIMATION::TAnimationClipPtr > clips;
        CORE::CString::StringVector names;
        CORE::CString problem;
        ASSERT_TRUE( model.ImportClips( clips, names, problem ) );
        ASSERT_TRUE( !clips.empty() && clips.size() == names.size() && "Wave" == names[ 0 ] );

        // every joint is read in the four spaces; the bind and the posed pose are the same at rest
        model.UnbindPose( true );
        model.RefreshJoints();
        for ( UInt32 j=0; j<definition->GetBoneCount(); ++j )
        {
            MATH::CTTransform3D< Float32 > posedLocal, posedModel, bindLocal, bindModel;
            ASSERT_TRUE( model.GetJointTransform( j, STAGEJOINTSPACE_POSED_LOCAL, posedLocal ) );
            ASSERT_TRUE( model.GetJointTransform( j, STAGEJOINTSPACE_POSED_MODEL, posedModel ) );
            ASSERT_TRUE( model.GetJointTransform( j, STAGEJOINTSPACE_BIND_LOCAL, bindLocal ) );
            ASSERT_TRUE( model.GetJointTransform( j, STAGEJOINTSPACE_BIND_MODEL, bindModel ) );
            ASSERT_TRUE( fabsf( posedLocal.rotation.Dot( bindLocal.rotation ) ) > 0.9999f );
            ASSERT_TRUE( ( posedModel.position - bindModel.position ).GetLength() < 1.0e-3f );
            // the joint of the definition is the bone of the engine of that name
            const Ogre::Bone* bone = OgreEntityOf( shell.GetModelView() )->getSkeleton()->getBone( definition->GetBone( j ).name.STL_String() );
            ASSERT_TRUE( GUCEF_NULL != bone );
            const Ogre::Vector3 derived = bone->_getDerivedPosition();
            ASSERT_TRUE( fabsf( derived.x - posedModel.position.x ) < 1.0e-3f && fabsf( derived.y - posedModel.position.y ) < 1.0e-3f && fabsf( derived.z - posedModel.position.z ) < 1.0e-3f );
        }

        // a joint with a child, turned in local space, read back, and by the skinning matrices
        UInt32 joint = 0;
        bool found = false;
        for ( UInt32 j=0; j<definition->GetBoneCount() && !found; ++j )
        {
            for ( UInt32 k=0; k<definition->GetBoneCount(); ++k )
            {
                if ( definition->GetBone( k ).parent == (Int32) j )
                {
                    joint = j;
                    found = true;
                    break;
                }
            }
        }
        ASSERT_TRUE( found );
        GUCEF::vector< MATH::CTMatrix4D< Float32 > > rest, turned;
        ASSERT_TRUE( model.GetSkinningMatrices( rest ) && rest.size() == definition->GetBoneCount() );
        MATH::CTTransform3D< Float32 > local;
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_LOCAL, local ) );
        ASSERT_FALSE( model.IsJointPosedByHand( joint ) );
        model.SetJointPosedByHand( joint, true );
        ASSERT_TRUE( model.IsJointPosedByHand( joint ) );
        MATH::CTTransform3D< Float32 > edited = local;
        edited.rotation = MATH::CTQuaternion< Float32 >::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::UnitZ(), MATH::CTRadian< Float32 >( 0.6f ) ) * local.rotation;
        ASSERT_TRUE( model.SetJointTransform( joint, STAGEJOINTSPACE_POSED_LOCAL, edited ) );
        MATH::CTTransform3D< Float32 > readBack;
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_LOCAL, readBack ) );
        ASSERT_TRUE( fabsf( readBack.rotation.Dot( edited.rotation ) ) > 0.9999f );
        ASSERT_TRUE( model.GetSkinningMatrices( turned ) );
        Float32 change = 0.0f;
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<4; ++c )
                change += fabsf( turned[ joint ]( r, c ) - rest[ joint ]( r, c ) );
        ASSERT_TRUE( change > 0.05f );

        // the model space round trip: set what was read
        MATH::CTTransform3D< Float32 > inModel, inModelBack;
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_MODEL, inModel ) );
        ASSERT_TRUE( model.SetJointTransform( joint, STAGEJOINTSPACE_POSED_MODEL, inModel ) );
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_MODEL, inModelBack ) );
        ASSERT_TRUE( ( inModel.position - inModelBack.position ).GetLength() < 1.0e-3f && fabsf( inModel.rotation.Dot( inModelBack.rotation ) ) > 0.9999f );

        // given back: the rest pose again
        model.ResetJoints();
        model.SetJointPosedByHand( joint, false );
        ASSERT_FALSE( model.IsJointPosedByHand( joint ) );
        model.RefreshJoints();
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_LOCAL, readBack ) );
        ASSERT_TRUE( fabsf( readBack.rotation.Dot( local.rotation ) ) > 0.9999f );

        // a pose of the skeleton is applied through the interface and shows on the bones
        ASSERT_TRUE( model.BindPose( problem ) );
        ANIMATION::CPose pose( definition->GetBoneCount() );
        pose.SetRotation( joint, edited.rotation );
        ASSERT_TRUE( model.ApplyPose( pose ) );
        model.RefreshJoints();
        ASSERT_TRUE( model.GetJointTransform( joint, STAGEJOINTSPACE_POSED_LOCAL, readBack ) );
        ASSERT_TRUE( fabsf( readBack.rotation.Dot( edited.rotation ) ) > 0.999f );
        model.UnbindPose( true );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimationPanel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the panel shows what plays, makes a row per graph parameter from its description (slider, check box, trigger button, vector field) and passes the user's changes on as events" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_panel" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 3 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_TRUE( GUCEF_NULL != animation && animation->IsPanelShown() );
        CAnimationPanelForm* panel = animation->GetPanel();
        ASSERT_TRUE( GUCEF_NULL != panel && 0 == panel->GetParameterRowCount() );

        ANIMATION::CAnimationParameterBlock block;
        ANIMATION::CAnimationParameterBlock::SParameterInfo info;
        info.name = "speed"; info.type = ANIMATION::ANIMATIONPARAMETERTYPE_FLOAT; info.hasRange = true; info.minimum = 0.0f; info.maximum = 3.0f;
        block.AddParameter( info );
        info.name = "grounded"; info.type = ANIMATION::ANIMATIONPARAMETERTYPE_BOOL; info.hasRange = false;
        block.AddParameter( info );
        info.name = "jump"; info.type = ANIMATION::ANIMATIONPARAMETERTYPE_TRIGGER;
        block.AddParameter( info );
        info.name = "lookTarget"; info.type = ANIMATION::ANIMATIONPARAMETERTYPE_VECTOR3;
        block.AddParameter( info );
        panel->SetParameters( &block );
        ASSERT_TRUE( 4 == panel->GetParameterRowCount() );

        CEventCounter changed( panel, CAnimationPanelForm::ParameterChangedEvent );
        CEventCounter triggered( panel, CAnimationPanelForm::TriggerPressedEvent );
        ASSERT_TRUE( panel->SetParameterValue( "speed", "2" ) && 1 == changed.count && changed.lastText.HasSubstr( "speed=2" ) == 0 );
        ASSERT_TRUE( panel->SetParameterValue( "grounded", "off" ) && 2 == changed.count && "grounded=off" == changed.lastText );
        ASSERT_TRUE( panel->SetParameterValue( "jump", CORE::CString::Empty ) && 1 == triggered.count && "jump" == triggered.lastText );
        // a vector field passes on three numbers only
        ASSERT_TRUE( panel->SetParameterValue( "lookTarget", "1 2" ) && 2 == changed.count );
        ASSERT_TRUE( panel->SetParameterValue( "lookTarget", "1 2 3" ) && 3 == changed.count && "lookTarget=1 2 3" == changed.lastText );
        ASSERT_FALSE( panel->SetParameterValue( "nothing", "1" ) );

        // the shown values follow the block without events
        block.SetFloat( 0, 1.5f );
        panel->ShowValues( block );
        ASSERT_TRUE( 3 == changed.count );
        DumpPicture( fixture.Frames( 2 ), "anim_panel_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRigMappingForm( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the rig mapping form lists the roles of the mapping, adds a profile, gives a chain role its bones and clears them, and the animator lists procedural motion for the mapped chain" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_map" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CORE::CString problem;
        ASSERT_TRUE( animation->OpenMappingForm( problem ) && animation->IsMappingFormShown() );
        CRigMappingForm* form = animation->GetMappingForm();
        CORE::CString vfsPath, location;
        ASSERT_TRUE( animation->GetMappingDocument( vfsPath, location ) && vfsPath.EndsWith( ".rigmap.json" ) );

        // a custom profile with a chain: the tail of a creature of three bones
        CEventCounter changed( form, CRigMappingForm::MappingChangedEvent );
        if ( GUCEF_NULL == form->GetMapping().FindBinding( "serpent" ) )
            ASSERT_TRUE( form->AddProfile( "serpent", CORE::CString::Empty, problem ) );
        ASSERT_FALSE( form->AddProfile( "serpent", CORE::CString::Empty, problem ) );
        ASSERT_FALSE( form->AddProfile( "dragon", CORE::CString::Empty, problem ) );
        ASSERT_TRUE( form->SetRoleBone( "serpent.Body", "Bone0..Bone1", problem ) );
        CORE::CString::StringVector bones;
        ASSERT_TRUE( form->GetMapping().GetBonesOfRole( "serpent", "Body", bones ) && 2 == bones.size() && "Bone0" == bones[ 0 ] && "Bone1" == bones[ 1 ] );
        ASSERT_FALSE( form->SetRoleBone( "serpent.Body", "Bone1..Bone0", problem ) );
        ASSERT_FALSE( form->SetRoleBone( "serpent.Nothing", "Bone0", problem ) );
        CORE::CString::StringVector rows;
        form->GetRows( rows );
        bool listed = false;
        for ( size_t r=0; r<rows.size(); ++r )
            listed = listed || ( rows[ r ].HasSubstr( "serpent.Body" ) == 0 && rows[ r ].HasSubstr( "Bone0 .. Bone1" ) > 0 );
        ASSERT_TRUE( listed );
        ASSERT_TRUE( changed.count >= 1 );
        ASSERT_TRUE( form->SelectRole( "serpent.Body" ) );
        ASSERT_TRUE( form->SetRoleBone( "serpent.Body", CORE::CString::Empty, problem ) );
        ASSERT_FALSE( form->GetMapping().GetBonesOfRole( "serpent", "Body", bones ) && !bones.empty() );
        animation->CloseMappingForm();
        ASSERT_FALSE( animation->IsMappingFormShown() );
        DumpPicture( fixture.Frames( 2 ), "anim_mapping_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestClipLibrary( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the placeholder clips are written to the library folder, the browser filters them by profile, tag and words, and a humanoid clip is refused on a skeleton without a humanoid mapping" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_library" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CORE::CString problem;
        CORE::CString::StringVector written;
        ASSERT_TRUE( animation->WritePlaceholders( CORE::CString::Empty, written, problem ) );
        ASSERT_TRUE( ANIMATION::CHumanoidPlaceholderClips::GetMotionCount() == written.size() );
        ASSERT_TRUE( ANIMATION::CHumanoidPlaceholderClips::GetMotionCount() == animation->GetLibrary().GetClipCount() );
        ASSERT_TRUE( animation->OpenLibraryForm( problem ) && animation->IsLibraryFormShown() );
        CClipLibraryForm* form = animation->GetLibraryForm();
        form->SetFilter( "humanoid", "humanoid/combat", CORE::CString::Empty );
        ASSERT_TRUE( 3 == form->GetShownClips().size() );
        form->SetFilter( "humanoid", CORE::CString::Empty, "wave" );
        ASSERT_TRUE( 1 == form->GetShownClips().size() && form->GetShownClips()[ 0 ]->info.name.HasSubstr( "wave" ) == 0 );
        form->SetFilter( "quadruped", CORE::CString::Empty, CORE::CString::Empty );
        ASSERT_TRUE( form->GetShownClips().empty() );
        form->SetFilter( CORE::CString::Empty, CORE::CString::Empty, "placeholder" );
        ASSERT_TRUE( ANIMATION::CHumanoidPlaceholderClips::GetMotionCount() == form->GetShownClips().size() );
        ASSERT_TRUE( form->SelectClip( "jump" ) && form->GetSelectedPath().EndsWith( "jump.gucanim" ) );
        // the test model has no humanoid: the clip is refused with the reason
        ASSERT_FALSE( animation->PreviewLibraryClip( form->GetSelectedPath(), problem ) );
        ASSERT_TRUE( problem.HasSubstr( "humanoid" ) >= 0 );
        DumpPicture( fixture.Frames( 2 ), "anim_library_" + CORE::CString( GetTestRenderer() ) );
        animation->CloseLibraryForm();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestClipAuthoring( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: a clip is authored on the model: new clip, keys of all bones and of a joint posed by hand, playback between the keys, undo and redo, keys selected, moved, eased and deleted on the key tracks of the time line, events, settings, copy and paste of a pose, save into the clip library, preview from there, and the question about unsaved changes" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_author" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CModelAnimator& animator = shell.GetModelView().GetAnimator();
        CClipAuthoring& authoring = animation->GetAuthoring();
        GUI::CTimelineForm* timeline = shell.GetTimeline();
        CORE::CString problem;

        // a new clip plays paused at its start, with its panel and its (empty) key tracks
        const UInt32 plainHeight = timeline->GetPreferredHeight();
        ASSERT_TRUE( animation->NewClip( "raise", 1.0f, problem ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( authoring.IsOpen() && !authoring.IsModified() && animation->IsAuthoringFormShown() );
        ASSERT_TRUE( animator.GetAuthoredIndex() >= 0 && animator.GetSelected() == animator.GetAuthoredIndex() );
        ASSERT_TRUE( timeline->AreKeyTracksShown() && timeline->GetKeyTracks().empty() && timeline->GetPreferredHeight() > plainHeight );
        ASSERT_TRUE( 1000 == timeline->GetClipLength() );

        // all bones keyed at the start
        ASSERT_TRUE( animation->KeyPose( true, CORE::CString::StringVector(), problem ) );
        ASSERT_TRUE( authoring.IsModified() && 1 == KeyCount( authoring, "Bone1" ) && TestGltfSkeletonBoneCount <= timeline->GetKeyTracks().size() );

        // a joint posed by hand (as the gizmo of joint edit Pose turns the bone of the display; this application has no glTF
        // importer of the converter for the joint edit) and keyed by name
        fixture.ShowTime( 1000 );
        Ogre::Entity* posed = OgreEntityOf( shell.GetModelView() );
        posed->getSkeleton()->getBone( "Bone1" )->rotate( Ogre::Vector3::UNIT_Z, Ogre::Degree( 40.0f ) );
        CORE::CString::StringVector bone1Only( 1, "Bone1" );
        ASSERT_TRUE( animation->KeyPose( false, bone1Only, problem ) );
        ASSERT_TRUE( 2 == KeyCount( authoring, "Bone1" ) && 1 == KeyCount( authoring, "Bone0" ) );
        ASSERT_FALSE( animation->KeyPose( false, CORE::CString::StringVector( 1, "NoSuchBone" ), problem ) );

        // played back: halfway the joint is turned about halfway
        Ogre::Entity* entity = OgreEntityOf( shell.GetModelView() );
        fixture.ShowTime( 1000 );
        const Float32 full = BoneTurn( entity, "Bone1" );
        fixture.ShowTime( 500 );
        const Float32 half = BoneTurn( entity, "Bone1" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: the authored clip turns Bone1 by " << half << " degrees at 0.5 s and " << full << " at 1 s" );
        ASSERT_TRUE( full > 35.0f && full < 45.0f && half > 15.0f && half < 25.0f );

        // undo and redo
        ASSERT_TRUE( animation->UndoClip() && 1 == KeyCount( authoring, "Bone1" ) );
        ASSERT_TRUE( animation->RedoClip() && 2 == KeyCount( authoring, "Bone1" ) );

        // the key tracks of the time line: select, move, ease, delete
        ASSERT_TRUE( 1 == animation->SelectKeys( 1.0f, 1.0f, "Bone1" ) );
        ASSERT_TRUE( animation->MoveSelectedKeys( -0.25f, problem ) );
        const Int32 bone1 = authoring.GetEditor().FindTrack( "Bone1", ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION );
        ASSERT_TRUE( bone1 >= 0 && fabsf( authoring.GetEditor().GetTrack( (UInt32) bone1 ).keys[ 1 ].time - 0.75f ) < 1.0e-3f );
        ASSERT_TRUE( 1 == animation->SelectKeys( 0.0f, 0.0f, "Bone1" ) );
        ASSERT_TRUE( animation->EaseSelectedKeys( "EaseInOutQuad", problem ) );
        ASSERT_TRUE( ANIMATION::ANIMATIONTRACKENCODING_KEYED_CUBIC == authoring.GetEditor().GetTrack( (UInt32) bone1 ).interpolation );
        ASSERT_FALSE( animation->EaseSelectedKeys( "Wobble", problem ) );
        ASSERT_TRUE( animation->SelectKeys( 0.0f, 0.0f, "Bone0" ) >= 1 );
        ASSERT_TRUE( animation->DeleteSelectedKeys( problem ) && KeyCount( authoring, "Bone0" ) <= 0 );

        // an event, the settings, copy and paste of a pose
        fixture.ShowTime( 500 );
        ASSERT_TRUE( animation->AddEvent( "raised", problem ) && 1 == authoring.GetEditor().GetEvents().size() );
        ASSERT_TRUE( "Events" == timeline->GetKeyTracks().back().name );
        CORE::CString::StringVector tags;
        tags.push_back( "emote/raise" );
        ASSERT_TRUE( animation->SetClipSettings( "raise_bone", 1.5f, true, tags, problem ) );
        fixture.Frames( 1 );
        ASSERT_TRUE( 1500 == timeline->GetClipLength() && animator.GetSources()[ animator.GetAuthoredIndex() ].name.HasSubstr( "raise_bone" ) >= 0 );
        fixture.ShowTime( 750 );
        ASSERT_TRUE( animation->CopyPose( problem ) );
        fixture.ShowTime( 1500 );
        ASSERT_TRUE( animation->PastePose( problem ) && 3 == KeyCount( authoring, "Bone1" ) );
        ASSERT_FALSE( animation->SetClipSettings( "raise_bone", 1.0f, true, tags, problem ) );     // keys lie after 1 s
        DumpPicture( fixture.Frames( 2 ), "anim_authoring_" + CORE::CString( GetTestRenderer() ) );

        // the panel's buttons are the same actions
        CClipAuthoringForm* form = animation->GetAuthoringForm();
        const Int32 keysBefore = KeyCount( authoring, "Bone1" );
        ASSERT_TRUE( form->Press( "Undo" ) && keysBefore - 1 == KeyCount( authoring, "Bone1" ) );
        ASSERT_TRUE( form->Press( "Redo" ) && keysBefore == KeyCount( authoring, "Bone1" ) );

        // saved into the clip library: found there, and it plays from there
        CORE::CString::StringVector written;
        ASSERT_TRUE( animation->SaveClip( written, problem ) && !written.empty() && !authoring.IsModified() );
        ANIMATION::TAnimationClipLibraryEntryPtr entry;
        ASSERT_TRUE( animation->GetLibrary().TryGetClip( written[ 0 ], entry ) && "raise_bone" == entry->info.name && entry->info.loop );
        ASSERT_TRUE( animation->PreviewLibraryClip( written[ 0 ], problem ) );
        ASSERT_TRUE( animator.GetSources()[ animator.GetSelected() ].kind == CModelAnimator::SOURCEKIND_LIBRARY_CLIP );
        timeline->Pause();

        // unsaved changes are asked about before another model opens or the workbench quits
        ASSERT_TRUE( animation->Play( animator.GetSources()[ animator.GetAuthoredIndex() ].name, problem ) );
        ASSERT_TRUE( animation->KeyPose( true, CORE::CString::StringVector(), problem ) && authoring.IsModified() );
        ASSERT_FALSE( shell.RequestQuit() );
        ASSERT_TRUE( animation->AskToSaveClip( AnimPath( "model.gltf" ), false ) );
        animation->CloseClip();
        fixture.Frames( 1 );
        ASSERT_TRUE( !authoring.IsOpen() && animator.GetAuthoredIndex() < 0 && !timeline->AreKeyTracksShown() );
        ASSERT_FALSE( animation->AskToSaveClip( AnimPath( "model.gltf" ), false ) );

        // a copy of a clip of the model
        ASSERT_TRUE( animation->EditCopyOfSource( "Wave", CORE::CString::Empty, problem ) );
        ASSERT_TRUE( authoring.IsOpen() && authoring.IsModified() && authoring.GetEditor().GetInfo().name.HasSubstr( "copy" ) > 0 && authoring.GetEditor().GetTrackCount() > 0 );
        animation->CloseClip();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMorphClipPlayback( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph weights: a mesh with poses and no skeleton lists its pose animations as clips, the time line sets the weights of the poses from the selected one (Blink at 250 ms is 0.25, at 1000 ms 1), no selection gives the rest shape, and the weights can be set by hand" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "anim_morph" );
        ASSERT_TRUE( WriteMorphProp( dir ) );
        CAnimationFixture fixture( "anim_morph", dir );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "morph.mesh" ) ) );
        fixture.Frames( 3 );
        CModelView& view = shell.GetModelView();
        ASSERT_TRUE( view.IsLoaded() && !view.GetAnimator().IsAttached() );
        ASSERT_TRUE( view.HasMorphWeights() && view.HasMorphClips() && view.GetMorphApplier().IsAttached() );
        ASSERT_TRUE( 2 == view.GetMorphApplier().GetWeightCount() );
        // the animation the applier made for itself is not a clip
        ASSERT_TRUE( 2 == view.GetClips().size() );
        ASSERT_TRUE( "Blink" == view.GetClips()[ 0 ].name && 1000 == view.GetClips()[ 0 ].lengthInMs );
        ASSERT_TRUE( "Smile" == view.GetClips()[ 1 ].name && 2000 == view.GetClips()[ 1 ].lengthInMs );
        // the first clip starts selected on the time line, at its start
        ASSERT_TRUE( 0 == shell.GetTimeline()->GetSelectedClip() && 0 == view.GetSelectedClip() );
        ASSERT_TRUE( view.IsMorphClipActive() );

        fixture.ShowTime( 250 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Blink" ) - 0.25f ) < 1.0e-4f && 0.0f == MorphWeightOf( view, "Smile" ) );
        fixture.ShowTime( 1000 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Blink" ) - 1.0f ) < 1.0e-4f && 0.0f == MorphWeightOf( view, "Smile" ) );

        // the other clip takes the other weight, and the first goes back to the rest
        shell.GetTimeline()->SelectClip( 1 );
        fixture.ShowTime( 1000 );
        ASSERT_TRUE( 1 == view.GetSelectedClip() );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 0.5f ) < 1.0e-4f && 0.0f == MorphWeightOf( view, "Blink" ) );

        // no clip: every weight 0
        shell.GetTimeline()->SelectClip( -1 );
        fixture.Frames( 1 );
        ASSERT_TRUE( -1 == view.GetSelectedClip() && !view.IsMorphClipActive() );
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Smile" ) && 0.0f == MorphWeightOf( view, "Blink" ) );

        // by hand
        ASSERT_TRUE( view.SetMorphWeight( "Smile", 0.7f ) && fabsf( MorphWeightOf( view, "Smile" ) - 0.7f ) < 1.0e-6f );
        ASSERT_TRUE( view.SetMorphWeight( (UInt32) view.GetMorphApplier().FindWeight( "Blink" ), 0.4f ) && fabsf( MorphWeightOf( view, "Blink" ) - 0.4f ) < 1.0e-6f );
        ASSERT_FALSE( view.SetMorphWeight( "Frown", 1.0f ) );
        ASSERT_FALSE( view.SetMorphWeight( 7, 1.0f ) );
        view.ResetMorphWeights();
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Smile" ) && 0.0f == MorphWeightOf( view, "Blink" ) );

        // the mesh has its animation of the applier while shown, and not after
        Ogre::MeshPtr mesh = COgreStageModel::From( &view.GetStageModel() )->GetMesh();
        ASSERT_TRUE( mesh->hasAnimation( ANIMPLUGINOGRE::COgreMorphWeightApplier::ManualAnimationName ) );
        shell.CloseAsset();
        fixture.Frames( 2 );
        ASSERT_FALSE( view.HasMorphWeights() || view.HasMorphClips() );
        ASSERT_FALSE( mesh->hasAnimation( ANIMPLUGINOGRE::COgreMorphWeightApplier::ManualAnimationName ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph weights: the weights show on the mesh: the picture of Blink at 0 ms, 500 ms and 1000 ms and of Smile at 2000 ms differ from each other and from the rest shape" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "anim_morph_pictures" );
        ASSERT_TRUE( WriteMorphProp( dir ) );
        CAnimationFixture fixture( "anim_morph_pictures", dir );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "morph.mesh" ) ) );
        fixture.Frames( 3 );
        CModelView& view = shell.GetModelView();
        ASSERT_TRUE( view.HasMorphClips() );

        fixture.ShowTime( 0 );
        const IMAGE::TPixelMapPtr rest = fixture.Frames( 3 );
        fixture.ShowTime( 500 );
        const IMAGE::TPixelMapPtr half = fixture.Frames( 3 );
        fixture.ShowTime( 1000 );
        const IMAGE::TPixelMapPtr blinked = fixture.Frames( 3 );
        shell.GetTimeline()->SelectClip( 1 );
        fixture.ShowTime( 2000 );
        const IMAGE::TPixelMapPtr smiled = fixture.Frames( 3 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 1.0f ) < 1.0e-4f );
        const UInt32 restToHalf = CountDifferingPixels( rest, half );
        const UInt32 halfToFull = CountDifferingPixels( half, blinked );
        const UInt32 restToSmile = CountDifferingPixels( rest, smiled );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: morph pictures differ by " << restToHalf << " (rest to Blink 0.5), " << halfToFull << " (0.5 to 1) and " << restToSmile << " (rest to Smile) pixels" );
        ASSERT_TRUE( restToHalf > 100 && halfToFull > 100 && restToSmile > 100 );
        DumpPicture( rest, "morph_rest_" + CORE::CString( GetTestRenderer() ) );
        DumpPicture( half, "morph_blink_0_5_" + CORE::CString( GetTestRenderer() ) );
        DumpPicture( blinked, "morph_blink_1_" + CORE::CString( GetTestRenderer() ) );
        DumpPicture( smiled, "morph_smile_1_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph weights: a model with a skeleton and poses plays the scalar tracks of an asset clip on the weights of its poses, matching the part of the track name after the slash, and a clip without them leaves the weights alone" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "anim_morph_skin" );
        ASSERT_TRUE( WriteMorphProp( dir, true ) );
        CAnimationFixture fixture( "anim_morph_skin", dir );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "morphskin.mesh" ) ) );
        fixture.Frames( 3 );
        CModelView& view = shell.GetModelView();
        CModelAnimator& animator = view.GetAnimator();
        ASSERT_TRUE( animator.IsAttached() && view.HasMorphWeights() && !view.HasMorphClips() );

        // the clip of an asset: a key of the bone, and the weight Smile from 0 to 1 over two seconds, named as a binder names it
        ANIMATION::CAnimationClip* clip = GUCEF_NEW ANIMATION::CAnimationClip();
        clip->GetInfo().name = "Face";
        clip->GetInfo().duration = 2.0f;
        clip->GetInfo().loop = false;
        ANIMATION::CRotationTrack rotation;
        ASSERT_TRUE( rotation.SetConstant( MATH::TFloat32Quaternion::Identity() ) );
        ASSERT_TRUE( clip->AddRotationTrack( "root", rotation ) );
        ANIMATION::CScalarTrack smile;
        const Float32 times[ 2 ] = { 0.0f, 2.0f };
        const Float32 values[ 2 ] = { 0.0f, 1.0f };
        ASSERT_TRUE( smile.SetKeyedLinear( times, values, 2 ) );
        ASSERT_TRUE( clip->AddScalarTrack( "Face/Smile", smile ) );
        CModelAnimator::TSourceVector clips;
        CModelAnimator::SSource source;
        source.name = "Face";
        CORE::CTSharedPtr< ANIMATION::CAnimationClip, MT::CMutex > owned( clip );
        source.clip = ANIMATION::TAnimationClipPtr( owned );
        clips.push_back( source );
        animator.SetAssetClips( clips );
        view.RefreshClips();
        const Int32 index = animator.FindSource( "Face" );
        ASSERT_TRUE( index >= 0 && index < (Int32) view.GetClips().size() );
        ASSERT_TRUE( view.SelectClip( index ) );

        view.SetClipTime( 1000 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 0.5f ) < 1.0e-4f && 0.0f == MorphWeightOf( view, "Blink" ) );
        ASSERT_TRUE( view.IsMorphClipActive() );
        CORE::CString::StringVector names;
        GUCEF::vector< Float32 > weights;
        ASSERT_TRUE( animator.GetMorphWeights( names, weights ) && 1 == names.size() && "Face/Smile" == names[ 0 ] && fabsf( weights[ 0 ] - 0.5f ) < 1.0e-4f );
        view.SetClipTime( 2000 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 1.0f ) < 1.0e-4f );
        // the clip does not loop: after its end the last value stays
        view.SetClipTime( 3000 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 1.0f ) < 1.0e-4f );

        // a weight that was set by hand is the clip's again at its next time; no clip is the rest shape
        ASSERT_TRUE( view.SetMorphWeight( "Blink", 0.9f ) );
        view.SetClipTime( 500 );
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Blink" ) && fabsf( MorphWeightOf( view, "Smile" ) - 0.25f ) < 1.0e-4f );
        ASSERT_TRUE( view.SelectClip( -1 ) );
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Smile" ) && !view.IsMorphClipActive() );
        ASSERT_FALSE( animator.GetMorphWeights( names, weights ) || !names.empty() || !weights.empty() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMorphWeightsForm( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Morph weights: the form opens from the animation panel with a slider per morph target, a slider sets the weight of the model with one event, Reset puts the rest shape back, the extended range allows -1 to 2, the sliders are disabled while a clip plays and Close hides it" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "anim_morph_form" );
        ASSERT_TRUE( WriteMorphProp( dir ) );
        CAnimationFixture fixture( "anim_morph_form", dir );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "morph.mesh" ) ) );
        fixture.Frames( 3 );
        CModelView& view = shell.GetModelView();
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_TRUE( GUCEF_NULL != animation && view.HasMorphWeights() );
        ASSERT_FALSE( animation->IsMorphWeightsFormShown() );

        // the animation panel is there for a model without a skeleton that has morph targets, and has the button
        ASSERT_TRUE( animation->IsPanelShown() );
        CAnimationPanelForm* panel = animation->GetPanel();
        CEventCounter requested( panel, CAnimationPanelForm::ActionRequestedEvent );
        ASSERT_TRUE( panel->Press( "MorphWeights" ) && 1 == requested.count && "morph" == requested.lastText );
        fixture.Frames( 2 );
        CMorphWeightsForm* form = animation->GetMorphWeightsForm();
        ASSERT_TRUE( GUCEF_NULL != form && animation->IsMorphWeightsFormShown() );
        ASSERT_TRUE( 2 == form->GetRowCount() && "Smile" == form->GetRowName( 0 ) && "Blink" == form->GetRowName( 1 ) );

        // a clip is selected at its start: pause, then the sliders are for the hand
        shell.GetTimeline()->Pause();
        fixture.Frames( 2 );
        ASSERT_TRUE( form->IsEditable() && form->IsRowEnabled( 0 ) && form->IsRowEnabled( 1 ) );

        CEventCounter changed( form, CMorphWeightsForm::WeightChangedEvent );
        ASSERT_TRUE( form->SetWeightValue( "Smile", 0.6f ) );
        ASSERT_TRUE( 1 == changed.count && changed.lastText.HasSubstr( "Smile=0.6" ) == 0 );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Smile" ) - 0.6f ) < 1.0e-4f && 0.0f == MorphWeightOf( view, "Blink" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( fabsf( form->GetRowValue( 0 ) - 0.6f ) < 1.0e-4f );
        ASSERT_TRUE( form->GetRowText( 0 ).HasSubstr( "Smile 0.6" ) == 0 );
        ASSERT_FALSE( form->SetWeightValue( "Frown", 0.5f ) );
        ASSERT_TRUE( 1 == changed.count );
        // the range of the sliders stops a weight at 1
        ASSERT_TRUE( form->SetWeightValue( "Blink", 1.5f ) );
        ASSERT_TRUE( fabsf( MorphWeightOf( view, "Blink" ) - 1.0f ) < 1.0e-4f );

        // the extended range
        form->SetExtendedRange( true );
        ASSERT_TRUE( form->IsExtendedRange() );
        ASSERT_TRUE( form->SetWeightValue( "Blink", 1.5f ) && fabsf( MorphWeightOf( view, "Blink" ) - 1.5f ) < 1.0e-4f );
        ASSERT_TRUE( form->SetWeightValue( "Smile", -0.5f ) && fabsf( MorphWeightOf( view, "Smile" ) + 0.5f ) < 1.0e-4f );
        fixture.Frames( 2 );
        ASSERT_TRUE( fabsf( form->GetRowValue( 0 ) + 0.5f ) < 1.0e-4f && fabsf( form->GetRowValue( 1 ) - 1.5f ) < 1.0e-4f );
        // the narrow range again brings the weights it leaves out to its ends, and the model follows
        const UInt32 before = changed.count;
        form->SetExtendedRange( false );
        ASSERT_TRUE( before + 2 == changed.count );
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Smile" ) && fabsf( MorphWeightOf( view, "Blink" ) - 1.0f ) < 1.0e-4f );

        // Reset
        CEventCounter reset( form, CMorphWeightsForm::ResetRequestedEvent );
        ASSERT_TRUE( form->Press( "Reset" ) && 1 == reset.count );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0.0f == MorphWeightOf( view, "Smile" ) && 0.0f == MorphWeightOf( view, "Blink" ) );
        ASSERT_TRUE( 0.0f == form->GetRowValue( 0 ) && 0.0f == form->GetRowValue( 1 ) );

        // a clip that plays sets the weights: the form follows it and is not for the hand
        shell.GetTimeline()->SelectClip( 0 );
        shell.GetTimeline()->SetLooping( true );
        shell.GetTimeline()->Play();
        for ( UInt32 i=0; i<20 && form->IsEditable(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 10 );
        }
        ASSERT_FALSE( form->IsEditable() || form->IsRowEnabled( 0 ) );
        ASSERT_FALSE( form->SetWeightValue( "Smile", 0.5f ) );
        ASSERT_FALSE( form->Press( "Reset" ) );
        ASSERT_TRUE( form->GetStatus().HasSubstr( "pause" ) >= 0 );
        shell.GetTimeline()->Pause();
        fixture.Frames( 2 );
        ASSERT_TRUE( form->IsEditable() && form->IsRowEnabled( 1 ) );
        // the clip at the time it stopped is what the form shows
        ASSERT_TRUE( fabsf( form->GetRowValue( 1 ) - MorphWeightOf( view, "Blink" ) ) < 1.0e-4f );

        // another form takes the place; Close hides it
        CORE::CString problem;
        ASSERT_TRUE( animation->OpenLibraryForm( problem ) && !animation->IsMorphWeightsFormShown() );
        ASSERT_TRUE( animation->OpenMorphWeightsForm( problem ) && animation->IsMorphWeightsFormShown() && !animation->IsLibraryFormShown() );
        CEventCounter closed( form, CMorphWeightsForm::CloseRequestedEvent );
        ASSERT_TRUE( form->Press( "Close" ) && 1 == closed.count );
        ASSERT_FALSE( animation->IsMorphWeightsFormShown() );

        // layout of the form and of the panel with its button
        ASSERT_TRUE( animation->OpenMorphWeightsForm( problem ) );
        ASSERT_TRUE( 0 == LintForm( fixture, form, "morph weights" ) );
        ASSERT_TRUE( 0 == LintForm( fixture, panel, "animation panel with morph weights" ) );
        DumpPicture( fixture.Frames( 2 ), "morph_form_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph weights: a model with a skeleton and no poses has the Morph weights button disabled and its form does not open" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_morph_none" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 3 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        ASSERT_FALSE( shell.GetModelView().HasMorphWeights() || shell.GetModelView().HasMorphClips() );
        ASSERT_FALSE( animation->GetPanel()->Press( "MorphWeights" ) );
        CORE::CString problem;
        ASSERT_FALSE( animation->OpenMorphWeightsForm( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        // the clips of its skeleton are as they were
        ASSERT_TRUE( !shell.GetModelView().GetClips().empty() && "Wave" == shell.GetModelView().GetClips()[ 0 ].name );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimationFormsLint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: the animation panel, the rig mapping form, the clip library and the clip authoring panel have no layout lint findings of the severities warning and error from 1000 x 700 to 3440 x 1440" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAnimationFixture fixture( "anim_lint" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CORE::CString problem;
        CORE::CString::StringVector written;
        ASSERT_TRUE( animation->WritePlaceholders( CORE::CString::Empty, written, problem ) );

        ASSERT_TRUE( animation->IsPanelShown() );
        ASSERT_TRUE( 0 == LintForm( fixture, animation->GetPanel(), "animation panel" ) );
        ASSERT_TRUE( animation->OpenMappingForm( problem ) );
        ASSERT_TRUE( 0 == LintForm( fixture, animation->GetMappingForm(), "rig mapping" ) );
        ASSERT_TRUE( animation->OpenLibraryForm( problem ) );
        ASSERT_TRUE( 0 == LintForm( fixture, animation->GetLibraryForm(), "clip library" ) );
        ASSERT_TRUE( animation->NewClip( "lint", 1.0f, problem ) && animation->KeyPose( true, CORE::CString::StringVector(), problem ) );
        ASSERT_TRUE( animation->IsAuthoringFormShown() && !animation->IsLibraryFormShown() );
        ASSERT_TRUE( 0 == LintForm( fixture, animation->GetAuthoringForm(), "clip authoring" ) );
        ASSERT_TRUE( 0 == LintForm( fixture, shell.GetTimeline(), "time line with key tracks" ) );
        animation->CloseClip();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchAnimationTests( void )
{GUCEF_TRACE;

    TestModelClipPlayback();
    TestStageModelJoints();
    TestAnimationPanel();
    TestMorphClipPlayback();
    TestMorphWeightsForm();
    TestRigMappingForm();
    TestClipLibrary();
    TestClipAuthoring();
    TestAnimationFormsLint();
}

/*-------------------------------------------------------------------------*/
