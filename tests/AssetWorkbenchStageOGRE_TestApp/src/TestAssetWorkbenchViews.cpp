/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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
#include <string.h>
#include <Ogre.h>

#include "gucef_test_framework.h"
#include "gucefCORE_CTEventHandlerFunctor.h"
#include "gucefVFS.h"
#include "dvcppstringutils.h"

#include "AssetWorkbenchLib.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchViews.h"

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

/** Whether the widget is the ancestor or below it */
bool
IsBelow( const GUI::CWidget* widget, const GUI::CWidget* ancestor )
{
    while ( GUCEF_NULL != widget )
    {
        if ( widget == ancestor )
            return true;
        widget = widget->GetParentWidget();
    }
    return false;
}

/** The workbench in a window of the tests with a model of a cube mounted */
class CViewFixture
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

    explicit CViewFixture( const CORE::CString& name )
        : contextPtr(), context( GUCEF_NULL ), window( GUCEF_NULL ), mounter(), capture( GUCEF_NULL ), shell( GUCEF_NULL ), dir(), ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestPng( dir + "/checker.png", 8, 8 ) || !mounter.Mount( "avviews", dir ) )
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

    ~CViewFixture()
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
};

/** What the list of the views shows */
CORE::CString
ViewListText( CWorkbenchShell& shell )
{
    GUI::CWidget* list = shell.GetViewport()->GetToggleWidget( "view" );
    return GUCEF_NULL != list ? list->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString( "no list" );
}

/** A hash of the pixels of a rectangle of a picture */
UInt64
HashRegion( const IMAGE::TPixelMapPtr& pixels, UInt32 left, UInt32 top, UInt32 width, UInt32 height )
{
    UInt64 hash = 1469598103934665603ULL;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() );
    const UInt32 stride = pixels->GetWidthInPixels() * 4;
    for ( UInt32 y=top; y<top+height; ++y )
    {
        for ( UInt32 x=left*4; x<( left + width ) * 4; ++x )
        {
            hash ^= data[ (size_t) y * stride + x ];
            hash *= 1099511628211ULL;
        }
    }
    return hash;
}

/** How many pixels of the rectangle are not the background of the stage */
UInt32
CountContent( const IMAGE::TPixelMapPtr& pixels, UInt32 left, UInt32 top, UInt32 width, UInt32 height )
{
    UInt32 count = 0;
    for ( UInt32 y=top; y<top+height; y+=2 )
    {
        for ( UInt32 x=left; x<left+width; x+=2 )
        {
            UInt8 rgba[ 4 ];
            GetPixel( pixels, (Int32) x, (Int32) y, rgba );
            if ( abs( (Int32) rgba[ 0 ] - 43 ) > 6 || abs( (Int32) rgba[ 1 ] - 46 ) > 6 || abs( (Int32) rgba[ 2 ] - 54 ) > 6 )
                ++count;
        }
    }
    return count;
}

/** Counts the events of a notifier */
class CEventCounter : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CEventCounter > TEventCallback;

    UInt32 count;

    CEventCounter( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 )
    {
        TEventCallback callback( this, &CEventCounter::OnEvent );
        SubscribeTo( notifier, id, callback );
    }

    virtual ~CEventCounter() { UnsubscribeAllFromObserver(); }

    void OnEvent( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) { ++count; }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestViewPresetTracker( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "View presets: the label is the preset only while the camera is at it, any orbit, pan, zoom or numeric change makes it Custom and going back makes it the preset again" )
    try
    {
        COrbitController controller;
        controller.SetBounds( COrbitController::SVector3( 1.0f, 2.0f, 3.0f ), 2.0f );
        CViewPresetTracker tracker;
        ASSERT_TRUE( "Frame" == tracker.GetLabel() && !tracker.IsCustom() && !tracker.IsFourViews() );

        const CViewPresetTracker::EPreset fixedViews[] = { CViewPresetTracker::PRESET_FRONT, CViewPresetTracker::PRESET_SIDE, CViewPresetTracker::PRESET_TOP, CViewPresetTracker::PRESET_THREE_QUARTER };
        for ( UInt32 i=0; i<4; ++i )
        {
            tracker.Apply( fixedViews[ i ], controller );
            ASSERT_TRUE( CViewPresetTracker::GetPresetName( fixedViews[ i ] ) == tracker.GetLabel() );
            ASSERT_FALSE( tracker.Update( controller ) );

            // orbit, pan, zoom and a number typed in each leave the preset
            COrbitController::SCameraState state = controller.GetState();
            controller.OnPointerButton( 10, 10, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
            controller.OnPointerMove( 14, 10, 1u << (UInt32) GUI::MOUSEBUTTON_LEFT, 0 );
            controller.OnPointerButton( 14, 10, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
            ASSERT_TRUE( tracker.Update( controller ) && tracker.IsCustom() && "Custom" == tracker.GetLabel() );
            ASSERT_FALSE( tracker.Update( controller ) );

            tracker.Apply( fixedViews[ i ], controller );
            controller.OnWheel( 0, 0, 1, 0 );
            ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
            tracker.Apply( fixedViews[ i ], controller );
            controller.SetTarget( COrbitController::SVector3( state.target.x + 0.5f, state.target.y, state.target.z ) );
            ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
            tracker.Apply( fixedViews[ i ], controller );
            controller.SetDistance( controller.GetDistance() * 1.02f );
            ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
            tracker.Apply( fixedViews[ i ], controller );
            controller.SetAngles( controller.GetYaw() + 0.05f, controller.GetPitch() );
            ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );

            // back at the preset by the preset itself, or by the keys of the view (1 to 4)
            controller.ApplyPreset( static_cast< COrbitController::EViewPreset >( (Int32) fixedViews[ i ] - 1 ) );
            ASSERT_TRUE( tracker.Update( controller ) && CViewPresetTracker::GetPresetName( fixedViews[ i ] ) == tracker.GetLabel() );
        }

        // another preset by the keys is that preset, not Custom
        tracker.Apply( CViewPresetTracker::PRESET_FRONT, controller );
        controller.OnKey( INPUT::KEYCODE_3, true, 0 );
        ASSERT_TRUE( tracker.Update( controller ) && "Top" == tracker.GetLabel() );

        // Frame is the bounds framed from the angles it was chosen at; orbiting from there is Custom, and back is Frame again
        controller.SetAngles( 0.7f, 0.2f );
        tracker.Apply( CViewPresetTracker::PRESET_FRAME, controller );
        ASSERT_TRUE( "Frame" == tracker.GetLabel() );
        controller.SetAngles( 0.9f, 0.2f );
        ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
        controller.SetAngles( 0.7f, 0.2f );
        ASSERT_TRUE( tracker.Update( controller ) && "Frame" == tracker.GetLabel() );
        controller.SetDistance( controller.GetDistance() * 2.0f );
        ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
        controller.Frame();
        ASSERT_TRUE( tracker.Update( controller ) && "Frame" == tracker.GetLabel() );

        // names of presets, the text of the command line
        CViewPresetTracker::EPreset parsed = CViewPresetTracker::PRESET_FRAME;
        ASSERT_TRUE( CViewPresetTracker::TryParsePreset( "four views", parsed ) && CViewPresetTracker::PRESET_FOUR_VIEWS == parsed );
        ASSERT_TRUE( CViewPresetTracker::TryParsePreset( "QUAD", parsed ) && CViewPresetTracker::PRESET_FOUR_VIEWS == parsed );
        ASSERT_TRUE( CViewPresetTracker::TryParsePreset( "Three quarter", parsed ) && CViewPresetTracker::PRESET_THREE_QUARTER == parsed );
        ASSERT_FALSE( CViewPresetTracker::TryParsePreset( "sideways", parsed ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "View presets: in the four views the label is Four views, Custom 1/4 while the perspective camera is away from its preset, and Four views again when it is back" )
    try
    {
        COrbitController controller;
        controller.SetBounds( COrbitController::SVector3(), 1.0f );
        CViewPresetTracker tracker;
        tracker.Apply( CViewPresetTracker::PRESET_FOUR_VIEWS, controller );
        ASSERT_TRUE( tracker.IsFourViews() && "Four views" == tracker.GetLabel() && CViewPresetTracker::PRESET_FOUR_VIEWS == tracker.GetPreset() );
        ASSERT_FALSE( tracker.Update( controller ) );

        controller.SetAngles( controller.GetYaw() + 0.3f, controller.GetPitch() );
        ASSERT_TRUE( tracker.Update( controller ) && tracker.IsCustom() && "Custom 1/4" == tracker.GetLabel() && tracker.IsFourViews() );
        controller.OnWheel( 0, 0, -1, 0 );
        ASSERT_FALSE( tracker.Update( controller ) );
        ASSERT_TRUE( "Custom 1/4" == tracker.GetLabel() );
        controller.ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        ASSERT_TRUE( tracker.Update( controller ) && "Four views" == tracker.GetLabel() );

        // another preset leaves the four views
        tracker.Apply( CViewPresetTracker::PRESET_TOP, controller );
        ASSERT_FALSE( tracker.IsFourViews() );
        controller.SetAngles( 0.2f, 0.3f );
        ASSERT_TRUE( tracker.Update( controller ) && "Custom" == tracker.GetLabel() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestViewList( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: the view list follows the camera: a preset of the list is the label until the camera moves, then Custom without the preset being applied again" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_list" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 3 );
        GUI::CViewportForm& form = *shell.GetViewport();
        ASSERT_TRUE( "Frame" == ViewListText( shell ) && "Frame" == shell.GetViewPresetLabel() );

        // the list has the choices of the presets
        const GUI::CViewportForm::TToggleVector& toggles = form.GetToggles();
        UInt32 viewChoices = 0;
        for ( size_t i=0; i<toggles.size(); ++i )
            if ( "view" == toggles[ i ].id )
                viewChoices = (UInt32) toggles[ i ].choices.size();
        ASSERT_TRUE( 6 == viewChoices );

        // Front chosen as the user does
        ASSERT_TRUE( form.SetToggleChoice( "view", 1 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( "Front" == ViewListText( shell ) && 0.0f == shell.GetController().GetYaw() && 0.0f == shell.GetController().GetPitch() );

        // the camera moves: the list says Custom and the camera stays where the user put it
        shell.GetController().SetAngles( 0.6f, 0.2f );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Custom" == ViewListText( shell ) && -1 == form.GetToggleChoice( "view" ) );
        ASSERT_TRUE( 0.6f == shell.GetController().GetYaw() && 0.2f == shell.GetController().GetPitch() );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Custom" == ViewListText( shell ) && 0.6f == shell.GetController().GetYaw() );

        // by the mouse in the view: a drag of the left button orbits
        shell.GetController().ApplyPreset( COrbitController::VIEWPRESET_SIDE );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Side" == ViewListText( shell ) );
        shell.GetController().OnPointerButton( 10, 10, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        shell.GetController().OnPointerMove( 30, 10, 1u << (UInt32) GUI::MOUSEBUTTON_LEFT, 0 );
        shell.GetController().OnPointerButton( 30, 10, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Custom" == ViewListText( shell ) );

        // the preset of the list again: the list shows it and the camera is at it
        ASSERT_TRUE( form.SetToggleChoice( "view", 3 ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Top" == ViewListText( shell ) && 3 == form.GetToggleChoice( "view" ) );
        shell.GetController().OnKey( INPUT::KEYCODE_1, true, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Front" == ViewListText( shell ) && 1 == form.GetToggleChoice( "view" ) );

        // the picture of the stage is drawn from the camera that the list names
        ASSERT_TRUE( shell.GetStage().GetViewCount() == 1 );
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
TestFourViews( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Four views: the layout has a perspective view and the front, side and top views in a grid of two by two that each show the model, with the same selection of the scene, and draw once when nothing changes" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_four" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 3 );
        COgreWorkbenchStage& stage = OgreStageOf( shell );
        ASSERT_TRUE( 1 == stage.GetViewCount() && !shell.IsFourViewsShown() );

        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "view", 5 ) );
        fixture.Frames( 4 );
        ASSERT_TRUE( shell.IsFourViewsShown() && 4 == stage.GetViewCount() && "Four views" == ViewListText( shell ) );
        ASSERT_TRUE( stage.GetViewLayout().GetCell( 0 ).projection == CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
        for ( UInt32 i=1; i<4; ++i )
            ASSERT_TRUE( stage.GetViewLayout().GetCell( i ).projection == CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC && Ogre::PT_ORTHOGRAPHIC == stage.GetViewCamera( i )->getProjectionType() );
        ASSERT_TRUE( Ogre::PT_PERSPECTIVE == stage.GetViewCamera( 0 )->getProjectionType() );

        // the four views share the target (the orthographic cameras look at what the controller looks at) and the extents of the bounds
        const COrbitController::SVector3& target = shell.GetController().GetTarget();
        for ( UInt32 i=1; i<4; ++i )
        {
            const Ogre::Camera* camera = stage.GetViewCamera( i );
            const Ogre::Vector3 forward = camera->getDerivedDirection();
            const Ogre::Vector3 toTarget = ( Ogre::Vector3( target.x, target.y, target.z ) - camera->getDerivedPosition() ).normalisedCopy();
            ASSERT_TRUE( forward.dotProduct( toTarget ) > 0.999f );
        }
        // the extents follow the bounds (and the box where there is one): each orthographic view shows its two sides of the box, filling the part of the view the controller asks for
        {
            const COrbitController& controller = shell.GetController();
            ASSERT_TRUE( controller.HasBoundsBox() );
            const Float32 size[ 3 ] = { controller.GetBoundsMaximum().x - controller.GetBoundsMinimum().x, controller.GetBoundsMaximum().y - controller.GetBoundsMinimum().y, controller.GetBoundsMaximum().z - controller.GetBoundsMinimum().z };
            // front: x by y, side: z by y, top: x by z
            const Float32 widths[ 3 ] = { size[ 0 ], size[ 2 ], size[ 0 ] };
            const Float32 heights[ 3 ] = { size[ 1 ], size[ 1 ], size[ 2 ] };
            for ( UInt32 i=1; i<4; ++i )
            {
                const Ogre::Camera* camera = stage.GetViewCamera( i );
                const Float32 filled = COrbitController::GetFilledFraction( widths[ i-1 ], heights[ i-1 ], camera->getOrthoWindowHeight(), camera->getAspectRatio() );
                ASSERT_TRUE( fabsf( filled - controller.GetFillFraction() ) < 1e-3f );
            }
        }

        // the views are four rectangles of the texture, with a gap between them
        UInt32 rects[ 4 ][ 4 ];
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( stage.GetViewRect( i, rects[ i ][ 0 ], rects[ i ][ 1 ], rects[ i ][ 2 ], rects[ i ][ 3 ] ) );
            ASSERT_TRUE( rects[ i ][ 2 ] > 40 && rects[ i ][ 3 ] > 40 );
        }
        ASSERT_TRUE( rects[ 1 ][ 0 ] >= rects[ 0 ][ 0 ] + rects[ 0 ][ 2 ] + 1 && rects[ 2 ][ 1 ] >= rects[ 0 ][ 1 ] + rects[ 0 ][ 3 ] + 1 );
        ASSERT_TRUE( rects[ 3 ][ 0 ] == rects[ 1 ][ 0 ] && rects[ 3 ][ 1 ] == rects[ 2 ][ 1 ] && rects[ 2 ][ 0 ] == rects[ 0 ][ 0 ] );

        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( stage.ReadPixels( picture ) );
        DumpPicture( picture, "four_views_stage_" + CORE::CString( GetTestRenderer() ) );
        UInt64 hashes[ 4 ];
        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_TRUE( CountContent( picture, rects[ i ][ 0 ], rects[ i ][ 1 ], rects[ i ][ 2 ], rects[ i ][ 3 ] ) > 30 );
            hashes[ i ] = HashRegion( picture, rects[ i ][ 0 ], rects[ i ][ 1 ], rects[ i ][ 2 ], rects[ i ][ 3 ] );
        }
        for ( UInt32 a=0; a<4; ++a )
            for ( UInt32 b=a+1; b<4; ++b )
                ASSERT_TRUE( hashes[ a ] != hashes[ b ] );

        // the gap between the views is the colour of the gap, not a view
        UInt8 gap[ 4 ];
        GetPixel( picture, (Int32) rects[ 1 ][ 0 ] - 1, (Int32) rects[ 0 ][ 1 ] + 20, gap );
        ASSERT_TRUE( abs( (Int32) gap[ 0 ] - 18 ) < 8 && abs( (Int32) gap[ 1 ] - 19 ) < 8 && abs( (Int32) gap[ 2 ] - 23 ) < 8 );

        // nothing changed: nothing is drawn
        fixture.Frames( 2 );
        ASSERT_FALSE( stage.IsDirty() );

        // the display of one view: the front view without grid, axes and bounds changes only the front view
        ASSERT_TRUE( stage.SetViewDisplay( 3, false, false, false ) );
        fixture.Frames( 2 );
        IMAGE::TPixelMapPtr changed;
        ASSERT_TRUE( stage.ReadPixels( changed ) );
        ASSERT_TRUE( hashes[ 0 ] == HashRegion( changed, rects[ 0 ][ 0 ], rects[ 0 ][ 1 ], rects[ 0 ][ 2 ], rects[ 0 ][ 3 ] ) );
        ASSERT_TRUE( hashes[ 1 ] == HashRegion( changed, rects[ 1 ][ 0 ], rects[ 1 ][ 1 ], rects[ 1 ][ 2 ], rects[ 1 ][ 3 ] ) );
        ASSERT_TRUE( hashes[ 2 ] == HashRegion( changed, rects[ 2 ][ 0 ], rects[ 2 ][ 1 ], rects[ 2 ][ 2 ], rects[ 2 ][ 3 ] ) );
        ASSERT_TRUE( hashes[ 3 ] != HashRegion( changed, rects[ 3 ][ 0 ], rects[ 3 ][ 1 ], rects[ 3 ][ 2 ], rects[ 3 ][ 3 ] ) );
        ASSERT_TRUE( stage.SetViewDisplay( 3, true, true, true ) );

        // the perspective camera moves: Custom 1/4, the layout stays and the orthographic views do not move with it
        const UInt64 frontBefore = hashes[ 1 ];
        shell.GetController().SetAngles( shell.GetController().GetYaw() + 0.4f, shell.GetController().GetPitch() );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Custom 1/4" == ViewListText( shell ) && 4 == stage.GetViewCount() && shell.IsFourViewsShown() );
        ASSERT_TRUE( stage.ReadPixels( changed ) );
        ASSERT_TRUE( hashes[ 0 ] != HashRegion( changed, rects[ 0 ][ 0 ], rects[ 0 ][ 1 ], rects[ 0 ][ 2 ], rects[ 0 ][ 3 ] ) );
        ASSERT_TRUE( frontBefore == HashRegion( changed, rects[ 1 ][ 0 ], rects[ 1 ][ 1 ], rects[ 1 ][ 2 ], rects[ 1 ][ 3 ] ) );

        // the perspective camera back at its preset: Four views again
        shell.GetController().ApplyPreset( COrbitController::VIEWPRESET_THREE_QUARTER );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Four views" == ViewListText( shell ) );

        // another asset keeps the layout, another preset leaves it
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 4 == stage.GetViewCount() && "Four views" == ViewListText( shell ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "view", 1 ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 1 == stage.GetViewCount() && !shell.IsFourViewsShown() && "Front" == ViewListText( shell ) );
        IMAGE::TPixelMapPtr single;
        ASSERT_TRUE( stage.ReadPixels( single ) && CountContent( single, 0, 0, stage.GetWidth(), stage.GetHeight() ) > 100 );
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

    GUCEF_TESTFW_TESTCASE( "Four views: the capture writes the sheet of the four views with different content in every quadrant, and the contact sheet is another picture" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_capture" );
        ASSERT_TRUE( fixture.ready );
        IMAGE::TPixelMapPtr sheet, contact;
        ASSERT_TRUE( fixture.capture->CaptureContactSheet( fixture.mounter, "/avviews/model.gltf", sheet, true ) );
        ASSERT_TRUE( !sheet.IsNULL() && CAssetCapture::GetSheetSize( 64 ) == sheet->GetWidthInPixels() && CAssetCapture::GetSheetSize( 64 ) == sheet->GetHeightInPixels() );
        DumpPicture( sheet, "capture_four_views_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( fixture.capture->CaptureContactSheet( fixture.mounter, "/avviews/model.gltf", contact, false ) );
        ASSERT_TRUE( !contact.IsNULL() && sheet->GetWidthInPixels() == contact->GetWidthInPixels() );

        // the stage is the single view again, at the size of a tile
        ASSERT_TRUE( 1 == fixture.capture->GetStage().GetViewCount() && 64 == fixture.capture->GetStage().GetWidth() );

        const UInt32 half = sheet->GetWidthInPixels() / 2;
        UInt64 hashes[ 4 ];
        for ( UInt32 q=0; q<4; ++q )
        {
            const UInt32 left = ( q % 2 ) * half + 3, top = ( q / 2 ) * half + 3;
            ASSERT_TRUE( CountContent( sheet, left, top, half - 6, half - 6 ) > 20 );
            hashes[ q ] = HashRegion( sheet, left, top, half - 6, half - 6 );
        }
        for ( UInt32 a=0; a<4; ++a )
            for ( UInt32 b=a+1; b<4; ++b )
                ASSERT_TRUE( hashes[ a ] != hashes[ b ] );
        ASSERT_TRUE( HashRegion( sheet, 0, 0, sheet->GetWidthInPixels(), sheet->GetHeightInPixels() ) != HashRegion( contact, 0, 0, contact->GetWidthInPixels(), contact->GetHeightInPixels() ) );

        // a texture has no four views: its sheet is the picture
        IMAGE::TPixelMapPtr textureSheet;
        ASSERT_TRUE( fixture.capture->CaptureContactSheet( fixture.mounter, "/avviews/checker.png", textureSheet, true ) && !textureSheet.IsNULL() );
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

    GUCEF_TESTFW_TESTCASE( "Four views: four views of the stage stay within the frame budget of a software renderer, drawn only when something changed" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_budget" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 4 );
        const UInt64 frequency = MT::PrecisionTimerResolution();
        ASSERT_TRUE( frequency > 0 );

        // the same frames with the single view first: what a frame of the window costs on this renderer without the four views
        UInt64 singleWorst = 0;
        for ( UInt32 frame=0; frame<20; ++frame )
        {
            shell.GetController().SetAngles( shell.GetController().GetYaw() + 0.02f, shell.GetController().GetPitch() );
            const UInt64 start = MT::PrecisionTickCount();
            fixture.Frames( 1 );
            const UInt64 took = ( MT::PrecisionTickCount() - start ) * 1000 / frequency;
            if ( took > singleWorst )
                singleWorst = took;
        }
        ASSERT_TRUE( shell.ApplyViewPreset( "Four views" ) );
        fixture.Frames( 4 );
        ASSERT_TRUE( 4 == shell.GetStage().GetViewCount() );
        // a software renderer of Vulkan needs more than 100 ms for a frame of the window with one view: there the four views may cost twice that
        const UInt64 budget = singleWorst < 50 ? 100 : 2 * singleWorst + 50;
        for ( UInt32 run=0; run<3; ++run )
        {
            UInt64 worst = 0, total = 0;
            for ( UInt32 frame=0; frame<20; ++frame )
            {
                // every frame has a changed camera, so every frame draws the four views
                shell.GetController().SetAngles( shell.GetController().GetYaw() + 0.02f, shell.GetController().GetPitch() );
                const UInt64 start = MT::PrecisionTickCount();
                fixture.Frames( 1 );
                const UInt64 took = ( MT::PrecisionTickCount() - start ) * 1000 / frequency;
                if ( took > worst )
                    worst = took;
                total += took;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Four views: run " << run << ", the slowest frame " << worst << " ms, " << total / 20 << " ms on average (one view: slowest " << singleWorst << " ms, budget " << budget << " ms)" );
            ASSERT_TRUE( worst < budget );
        }
        // an idle frame draws nothing
        fixture.Frames( 3 );
        ASSERT_FALSE( shell.GetStage().IsDirty() );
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

    GUCEF_TESTFW_TESTCASE( "Four views: an asset kind can name the view preset its assets open with" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_default" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( "Four views" == shell.GetDefaultViewPreset( ASSETKIND_PARTICLE ) && shell.GetDefaultViewPreset( ASSETKIND_MODEL ).IsNULLOrEmpty() );
        shell.SetDefaultViewPreset( ASSETKIND_MODEL, "Four views" );
        ASSERT_TRUE( "Four views" == shell.GetDefaultViewPreset( ASSETKIND_MODEL ) );
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( shell.IsFourViewsShown() && 4 == shell.GetStage().GetViewCount() && "Four views" == ViewListText( shell ) );
        shell.SetDefaultViewPreset( ASSETKIND_MODEL, "Top" );
        ASSERT_TRUE( shell.OpenAsset( "/avviews/model.gltf" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !shell.IsFourViewsShown() && 1 == shell.GetStage().GetViewCount() && "Top" == ViewListText( shell ) );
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
TestWindowArrangement( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell layout: the five modes, the window starts in the Catalog (its grid and its right panel at the default width of the resolution class); the frame has the top bar, the workspace, the drawer (closed: no room; open: its part of the height, Messages and Jobs, Ctrl+M, Ctrl+J, Close) and the status strip; the forms no mode shows are in the hidden home" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_arrange" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL != shell.GetFrame() && GUCEF_NULL != shell.GetCatalogWorkspace() );
        CCatalogWorkspace& catalog = *shell.GetCatalogWorkspace();
        ASSERT_TRUE( GUCEF_NULL != catalog.GetSplitter() && GUCEF_NULL != catalog.GetRightPanel() );
        const GUI::CRect root = catalog.GetSplitter()->GetRect();
        const GUI::CRect right = catalog.GetRightPanel()->GetRect();

        // the right panel has the width of the default layout of the class of the window (the grid gets the rest)
        GUI::CLayoutState defaults;
        catalog.GetDefaultLayout( (UInt32) root.width, (UInt32) root.height, defaults );
        Float32 ratio = 0.0f;
        ASSERT_TRUE( defaults.TryGetSplitRatio( "catalog.Split", ratio ) );
        const Int32 expectedRight = root.width - (Int32) ( ratio * (Float32) ( root.width - catalog.GetSplitter()->GetHandleExtent() ) ) - catalog.GetSplitter()->GetHandleExtent();
        ASSERT_TRUE( right.width > expectedRight - 3 && right.width < expectedRight + 3 && right.Right() == root.Right() );
        ASSERT_TRUE( CCatalogWorkspace::STATE_GRID == catalog.GetState() && shell.GetBrowser()->GetRootWidget()->IsEffectivelyVisible() );

        // the forms of the other modes are at home, hidden
        ASSERT_TRUE( GUCEF_NULL != shell.GetFormHome() && !shell.GetFormHome()->IsVisible() );
        ASSERT_TRUE( IsBelow( shell.GetPhotobooth()->GetForm()->GetRootWidget(), shell.GetFormHome() ) && IsBelow( shell.GetTimeline()->GetRootWidget(), shell.GetFormHome() ) );

        // the frame: the workspace fills the deck between the top bar and the status strip; the drawer is closed and takes no room
        CWorkbenchFrame& frame = *shell.GetFrame();
        GUI::CWidget* deck = frame.GetDeckHost();
        const Int32 height = (Int32) fixture.context->GetLogicalHeight();
        // the Asset Catalog (Ctrl+1), Import and Conversion (Ctrl+2), Photobooth (Ctrl+3), Animator (Ctrl+4), Rigging (Ctrl+5), Effects (Ctrl+6), Pack Designer (Ctrl+7); the shell
        // starts in the Catalog (the application chooses the mode of the last session)
        ASSERT_TRUE( 7 == frame.GetWorkspaces().GetCount() && CCatalogWorkspace::WorkspaceId == frame.GetWorkspaces().GetActiveId() );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == frame.GetWorkspaces().GetAt( 0 )->GetId() && CImportWorkspace::WorkspaceId == frame.GetWorkspaces().GetAt( 1 )->GetId() &&
                     CPhotoboothWorkspace::WorkspaceId == frame.GetWorkspaces().GetAt( 2 )->GetId() && CAnimatorWorkspace::WorkspaceId == frame.GetWorkspaces().GetAt( 3 )->GetId() &&
                     CRiggingWorkspace::WorkspaceId == frame.GetWorkspaces().GetAt( 4 )->GetId() );
        ASSERT_TRUE( !frame.IsDrawerOpen() && !frame.GetDrawer()->IsEffectivelyVisible() );
        ASSERT_TRUE( (Int32) frame.GetTopBarHeight() == deck->GetRect().top && root.top == deck->GetRect().top && root.Bottom() == deck->GetRect().Bottom() );
        ASSERT_TRUE( deck->GetRect().Bottom() == height - (Int32) frame.GetStatusStripHeight() );
        const Int32 deckBefore = deck->GetRect().height;

        // Ctrl+M: the drawer on the page Messages, the report view in it; the workspace gives it its part of the height
        CEventCounter drawer( &frame, CWorkbenchFrame::DrawerChangedEvent );
        fixture.context->InjectKey( INPUT::KEYCODE_M, true, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_M, false, INPUT::KEYMOD_CTRL );
        fixture.Frames( 3 );
        ASSERT_TRUE( frame.IsDrawerOpen() && CWorkbenchFrame::DRAWERPAGE_MESSAGES == frame.GetDrawerPage() && 1 == drawer.count );
        ASSERT_TRUE( shell.GetReport()->GetRootWidget()->IsEffectivelyVisible() && !shell.GetTransfers()->GetRootWidget()->IsEffectivelyVisible() );
        const GUI::CRect drawerRect = frame.GetDrawer()->GetRect();
        const Int32 inner = height - (Int32) frame.GetTopBarHeight() - (Int32) frame.GetStatusStripHeight();
        ASSERT_TRUE( drawerRect.top == deck->GetRect().Bottom() && drawerRect.Bottom() == height - (Int32) frame.GetStatusStripHeight() );
        const Int32 share = inner * (Int32) CWorkbenchFrame::DrawerPercent / 100;
        ASSERT_TRUE( drawerRect.height == ( share > (Int32) CWorkbenchFrame::DrawerMinHeight ? share : (Int32) CWorkbenchFrame::DrawerMinHeight ) );
        ASSERT_TRUE( deck->GetRect().height == deckBefore - drawerRect.height && catalog.GetSplitter()->GetRect().Bottom() == drawerRect.top );
        DumpPicture( fixture.Frames( 1 ), "frame_drawer_messages" );

        // Ctrl+J: the page Jobs (the jobs of the service), Ctrl+J again closes; Close closes as well
        fixture.context->InjectKey( INPUT::KEYCODE_J, true, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_J, false, INPUT::KEYMOD_CTRL );
        fixture.Frames( 3 );
        ASSERT_TRUE( frame.IsDrawerOpen() && CWorkbenchFrame::DRAWERPAGE_JOBS == frame.GetDrawerPage() && 2 == drawer.count );
        ASSERT_TRUE( shell.GetTransfers()->GetRootWidget()->IsEffectivelyVisible() && !shell.GetReport()->GetRootWidget()->IsEffectivelyVisible() );
        fixture.context->InjectKey( INPUT::KEYCODE_J, true, INPUT::KEYMOD_CTRL );
        fixture.context->InjectKey( INPUT::KEYCODE_J, false, INPUT::KEYMOD_CTRL );
        fixture.Frames( 3 );
        ASSERT_TRUE( !frame.IsDrawerOpen() && deckBefore == deck->GetRect().height && 3 == drawer.count );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDrawerMessages ) && frame.IsDrawerOpen() );
        fixture.Frames( 3 );
        GUI::CWidget* close = frame.GetDrawer()->GetChildWidget( "DrawerClose" );
        ASSERT_TRUE( GUCEF_NULL != close && close->IsEffectivelyVisible() );
        fixture.context->InjectMouseMove( close->GetRect().left + close->GetRect().width / 2, close->GetRect().top + close->GetRect().height / 2 );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        fixture.Frames( 3 );
        ASSERT_TRUE( !frame.IsDrawerOpen() && deckBefore == deck->GetRect().height );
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

    GUCEF_TESTFW_TESTCASE( "Shell layout: F9 and F10 fold the left and the right panels of the mode into strips, F11 folds both (focus view) and back, and the centre gets the width; "
                           "the layouts Browse, Review and Preview are the Catalog with its right panel open or folded" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CViewFixture fixture( "views_fold" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        ASSERT_TRUE( workspaces.SwitchTo( CImportWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        CImportWorkspace& import = *shell.GetImportWorkspace();
        GUI::CFoldablePanel* leftPanel = import.GetSourcesPanel();
        GUI::CFoldablePanel* rightPanel = import.GetDetailsPanel();
        GUI::CWidget* pages = import.GetPageHost( CImportWorkspace::PAGE_BROWSE );
        ASSERT_TRUE( GUCEF_NULL != leftPanel && GUCEF_NULL != rightPanel && GUCEF_NULL != pages );
        const Int32 centreBefore = pages->GetRect().width;
        const Int32 leftBefore = leftPanel->GetRect().width;
        const Int32 rightBefore = rightPanel->GetRect().width;
        ASSERT_TRUE( "F9" == shell.GetShortcuts().GetShortcutText( CWorkbenchShell::ActionFoldLeft ) && "F10" == shell.GetShortcuts().GetShortcutText( CWorkbenchShell::ActionFoldRight ) );

        const Int32 strip = leftPanel->GetFoldedExtent();
        CEventCounter changed( &workspaces, GUI::CWorkspaceManager::LayoutChangedEvent );
        fixture.context->InjectKey( INPUT::KEYCODE_F9, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_F9, false, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( leftPanel->IsFolded() && !rightPanel->IsFolded() && strip == leftPanel->GetRect().width && changed.count >= 1 );
        ASSERT_TRUE( pages->GetRect().width > centreBefore );
        fixture.context->InjectKey( INPUT::KEYCODE_F10, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_F10, false, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( leftPanel->IsFolded() && rightPanel->IsFolded() && rightPanel->GetFoldedExtent() == rightPanel->GetRect().width );
        const Int32 bothFolded = pages->GetRect().width;
        DumpPicture( fixture.Frames( 1 ), "layout_folded_" + CORE::CString( GetTestRenderer() ) );

        // unfolded again by a click on the strip: the sizes come back
        fixture.context->InjectMouseMove( leftPanel->GetRect().left + 10, leftPanel->GetRect().top + 200 );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        fixture.Frames( 3 );
        ASSERT_TRUE( !leftPanel->IsFolded() && leftBefore == leftPanel->GetRect().width );
        ASSERT_TRUE( shell.FoldModePanels( "Right", 0 ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !rightPanel->IsFolded() && centreBefore == pages->GetRect().width && rightBefore == rightPanel->GetRect().width );

        // F11: both sides fold, and again both open
        fixture.context->InjectKey( INPUT::KEYCODE_F11, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_F11, false, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( leftPanel->IsFolded() && rightPanel->IsFolded() && bothFolded == pages->GetRect().width );
        fixture.context->InjectKey( INPUT::KEYCODE_F11, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_F11, false, 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( !leftPanel->IsFolded() && !rightPanel->IsFolded() && centreBefore == pages->GetRect().width );

        // the legacy layout names: the Catalog, its right panel open (Browse, Review) or folded (Preview); the Layout: action does the same
        CCatalogWorkspace& catalog = *shell.GetCatalogWorkspace();
        ASSERT_TRUE( shell.ApplyCatalogLayout( "Preview" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && catalog.GetRightPanel()->IsFolded() );
        ASSERT_TRUE( shell.ExecuteAction( "Layout:Review" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !catalog.GetRightPanel()->IsFolded() && CCatalogWorkspace::STATE_GRID == catalog.GetState() );
        ASSERT_TRUE( workspaces.SwitchTo( CImportWorkspace::WorkspaceId ) && shell.ApplyCatalogLayout( "browse" ) );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && !catalog.GetRightPanel()->IsFolded() );
        ASSERT_FALSE( shell.ApplyCatalogLayout( "Nothing" ) );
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

    GUCEF_TESTFW_TESTCASE( "Shell layout: the layout the user gave a mode is kept in the settings (Workspaces) and comes back with the side that was folded; "
                           "the legacy window layout (the node Layout) migrates once into the Catalog: Preview or a folded inspector fold its right panel, Browse is its grid, the legacy workspace leaves the records" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CORE::CDataNode section( "Workspaces" );
        Float32 shapedRatio = 0.0f;
        {
            CViewFixture fixture( "views_keep_a" );
            ASSERT_TRUE( fixture.ready );
            fixture.Frames( 3 );
            CCatalogWorkspace& catalog = *fixture.shell->GetCatalogWorkspace();
            catalog.GetSplitter()->SetSplitRatio( 0.6f );
            catalog.GetRightPanel()->SetFolded( true );
            fixture.Frames( 2 );
            shapedRatio = catalog.GetSplitter()->GetSplitRatio();
            ASSERT_TRUE( fixture.shell->GetFrame()->GetWorkspaces().Save( section ) );
        }
        {
            CViewFixture fixture( "views_keep_b" );
            ASSERT_TRUE( fixture.ready );
            ASSERT_TRUE( fixture.shell->GetFrame()->GetWorkspaces().Load( section ) );
            fixture.Frames( 3 );
            CCatalogWorkspace& catalog = *fixture.shell->GetCatalogWorkspace();
            ASSERT_TRUE( shapedRatio - catalog.GetSplitter()->GetSplitRatio() < 0.001f && catalog.GetSplitter()->GetSplitRatio() - shapedRatio < 0.001f );
            ASSERT_TRUE( catalog.GetRightPanel()->IsFolded() && catalog.GetRightPanel()->GetFoldedExtent() == catalog.GetRightPanel()->GetRect().width );
        }

        // legacy settings: the Preview layout, the workspace "workbench" active and recorded
        CORE::CDataNode legacy( "Layout" );
        legacy.SetAttribute( "active", "Preview" );
        GUI::CLayoutState old;
        old.SetSplitRatio( "SideSplit", 0.28f );
        old.SetFolded( "LeftSide", true );
        old.SetFolded( "RightSide", true );
        ASSERT_TRUE( old.Save( *legacy.AddChild( "Current" ) ) );
        CORE::CDataNode oldWorkspaces( "Workspaces" );
        oldWorkspaces.SetAttribute( "Active", CCatalogWorkspace::LegacyWorkspaceId );
        oldWorkspaces.AddChild( CCatalogWorkspace::LegacyWorkspaceId )->AddChild( "Layout" );
        ASSERT_TRUE( CCatalogWorkspace::MigrateLegacySettings( &legacy, oldWorkspaces ) );
        ASSERT_TRUE( GUCEF_NULL == oldWorkspaces.FindChild( CCatalogWorkspace::LegacyWorkspaceId ) );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == oldWorkspaces.GetAttributeValueOrChildValueByName( "Active" ).AsString( CORE::CString::Empty, true ) );
        const CORE::CDataNode* migrated = oldWorkspaces.FindChild( CCatalogWorkspace::WorkspaceId );
        ASSERT_TRUE( GUCEF_NULL != migrated && GUCEF_NULL != migrated->FindChild( "State" ) && GUCEF_NULL != migrated->FindChild( "Layout" ) );
        ASSERT_TRUE( GUCEF_NULL != migrated->FindChild( "Layout" )->FindChild( "Standard" ) && GUCEF_NULL != migrated->FindChild( "Layout" )->FindChild( "Wide" ) );
        // once: a Catalog with a layout of its own keeps it
        ASSERT_FALSE( CCatalogWorkspace::MigrateLegacySettings( &legacy, oldWorkspaces ) );
        {
            CViewFixture fixture( "views_keep_c" );
            ASSERT_TRUE( fixture.ready );
            GUI::CWorkspaceManager& workspaces = fixture.shell->GetFrame()->GetWorkspaces();
            ASSERT_TRUE( workspaces.Load( oldWorkspaces ) && CCatalogWorkspace::WorkspaceId == workspaces.GetLoadedActiveId() );
            fixture.Frames( 3 );
            ASSERT_TRUE( fixture.shell->GetCatalogWorkspace()->GetRightPanel()->IsFolded() );
        }

        // Browse: the grid with the right panel open, which is the default: no layout of the user is written
        CORE::CDataNode browse( "Layout" );
        browse.SetAttribute( "active", "Browse" );
        CORE::CDataNode browseWorkspaces( "Workspaces" );
        ASSERT_TRUE( CCatalogWorkspace::MigrateLegacySettings( &browse, browseWorkspaces ) );
        const CORE::CDataNode* browseCatalog = browseWorkspaces.FindChild( CCatalogWorkspace::WorkspaceId );
        const CORE::CDataNode* catalogLayout = GUCEF_NULL != browseCatalog ? browseCatalog->FindChild( "Layout" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != catalogLayout && !catalogLayout->HasChildren() );
        ASSERT_FALSE( CCatalogWorkspace::MigrateLegacySettings( GUCEF_NULL, browseWorkspaces ) );

        // nothing stored: the Catalog starts with its right panel open
        CViewFixture fixture( "views_keep_d" );
        ASSERT_TRUE( fixture.ready );
        fixture.Frames( 3 );
        ASSERT_TRUE( !fixture.shell->GetCatalogWorkspace()->GetRightPanel()->IsFolded() );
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
PerformAssetWorkbenchViewTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Views" );

    TestViewPresetTracker();
    TestViewList();
    TestFourViews();
    TestWindowArrangement();
}

/*-------------------------------------------------------------------------*/
