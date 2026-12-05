/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CLISTBOX_H
#include "gucefGUI_CListBox.h"
#define GUCEF_GUI_CLISTBOX_H
#endif /* GUCEF_GUI_CLISTBOX_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_GUI_CCHECKBOX_H
#include "gucefGUI_CCheckbox.h"
#define GUCEF_GUI_CCHECKBOX_H
#endif /* GUCEF_GUI_CCHECKBOX_H ? */

#ifndef GUCEF_GUI_CSLIDER_H
#include "gucefGUI_CSlider.h"
#define GUCEF_GUI_CSLIDER_H
#endif /* GUCEF_GUI_CSLIDER_H ? */

#ifndef GUCEF_GUI_CEDITBOX_H
#include "gucefGUI_CEditbox.h"
#define GUCEF_GUI_CEDITBOX_H
#endif /* GUCEF_GUI_CEDITBOX_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#include "gucefGUI_CTimelineForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CTimelineForm::ClipSelectedEvent = "GUCEF::GUI::CTimelineForm::ClipSelectedEvent";
const CORE::CEvent CTimelineForm::TimeChangedEvent = "GUCEF::GUI::CTimelineForm::TimeChangedEvent";
const CORE::CEvent CTimelineForm::PlayStateChangedEvent = "GUCEF::GUI::CTimelineForm::PlayStateChangedEvent";
const CORE::CEvent CTimelineForm::KeySelectionChangedEvent = "GUCEF::GUI::CTimelineForm::KeySelectionChangedEvent";
const CORE::CEvent CTimelineForm::KeysMoveRequestedEvent = "GUCEF::GUI::CTimelineForm::KeysMoveRequestedEvent";
const CORE::CEvent CTimelineForm::KeysDeleteRequestedEvent = "GUCEF::GUI::CTimelineForm::KeysDeleteRequestedEvent";
const CORE::CEvent CTimelineForm::TrackFilterChangedEvent = "GUCEF::GUI::CTimelineForm::TrackFilterChangedEvent";

namespace {

/** The entries of the speed choice */
const char* const SpeedTexts[] = { "0.25x", "0.5x", "1x", "2x", "4x" };
const Float32 SpeedValues[] = { 0.25f, 0.5f, 1.0f, 2.0f, 4.0f };
const Int32 DefaultSpeedChoice = 2;

/** The room at the end of the slider row for the readout of the time: the lanes of the key tracks end where the slider does */
const Int32 ReadoutRoom = 176;

/** The height of the title bar of the window form, and the room of its rows */
const char* const TitleHeight = "28";

/** The height of the transport rows (buttons, slider) and of the one row of the compact mode */
const Int32 TransportHeight = 84;
const Int32 CompactHeight = 36;

/** The height of the filter row above the key tracks */
const Int32 FilterRowHeight = 34;

/** The scroll bar of the key track rows, at the right end of the rows */
const Int32 ScrollBarWidth = 10;
const Int32 ScrollBarMargin = 4;

/** The width of the list of clips in compact mode */
const Int32 CompactClipWidth = 200;

/** The entries of the filter of the key tracks */
const char* const TrackFilterTexts[] = { "All", "Keyed", "Selected" };
const UInt32 TrackFilterCount = 3;

/** The buttons of the transport, at the bottom of the full form */
struct SButtonSpec { const char* name; const char* text; const char* tooltip; Int32 left; Int32 width; };
const SButtonSpec TransportButtons[] = { { "StepBack", "Back", "Step back", 6, 60 },
                                         { "Play", "Play", "Play", 72, 60 },
                                         { "Pause", "Pause", "Pause", 138, 70 },
                                         { "StepForward", "Forward", "Step forward", 214, 76 } };
const UInt32 TransportButtonCount = sizeof( TransportButtons ) / sizeof( TransportButtons[ 0 ] );

CString
TwoDigits( UInt32 value )
{
    return value < 10 ? "0" + CORE::UInt32ToString( value ) : CORE::UInt32ToString( value );
}

CString
ThreeDigits( UInt32 value )
{
    return value < 10 ? "00" + CORE::UInt32ToString( value ) : ( value < 100 ? "0" + CORE::UInt32ToString( value ) : CORE::UInt32ToString( value ) );
}

CString
FormatOne( UInt32 timeInMs )
{
    const UInt32 seconds = timeInMs / 1000;
    return CORE::UInt32ToString( seconds / 60 ) + ":" + TwoDigits( seconds % 60 ) + "." + ThreeDigits( timeInMs % 1000 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTimelineForm::SClip::SClip( void )
    : name()
    , lengthInMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTimelineForm::SClip::SClip( const CString& clipName, UInt32 clipLengthInMs )
    : name( clipName )
    , lengthInMs( clipLengthInMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTimelineForm::SKeyTrack::SKeyTrack( void )
    : name()
    , keyTimesInMs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTimelineForm::SKeyTrack::SKeyTrack( const CString& trackName )
    : name( trackName )
    , keyTimesInMs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTimelineForm::SKeyRef::SKeyRef( void )
    : track( 0 )
    , key( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTimelineForm::SKeyRef::SKeyRef( UInt32 trackIndex, UInt32 keyIndex )
    : track( trackIndex )
    , key( keyIndex )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::RegisterEvents( void )
{GUCEF_TRACE;

    ClipSelectedEvent.Initialize();
    TimeChangedEvent.Initialize();
    PlayStateChangedEvent.Initialize();
    KeySelectionChangedEvent.Initialize();
    KeysMoveRequestedEvent.Initialize();
    KeysDeleteRequestedEvent.Initialize();
    TrackFilterChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTimelineForm::CTimelineForm( void )
    : CFormEx()
    , m_clips()
    , m_selectedClip( -1 )
    , m_time( 0.0 )
    , m_playing( false )
    , m_speed( 1.0f )
    , m_loop( false )
    , m_stepInMs( 33 )
    , m_updatingWidgets( false )
    , m_frameSubscribed( false )
    , m_keyTracks()
    , m_selectedKeys()
    , m_keyTracksShown( false )
    , m_firstShownTrack( 0 )
    , m_selectionShift( 0 )
    , m_nameWidth( 0 )
    , m_rowHeight( 0 )
    , m_drawnWidth( -1 )
    , m_laidOutRows( -1 )
    , m_dragging( false )
    , m_boxing( false )
    , m_pressAdds( false )
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_pointerX( 0 )
    , m_pointerY( 0 )
    , m_dragOffsetInMs( 0 )
    , m_readoutRoom( ReadoutRoom )
    , m_fitRows( MaxShownTrackRows )
    , m_laidOutHeight( -1 )
    , m_clipListShown( true )
    , m_compact( false )
    , m_trackFilterShown( false )
    , m_trackFilter( TRACKFILTER_ALL )
    , m_trackFilterText()
    , m_selectedTrackNames()
    , m_filteredTracks()
    , m_maxShownRows( MaxShownTrackRows )
    , m_scrollDragging( false )
    , m_scrollGrab( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CTimelineForm::CTimelineForm( CIGUIContext* context )
    : CFormEx( context )
    , m_clips()
    , m_selectedClip( -1 )
    , m_time( 0.0 )
    , m_playing( false )
    , m_speed( 1.0f )
    , m_loop( false )
    , m_stepInMs( 33 )
    , m_updatingWidgets( false )
    , m_frameSubscribed( false )
    , m_keyTracks()
    , m_selectedKeys()
    , m_keyTracksShown( false )
    , m_firstShownTrack( 0 )
    , m_selectionShift( 0 )
    , m_nameWidth( 0 )
    , m_rowHeight( 0 )
    , m_drawnWidth( -1 )
    , m_laidOutRows( -1 )
    , m_dragging( false )
    , m_boxing( false )
    , m_pressAdds( false )
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_pointerX( 0 )
    , m_pointerY( 0 )
    , m_dragOffsetInMs( 0 )
    , m_readoutRoom( ReadoutRoom )
    , m_fitRows( MaxShownTrackRows )
    , m_laidOutHeight( -1 )
    , m_clipListShown( true )
    , m_compact( false )
    , m_trackFilterShown( false )
    , m_trackFilter( TRACKFILTER_ALL )
    , m_trackFilterText()
    , m_selectedTrackNames()
    , m_filteredTracks()
    , m_maxShownRows( MaxShownTrackRows )
    , m_scrollDragging( false )
    , m_scrollGrab( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CTimelineForm::~CTimelineForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::BuildLayout( CORE::CDataNode& layout, bool asWindow, const CString& title )
{GUCEF_TRACE;

    CORE::CDataNode* content = GUCEF_NULL;
    if ( asWindow )
    {
        CORE::CDataNode* window = CFormLayout::AddWidgetNode( layout, "Window", "TimelineForm", "0.1,0 0.1,0", "0.8,0 0.8,0" );
        CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_Title, title );
        CFormLayout::SetWidgetNodeProperty( *window, EWidgetProperty_TitleHeight, TitleHeight );
        content = CFormLayout::AddWidgetNode( *window, "Panel", "Content", "0,0 0,28", "1,0 1,-28" );
    }
    else
        content = CFormLayout::AddWidgetNode( layout, "Panel", "TimelineForm", "0,0 0,0", "1,0 1,0" );

    // the clips fill the form above the transport rows
    CFormLayout::AddWidgetNode( *content, "Listbox", "Clips", "0,0 0,0", "1,0 1,-84" );

    for ( UInt32 i=0; i<TransportButtonCount; ++i )
    {
        const SButtonSpec& spec = TransportButtons[ i ];
        CORE::CDataNode* button = CFormLayout::AddWidgetNode( *content, "Button", spec.name, "0," + CORE::Int32ToString( spec.left ) + " 1,-78", "0," + CORE::Int32ToString( spec.width ) + " 0,30" );
        CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Text, spec.text );
        CFormLayout::SetWidgetNodeProperty( *button, EWidgetProperty_Tooltip, spec.tooltip );
    }

    CORE::CDataNode* speed = CFormLayout::AddWidgetNode( *content, "Combobox", "Speed", "0,298 1,-78", "0,90 0,30" );
    CString items;
    for ( UInt32 i=0; i<(UInt32) SpeedCount; ++i )
        items += ( i > 0 ? "\n" : "" ) + CString( SpeedTexts[ i ] );
    CFormLayout::SetWidgetNodeProperty( *speed, EWidgetProperty_Items, items );
    CFormLayout::SetWidgetNodeProperty( *speed, EWidgetProperty_SelectedIndex, CORE::Int32ToString( DefaultSpeedChoice ) );
    CFormLayout::SetWidgetNodeProperty( *speed, EWidgetProperty_Tooltip, "Speed" );

    CORE::CDataNode* loop = CFormLayout::AddWidgetNode( *content, "Checkbox", "Loop", "0,394 1,-78", "0,80 0,30" );
    CFormLayout::SetWidgetNodeProperty( *loop, EWidgetProperty_Text, "Loop" );

    // the readout at the end of the slider row, where it has room at every width
    CFormLayout::AddWidgetNode( *content, "Label", "Readout", "1,-" + CORE::Int32ToString( ReadoutRoom ) + " 1,-39", "0," + CORE::Int32ToString( ReadoutRoom - 6 ) + " 0,24" );

    // the key tracks between the clips and the transport, placed by LayoutTracks()
    CORE::CDataNode* tracks = CFormLayout::AddWidgetNode( *content, "DrawSurface", "KeyTracks", "0,0 1,-84", "1,0 0,0" );
    CFormLayout::SetWidgetNodeProperty( *tracks, EWidgetProperty_Visible, "false" );
    CFormLayout::SetWidgetNodeProperty( *tracks, EWidgetProperty_Focusable, "true" );
    CFormLayout::SetWidgetNodeProperty( *tracks, EWidgetProperty_Tooltip,
        "Key tracks: click a key to select it (Shift adds, Ctrl toggles), a name for the keys of its row, drag over a lane to select a box; drag selected keys to move them, Delete deletes them; a click on a lane moves the time there" );

    CORE::CDataNode* time = CFormLayout::AddWidgetNode( *content, "Slider", "Time", "0,6 1,-42", "1,-" + CORE::Int32ToString( ReadoutRoom + 6 ) + " 0,30" );
    CFormLayout::SetWidgetNodeProperty( *time, EWidgetProperty_Min, "0" );
    CFormLayout::SetWidgetNodeProperty( *time, EWidgetProperty_Max, "0" );
    CFormLayout::SetWidgetNodeProperty( *time, EWidgetProperty_Step, "1" );
    CFormLayout::SetWidgetNodeProperty( *time, EWidgetProperty_Enabled, "false" );

    // the list of the clips of the compact mode, placed by PlaceTransport()
    CORE::CDataNode* clipChoice = CFormLayout::AddWidgetNode( *content, "Combobox", "ClipChoice", "0,148 0,3", "0," + CORE::Int32ToString( CompactClipWidth ) + " 0,30" );
    CFormLayout::SetWidgetNodeProperty( *clipChoice, EWidgetProperty_Visible, "false" );
    CFormLayout::SetWidgetNodeProperty( *clipChoice, EWidgetProperty_Tooltip, "Clip" );

    // the filter row of the key tracks, placed by LayoutTracks()
    CString filterItems;
    for ( UInt32 i=0; i<TrackFilterCount; ++i )
        filterItems += ( i > 0 ? "\n" : "" ) + CString( TrackFilterTexts[ i ] );
    CORE::CDataNode* filterLabel = CFormLayout::AddWidgetNode( *content, "Label", "TrackFilterLabel", "0,6 0,0", "0,60 0,24" );
    CFormLayout::SetWidgetNodeProperty( *filterLabel, EWidgetProperty_Text, "Tracks" );
    CFormLayout::SetWidgetNodeProperty( *filterLabel, EWidgetProperty_Visible, "false" );
    CORE::CDataNode* filterMode = CFormLayout::AddWidgetNode( *content, "Combobox", "TrackFilterMode", "0,72 0,0", "0,120 0,28" );
    CFormLayout::SetWidgetNodeProperty( *filterMode, EWidgetProperty_Items, filterItems );
    CFormLayout::SetWidgetNodeProperty( *filterMode, EWidgetProperty_SelectedIndex, "0" );
    CFormLayout::SetWidgetNodeProperty( *filterMode, EWidgetProperty_Tooltip, "Which tracks: all, the tracks with keys, or the tracks of what is selected" );
    CFormLayout::SetWidgetNodeProperty( *filterMode, EWidgetProperty_Visible, "false" );
    CORE::CDataNode* filterText = CFormLayout::AddWidgetNode( *content, "Editbox", "TrackFilterText", "0,200 0,0", "0,200 0,28" );
    CFormLayout::SetWidgetNodeProperty( *filterText, EWidgetProperty_Tooltip, "Only the tracks whose name has this text" );
    CFormLayout::SetWidgetNodeProperty( *filterText, EWidgetProperty_Visible, "false" );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::Build( const CString& title )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetContext() )
        return false;
    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    BuildLayout( layout, true, title );
    if ( !LoadLayout( layout ) )
        return false;
    return Show();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::Build( CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );
    CORE::CDataNode layout;
    CFormLayout::InitLayout( layout );
    BuildLayout( layout, false, CString::Empty );
    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    CFormEx::OnPostLayoutLoad();

    CWidget* widget = GetWidget( "Play" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnPlayActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "Pause" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnPauseActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "StepBack" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnStepBackActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "StepForward" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnStepForwardActivated );
        SubscribeTo( widget, CWidget::ActivatedEvent, callback );
    }
    widget = GetWidget( "Clips" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnClipsSelectionChanged );
        SubscribeTo( widget, CListbox::SelectionChangedEvent, callback );
    }
    widget = GetWidget( "Time" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnTimeValueChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "Speed" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnSpeedValueChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "Loop" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback checkedCallback( this, &CTimelineForm::OnLoopChecked );
        SubscribeTo( widget, CCheckbox::BoxCheckedEvent, checkedCallback );
        TEventCallback uncheckedCallback( this, &CTimelineForm::OnLoopUnchecked );
        SubscribeTo( widget, CCheckbox::BoxUncheckedEvent, uncheckedCallback );
    }
    widget = GetRootWidget();
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnKeyDown );
        SubscribeTo( widget, CWidget::KeyDownEvent, callback );
    }
    widget = GetWidget( "KeyTracks" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback downCallback( this, &CTimelineForm::OnTracksMouseDown );
        SubscribeTo( widget, CWidget::MouseDownEvent, downCallback );
        TEventCallback moveCallback( this, &CTimelineForm::OnTracksMouseMove );
        SubscribeTo( widget, CWidget::MouseMoveEvent, moveCallback );
        TEventCallback upCallback( this, &CTimelineForm::OnTracksMouseUp );
        SubscribeTo( widget, CWidget::MouseUpEvent, upCallback );
        TEventCallback wheelCallback( this, &CTimelineForm::OnTracksMouseWheel );
        SubscribeTo( widget, CWidget::MouseWheelEvent, wheelCallback );
        TEventCallback lostCallback( this, &CTimelineForm::OnTracksCaptureLost );
        SubscribeTo( widget, CWidget::MouseCaptureLostEvent, lostCallback );
    }
    widget = GetWidget( "ClipChoice" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnClipChoiceChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "TrackFilterMode" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnTrackFilterModeChanged );
        SubscribeTo( widget, CWidget::ValueChangedEvent, callback );
    }
    widget = GetWidget( "TrackFilterText" );
    if ( GUCEF_NULL != widget )
    {
        TEventCallback callback( this, &CTimelineForm::OnTrackFilterTextChanged );
        SubscribeTo( widget, CEditbox::TextChangedEvent, callback );
    }
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context && !m_frameSubscribed )
    {
        m_frameSubscribed = true;
        TEventCallback callback( this, &CTimelineForm::OnFrameStarted );
        SubscribeTo( context, CGUIContext::FrameStartedEvent, callback );
    }

    ShowClips();
    UpdateWidgets();
    m_laidOutRows = -1;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ShowClips( void )
{GUCEF_TRACE;

    CListbox* list = GetWidgetAs< CListbox >( "Clips" );
    if ( GUCEF_NULL == list )
        return;
    CListbox::TStringVector items;
    for ( UInt32 i=0; i<(UInt32)m_clips.size(); ++i )
        items.push_back( m_clips[ i ].name + "  (" + FormatOne( m_clips[ i ].lengthInMs ) + ")" );
    m_updatingWidgets = true;
    list->SetItems( items );
    list->SetSelectedIndex( m_selectedClip );
    CCombobox* choice = GetWidgetAs< CCombobox >( "ClipChoice" );
    if ( GUCEF_NULL != choice )
    {
        CString choiceItems;
        for ( UInt32 i=0; i<(UInt32)m_clips.size(); ++i )
            choiceItems += ( i > 0 ? "\n" : "" ) + m_clips[ i ].name;
        choice->SetProperty( EWidgetProperty_Items, choiceItems );
        choice->SetSelectedIndex( m_selectedClip );
    }
    m_updatingWidgets = false;
    // the keys are placed by the length of the clip, the rows fit below as many rows of clips as there are
    if ( m_keyTracksShown )
        LayoutTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::UpdateWidgets( void )
{GUCEF_TRACE;

    const UInt32 length = GetClipLength();
    const bool haveClip = m_selectedClip >= 0 && length > 0;
    m_updatingWidgets = true;

    CWidget* time = GetWidget( "Time" );
    if ( GUCEF_NULL != time )
    {
        time->SetFloatProperty( EWidgetProperty_Max, (Float32) length );
        time->SetFloatProperty( EWidgetProperty_Value, (Float32) GetTime() );
        time->SetBoolProperty( EWidgetProperty_Enabled, haveClip );
    }
    CWidget* readout = GetWidget( "Readout" );
    if ( GUCEF_NULL != readout )
        readout->SetProperty( EWidgetProperty_Text, FormatTime( GetTime(), length ) );
    CWidget* play = GetWidget( "Play" );
    if ( GUCEF_NULL != play )
        play->SetBoolProperty( EWidgetProperty_Enabled, haveClip && !m_playing );
    CWidget* pause = GetWidget( "Pause" );
    if ( GUCEF_NULL != pause )
        pause->SetBoolProperty( EWidgetProperty_Enabled, m_playing );
    CWidget* back = GetWidget( "StepBack" );
    if ( GUCEF_NULL != back )
        back->SetBoolProperty( EWidgetProperty_Enabled, haveClip );
    CWidget* forward = GetWidget( "StepForward" );
    if ( GUCEF_NULL != forward )
        forward->SetBoolProperty( EWidgetProperty_Enabled, haveClip );
    CWidget* loop = GetWidget( "Loop" );
    if ( GUCEF_NULL != loop )
        loop->SetBoolProperty( EWidgetProperty_Checked, m_loop );
    CCombobox* speed = GetWidgetAs< CCombobox >( "Speed" );
    if ( GUCEF_NULL != speed )
    {
        Int32 choice = DefaultSpeedChoice;
        for ( UInt32 i=0; i<(UInt32) SpeedCount; ++i )
            if ( SpeedValues[ i ] == m_speed )
                choice = (Int32) i;
        if ( speed->GetSelectedIndex() != choice )
            speed->SetSelectedIndex( choice );
    }
    m_updatingWidgets = false;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetClips( const TClipVector& clips )
{GUCEF_TRACE;

    const bool wasPlaying = m_playing;
    const Int32 previous = m_selectedClip;
    m_clips = clips;
    m_selectedClip = -1;
    m_time = 0.0;
    m_playing = false;
    ShowClips();
    UpdateWidgets();
    if ( wasPlaying )
        ChangePlayState( false );
    if ( previous >= 0 )
    {
        CORE::TCloneableInt32 eventData( -1 );
        NotifyObservers( ClipSelectedEvent, &eventData );
    }
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::AddClip( const CString& name, UInt32 lengthInMs )
{GUCEF_TRACE;

    m_clips.push_back( TClip( name, lengthInMs ) );
    ShowClips();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ClearClips( void )
{GUCEF_TRACE;

    SetClips( TClipVector() );
}

/*-------------------------------------------------------------------------*/

const CTimelineForm::TClipVector&
CTimelineForm::GetClips( void ) const
{GUCEF_TRACE;

    return m_clips;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::SelectClip( Int32 index )
{GUCEF_TRACE;

    if ( index < -1 || index >= (Int32) m_clips.size() )
        return false;
    if ( index == m_selectedClip )
        return true;
    m_selectedClip = index;
    const bool timeMoved = m_time != 0.0;
    m_time = 0.0;
    if ( index < 0 || 0 == m_clips[ index ].lengthInMs )
    {
        const bool wasPlaying = m_playing;
        m_playing = false;
        if ( wasPlaying )
            ChangePlayState( false );
    }
    ShowClips();
    UpdateWidgets();
    CORE::TCloneableInt32 eventData( index );
    NotifyObservers( ClipSelectedEvent, &eventData );
    if ( timeMoved )
        ChangeTime( 0.0, false );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CTimelineForm::GetSelectedClip( void ) const
{GUCEF_TRACE;

    return m_selectedClip;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetClipLength( void ) const
{GUCEF_TRACE;

    return m_selectedClip >= 0 && m_selectedClip < (Int32) m_clips.size() ? m_clips[ m_selectedClip ].lengthInMs : 0;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ChangeTime( Float64 timeInMs, bool scrubbed )
{GUCEF_TRACE;

    m_time = timeInMs;
    UpdateWidgets();
    if ( m_keyTracksShown )
        DrawTracks();
    TTimeChange change;
    change.timeInMs = GetTime();
    change.scrubbed = scrubbed;
    TTimeChangedEventData eventData( change );
    NotifyObservers( TimeChangedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::SetTime( UInt32 timeInMs )
{GUCEF_TRACE;

    if ( m_selectedClip < 0 )
        return false;
    const UInt32 length = GetClipLength();
    if ( timeInMs > length )
        timeInMs = length;
    if ( (Float64) timeInMs == m_time )
        return true;
    ChangeTime( (Float64) timeInMs, false );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetTime( void ) const
{GUCEF_TRACE;

    return (UInt32) m_time;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ChangePlayState( bool playing )
{GUCEF_TRACE;

    m_playing = playing;
    UpdateWidgets();
    CORE::TCloneableBool eventData( playing );
    NotifyObservers( PlayStateChangedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::Play( void )
{GUCEF_TRACE;

    const UInt32 length = GetClipLength();
    if ( m_selectedClip < 0 || 0 == length )
        return false;
    if ( m_playing )
        return true;
    if ( m_time >= (Float64) length )
        ChangeTime( 0.0, false );
    ChangePlayState( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::Pause( void )
{GUCEF_TRACE;

    if ( m_playing )
        ChangePlayState( false );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsPlaying( void ) const
{GUCEF_TRACE;

    return m_playing;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsDraggingKeys( void ) const
{GUCEF_TRACE;

    return m_dragging;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetStepInMs( UInt32 stepInMs )
{GUCEF_TRACE;

    m_stepInMs = stepInMs > 0 ? stepInMs : 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetStepInMs( void ) const
{GUCEF_TRACE;

    return m_stepInMs;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::StepForward( void )
{GUCEF_TRACE;

    if ( m_selectedClip < 0 )
        return false;
    return SetTime( GetTime() + m_stepInMs );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::StepBack( void )
{GUCEF_TRACE;

    if ( m_selectedClip < 0 )
        return false;
    return SetTime( GetTime() > m_stepInMs ? GetTime() - m_stepInMs : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::SetSpeed( Float32 speed )
{GUCEF_TRACE;

    if ( !( speed > 0.0f ) )
        return false;
    m_speed = speed;
    UpdateWidgets();
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CTimelineForm::GetSpeed( void ) const
{GUCEF_TRACE;

    return m_speed;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetLooping( bool loop )
{GUCEF_TRACE;

    m_loop = loop;
    UpdateWidgets();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsLooping( void ) const
{GUCEF_TRACE;

    return m_loop;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::Update( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( !m_playing || 0 == deltaInMs )
        return;
    const Float64 length = (Float64) GetClipLength();
    Float64 next = m_time + (Float64) deltaInMs * (Float64) m_speed;
    bool ended = false;
    if ( next >= length )
    {
        if ( m_loop && length > 0.0 )
        {
            while ( next >= length )
                next -= length;
        }
        else
        {
            next = length;
            ended = true;
        }
    }
    if ( (UInt32) next != (UInt32) m_time || ended )
        ChangeTime( next, false );
    else
        m_time = next;
    if ( ended )
        ChangePlayState( false );
}

/*-------------------------------------------------------------------------*/

CString
CTimelineForm::FormatTime( UInt32 timeInMs, UInt32 lengthInMs )
{GUCEF_TRACE;

    return FormatOne( timeInMs ) + " / " + FormatOne( lengthInMs );
}

/*-------------------------------------------------------------------------*/

Float32
CTimelineForm::GetSpeedOfChoice( UInt32 index )
{GUCEF_TRACE;

    return index < (UInt32) SpeedCount ? SpeedValues[ index ] : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnPlayActivated( CORE::CNotifier* notifier    ,
                                const CORE::CEvent& eventId  ,
                                CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Play();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnPauseActivated( CORE::CNotifier* notifier    ,
                                 const CORE::CEvent& eventId  ,
                                 CORE::CICloneable* eventData )
{GUCEF_TRACE;

    Pause();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnStepBackActivated( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    StepBack();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnStepForwardActivated( CORE::CNotifier* notifier    ,
                                       const CORE::CEvent& eventId  ,
                                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    StepForward();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnClipsSelectionChanged( CORE::CNotifier* notifier    ,
                                        const CORE::CEvent& eventId  ,
                                        CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    CListbox* list = GetWidgetAs< CListbox >( "Clips" );
    if ( GUCEF_NULL != list )
        SelectClip( list->GetSelectedIndex() );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTimeValueChanged( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets || m_selectedClip < 0 )
        return;
    CSlider* slider = GetWidgetAs< CSlider >( "Time" );
    if ( GUCEF_NULL == slider )
        return;
    Float32 value = slider->GetValue();
    if ( value < 0.0f )
        value = 0.0f;
    Float64 time = (Float64) value;
    if ( time > (Float64) GetClipLength() )
        time = (Float64) GetClipLength();
    if ( (UInt32) time != GetTime() )
        ChangeTime( time, true );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnSpeedValueChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    CCombobox* speed = GetWidgetAs< CCombobox >( "Speed" );
    if ( GUCEF_NULL != speed && speed->GetSelectedIndex() >= 0 )
        SetSpeed( GetSpeedOfChoice( (UInt32) speed->GetSelectedIndex() ) );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnLoopChecked( CORE::CNotifier* notifier    ,
                              const CORE::CEvent& eventId  ,
                              CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_updatingWidgets )
        m_loop = true;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnLoopUnchecked( CORE::CNotifier* notifier    ,
                                const CORE::CEvent& eventId  ,
                                CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_updatingWidgets )
        m_loop = false;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnKeyDown( CORE::CNotifier* notifier    ,
                          const CORE::CEvent& eventId  ,
                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CKeyEventData* key = static_cast< CKeyEventData* >( eventData );
    if ( GUCEF_NULL == key || key->handled || EVENTPHASE_BUBBLE != key->phase )
        return;
    // Delete asks to delete the selected keys, from the key tracks or the form
    if ( INPUT::KEYCODE_DELETE == key->keyCode && m_keyTracksShown && !m_selectedKeys.empty() &&
         ( GUCEF_NULL == key->source || key->source == GetWidget( "KeyTracks" ) || key->source == GetRootWidget() ) )
    {
        key->handled = true;
        RequestDeleteSelectedKeys();
        return;
    }
    if ( INPUT::KEYCODE_SPACE != key->keyCode )
        return;

    // the list, the slider and the form itself: a button or check box keeps the key for its own use
    if ( GUCEF_NULL != key->source && key->source != GetWidget( "Clips" ) && key->source != GetWidget( "Time" ) && key->source != GetRootWidget() )
        return;
    key->handled = true;
    if ( m_playing )
        Pause();
    else
        Play();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnFrameStarted( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventId  ,
                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != eventData )
        Update( static_cast< CORE::TCloneableUInt32* >( eventData )->GetData() );
    // the lanes follow the width of the form, the rows and the readout the size of the text
    {
        const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
        const Int32 rowHeight = m_rowHeight;
        // a new width, or a new line height (the text scale or the font changed): the rows are made again
        const CWidget* root = GetRootWidget();
        const bool newHeight = m_keyTracksShown && GUCEF_NULL != root && root->GetRect().height != m_laidOutHeight;
        if ( ( m_keyTracksShown && GUCEF_NULL != surface && surface->GetRect().width != m_drawnWidth ) || GetTrackRowHeight() != rowHeight || newHeight )
            LayoutTracks();
    }
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetKeyTracks( const TKeyTrackVector& tracks )
{GUCEF_TRACE;

    // the selection follows the keys by the name of their track and their time (moved by a move that was asked)
    TKeyRefVector selected;
    for ( size_t i=0; i<m_selectedKeys.size(); ++i )
    {
        const TKeyRef& old = m_selectedKeys[ i ];
        if ( old.track >= m_keyTracks.size() || old.key >= m_keyTracks[ old.track ].keyTimesInMs.size() )
            continue;
        const CString& name = m_keyTracks[ old.track ].name;
        const Int64 wanted = (Int64) m_keyTracks[ old.track ].keyTimesInMs[ old.key ] + m_selectionShift;
        for ( UInt32 t=0; t<(UInt32) tracks.size(); ++t )
        {
            if ( tracks[ t ].name != name )
                continue;
            for ( UInt32 k=0; k<(UInt32) tracks[ t ].keyTimesInMs.size(); ++k )
                if ( (Int64) tracks[ t ].keyTimesInMs[ k ] == wanted )
                    selected.push_back( TKeyRef( t, k ) );
            break;
        }
    }
    const bool selectionChanged = selected.size() != m_selectedKeys.size();
    m_keyTracks = tracks;
    m_selectedKeys = selected;
    m_dragging = false;
    m_boxing = false;
    m_scrollDragging = false;
    ApplyTrackFilter();
    if ( selectionChanged )
        NotifySelectionChanged();
}

/*-------------------------------------------------------------------------*/

const CTimelineForm::TKeyTrackVector&
CTimelineForm::GetKeyTracks( void ) const
{GUCEF_TRACE;

    return m_keyTracks;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetKeyTracksShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_keyTracksShown )
        return;
    m_keyTracksShown = shown;
    m_dragging = false;
    m_boxing = false;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::AreKeyTracksShown( void ) const
{GUCEF_TRACE;

    return m_keyTracksShown;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::NotifySelectionChanged( void )
{GUCEF_TRACE;

    if ( m_keyTracksShown )
        DrawTracks();
    NotifyObservers( KeySelectionChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsKeySelected( UInt32 track, UInt32 key ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_selectedKeys.size(); ++i )
        if ( m_selectedKeys[ i ].track == track && m_selectedKeys[ i ].key == key )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::SelectKey( UInt32 track, UInt32 key, bool add )
{GUCEF_TRACE;

    if ( track >= m_keyTracks.size() || key >= m_keyTracks[ track ].keyTimesInMs.size() )
        return false;
    if ( !add )
        m_selectedKeys.clear();
    if ( !IsKeySelected( track, key ) )
        m_selectedKeys.push_back( TKeyRef( track, key ) );
    NotifySelectionChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::SelectKeysInRange( UInt32 fromInMs, UInt32 toInMs, Int32 track, bool add )
{GUCEF_TRACE;

    if ( !add )
        m_selectedKeys.clear();
    if ( fromInMs > toInMs )
    {
        const UInt32 swap = fromInMs;
        fromInMs = toInMs;
        toInMs = swap;
    }
    for ( UInt32 t=0; t<(UInt32) m_keyTracks.size(); ++t )
    {
        if ( track >= 0 && (UInt32) track != t )
            continue;
        const TUInt32Vector& times = m_keyTracks[ t ].keyTimesInMs;
        for ( UInt32 k=0; k<(UInt32) times.size(); ++k )
            if ( times[ k ] >= fromInMs && times[ k ] <= toInMs && !IsKeySelected( t, k ) )
                m_selectedKeys.push_back( TKeyRef( t, k ) );
    }
    NotifySelectionChanged();
    return (UInt32) m_selectedKeys.size();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ClearKeySelection( void )
{GUCEF_TRACE;

    if ( m_selectedKeys.empty() )
        return;
    m_selectedKeys.clear();
    NotifySelectionChanged();
}

/*-------------------------------------------------------------------------*/

const CTimelineForm::TKeyRefVector&
CTimelineForm::GetSelectedKeys( void ) const
{GUCEF_TRACE;

    return m_selectedKeys;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::RequestMoveSelectedKeys( Int32 offsetInMs )
{GUCEF_TRACE;

    if ( m_selectedKeys.empty() || 0 == offsetInMs )
        return false;
    m_selectionShift = offsetInMs;
    CORE::TCloneableInt32 eventData( offsetInMs );
    NotifyObservers( KeysMoveRequestedEvent, &eventData );
    m_selectionShift = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::RequestDeleteSelectedKeys( void )
{GUCEF_TRACE;

    if ( m_selectedKeys.empty() )
        return false;
    NotifyObservers( KeysDeleteRequestedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ScrollKeyTracks( Int32 rows )
{GUCEF_TRACE;

    Int32 first = (Int32) m_firstShownTrack + rows;
    const Int32 last = (Int32) m_filteredTracks.size() - (Int32) GetShownTrackRows();
    if ( first > last )
        first = last;
    if ( first < 0 )
        first = 0;
    if ( (UInt32) first == m_firstShownTrack )
        return;
    m_firstShownTrack = (UInt32) first;
    if ( m_keyTracksShown )
        DrawTracks();
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetFirstShownTrack( void ) const
{GUCEF_TRACE;

    const Int32 track = TrackOfRow( 0 );
    return track >= 0 ? (UInt32) track : m_firstShownTrack;
}

/*-------------------------------------------------------------------------*/

Int32
CTimelineForm::GetTrackRowHeight( void )
{GUCEF_TRACE;

    CGUIContext* context = GetGUIContext();
    const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
    Int32 lineHeight = 16;
    if ( GUCEF_NULL != context && GUCEF_NULL != surface )
        lineHeight = context->GetLineHeight( surface->GetPropertyRef( EWidgetProperty_Font ) );
    m_rowHeight = ( lineHeight > 16 ? lineHeight : 16 ) + 6;
    return m_rowHeight;
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetShownTrackRows( void ) const
{GUCEF_TRACE;

    if ( !m_keyTracksShown || m_compact )
        return 0;
    // an empty list shows one row that says so
    if ( m_filteredTracks.empty() )
        return 1;
    const UInt32 most = m_fitRows > 0 ? (UInt32) m_fitRows : ( m_maxShownRows > 0 ? m_maxShownRows : (UInt32) m_filteredTracks.size() );
    return m_filteredTracks.size() > (size_t) most ? most : (UInt32) m_filteredTracks.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetPreferredHeight( void )
{GUCEF_TRACE;

    if ( m_compact )
        return (UInt32) CompactHeight;
    // two rows of clips at least, the rows of the key tracks, the transport and the slider
    const CListbox* clips = GetWidgetAs< CListbox >( "Clips" );
    const Int32 clipRow = GUCEF_NULL != clips ? clips->GetRowHeight() : 24;
    // two rows at least, three when there are three clips or more
    const Int32 clipRows = m_clips.size() >= 3 ? 3 : 2;
    const Int32 clipsHeight = m_clipListShown ? clipRows * ( clipRow > 16 ? clipRow : 16 ) + 8 : 0;
    // all the rows it can show, not those that fit now
    const UInt32 count = (UInt32) m_filteredTracks.size();
    const UInt32 wanted = 0 == count ? 1 : ( m_maxShownRows > 0 && count > m_maxShownRows ? m_maxShownRows : count );
    const Int32 tracksHeight = m_keyTracksShown ? (Int32) wanted * GetTrackRowHeight() + 4 + ( m_trackFilterShown ? FilterRowHeight : 0 ) : 0;
    return (UInt32) ( clipsHeight + tracksHeight + TransportHeight );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::GetLane( Int32& left, Int32& width ) const
{GUCEF_TRACE;

    const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
    const Int32 surfaceWidth = GUCEF_NULL != surface ? surface->GetRect().width : 0;
    left = m_nameWidth;
    width = surfaceWidth - m_nameWidth - m_readoutRoom;
    if ( width < 1 )
        width = 1;
}

/*-------------------------------------------------------------------------*/

Int32
CTimelineForm::TimeToX( UInt32 timeInMs ) const
{GUCEF_TRACE;

    Int32 left = 0, width = 0;
    GetLane( left, width );
    const UInt32 length = GetClipLength();
    if ( 0 == length )
        return left;
    if ( timeInMs > length )
        timeInMs = length;
    return left + (Int32) ( (Int64) timeInMs * (Int64) width / (Int64) length );
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::XToTime( Int32 x ) const
{GUCEF_TRACE;

    Int32 left = 0, width = 0;
    GetLane( left, width );
    const UInt32 length = GetClipLength();
    if ( x <= left || 0 == length )
        return 0;
    if ( x >= left + width )
        return length;
    return (UInt32) ( ( (Int64) ( x - left ) * (Int64) length + width / 2 ) / (Int64) width );
}

/*-------------------------------------------------------------------------*/

Int32
CTimelineForm::RowAt( Int32 y ) const
{GUCEF_TRACE;

    if ( y < 2 || m_rowHeight <= 0 )
        return -1;
    const Int32 row = ( y - 2 ) / m_rowHeight;
    if ( row >= (Int32) GetShownTrackRows() || TrackOfRow( (UInt32) row ) < 0 )
        return -1;
    return row;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::HitKey( Int32 x, Int32 y, TKeyRef& hit ) const
{GUCEF_TRACE;

    const Int32 row = RowAt( y );
    if ( row < 0 )
        return false;
    const UInt32 track = (UInt32) TrackOfRow( (UInt32) row );
    const TUInt32Vector& times = m_keyTracks[ track ].keyTimesInMs;
    Int32 best = 7;
    bool found = false;
    for ( UInt32 k=0; k<(UInt32) times.size(); ++k )
    {
        Int32 distance = TimeToX( times[ k ] ) - x;
        distance = distance < 0 ? -distance : distance;
        if ( distance < best )
        {
            best = distance;
            hit = TKeyRef( track, k );
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::GetKeyPoint( UInt32 track, UInt32 key, Int32& x, Int32& y ) const
{GUCEF_TRACE;

    const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
    if ( !m_keyTracksShown || m_compact || GUCEF_NULL == surface || track >= m_keyTracks.size() || key >= m_keyTracks[ track ].keyTimesInMs.size() )
        return false;
    // the row of the track among those shown
    Int32 row = -1;
    for ( UInt32 r=0; r<GetShownTrackRows(); ++r )
        if ( TrackOfRow( r ) == (Int32) track )
            row = (Int32) r;
    if ( row < 0 )
        return false;
    x = surface->GetRect().left + TimeToX( m_keyTracks[ track ].keyTimesInMs[ key ] );
    y = surface->GetRect().top + 2 + row * m_rowHeight + m_rowHeight / 2;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::LayoutTracks( void )
{GUCEF_TRACE;

    CWidget* surface = GetWidget( "KeyTracks" );
    CWidget* clips = GetWidget( "Clips" );
    CWidget* time = GetWidget( "Time" );
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == surface || GUCEF_NULL == clips || GUCEF_NULL == time )
        return;

    // the room of the names: the longest name, at most a third of the width
    const CWidget* root = GetRootWidget();
    const Int32 surfaceWidth = surface->GetRect().width > 0 ? surface->GetRect().width : ( GUCEF_NULL != root ? root->GetRect().width : 0 );
    Int32 longest = 0;
    if ( GUCEF_NULL != context )
    {
        const CString& font = surface->GetPropertyRef( EWidgetProperty_Font );
        for ( size_t t=0; t<m_keyTracks.size(); ++t )
        {
            Int32 width = 0, height = 0;
            if ( context->MeasureText( font, m_keyTracks[ t ].name, 0, width, height ) && width > longest )
                longest = width;
        }
    }
    Int32 nameWidth = longest + 16;
    if ( nameWidth < 96 )
        nameWidth = 96;
    if ( surfaceWidth > 0 && nameWidth > surfaceWidth / 3 )
        nameWidth = surfaceWidth / 3;
    m_nameWidth = nameWidth;

    // the readout: as wide as its longest text in its font, never shortened
    CWidget* readout = GetWidget( "Readout" );
    if ( GUCEF_NULL != context && GUCEF_NULL != readout )
    {
        Int32 width = 0, height = 0;
        if ( context->MeasureText( readout->GetPropertyRef( EWidgetProperty_Font ), "00:00.000 / 00:00.000", 0, width, height ) && width + 18 > ReadoutRoom )
            m_readoutRoom = width + 18;
        else
            m_readoutRoom = ReadoutRoom;
        readout->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( m_readoutRoom ) + " 1,-39" );
        readout->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( m_readoutRoom - 6 ) + " 0,24" );
    }

    // the rows that fit below the rows of clips (two, three for three clips or more, none without the list) and the filter row in
    // the height the form has, at most the most rows that are wanted; the rest scroll
    const bool tracksShown = m_keyTracksShown && !m_compact;
    const bool filterShown = tracksShown && m_trackFilterShown;
    const Int32 filterHeight = filterShown ? FilterRowHeight : 0;
    m_fitRows = m_maxShownRows > 0 ? (Int32) m_maxShownRows : 0;
    const CListbox* list = GetWidgetAs< CListbox >( "Clips" );
    const Int32 clipRow = GUCEF_NULL != list ? list->GetRowHeight() : 24;
    const Int32 formHeight = GUCEF_NULL != root ? root->GetRect().height : 0;
    const Int32 rowHeight = GetTrackRowHeight();
    if ( formHeight > 0 )
    {
        const Int32 clipRows = m_clips.size() >= 3 ? 3 : 2;
        const Int32 clipsHeight = m_clipListShown ? clipRows * ( clipRow > 16 ? clipRow : 16 ) + 8 : 0;
        const Int32 room = formHeight - TransportHeight - filterHeight - clipsHeight - 4;
        m_fitRows = room / rowHeight;
        if ( m_fitRows < 1 )
            m_fitRows = 1;
        if ( m_maxShownRows > 0 && m_fitRows > (Int32) m_maxShownRows )
            m_fitRows = (Int32) m_maxShownRows;
    }
    m_laidOutHeight = formHeight;

    // the first row shown stays within the tracks that pass the filter
    const Int32 rows = (Int32) GetShownTrackRows();
    if ( m_firstShownTrack + (UInt32) rows > (UInt32) m_filteredTracks.size() )
        m_firstShownTrack = m_filteredTracks.size() > (size_t) rows ? (UInt32) m_filteredTracks.size() - (UInt32) rows : 0;

    const Int32 height = tracksShown ? rows * rowHeight + 4 : 0;
    const Int32 bottom = TransportHeight + height;
    clips->SetProperty( EWidgetProperty_Size, "1,0 1,-" + CORE::Int32ToString( bottom + filterHeight ) );
    clips->SetVisibility( m_clipListShown && !m_compact );
    surface->SetProperty( EWidgetProperty_Position, "0,0 1,-" + CORE::Int32ToString( bottom ) );
    surface->SetProperty( EWidgetProperty_Size, "1,0 0," + CORE::Int32ToString( height ) );
    surface->SetVisibility( tracksShown );

    // the filter row: its label, the choice and the text
    CWidget* filterLabel = GetWidget( "TrackFilterLabel" );
    if ( GUCEF_NULL != filterLabel )
    {
        Int32 labelWidth = 0, labelHeight = 0;
        if ( GUCEF_NULL != context )
            context->MeasureText( filterLabel->GetPropertyRef( EWidgetProperty_Font ), filterLabel->GetPropertyRef( EWidgetProperty_Text ), 0, labelWidth, labelHeight );
        labelWidth = labelWidth + 8 > 60 ? labelWidth + 8 : 60;
        filterLabel->SetProperty( EWidgetProperty_Position, "0,6 1,-" + CORE::Int32ToString( bottom + filterHeight - 5 ) );
        filterLabel->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( labelWidth ) + " 0,24" );
        filterLabel->SetVisibility( filterShown );
        CWidget* filterMode = GetWidget( "TrackFilterMode" );
        if ( GUCEF_NULL != filterMode )
        {
            filterMode->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( 12 + labelWidth ) + " 1,-" + CORE::Int32ToString( bottom + filterHeight - 2 ) );
            filterMode->SetVisibility( filterShown );
        }
        CWidget* filterText = GetWidget( "TrackFilterText" );
        if ( GUCEF_NULL != filterText )
        {
            filterText->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( 12 + labelWidth + 128 ) + " 1,-" + CORE::Int32ToString( bottom + filterHeight - 2 ) );
            filterText->SetProperty( EWidgetProperty_Size, "0.5,-" + CORE::Int32ToString( ( 12 + labelWidth + 128 ) / 2 ) + " 0,28" );
            filterText->SetVisibility( filterShown );
        }
    }

    PlaceTransport();
    // the slider spans the lanes, so a time is at the same place on both
    if ( m_compact )
    {
        // placed by PlaceTransport()
    }
    else
    if ( tracksShown )
    {
        time->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( m_nameWidth ) + " 1,-42" );
        time->SetProperty( EWidgetProperty_Size, "1,-" + CORE::Int32ToString( m_nameWidth + m_readoutRoom ) + " 0,30" );
    }
    else
    {
        time->SetProperty( EWidgetProperty_Position, "0,6 1,-42" );
        time->SetProperty( EWidgetProperty_Size, "1,-" + CORE::Int32ToString( m_readoutRoom + 6 ) + " 0,30" );
    }
    m_laidOutRows = rows;
    if ( tracksShown )
        DrawTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::PlaceTransport( void )
{GUCEF_TRACE;

    CWidget* time = GetWidget( "Time" );
    CWidget* readout = GetWidget( "Readout" );
    CWidget* choice = GetWidget( "ClipChoice" );
    const char* const fullOnly[] = { "StepBack", "StepForward", "Speed", "Loop" };
    for ( UInt32 i=0; i<sizeof( fullOnly ) / sizeof( fullOnly[ 0 ] ); ++i )
    {
        CWidget* widget = GetWidget( fullOnly[ i ] );
        if ( GUCEF_NULL != widget )
            widget->SetVisibility( !m_compact );
    }
    if ( !m_compact )
    {
        // two rows at the bottom: the buttons, the speed and the loop box; the slider and the readout below them
        for ( UInt32 i=0; i<TransportButtonCount; ++i )
        {
            CWidget* button = GetWidget( TransportButtons[ i ].name );
            if ( GUCEF_NULL != button )
                button->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( TransportButtons[ i ].left ) + " 1,-78" );
        }
        if ( GUCEF_NULL != readout )
            readout->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( m_readoutRoom ) + " 1,-39" );
        if ( GUCEF_NULL != choice )
            choice->SetVisibility( false );
        return;
    }

    // one row at the top: play, pause, the clip, the slider and the readout
    Int32 x = 6;
    const char* const buttons[] = { "Play", "Pause" };
    const Int32 widths[] = { 60, 70 };
    for ( UInt32 i=0; i<2; ++i )
    {
        CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
            button->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( x ) + " 0,3" );
        x += widths[ i ] + 6;
    }
    if ( GUCEF_NULL != choice )
    {
        choice->SetVisibility( m_clipListShown );
        if ( m_clipListShown )
        {
            choice->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( x ) + " 0,3" );
            choice->SetProperty( EWidgetProperty_Size, "0," + CORE::Int32ToString( CompactClipWidth ) + " 0,30" );
            x += CompactClipWidth + 8;
        }
    }
    if ( GUCEF_NULL != time )
    {
        time->SetProperty( EWidgetProperty_Position, "0," + CORE::Int32ToString( x ) + " 0,3" );
        time->SetProperty( EWidgetProperty_Size, "1,-" + CORE::Int32ToString( x + m_readoutRoom + 6 ) + " 0,30" );
    }
    if ( GUCEF_NULL != readout )
        readout->SetProperty( EWidgetProperty_Position, "1,-" + CORE::Int32ToString( m_readoutRoom ) + " 0,6" );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::DrawTracks( void )
{GUCEF_TRACE;

    CWidget* widget = GetWidget( "KeyTracks" );
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL == widget || !widget->IsRegisteredAs( "DrawSurface" ) || GUCEF_NULL == context )
        return;
    CDrawSurface* surface = static_cast< CDrawSurface* >( widget );
    const CRect& rect = surface->GetRect();
    m_drawnWidth = rect.width;
    const CString& font = surface->GetPropertyRef( EWidgetProperty_Font );
    const Int32 lineHeight = context->GetLineHeight( font );
    const Int32 rowHeight = m_rowHeight > 0 ? m_rowHeight : GetTrackRowHeight();
    const CColour background( 30, 33, 40, 255 );
    const CColour laneEven( 46, 50, 60, 255 );
    const CColour laneOdd( 40, 44, 53, 255 );
    const CColour text( 226, 229, 236, 255 );
    const CColour keyColour( 214, 214, 222, 255 );
    const CColour selectedColour( 255, 150, 40, 255 );
    const CColour timeColour( 90, 170, 255, 255 );

    surface->Clear();
    surface->FillRect( CRect( 0, 0, rect.width, rect.height ), background );
    if ( m_filteredTracks.empty() )
    {
        surface->DrawString( font, m_keyTracks.empty() ? "No keys" : "No tracks pass the filter", 6, 2 + ( rowHeight - lineHeight ) / 2, text );
        surface->Commit();
        return;
    }
    Int32 laneLeft = 0, laneWidth = 0;
    GetLane( laneLeft, laneWidth );
    const UInt32 rows = GetShownTrackRows();
    const Int32 nameRoom = laneLeft - 12;
    for ( UInt32 r=0; r<rows; ++r )
    {
        const Int32 shownTrack = TrackOfRow( r );
        if ( shownTrack < 0 )
            break;
        const UInt32 track = (UInt32) shownTrack;
        const Int32 top = 2 + (Int32) r * rowHeight;
        surface->FillRect( CRect( laneLeft, top, laneWidth, rowHeight - 2 ), 0 == ( track & 1 ) ? laneEven : laneOdd );

        // the name, shortened with dots when it does not fit (the tooltip of the surface says what the rows are)
        CString name = m_keyTracks[ track ].name;
        Int32 width = 0, height = 0;
        if ( context->MeasureText( font, name, 0, width, height ) && width > nameRoom )
        {
            while ( name.Length() > 1 )
            {
                name = name.SubstrFromRange( 0, name.Length() - 1 );
                if ( context->MeasureText( font, name + "...", 0, width, height ) && width <= nameRoom )
                    break;
            }
            name += "...";
        }
        surface->DrawString( font, name, 6, top + ( rowHeight - 2 - lineHeight ) / 2, text );

        // the keys; keys that fall on the same pixel are drawn once
        const TUInt32Vector& times = m_keyTracks[ track ].keyTimesInMs;
        Int32 lastX = -1000;
        bool lastSelected = false;
        for ( UInt32 k=0; k<(UInt32) times.size(); ++k )
        {
            const bool selected = IsKeySelected( track, k );
            Int64 keyTime = (Int64) times[ k ];
            if ( selected && m_dragging )
                keyTime += m_dragOffsetInMs;
            const Int32 x = TimeToX( keyTime < 0 ? 0 : (UInt32) keyTime );
            if ( x == lastX && selected == lastSelected )
                continue;
            lastX = x;
            lastSelected = selected;
            const Int32 middle = top + ( rowHeight - 2 ) / 2;
            surface->FillRect( CRect( x - 4, middle - 4, 9, 9 ), selected ? selectedColour : keyColour );
        }
    }

    // the current time over all lanes
    const Int32 now = TimeToX( GetTime() );
    surface->DrawLine( now, 0, now, rect.height, timeColour, 2 );

    // the box of a selection by dragging
    if ( m_boxing )
    {
        const Int32 left = m_pressX < m_pointerX ? m_pressX : m_pointerX;
        const Int32 top = m_pressY < m_pointerY ? m_pressY : m_pointerY;
        const Int32 boxWidth = m_pressX < m_pointerX ? m_pointerX - m_pressX : m_pressX - m_pointerX;
        const Int32 boxHeight = m_pressY < m_pointerY ? m_pointerY - m_pressY : m_pressY - m_pointerY;
        surface->StrokeRect( CRect( left, top, boxWidth + 1, boxHeight + 1 ), timeColour, 1 );
    }

    // the scroll bar of the rows, at their right end, beyond the lanes
    CRect bar, thumb;
    if ( GetScrollBarOnSurface( bar, thumb ) )
    {
        surface->FillRect( bar, laneOdd );
        surface->FillRect( thumb, m_scrollDragging ? timeColour : CColour( 120, 126, 140, 255 ) );
    }
    surface->Commit();
}

/*-------------------------------------------------------------------------*/

Int32
CTimelineForm::TrackOfRow( UInt32 row ) const
{GUCEF_TRACE;

    const UInt32 place = m_firstShownTrack + row;
    return place < (UInt32) m_filteredTracks.size() ? (Int32) m_filteredTracks[ place ] : -1;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::AreKeyTracksScrollable( void ) const
{GUCEF_TRACE;

    return m_keyTracksShown && !m_compact && m_filteredTracks.size() > (size_t) GetShownTrackRows();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::GetScrollBarOnSurface( CRect& bar, CRect& thumb ) const
{GUCEF_TRACE;

    const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
    if ( !AreKeyTracksScrollable() || GUCEF_NULL == surface )
        return false;
    const CRect& rect = surface->GetRect();
    const Int32 rows = (Int32) GetShownTrackRows();
    const Int32 count = (Int32) m_filteredTracks.size();
    bar = CRect( rect.width - ScrollBarWidth - ScrollBarMargin, 2, ScrollBarWidth, rect.height - 4 );
    if ( bar.height <= 0 || count <= 0 )
        return false;
    Int32 thumbHeight = bar.height * rows / count;
    if ( thumbHeight < 12 )
        thumbHeight = 12;
    if ( thumbHeight > bar.height )
        thumbHeight = bar.height;
    const Int32 travel = bar.height - thumbHeight;
    const Int32 last = count - rows;
    const Int32 top = last > 0 ? bar.top + travel * (Int32) m_firstShownTrack / last : bar.top;
    thumb = CRect( bar.left, top, bar.width, thumbHeight );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::GetTrackScrollBar( CRect& bar, CRect& thumb ) const
{GUCEF_TRACE;

    const CWidget* surface = const_cast< CTimelineForm* >( this )->GetWidget( "KeyTracks" );
    if ( GUCEF_NULL == surface || !GetScrollBarOnSurface( bar, thumb ) )
        return false;
    const CRect& rect = surface->GetRect();
    bar = CRect( rect.left + bar.left, rect.top + bar.top, bar.width, bar.height );
    thumb = CRect( rect.left + thumb.left, rect.top + thumb.top, thumb.width, thumb.height );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ScrollToThumb( Int32 thumbTop )
{GUCEF_TRACE;

    CRect bar, thumb;
    if ( !GetScrollBarOnSurface( bar, thumb ) )
        return;
    const Int32 travel = bar.height - thumb.height;
    const Int32 last = (Int32) m_filteredTracks.size() - (Int32) GetShownTrackRows();
    if ( travel <= 0 || last <= 0 )
        return;
    const Int32 wanted = ( ( thumbTop - bar.top ) * last + travel / 2 ) / travel;
    ScrollKeyTracks( wanted - (Int32) m_firstShownTrack );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::ApplyTrackFilter( void )
{GUCEF_TRACE;

    const CString text = m_trackFilterText.Lowercase();
    m_filteredTracks.clear();
    for ( UInt32 t=0; t<(UInt32) m_keyTracks.size(); ++t )
    {
        const TKeyTrack& track = m_keyTracks[ t ];
        if ( TRACKFILTER_KEYED == m_trackFilter && track.keyTimesInMs.empty() )
            continue;
        if ( TRACKFILTER_SELECTED == m_trackFilter )
        {
            bool selected = false;
            for ( UInt32 n=0; n<(UInt32) m_selectedTrackNames.size() && !selected; ++n )
                selected = m_selectedTrackNames[ n ] == track.name;
            if ( !selected )
                continue;
        }
        if ( !text.IsNULLOrEmpty() && track.name.Lowercase().HasSubstr( text ) < 0 )
            continue;
        m_filteredTracks.push_back( t );
    }
    m_scrollDragging = false;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetClipListShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_clipListShown )
        return;
    m_clipListShown = shown;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsClipListShown( void ) const
{GUCEF_TRACE;

    return m_clipListShown;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetCompactMode( bool compact )
{GUCEF_TRACE;

    if ( compact == m_compact )
        return;
    m_compact = compact;
    m_dragging = false;
    m_boxing = false;
    m_scrollDragging = false;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsCompactMode( void ) const
{GUCEF_TRACE;

    return m_compact;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetTrackFilterShown( bool shown )
{GUCEF_TRACE;

    if ( shown == m_trackFilterShown )
        return;
    m_trackFilterShown = shown;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::IsTrackFilterShown( void ) const
{GUCEF_TRACE;

    return m_trackFilterShown;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetTrackFilter( ETrackFilter filter, const CString& text )
{GUCEF_TRACE;

    m_trackFilter = filter;
    m_trackFilterText = text;
    m_updatingWidgets = true;
    CCombobox* mode = GetWidgetAs< CCombobox >( "TrackFilterMode" );
    if ( GUCEF_NULL != mode && mode->GetSelectedIndex() != (Int32) filter )
        mode->SetSelectedIndex( (Int32) filter );
    CWidget* edit = GetWidget( "TrackFilterText" );
    if ( GUCEF_NULL != edit && edit->GetPropertyRef( EWidgetProperty_Text ) != text )
        edit->SetProperty( EWidgetProperty_Text, text );
    m_updatingWidgets = false;
    m_firstShownTrack = 0;
    ApplyTrackFilter();
}

/*-------------------------------------------------------------------------*/

CTimelineForm::ETrackFilter
CTimelineForm::GetTrackFilter( void ) const
{GUCEF_TRACE;

    return m_trackFilter;
}

/*-------------------------------------------------------------------------*/

const CString&
CTimelineForm::GetTrackFilterText( void ) const
{GUCEF_TRACE;

    return m_trackFilterText;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetSelectedTracks( const CString::StringVector& names )
{GUCEF_TRACE;

    m_selectedTrackNames = names;
    if ( TRACKFILTER_SELECTED == m_trackFilter )
        ApplyTrackFilter();
}

/*-------------------------------------------------------------------------*/

const CTimelineForm::TUInt32Vector&
CTimelineForm::GetFilteredTracks( void ) const
{GUCEF_TRACE;

    return m_filteredTracks;
}

/*-------------------------------------------------------------------------*/

CString
CTimelineForm::TrackFilterToString( ETrackFilter filter )
{GUCEF_TRACE;

    return (UInt32) filter < TrackFilterCount ? CString( TrackFilterTexts[ filter ] ) : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CTimelineForm::StringToTrackFilter( const CString& text, ETrackFilter& filter )
{GUCEF_TRACE;

    const CString lower = text.Lowercase();
    for ( UInt32 i=0; i<TrackFilterCount; ++i )
    {
        if ( lower == CString( TrackFilterTexts[ i ] ).Lowercase() )
        {
            filter = (ETrackFilter) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::SetMaxShownTrackRows( UInt32 rows )
{GUCEF_TRACE;

    if ( rows == m_maxShownRows )
        return;
    m_maxShownRows = rows;
    LayoutTracks();
}

/*-------------------------------------------------------------------------*/

UInt32
CTimelineForm::GetMaxShownTrackRows( void ) const
{GUCEF_TRACE;

    return m_maxShownRows;
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnClipChoiceChanged( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    CCombobox* choice = GetWidgetAs< CCombobox >( "ClipChoice" );
    if ( GUCEF_NULL != choice && choice->GetSelectedIndex() != m_selectedClip )
        SelectClip( choice->GetSelectedIndex() );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTrackFilterModeChanged( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    CCombobox* mode = GetWidgetAs< CCombobox >( "TrackFilterMode" );
    if ( GUCEF_NULL == mode || mode->GetSelectedIndex() < 0 || mode->GetSelectedIndex() >= (Int32) TrackFilterCount || mode->GetSelectedIndex() == (Int32) m_trackFilter )
        return;
    m_trackFilter = (ETrackFilter) mode->GetSelectedIndex();
    m_firstShownTrack = 0;
    ApplyTrackFilter();
    NotifyObservers( TrackFilterChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTrackFilterTextChanged( CORE::CNotifier* notifier    ,
                                         const CORE::CEvent& eventId  ,
                                         CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_updatingWidgets )
        return;
    CWidget* edit = GetWidget( "TrackFilterText" );
    if ( GUCEF_NULL == edit || edit->GetPropertyRef( EWidgetProperty_Text ) == m_trackFilterText )
        return;
    m_trackFilterText = edit->GetPropertyRef( EWidgetProperty_Text );
    m_firstShownTrack = 0;
    ApplyTrackFilter();
    NotifyObservers( TrackFilterChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTracksMouseDown( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CPointerEventData* pointer = static_cast< CPointerEventData* >( eventData );
    if ( GUCEF_NULL == pointer || MOUSEBUTTON_LEFT != pointer->button || !m_keyTracksShown || EVENTPHASE_TUNNEL == pointer->phase )
        return;
    pointer->handled = true;
    // the keys take Delete from here on
    CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
        context->SetFocus( GetWidget( "KeyTracks" ) );
    const bool shift = 0 != ( pointer->modifiers & INPUT::KEYMOD_SHIFT );
    const bool ctrl = 0 != ( pointer->modifiers & INPUT::KEYMOD_CTRL );
    m_pressX = m_pointerX = pointer->localX;
    m_pressY = m_pointerY = pointer->localY;
    m_pressAdds = shift || ctrl;
    m_dragOffsetInMs = 0;

    // the scroll bar: the thumb is dragged, a press beside it pages
    CRect bar, thumb;
    if ( GetScrollBarOnSurface( bar, thumb ) && pointer->localX >= bar.left - 2 && pointer->localX < bar.Right() + 2 )
    {
        if ( thumb.Contains( thumb.left, pointer->localY ) )
        {
            m_scrollDragging = true;
            m_scrollGrab = pointer->localY - thumb.top;
            DrawTracks();
        }
        else
            ScrollKeyTracks( pointer->localY < thumb.top ? -(Int32) GetShownTrackRows() : (Int32) GetShownTrackRows() );
        return;
    }

    TKeyRef hit;
    if ( HitKey( pointer->localX, pointer->localY, hit ) )
    {
        if ( ctrl && IsKeySelected( hit.track, hit.key ) )
        {
            for ( size_t i=0; i<m_selectedKeys.size(); ++i )
                if ( m_selectedKeys[ i ].track == hit.track && m_selectedKeys[ i ].key == hit.key )
                {
                    m_selectedKeys.erase( m_selectedKeys.begin() + i );
                    break;
                }
            NotifySelectionChanged();
            return;
        }
        if ( !IsKeySelected( hit.track, hit.key ) )
            SelectKey( hit.track, hit.key, shift || ctrl );
        m_dragging = true;
        return;
    }
    const Int32 row = RowAt( pointer->localY );
    Int32 laneLeft = 0, laneWidth = 0;
    GetLane( laneLeft, laneWidth );
    if ( row >= 0 && pointer->localX < laneLeft )
    {
        // the name: the keys of the row
        SelectKeysInRange( 0, GetClipLength(), TrackOfRow( (UInt32) row ), shift || ctrl );
        return;
    }
    m_boxing = true;
    DrawTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTracksMouseMove( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CPointerEventData* pointer = static_cast< const CPointerEventData* >( eventData );
    if ( GUCEF_NULL != pointer && EVENTPHASE_TUNNEL != pointer->phase && m_scrollDragging )
    {
        ScrollToThumb( pointer->localY - m_scrollGrab );
        return;
    }
    if ( GUCEF_NULL == pointer || EVENTPHASE_TUNNEL == pointer->phase || ( !m_dragging && !m_boxing ) )
        return;
    m_pointerX = pointer->localX;
    m_pointerY = pointer->localY;
    if ( m_dragging )
    {
        Int32 laneLeft = 0, laneWidth = 0;
        GetLane( laneLeft, laneWidth );
        const Int64 length = (Int64) GetClipLength();
        Int64 offset = ( (Int64) ( m_pointerX - m_pressX ) * length ) / (Int64) laneWidth;
        // the keys stay within the clip
        for ( size_t i=0; i<m_selectedKeys.size(); ++i )
        {
            const Int64 time = (Int64) m_keyTracks[ m_selectedKeys[ i ].track ].keyTimesInMs[ m_selectedKeys[ i ].key ];
            if ( time + offset < 0 )
                offset = -time;
            if ( time + offset > length )
                offset = length - time;
        }
        m_dragOffsetInMs = (Int32) offset;
    }
    DrawTracks();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTracksMouseUp( CORE::CNotifier* notifier    ,
                                const CORE::CEvent& eventId  ,
                                CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CPointerEventData* pointer = static_cast< const CPointerEventData* >( eventData );
    if ( GUCEF_NULL == pointer || MOUSEBUTTON_LEFT != pointer->button || EVENTPHASE_TUNNEL == pointer->phase )
        return;
    m_pointerX = pointer->localX;
    m_pointerY = pointer->localY;
    if ( m_scrollDragging )
    {
        m_scrollDragging = false;
        DrawTracks();
        return;
    }
    if ( m_dragging )
    {
        m_dragging = false;
        const Int32 offset = m_dragOffsetInMs;
        m_dragOffsetInMs = 0;
        if ( 0 == offset || !RequestMoveSelectedKeys( offset ) )
            DrawTracks();
        return;
    }
    if ( !m_boxing )
        return;
    m_boxing = false;
    const Int32 dx = m_pointerX - m_pressX;
    const Int32 dy = m_pointerY - m_pressY;
    if ( dx > -4 && dx < 4 && dy > -4 && dy < 4 )
    {
        // a click on a lane: the time goes there
        if ( !m_pressAdds )
            ClearKeySelection();
        if ( m_selectedClip >= 0 )
            ChangeTime( (Float64) XToTime( m_pressX ), true );
        DrawTracks();
        return;
    }
    // the keys in the box
    const Int32 topRow = RowAt( m_pressY < m_pointerY ? m_pressY : m_pointerY );
    Int32 bottomRow = RowAt( m_pressY < m_pointerY ? m_pointerY : m_pressY );
    if ( bottomRow < 0 )
        bottomRow = (Int32) GetShownTrackRows() - 1;
    const Int32 firstRow = topRow < 0 ? 0 : topRow;
    const UInt32 from = XToTime( m_pressX < m_pointerX ? m_pressX : m_pointerX );
    const UInt32 to = XToTime( m_pressX < m_pointerX ? m_pointerX : m_pressX );
    if ( !m_pressAdds )
        m_selectedKeys.clear();
    for ( Int32 r=firstRow; r<=bottomRow; ++r )
    {
        const Int32 shownTrack = TrackOfRow( (UInt32) r );
        if ( shownTrack < 0 )
            break;
        const UInt32 track = (UInt32) shownTrack;
        const TUInt32Vector& times = m_keyTracks[ track ].keyTimesInMs;
        for ( UInt32 k=0; k<(UInt32) times.size(); ++k )
            if ( times[ k ] >= from && times[ k ] <= to && !IsKeySelected( track, k ) )
                m_selectedKeys.push_back( TKeyRef( track, k ) );
    }
    NotifySelectionChanged();
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTracksMouseWheel( CORE::CNotifier* notifier    ,
                                   const CORE::CEvent& eventId  ,
                                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CWheelEventData* wheel = static_cast< CWheelEventData* >( eventData );
    if ( GUCEF_NULL == wheel || EVENTPHASE_TUNNEL == wheel->phase || m_filteredTracks.size() <= (size_t) GetShownTrackRows() )
        return;
    wheel->handled = true;
    ScrollKeyTracks( -wheel->delta );
}

/*-------------------------------------------------------------------------*/

void
CTimelineForm::OnTracksCaptureLost( CORE::CNotifier* notifier    ,
                                    const CORE::CEvent& eventId  ,
                                    CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_dragging && !m_boxing && !m_scrollDragging )
        return;
    m_dragging = false;
    m_boxing = false;
    m_scrollDragging = false;
    m_dragOffsetInMs = 0;
    DrawTracks();
}

/*-------------------------------------------------------------------------*/

const CString&
CTimelineForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CTimelineForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
