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

#ifndef GUCEF_TESTFW_H
#include "gucef_test_framework.h"
#define GUCEF_TESTFW_H
#endif /* GUCEF_TESTFW_H ? */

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
        capture = GUCEF_NEW CAssetCapture( window );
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
        Ogre::Entity* entity = shell.GetModelView().GetEntity();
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
TestSirchan( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation (real data, GUCEF_TEST_SIRCHAN_GLB): the rigged Sirchan maps as a humanoid with a serpent tail; the serpent graph slithers the tail with a humanoid placeholder clip on the upper body; the mapping is saved for the converter" )
    try
    {
        const char* glb = getenv( "GUCEF_TEST_SIRCHAN_GLB" );
        if ( GUCEF_NULL == glb || '\0' == *glb || !CORE::FileExists( glb ) )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_SIRCHAN_GLB does not name the rigged Sirchan glTF" );
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString file = glb;
        CAnimationFixture fixture( "anim_sirchan", CORE::StripFilename( file ) );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AnimPath( CORE::ExtractFilename( file ) ) ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        fixture.Frames( 2 );
        CModelAnimator& animator = shell.GetModelView().GetAnimator();
        ASSERT_TRUE( animator.IsAttached() && !animator.GetMapping().IsNULL() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: Sirchan mapping " << animator.DescribeMapping() );
        CORE::CString::StringVector tail;
        ASSERT_TRUE( animator.GetMapping()->GetBonesOfRole( "serpent", "Body", tail ) && tail.size() >= 6 );
        ASSERT_TRUE( GUCEF_NULL != animator.GetMapping()->FindBinding( "humanoid" ) );

        CWorkbenchAnimation* animation = shell.GetAnimation();
        CORE::CString problem;
        ASSERT_TRUE( animation->Play( "Graph: serpent-humanoid", problem ) );
        ASSERT_TRUE( animator.HasLayerClip() && animator.SetLayerClip( "wave", problem ) );
        Ogre::Entity* entity = shell.GetModelView().GetEntity();
        GUCEF::vector< Ogre::Quaternion > early, later;
        fixture.ShowTime( 500 );
        ReadBoneRotations( entity, early );
        fixture.ShowTime( 1400 );
        ReadBoneRotations( entity, later );
        Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        const unsigned short tailBone = skeleton->getBone( tail[ tail.size() / 2 ].STL_String() )->getHandle();
        GUCEF::vector< Ogre::Quaternion > a( 1, early[ tailBone ] ), b( 1, later[ tailBone ] );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: the tail bone " << tail[ tail.size() / 2 ] << " turns by " << LargestTurn( a, b ) << " degrees from 0.5 s to 1.4 s" );
        ASSERT_TRUE( LargestTurn( a, b ) > 2.0f );
        CORE::CString::StringVector arm;
        ASSERT_TRUE( animator.GetMapping()->GetBonesOfRole( "humanoid", "RightUpperArm", arm ) && !arm.empty() );
        const unsigned short armBone = skeleton->getBone( arm[ 0 ].STL_String() )->getHandle();
        GUCEF::vector< Ogre::Quaternion > c( 1, later[ armBone ] ), d( 1, skeleton->getBone( armBone )->getInitialOrientation() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: the right upper arm " << arm[ 0 ] << " is turned by " << LargestTurn( c, d ) << " degrees from its bind pose by the wave" );
        ASSERT_TRUE( LargestTurn( c, d ) > 20.0f );
        DumpPicture( fixture.Frames( 1 ), "anim_sirchan_" + CORE::CString( GetTestRenderer() ) );

        // the mapping file for the converter, named after the hash of the converter's skeleton
        CORE::CString vfsPath, location;
        ASSERT_TRUE( animation->GetMappingDocument( vfsPath, location ) );
        ASSERT_TRUE( animation->SaveMapping( problem ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        // the skeleton of the converter needs its glTF importer, a plugin this test application may not load
        GUCEF::vector< ASSETCONVERTER::TAssetImporterPtr > importers;
        ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetImporters( importers );
        bool gltf = false;
        for ( size_t i=0; i<importers.size(); ++i )
            gltf = gltf || "gltf" == importers[ i ]->GetName();
        if ( gltf )
        {
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: the mapping was saved to " << location );
        }
        else
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: no glTF importer of the converter is loaded: the save of the mapping is checked in the workbench" );

        // authored on the model: a two-key arm raise with a tail curl, saved as a role space clip per profile, played back from the library
        animation->Play( "none", problem );
        ASSERT_TRUE( animation->NewClip( "arm_raise_tail_curl", 1.0f, problem ) );
        ASSERT_TRUE( animation->KeyPose( true, CORE::CString::StringVector(), problem ) );
        fixture.ShowTime( 1000 );
        entity = shell.GetModelView().GetEntity();
        skeleton = entity->getSkeleton();
        CORE::CString::StringVector raised;
        skeleton->getBone( arm[ 0 ].STL_String() )->rotate( Ogre::Vector3::UNIT_X, Ogre::Degree( -70.0f ) );
        raised.push_back( arm[ 0 ] );
        for ( size_t t=tail.size() / 3; t<tail.size(); ++t )
        {
            skeleton->getBone( tail[ t ].STL_String() )->rotate( Ogre::Vector3::UNIT_X, Ogre::Degree( 18.0f ) );
            raised.push_back( tail[ t ] );
        }
        ASSERT_TRUE( animation->KeyPose( false, raised, problem ) );
        ASSERT_TRUE( animation->Mirror( false, problem ) && animation->UndoClip() );
        CORE::CString::StringVector tags( 1, "emote/raise" );
        ASSERT_TRUE( animation->SetClipSettings( "arm_raise_tail_curl", 1.0f, false, tags, problem ) );
        CORE::CString::StringVector written;
        ASSERT_TRUE( animation->SaveClip( written, problem ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: the authored clip was saved as " << written.size() << " files: " << ( written.empty() ? CORE::CString::Empty : written[ 0 ] ) );
        ASSERT_TRUE( 2 == written.size() );
        ANIMATION::TAnimationClipLibraryEntryPtr humanoidEntry;
        size_t humanoidFile = written[ 0 ].HasSubstr( "/humanoid/" ) >= 0 ? 0 : 1;
        ASSERT_TRUE( animation->GetLibrary().TryGetClip( written[ humanoidFile ], humanoidEntry ) && humanoidEntry->IsRoleSpace() && "humanoid" == humanoidEntry->info.profileId );
        animation->CloseClip();
        ASSERT_TRUE( animation->PreviewLibraryClip( written[ humanoidFile ], problem ) );
        fixture.ShowTime( 0 );
        GUCEF::vector< Ogre::Quaternion > start, end;
        ReadBoneRotations( entity, start );
        fixture.ShowTime( 1000 );
        ReadBoneRotations( entity, end );
        const unsigned short tipBone = skeleton->getBone( tail.back().STL_String() )->getHandle();
        GUCEF::vector< Ogre::Quaternion > e( 1, start[ armBone ] ), f( 1, end[ armBone ] ), g( 1, start[ tipBone ] ), h( 1, end[ tipBone ] );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestAnimation: played from the library, the arm turns by " << LargestTurn( e, f ) << " degrees and the tail tip by " << LargestTurn( g, h ) );
        ASSERT_TRUE( LargestTurn( e, f ) > 30.0f && LargestTurn( g, h ) > 5.0f );
        DumpPicture( fixture.Frames( 1 ), "anim_sirchan_authored_" + CORE::CString( GetTestRenderer() ) );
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
        Ogre::Entity* posed = shell.GetModelView().GetEntity();
        posed->getSkeleton()->getBone( "Bone1" )->rotate( Ogre::Vector3::UNIT_Z, Ogre::Degree( 40.0f ) );
        CORE::CString::StringVector bone1Only( 1, "Bone1" );
        ASSERT_TRUE( animation->KeyPose( false, bone1Only, problem ) );
        ASSERT_TRUE( 2 == KeyCount( authoring, "Bone1" ) && 1 == KeyCount( authoring, "Bone0" ) );
        ASSERT_FALSE( animation->KeyPose( false, CORE::CString::StringVector( 1, "NoSuchBone" ), problem ) );

        // played back: halfway the joint is turned about halfway
        Ogre::Entity* entity = shell.GetModelView().GetEntity();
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
    TestAnimationPanel();
    TestRigMappingForm();
    TestClipLibrary();
    TestClipAuthoring();
    TestAnimationFormsLint();
    TestSirchan();
}

/*-------------------------------------------------------------------------*/
