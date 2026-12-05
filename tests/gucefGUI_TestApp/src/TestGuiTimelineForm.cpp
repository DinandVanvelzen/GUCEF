/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

GUI::CTimelineForm::TClipVector
MakeClips( void )
{
    GUI::CTimelineForm::TClipVector clips;
    clips.push_back( GUI::CTimelineForm::TClip( "Walk", 4000 ) );
    clips.push_back( GUI::CTimelineForm::TClip( "Run", 2000 ) );
    clips.push_back( GUI::CTimelineForm::TClip( "Idle", 0 ) );
    return clips;
}

/** A form with the clips, in a context of its own */
class CTimelineScene : public CFormScene
{
    public:

    GUI::CTimelineForm form;

    explicit CTimelineScene( GUI::CGUIContext* context ) : CFormScene(), form( context )
    {
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        form.SetTime( 1500 );
        form.SetLooping( true );
        form.SetSpeed( 2.0f );
    }
};

CFormScene*
BuildTimelineScene( GUI::CGUIContext* context )
{
    return new CTimelineScene( context );
}

GUI::CTimelineForm::TKeyTrackVector
MakeKeyTracks( UInt32 count )
{
    GUI::CTimelineForm::TKeyTrackVector tracks;
    for ( UInt32 t=0; t<count; ++t )
    {
        GUI::CTimelineForm::TKeyTrack track( "Bone" + CORE::UInt32ToString( t ) + " rotation" );
        track.keyTimesInMs.push_back( 0 );
        track.keyTimesInMs.push_back( 1000 + 100 * t );
        track.keyTimesInMs.push_back( 3000 );
        tracks.push_back( track );
    }
    return tracks;
}

/** Does what an application does with a move that is asked: moves the selected keys and gives the tracks again */
class CKeyMover : public CORE::CObserver
{
    public:

    GUI::CTimelineForm& form;
    UInt32 count;
    Int32 lastOffset;

    explicit CKeyMover( GUI::CTimelineForm& timeline ) : CORE::CObserver(), form( timeline ), count( 0 ), lastOffset( 0 )
    {
        SubscribeTo( &form, GUI::CTimelineForm::KeysMoveRequestedEvent );
    }

    virtual ~CKeyMover() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUI::CTimelineForm::KeysMoveRequestedEvent != id || GUCEF_NULL == eventData )
            return;
        ++count;
        lastOffset = static_cast< CORE::TCloneableInt32* >( eventData )->GetData();
        GUI::CTimelineForm::TKeyTrackVector tracks = form.GetKeyTracks();
        const GUI::CTimelineForm::TKeyRefVector selected = form.GetSelectedKeys();
        for ( size_t i=0; i<selected.size(); ++i )
            tracks[ selected[ i ].track ].keyTimesInMs[ selected[ i ].key ] += lastOffset;
        form.SetKeyTracks( tracks );
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString typeName = "CKeyMover";
        return typeName;
    }
};

/** The form with key tracks shown, as an editor of keys has it */
class CTimelineKeyTracksScene : public CFormScene
{
    public:

    GUI::CTimelineForm form;

    explicit CTimelineKeyTracksScene( GUI::CGUIContext* context ) : CFormScene(), form( context )
    {
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        form.SetTime( 1500 );
        form.SetKeyTracks( MakeKeyTracks( 3 ) );
        form.SetKeyTracksShown( true );
        form.SelectKey( 1, 1 );
    }
};

CFormScene*
BuildTimelineKeyTracksScene( GUI::CGUIContext* context )
{
    return new CTimelineKeyTracksScene( context );
}

/** The form as a docked editor of keys has it: no clip list, the filter row, as many rows as the height holds, 67 tracks */
class CTimelineEditorScene : public CFormScene
{
    public:

    GUI::CTimelineForm form;

    explicit CTimelineEditorScene( GUI::CGUIContext* context ) : CFormScene(), form( context )
    {
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        form.SetTime( 1500 );
        form.SetClipListShown( false );
        form.SetTrackFilterShown( true );
        form.SetMaxShownTrackRows( 0 );
        form.SetKeyTracks( MakeKeyTracks( 67 ) );
        form.SetKeyTracksShown( true );
        context->RenderFrame( 16 );
    }
};

CFormScene*
BuildTimelineEditorScene( GUI::CGUIContext* context )
{
    return new CTimelineEditorScene( context );
}

/** The one row of the compact mode, as a viewer that only plays has it */
class CTimelineCompactScene : public CFormScene
{
    public:

    GUI::CTimelineForm form;

    explicit CTimelineCompactScene( GUI::CGUIContext* context ) : CFormScene(), form( context )
    {
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* row = context->CreateWidget( "Panel", "Row", screen );
        row->SetProperty( "Position", "0,0 1,-36" );
        row->SetProperty( "Size", "1,0 0,36" );
        form.Build( row );
        form.SetCompactMode( true );
        form.SetClips( MakeClips() );
        form.SelectClip( 1 );
        form.SetTime( 500 );
        context->RenderFrame( 16 );
    }
};

CFormScene*
BuildTimelineCompactScene( GUI::CGUIContext* context )
{
    return new CTimelineCompactScene( context );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiTimelineFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.TimelineForm" );

    GUCEF_TESTFW_TESTCASE( "Timeline: The form builds as a window and in the place of a widget, with the widgets of a time line" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );

        GUI::CTimelineForm window( context );
        ASSERT_TRUE( window.Build( "Clips" ) );
        ASSERT_TRUE( window.IsVisible() );
        ASSERT_TRUE( "Window" == window.GetRootWidget()->GetType() && "Clips" == window.GetRootWidget()->GetProperty( "Title" ) );
        const char* names[] = { "Clips", "Play", "Pause", "StepBack", "StepForward", "Time", "Speed", "Loop", "Readout" };
        for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
            ASSERT_TRUE( HasWidget( window, names[ i ] ) );

        // nothing to play yet: the buttons that need a clip wait for one
        ASSERT_FALSE( window.GetWidget( "Play" )->IsEnabled() );
        ASSERT_FALSE( window.GetWidget( "Pause" )->IsEnabled() );
        ASSERT_FALSE( window.Play() );
        ASSERT_TRUE( -1 == window.GetSelectedClip() && 0 == window.GetTime() );

        // in the place of a widget of another form
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* placeholder = context->CreateWidget( "Panel", "Place", screen );
        placeholder->SetProperty( "Position", "0,10 0,10" );
        placeholder->SetProperty( "Size", "0,400 0,300" );
        GUI::CTimelineForm inPlace;
        ASSERT_FALSE( inPlace.Build( static_cast< GUI::CWidget* >( GUCEF_NULL ) ) );
        ASSERT_TRUE( inPlace.Build( placeholder ) );
        ASSERT_TRUE( "Panel" == inPlace.GetRootWidget()->GetType() && placeholder == inPlace.GetRootWidget()->GetParentWidget() );
        context->RenderFrame( 16 );
        ASSERT_TRUE( inPlace.GetWidget( "Time" )->GetRect().width > 200 && inPlace.GetWidget( "Time" )->GetRect().left >= 10 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: Clips are selected by the user and by the functions, with ClipSelectedEvent, and the time goes back to the start" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm form( context );
        ASSERT_TRUE( form.Build() );
        form.SetClips( MakeClips() );
        ASSERT_TRUE( 3 == form.GetClips().size() && "Walk" == form.GetClips()[ 0 ].name );
        GUI::CListbox* list = form.GetWidgetAs< GUI::CListbox >( "Clips" );
        ASSERT_TRUE( 3 == list->GetLineCount() );

        CEventRecorder selected( &form, GUI::CTimelineForm::ClipSelectedEvent );
        CEventRecorder timeChanged( &form, GUI::CTimelineForm::TimeChangedEvent );
        ASSERT_FALSE( form.SelectClip( 3 ) );
        ASSERT_TRUE( form.SelectClip( 1 ) );
        ASSERT_TRUE( 1 == selected.count && 1 == static_cast< CORE::TCloneableInt32* >( selected.data[ 0 ] )->GetData() );
        ASSERT_TRUE( 1 == form.GetSelectedClip() && 2000 == form.GetClipLength() && 1 == list->GetSelectedIndex() );
        ASSERT_TRUE( form.SelectClip( 1 ) && 1 == selected.count );        // already there

        // the user clicks the first clip in the list
        ASSERT_TRUE( form.SetTime( 700 ) && 700 == form.GetTime() );
        context->RenderFrame( 16 );
        const GUI::CRect& rect = list->GetRect();
        ClickAt( context, rect.left + 20, rect.top + list->GetRowHeight() / 2 + 1 );
        ASSERT_TRUE( 0 == form.GetSelectedClip() && 2 == selected.count );
        ASSERT_TRUE( 4000 == form.GetClipLength() && 0 == form.GetTime() );
        ASSERT_TRUE( timeChanged.count >= 2 && !static_cast< GUI::CTimelineForm::TTimeChangedEventData* >( timeChanged.data.back() )->GetData().scrubbed );
        ASSERT_TRUE( form.GetWidget( "Play" )->IsEnabled() );

        // a clip without length plays nothing
        ASSERT_TRUE( form.SelectClip( 2 ) );
        ASSERT_FALSE( form.Play() );
        ASSERT_FALSE( form.GetWidget( "Play" )->IsEnabled() );
        form.ClearClips();
        ASSERT_TRUE( -1 == form.GetSelectedClip() && 0 == list->GetLineCount() );
        ASSERT_TRUE( -1 == static_cast< CORE::TCloneableInt32* >( selected.data.back() )->GetData() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: Playing advances the time with the time that passes and the speed, loops or stops at the end, and notifies the changes" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm form( context );
        ASSERT_TRUE( form.Build() );
        form.SetClips( MakeClips() );
        ASSERT_TRUE( form.SelectClip( 1 ) );     // 2000 ms
        CEventRecorder timeChanged( &form, GUI::CTimelineForm::TimeChangedEvent );
        CEventRecorder playState( &form, GUI::CTimelineForm::PlayStateChangedEvent );

        form.Update( 500 );                      // not playing: nothing moves
        ASSERT_TRUE( 0 == form.GetTime() && 0 == timeChanged.count );
        ASSERT_TRUE( form.Play() && form.IsPlaying() );
        ASSERT_TRUE( 1 == playState.count && static_cast< CORE::TCloneableBool* >( playState.data[ 0 ] )->GetData() );
        ASSERT_FALSE( form.GetWidget( "Play" )->IsEnabled() );
        ASSERT_TRUE( form.GetWidget( "Pause" )->IsEnabled() );
        form.Update( 500 );
        ASSERT_TRUE( 500 == form.GetTime() && 1 == timeChanged.count );
        ASSERT_FALSE( static_cast< GUI::CTimelineForm::TTimeChangedEventData* >( timeChanged.data.back() )->GetData().scrubbed );
        ASSERT_TRUE( 500 == static_cast< GUI::CTimelineForm::TTimeChangedEventData* >( timeChanged.data.back() )->GetData().timeInMs );
        ASSERT_TRUE( "0:00.500 / 0:02.000" == form.GetWidget( "Readout" )->GetProperty( "Text" ) );
        ASSERT_TRUE( 500.0f == form.GetWidget( "Time" )->GetFloatProperty( GUI::EWidgetProperty_Value ) && 2000.0f == form.GetWidget( "Time" )->GetFloatProperty( GUI::EWidgetProperty_Max ) );

        // a speed
        ASSERT_TRUE( form.SetSpeed( 2.0f ) && 2.0f == form.GetSpeed() );
        ASSERT_FALSE( form.SetSpeed( 0.0f ) );
        form.Update( 250 );
        ASSERT_TRUE( 1000 == form.GetTime() );
        ASSERT_TRUE( 3 == form.GetWidget( "Speed" )->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) );

        // the end: the time stays there and playing stops
        form.Update( 600 );
        ASSERT_TRUE( 2000 == form.GetTime() && !form.IsPlaying() );
        ASSERT_TRUE( 2 == playState.count && !static_cast< CORE::TCloneableBool* >( playState.data[ 1 ] )->GetData() );

        // from the end it plays from the start
        ASSERT_TRUE( form.Play() && 0 == form.GetTime() && form.IsPlaying() );

        // looping goes round, also by more than one length
        form.SetLooping( true );
        ASSERT_TRUE( form.IsLooping() && form.GetWidget( "Loop" )->GetBoolProperty( GUI::EWidgetProperty_Checked ) );
        form.SetSpeed( 1.0f );
        form.Update( 2500 );
        ASSERT_TRUE( 500 == form.GetTime() && form.IsPlaying() );
        form.Pause();
        ASSERT_FALSE( form.IsPlaying() );
        form.Update( 100 );
        ASSERT_TRUE( 500 == form.GetTime() );

        // the time of the form is kept within the clip
        ASSERT_TRUE( form.SetTime( 99999 ) && 2000 == form.GetTime() );
        form.SelectClip( -1 );
        ASSERT_FALSE( form.SetTime( 10 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: A form in a context that renders frames plays on its own, with the frame time" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm form( context );
        ASSERT_TRUE( form.Build() );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        ASSERT_TRUE( form.Play() );
        context->RenderFrame( 100 );
        context->RenderFrame( 150 );
        ASSERT_TRUE( 250 == form.GetTime() );

        // the form loaded again plays on without a second subscription: the time goes once
        CORE::CDataNode layout;
        ASSERT_TRUE( form.SaveLayout( layout ) && form.LoadLayout( layout ) );
        context->RenderFrame( 50 );
        ASSERT_TRUE( 300 == form.GetTime() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: The buttons, the slider, the speed list and the loop box are the user's way to the same functions" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm form( context );
        ASSERT_TRUE( form.Build() );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        context->RenderFrame( 16 );
        CEventRecorder timeChanged( &form, GUI::CTimelineForm::TimeChangedEvent );
        CEventRecorder playState( &form, GUI::CTimelineForm::PlayStateChangedEvent );

        // play and pause
        ClickWidget( context, form.GetWidget( "Play" ) );
        ASSERT_TRUE( form.IsPlaying() && 1 == playState.count );
        context->RenderFrame( 500 );
        context->RenderFrame( 16 );
        ClickWidget( context, form.GetWidget( "Pause" ) );
        ASSERT_FALSE( form.IsPlaying() );
        const UInt32 stopped = form.GetTime();
        ASSERT_TRUE( stopped >= 500 && stopped < 600 );

        // the steps are a step of the form long
        form.SetStepInMs( 100 );
        ASSERT_TRUE( 100 == form.GetStepInMs() );
        ClickWidget( context, form.GetWidget( "StepForward" ) );
        ASSERT_TRUE( stopped + 100 == form.GetTime() );
        ClickWidget( context, form.GetWidget( "StepBack" ) );
        ClickWidget( context, form.GetWidget( "StepBack" ) );
        ASSERT_TRUE( stopped - 100 == form.GetTime() );
        form.SetTime( 50 );
        ASSERT_TRUE( form.StepBack() && 0 == form.GetTime() );

        // a click in the track of the slider is a scrub: the time of the place, and the data says the user did it
        timeChanged.Reset();
        GUI::CWidget* slider = form.GetWidget( "Time" );
        const GUI::CRect& rect = slider->GetRect();
        ClickAt( context, rect.left + rect.width / 2, rect.top + rect.height / 2 );
        ASSERT_TRUE( timeChanged.count >= 1 );
        GUI::CTimelineForm::TTimeChangedEventData* last = timeChanged.Last< GUI::CTimelineForm::TTimeChangedEventData >();
        ASSERT_TRUE( last->GetData().scrubbed );
        ASSERT_TRUE( form.GetTime() > 1500 && form.GetTime() < 2500 && form.GetTime() == last->GetData().timeInMs );

        // the speed: a pick of the user in the list
        form.GetWidget( "Speed" )->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "0" );
        ASSERT_TRUE( 0.25f == form.GetSpeed() );
        form.GetWidget( "Speed" )->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "4" );
        ASSERT_TRUE( 4.0f == form.GetSpeed() && 4.0f == GUI::CTimelineForm::GetSpeedOfChoice( 4 ) );

        // loop
        ASSERT_FALSE( form.IsLooping() );
        ClickWidget( context, form.GetWidget( "Loop" ) );
        ASSERT_TRUE( form.IsLooping() );
        ClickWidget( context, form.GetWidget( "Loop" ) );
        ASSERT_FALSE( form.IsLooping() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: Space plays and pauses while the list or the slider has the focus, and the list keeps its arrow keys" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm form( context );
        ASSERT_TRUE( form.Build() );
        form.SetClips( MakeClips() );
        context->RenderFrame( 16 );

        context->SetFocus( form.GetWidget( "Clips" ) );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 0 == form.GetSelectedClip() );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 1 == form.GetSelectedClip() );
        PressKey( context, INPUT::KEYCODE_SPACE );
        ASSERT_TRUE( form.IsPlaying() );
        PressKey( context, INPUT::KEYCODE_SPACE );
        ASSERT_FALSE( form.IsPlaying() );
        context->SetFocus( form.GetWidget( "Time" ) );
        PressKey( context, INPUT::KEYCODE_SPACE );
        ASSERT_TRUE( form.IsPlaying() );
        form.Pause();

        // the loop check box keeps Space for itself
        context->SetFocus( form.GetWidget( "Loop" ) );
        PressKey( context, INPUT::KEYCODE_SPACE );
        ASSERT_FALSE( form.IsPlaying() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: A layout of the form saves and loads again: a new form of the layout works as the first one" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CTimelineForm first( context );
        ASSERT_TRUE( first.Build() );
        CORE::CDataNode layout;
        ASSERT_TRUE( first.SaveLayout( layout ) );

        GUI::CTimelineForm second( context );
        ASSERT_TRUE( second.LoadLayout( layout ) );
        ASSERT_TRUE( second.Show() );
        ASSERT_TRUE( HasWidget( second, "Play" ) && HasWidget( second, "Time" ) && HasWidget( second, "Speed" ) );
        second.SetClips( MakeClips() );
        second.SelectClip( 1 );
        context->RenderFrame( 16 );
        CEventRecorder playState( &second, GUI::CTimelineForm::PlayStateChangedEvent );
        ClickWidget( context, second.GetWidget( "Play" ) );
        ASSERT_TRUE( second.IsPlaying() && 1 == playState.count );
        second.Update( 250 );
        ASSERT_TRUE( 250 == second.GetTime() );
        ASSERT_TRUE( "0:00.250 / 0:02.000" == second.GetWidget( "Readout" )->GetProperty( "Text" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: Key tracks show a row per track below the clips, select keys by click, name and box, ask to move a dragged selection and to delete it, follow the keys when the tracks come again, and make the form ask for their height" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* placeholder = context->CreateWidget( "Panel", "Place", screen );
        placeholder->SetProperty( "Position", "0,0 0,0" );
        placeholder->SetProperty( "Size", "1,0 1,0" );
        GUI::CTimelineForm form;
        ASSERT_TRUE( form.Build( placeholder ) );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        context->RenderFrame( 16 );

        // the clips get two rows at least; the key tracks add their rows
        const UInt32 plain = form.GetPreferredHeight();
        ASSERT_TRUE( plain >= 84 + 2 * 16 );
        ASSERT_FALSE( form.AreKeyTracksShown() );
        ASSERT_FALSE( form.GetWidget( "KeyTracks" )->IsVisible() );
        form.SetKeyTracks( MakeKeyTracks( 3 ) );
        form.SetKeyTracksShown( true );
        context->RenderFrame( 16 );
        ASSERT_TRUE( form.GetWidget( "KeyTracks" )->IsVisible() );
        const UInt32 withTracks = form.GetPreferredHeight();
        ASSERT_TRUE( withTracks >= plain + 3 * 22 );
        // more rows than shown scroll
        form.SetKeyTracks( MakeKeyTracks( 10 ) );
        ASSERT_TRUE( form.GetPreferredHeight() == plain + (UInt32) GUI::CTimelineForm::MaxShownTrackRows * ( withTracks - plain - 4 ) / 3 + 4 );
        form.ScrollKeyTracks( 100 );
        ASSERT_TRUE( 10 - (UInt32) GUI::CTimelineForm::MaxShownTrackRows == form.GetFirstShownTrack() );
        form.ScrollKeyTracks( -100 );
        ASSERT_TRUE( 0 == form.GetFirstShownTrack() );
        form.SetKeyTracks( MakeKeyTracks( 3 ) );
        context->RenderFrame( 16 );

        // a click on a key selects it, Ctrl adds through the functions too
        CEventRecorder selection( &form, GUI::CTimelineForm::KeySelectionChangedEvent );
        Int32 x = 0, y = 0;
        ASSERT_TRUE( form.GetKeyPoint( 1, 1, x, y ) );
        ClickAt( context, x, y );
        ASSERT_TRUE( 1 == form.GetSelectedKeys().size() && form.IsKeySelected( 1, 1 ) && selection.count >= 1 );
        ASSERT_TRUE( form.SelectKey( 2, 2, true ) && 2 == form.GetSelectedKeys().size() );
        ASSERT_FALSE( form.SelectKey( 7, 0 ) );

        // a click on the name of a row selects its keys
        const GUI::CRect& lanes = form.GetWidget( "KeyTracks" )->GetRect();
        ClickAt( context, lanes.left + 10, y );
        ASSERT_TRUE( 3 == form.GetSelectedKeys().size() && form.IsKeySelected( 1, 0 ) && form.IsKeySelected( 1, 2 ) );

        // a box over the lanes selects the keys in it: the middle keys of every row (1000, 1100 and 1200 ms)
        Int32 x0 = 0, y0 = 0, x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        ASSERT_TRUE( form.GetKeyPoint( 0, 0, x0, y0 ) && form.GetKeyPoint( 0, 1, x1, y1 ) && form.GetKeyPoint( 2, 2, x2, y2 ) );
        context->InjectMouseMove( ( x0 + x1 ) / 2, y0 - 6 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( x1 + 30, y0 );
        context->InjectMouseMove( ( x1 + x2 ) / 2, y2 + 6 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 3 == form.GetSelectedKeys().size() );
        for ( size_t i=0; i<form.GetSelectedKeys().size(); ++i )
            ASSERT_TRUE( 1 == form.GetSelectedKeys()[ i ].key );

        // dragging a selected key asks to move the selection; the application moves the keys and the selection follows them
        form.ClearKeySelection();
        ASSERT_TRUE( form.SelectKey( 1, 1 ) );
        CKeyMover mover( form );
        ASSERT_TRUE( form.GetKeyPoint( 1, 1, x, y ) );
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( x + 20, y );
        context->InjectMouseMove( x + 60, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 1 == mover.count && mover.lastOffset > 0 );
        ASSERT_TRUE( form.IsKeySelected( 1, 1 ) && 1100 + (UInt32) mover.lastOffset == form.GetKeyTracks()[ 1 ].keyTimesInMs[ 1 ] );
        const UInt32 dragged = form.GetKeyTracks()[ 1 ].keyTimesInMs[ 1 ];
        ASSERT_TRUE( form.RequestMoveSelectedKeys( -100 ) && 2 == mover.count );
        ASSERT_TRUE( form.IsKeySelected( 1, 1 ) && dragged - 100 == form.GetKeyTracks()[ 1 ].keyTimesInMs[ 1 ] );
        ASSERT_FALSE( form.RequestMoveSelectedKeys( 0 ) );

        // Delete asks to delete the selection
        CEventRecorder deleted( &form, GUI::CTimelineForm::KeysDeleteRequestedEvent );
        ASSERT_TRUE( form.RequestDeleteSelectedKeys() && 1 == deleted.count );
        context->SetFocus( form.GetWidget( "KeyTracks" ) );
        PressKey( context, INPUT::KEYCODE_DELETE );
        ASSERT_TRUE( 2 == deleted.count );
        // tracks without the key: nothing selected
        form.SetKeyTracks( MakeKeyTracks( 3 ) );
        ASSERT_TRUE( form.GetSelectedKeys().empty() );
        ASSERT_FALSE( form.RequestDeleteSelectedKeys() );

        // a click on an empty spot of a lane moves the time there
        CEventRecorder time( &form, GUI::CTimelineForm::TimeChangedEvent );
        ASSERT_TRUE( form.GetKeyPoint( 0, 1, x0, y0 ) && form.GetKeyPoint( 0, 2, x2, y2 ) );
        ClickAt( context, ( x0 + x2 ) / 2, y0 );
        ASSERT_TRUE( 1 == time.count && form.GetTime() > 1700 && form.GetTime() < 2300 );

        // hidden again: the form asks for its plain height
        form.SetKeyTracksShown( false );
        ASSERT_TRUE( plain == form.GetPreferredHeight() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Timeline: The clip list is optional, the compact mode is one row, the filter row shows the tracks that pass, and the rows of many tracks scroll by wheel and scroll bar with the keys still working" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* placeholder = context->CreateWidget( "Panel", "Place", screen );
        placeholder->SetProperty( "Size", "1,0 1,0" );
        GUI::CTimelineForm form;
        ASSERT_TRUE( form.Build( placeholder ) );
        form.SetClips( MakeClips() );
        form.SelectClip( 0 );
        context->RenderFrame( 16 );
        const UInt32 plain = form.GetPreferredHeight();

        // no clip list: hidden, and the form asks for less
        ASSERT_TRUE( form.IsClipListShown() );
        form.SetClipListShown( false );
        context->RenderFrame( 16 );
        ASSERT_TRUE( !form.GetWidget( "Clips" )->IsVisible() && form.GetPreferredHeight() < plain && 84 == form.GetPreferredHeight() );
        ASSERT_TRUE( form.SelectClip( 1 ) && 1 == form.GetSelectedClip() );

        // 67 tracks, as many rows as the height holds: they scroll
        GUI::CTimelineForm::TKeyTrackVector tracks = MakeKeyTracks( 67 );
        tracks[ 5 ].keyTimesInMs.clear();
        tracks[ 9 ].keyTimesInMs.clear();
        form.SelectClip( 0 );
        form.SetKeyTracks( tracks );
        form.SetKeyTracksShown( true );
        form.SetMaxShownTrackRows( 0 );
        context->RenderFrame( 16 );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 67 == form.GetFilteredTracks().size() && form.AreKeyTracksScrollable() );
        GUI::CRect bar, thumb;
        ASSERT_TRUE( form.GetTrackScrollBar( bar, thumb ) && thumb.height < bar.height && thumb.top == bar.top );
        // the wheel scrolls
        const GUI::CRect lanes = form.GetWidget( "KeyTracks" )->GetRect();
        context->InjectMouseMove( lanes.left + lanes.width / 2, lanes.top + 10 );
        context->InjectMouseWheel( -3 );
        ASSERT_TRUE( 3 == form.GetFirstShownTrack() );
        // the thumb is dragged to the end: the last rows
        ASSERT_TRUE( form.GetTrackScrollBar( bar, thumb ) );
        context->InjectMouseMove( thumb.left + thumb.width / 2, thumb.top + 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( thumb.left + thumb.width / 2, bar.Bottom() + 40 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        Int32 x = 0, y = 0;
        ASSERT_TRUE( form.GetKeyPoint( 66, 1, x, y ) );
        ASSERT_FALSE( form.GetKeyPoint( 0, 1, x, y ) );
        // a press beside the thumb pages up
        const UInt32 last = form.GetFirstShownTrack();
        ASSERT_TRUE( form.GetTrackScrollBar( bar, thumb ) );
        ClickAt( context, bar.left + bar.width / 2, bar.top + 2 );
        ASSERT_TRUE( form.GetFirstShownTrack() < last );
        // the keys of a row scrolled into view can be selected
        form.ScrollKeyTracks( 100 );
        ASSERT_TRUE( form.GetKeyPoint( 66, 1, x, y ) );
        ClickAt( context, x, y );
        ASSERT_TRUE( 1 == form.GetSelectedKeys().size() && form.IsKeySelected( 66, 1 ) );

        // the filter: keyed drops the tracks without keys, a text the names must contain
        form.SetTrackFilterShown( true );
        context->RenderFrame( 16 );
        ASSERT_TRUE( form.GetWidget( "TrackFilterMode" )->IsVisible() && form.GetWidget( "TrackFilterText" )->IsVisible() );
        ASSERT_TRUE( form.GetWidget( "TrackFilterMode" )->GetRect().Bottom() <= form.GetWidget( "KeyTracks" )->GetRect().top );
        CEventRecorder filterChanged( &form, GUI::CTimelineForm::TrackFilterChangedEvent );
        form.GetWidget( "TrackFilterMode" )->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "1" );
        ASSERT_TRUE( 1 == filterChanged.count && GUI::CTimelineForm::TRACKFILTER_KEYED == form.GetTrackFilter() && 65 == form.GetFilteredTracks().size() );
        TypeInto( context, form.GetWidget( "TrackFilterText" ), "bone1", false );
        ASSERT_TRUE( "bone1" == form.GetTrackFilterText() );
        // Bone1, Bone10 .. Bone19: eleven names
        context->RenderFrame( 16 );
        ASSERT_TRUE( 11 == form.GetFilteredTracks().size() && 1 == form.GetFirstShownTrack() );
        ASSERT_TRUE( form.GetKeyPoint( 12, 0, x, y ) && !form.GetKeyPoint( 2, 0, x, y ) );
        // a click on a row selects the keys of its track, not of the row of the unfiltered list
        form.ClearKeySelection();
        ASSERT_TRUE( form.GetKeyPoint( 1, 1, x, y ) );
        ClickAt( context, x, y );
        ASSERT_TRUE( form.IsKeySelected( 1, 1 ) );
        // selected: the tracks the application names
        CORE::CString::StringVector selectedNames;
        selectedNames.push_back( "Bone3 rotation" );
        selectedNames.push_back( "Bone40 rotation" );
        form.SetSelectedTracks( selectedNames );
        form.SetTrackFilter( GUI::CTimelineForm::TRACKFILTER_SELECTED );
        ASSERT_TRUE( 2 == form.GetFilteredTracks().size() && 40 == form.GetFilteredTracks()[ 1 ] && !form.AreKeyTracksScrollable() );
        ASSERT_TRUE( 0 == form.GetWidget( "TrackFilterMode" )->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) - 2 );
        form.SetTrackFilter( GUI::CTimelineForm::TRACKFILTER_ALL, "nothing like it" );
        ASSERT_TRUE( form.GetFilteredTracks().empty() );
        form.SetTrackFilter( GUI::CTimelineForm::TRACKFILTER_ALL );
        GUI::CTimelineForm::ETrackFilter parsed = GUI::CTimelineForm::TRACKFILTER_ALL;
        ASSERT_TRUE( GUI::CTimelineForm::StringToTrackFilter( "keyed", parsed ) && GUI::CTimelineForm::TRACKFILTER_KEYED == parsed );
        ASSERT_TRUE( "Selected" == GUI::CTimelineForm::TrackFilterToString( GUI::CTimelineForm::TRACKFILTER_SELECTED ) );

        // the compact mode: one row at the top, the list of clips in it
        form.SetClipListShown( true );
        form.SetCompactMode( true );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 36 == form.GetPreferredHeight() && form.IsCompactMode() );
        ASSERT_TRUE( !form.GetWidget( "KeyTracks" )->IsVisible() && !form.GetWidget( "Clips" )->IsVisible() && !form.GetWidget( "Speed" )->IsVisible() );
        ASSERT_TRUE( !form.GetWidget( "TrackFilterMode" )->IsVisible() && !form.GetWidget( "StepBack" )->IsVisible() );
        GUI::CWidget* play = form.GetWidget( "Play" );
        GUI::CWidget* choice = form.GetWidget( "ClipChoice" );
        GUI::CWidget* time = form.GetWidget( "Time" );
        ASSERT_TRUE( play->IsVisible() && choice->IsVisible() && time->IsVisible() );
        ASSERT_TRUE( play->GetRect().top == time->GetRect().top && choice->GetRect().top == play->GetRect().top && play->GetRect().Right() < choice->GetRect().left && choice->GetRect().Right() < time->GetRect().left );
        ASSERT_FALSE( form.GetKeyPoint( 0, 0, x, y ) );
        choice->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "1" );
        ASSERT_TRUE( 1 == form.GetSelectedClip() );
        ASSERT_TRUE( form.Play() && form.IsPlaying() );
        form.Pause();
        // back: the full form as it was
        form.SetCompactMode( false );
        context->RenderFrame( 16 );
        ASSERT_TRUE( form.GetWidget( "KeyTracks" )->IsVisible() && form.GetWidget( "Speed" )->IsVisible() && !choice->IsVisible() );
        ASSERT_TRUE( form.GetWidget( "Play" )->GetRect().top > form.GetWidget( "KeyTracks" )->GetRect().top );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormRenderTests( "time line", &BuildTimelineScene );
    RunFormLintBaseline( "Timeline", &BuildTimelineScene );
    RunFormLintBaseline( "TimelineKeyTracks", &BuildTimelineKeyTracksScene );
    RunFormLintBaseline( "TimelineEditor", &BuildTimelineEditorScene );
    RunFormLintBaseline( "TimelineCompact", &BuildTimelineCompactScene );
}

/*-------------------------------------------------------------------------*/
