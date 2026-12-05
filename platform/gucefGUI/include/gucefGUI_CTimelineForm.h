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
#ifndef GUCEF_GUI_CTIMELINEFORM_H
#define GUCEF_GUI_CTIMELINEFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A time line control: a list of clips (a name and a length each), play, pause, step back and step forward, a slider for
 *  the time, a speed choice, a loop check box and a readout of the time. The form keeps the current time of the selected
 *  clip and advances it while playing: Update() does it with the time that passed, and the form calls it on every
 *  FrameStartedEvent of its context, so a form in a context that renders frames plays on its own. A test drives it with a
 *  manual clock by calling Update().
 *
 *  Times are in milliseconds. The form knows nothing of what a clip is: the application gives names and lengths and reacts
 *  to the events.
 *
 *  Events (notified by the form, the changes of the user and those made through the functions alike):
 *      ClipSelectedEvent           TCloneableInt32 with the index of the clip, -1 when none is selected
 *      TimeChangedEvent            TTimeChangedEventData: the time and whether the user scrubbed (slider, keys of the slider)
 *      PlayStateChangedEvent       TCloneableBool: playing or not
 *
 *  Keys: Space plays and pauses while the clips, the slider or the form itself has the focus; the list and the slider keep
 *  their own keys (Up and Down choose a clip, Left and Right move the slider); the buttons and the check box are activated
 *  as every button and check box is. A clip of length 0 plays nothing: Play() refuses.
 *
 *  Key tracks (optional, SetKeyTracksShown()): rows below the clips, one per track of keys the application gives (a name
 *  and the times of its keys), drawn on a lane that spans the time of the slider, with a line at the current time. A
 *  click on a key selects it (Shift adds, Ctrl toggles), a click on the name of a row selects the keys of the row, a drag
 *  over a lane selects the keys in the box, a click on a lane without a drag moves the time there. Dragging selected
 *  keys asks to move them (KeysMoveRequestedEvent, the offset in milliseconds), Delete asks to delete them
 *  (KeysDeleteRequestedEvent): the form changes no keys itself, the application does and gives the tracks again
 *  (SetKeyTracks()); the selection follows the keys by track name and time. The wheel scrolls the rows when there are
 *  more than MaxShownTrackRows.
 *
 *  Events of the key tracks:
 *      KeySelectionChangedEvent    no data: GetSelectedKeys() says which keys are selected
 *      KeysMoveRequestedEvent      TCloneableInt32 with the offset in milliseconds
 *      KeysDeleteRequestedEvent    no data
 *
 *  Options for hosts that show the clips elsewhere or have little room:
 *      SetClipListShown( false )   no list of clips (the application selects them with SelectClip()); the rows of the key tracks
 *                                  or the transport take its room
 *      SetCompactMode( true )      one row: play, pause, a list of the clips (while the clip list is shown), the time slider and
 *                                  the readout; the key tracks, the steps, the speed and the loop box are hidden
 *      SetTrackFilterShown( true ) a row above the key tracks: All, Keyed (tracks with keys) or Selected (the tracks the
 *                                  application names with SetSelectedTracks(), the joints selected in a view), and a text the
 *                                  names must contain (SetTrackFilter() does the same); TrackFilterChangedEvent when the user
 *                                  changes it. The rows show the tracks that pass, in their order
 *      SetMaxShownTrackRows( n )   at most n rows at once (MaxShownTrackRows by default; 0: as many as the height holds); more
 *                                  rows scroll with the wheel and with the scroll bar at the right end of the rows
 *
 *  GetPreferredHeight() is the height the form needs: two rows of clips at least (when shown), the filter row and the shown key
 *  track rows, and the transport (one row in compact mode); the host of the form gives it that height.
 *
 *  The form builds its layout in code, as a window (Build()) or in the place of a widget of another form (Build( placeholder )).
 */
class GUCEF_GUI_PUBLIC_CPP CTimelineForm : public CFormEx
{
    public:

    static const CORE::CEvent ClipSelectedEvent;
    static const CORE::CEvent TimeChangedEvent;
    static const CORE::CEvent PlayStateChangedEvent;
    static const CORE::CEvent KeySelectionChangedEvent;
    static const CORE::CEvent KeysMoveRequestedEvent;
    static const CORE::CEvent KeysDeleteRequestedEvent;
    static const CORE::CEvent TrackFilterChangedEvent;  /**< no data: the user changed the filter of the key tracks */

    static void RegisterEvents( void );

    /** Which key tracks the rows show */
    enum ETrackFilter
    {
        TRACKFILTER_ALL = 0     ,   /**< every track */
        TRACKFILTER_KEYED       ,   /**< the tracks that have keys */
        TRACKFILTER_SELECTED        /**< the tracks SetSelectedTracks() names */
    };

    /** A clip of the application: shown as its name and length */
    struct GUCEF_GUI_PUBLIC_CPP SClip
    {
        CString name;
        UInt32 lengthInMs;

        SClip( void );
        SClip( const CString& clipName, UInt32 clipLengthInMs );
    };
    typedef struct SClip TClip;
    typedef GUCEF::vector< TClip > TClipVector;

    /** The data of TimeChangedEvent */
    struct STimeChange
    {
        UInt32 timeInMs;
        bool scrubbed;          /**< the user moved the slider (else playing, a step or a function made the change) */
    };
    typedef struct STimeChange TTimeChange;
    typedef CORE::CTCloneableObj< TTimeChange > TTimeChangedEventData;

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** A track of keys of the application: shown as its name and a mark per key time */
    struct GUCEF_GUI_PUBLIC_CPP SKeyTrack
    {
        CString name;
        TUInt32Vector keyTimesInMs;     /**< ascending */

        SKeyTrack( void );
        explicit SKeyTrack( const CString& trackName );
    };
    typedef struct SKeyTrack TKeyTrack;
    typedef GUCEF::vector< TKeyTrack > TKeyTrackVector;

    /** A key: the index of its track and its index in the track */
    struct GUCEF_GUI_PUBLIC_CPP SKeyRef
    {
        UInt32 track;
        UInt32 key;

        SKeyRef( void );
        SKeyRef( UInt32 trackIndex, UInt32 keyIndex );
    };
    typedef struct SKeyRef TKeyRef;
    typedef GUCEF::vector< TKeyRef > TKeyRefVector;

    /** The most key track rows shown at once; more scroll */
    enum { MaxShownTrackRows = 6 };

    /** The speeds the speed choice offers, in the order it lists them */
    enum ESpeedChoices
    {
        SpeedCount = 5
    };

    CTimelineForm( void );

    explicit CTimelineForm( CIGUIContext* context );

    virtual ~CTimelineForm();

    /** Makes the form as a window of the context; false when it has no context */
    bool Build( const CString& title = "Time line" );

    /** Makes the form in the place of 'placeholder', which it fills (as a settings page is built in its pane) */
    bool Build( CWidget* placeholder );

    /*
     *  Clips
     */

    void SetClips( const TClipVector& clips );

    void AddClip( const CString& name, UInt32 lengthInMs );

    void ClearClips( void );

    const TClipVector& GetClips( void ) const;

    /** Selects a clip (-1: none); the time goes to 0 and playing goes on; false for an index that is no clip */
    bool SelectClip( Int32 index );

    Int32 GetSelectedClip( void ) const;

    /** The length of the selected clip, 0 when none is selected */
    UInt32 GetClipLength( void ) const;

    /*
     *  Time and playing
     */

    /** Moves to a time, kept within the clip; false without a selected clip */
    bool SetTime( UInt32 timeInMs );

    UInt32 GetTime( void ) const;

    /** Plays the selected clip; from the start when it was at its end. False without a clip or for a clip of length 0 */
    bool Play( void );

    void Pause( void );

    bool IsPlaying( void ) const;

    /** Whether the user drags selected keys now */
    bool IsDraggingKeys( void ) const;

    /** A step of the step buttons, 33 ms by default (about a frame at 30 per second) */
    void SetStepInMs( UInt32 stepInMs );

    UInt32 GetStepInMs( void ) const;

    bool StepForward( void );

    bool StepBack( void );

    /** The speed that time passes at while playing; the choice of the speed list sets it too. Any value above 0 */
    bool SetSpeed( Float32 speed );

    Float32 GetSpeed( void ) const;

    void SetLooping( bool loop );

    bool IsLooping( void ) const;

    /** Lets time pass: advances the time of a clip that plays by 'deltaInMs' times the speed; at the end it loops or pauses */
    void Update( UInt32 deltaInMs );

    /*
     *  Key tracks
     */

    /** Gives the tracks; selected keys stay selected when their track (by name) has a key at the same time */
    void SetKeyTracks( const TKeyTrackVector& tracks );

    const TKeyTrackVector& GetKeyTracks( void ) const;

    void SetKeyTracksShown( bool shown );

    bool AreKeyTracksShown( void ) const;

    /** Selects a key, alone or added to the selection; false for a key that is not there */
    bool SelectKey( UInt32 track, UInt32 key, bool add = false );

    /** Selects the keys from 'fromInMs' to 'toInMs' of a track (-1: of every track), alone or added; returns how many are selected */
    UInt32 SelectKeysInRange( UInt32 fromInMs, UInt32 toInMs, Int32 track = -1, bool add = false );

    void ClearKeySelection( void );

    const TKeyRefVector& GetSelectedKeys( void ) const;

    bool IsKeySelected( UInt32 track, UInt32 key ) const;

    /** Asks to move the selected keys by an offset, as a drag does (KeysMoveRequestedEvent); false without a selection or offset */
    bool RequestMoveSelectedKeys( Int32 offsetInMs );

    /** Asks to delete the selected keys, as the Delete key does (KeysDeleteRequestedEvent); false without a selection */
    bool RequestDeleteSelectedKeys( void );

    /** Scrolls the rows of the key tracks by a number of rows (positive: down) */
    void ScrollKeyTracks( Int32 rows );

    /** The first track shown in the rows */
    UInt32 GetFirstShownTrack( void ) const;

    /** Where a key is drawn, in the coordinates of the GUI context; false when it is not shown (tests and scripts drag it there) */
    bool GetKeyPoint( UInt32 track, UInt32 key, Int32& x, Int32& y ) const;

    /** The height the form needs in logical pixels: the clips (two rows at least), the key track rows when shown, the transport */
    UInt32 GetPreferredHeight( void );

    /*
     *  Options
     */

    /** The list of the clips (true, the default) or none */
    void SetClipListShown( bool shown );

    bool IsClipListShown( void ) const;

    /** One row of transport (see the class); false, the default: the full form */
    void SetCompactMode( bool compact );

    bool IsCompactMode( void ) const;

    /** The filter row above the key tracks (false by default); the filter applies also while its row is hidden */
    void SetTrackFilterShown( bool shown );

    bool IsTrackFilterShown( void ) const;

    /** Which tracks the rows show: the filter and a text the names must contain (any case; empty: every name) */
    void SetTrackFilter( ETrackFilter filter, const CString& text = CString::Empty );

    ETrackFilter GetTrackFilter( void ) const;

    const CString& GetTrackFilterText( void ) const;

    /** The names of the tracks that count as selected for TRACKFILTER_SELECTED (the joints selected in a view) */
    void SetSelectedTracks( const CString::StringVector& names );

    /** The tracks the filter lets through, as indices into GetKeyTracks(), in their order */
    const TUInt32Vector& GetFilteredTracks( void ) const;

    /** "All", "Keyed", "Selected" */
    static CString TrackFilterToString( ETrackFilter filter );

    static bool StringToTrackFilter( const CString& text, ETrackFilter& filter );

    /** At most this many key track rows at once; 0: as many as the height of the form holds */
    void SetMaxShownTrackRows( UInt32 rows );

    UInt32 GetMaxShownTrackRows( void ) const;

    /** Whether more tracks pass the filter than rows are shown: the rows scroll, with a scroll bar at their right end */
    bool AreKeyTracksScrollable( void ) const;

    /** The scroll bar of the rows and its thumb, in the coordinates of the context; false when the rows do not scroll */
    bool GetTrackScrollBar( CRect& bar, CRect& thumb ) const;

    /** The readout text for a time and a length, "m:ss.mmm / m:ss.mmm" */
    static CString FormatTime( UInt32 timeInMs, UInt32 lengthInMs );

    /** The speed of an entry of the speed choice */
    static Float32 GetSpeedOfChoice( UInt32 index );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CTimelineForm > TEventCallback;

    void OnPlayActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPauseActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStepBackActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStepForwardActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnClipsSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTimeValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSpeedValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLoopChecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnLoopUnchecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTracksMouseDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTracksMouseMove( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTracksMouseUp( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTracksMouseWheel( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTracksCaptureLost( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnClipChoiceChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTrackFilterModeChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTrackFilterTextChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Makes the list of the tracks that pass the filter again, and the rows */
    void ApplyTrackFilter( void );

    /** The track a row shows, -1 for none */
    Int32 TrackOfRow( UInt32 row ) const;

    /** Places the transport for the mode: two rows at the bottom, or one row in compact mode */
    void PlaceTransport( void );

    /** The scroll bar of the rows in the coordinates of the surface; false when the rows do not scroll */
    bool GetScrollBarOnSurface( CRect& bar, CRect& thumb ) const;

    /** Scrolls the rows so that the thumb of the scroll bar has its top at a y of the surface */
    void ScrollToThumb( Int32 thumbTop );

    void BuildLayout( CORE::CDataNode& layout, bool asWindow, const CString& title );
    void UpdateWidgets( void );
    void ShowClips( void );
    void ChangeTime( Float64 timeInMs, bool scrubbed );
    void ChangePlayState( bool playing );

    /** Places the clips, the key tracks and the slider for the rows the tracks need */
    void LayoutTracks( void );

    /** Draws the key tracks */
    void DrawTracks( void );

    Int32 GetTrackRowHeight( void );

    UInt32 GetShownTrackRows( void ) const;

    /** The lane of the key tracks in the coordinates of the surface: its left and its width */
    void GetLane( Int32& left, Int32& width ) const;

    Int32 TimeToX( UInt32 timeInMs ) const;

    UInt32 XToTime( Int32 x ) const;

    /** The key at a point of the surface; false for none */
    bool HitKey( Int32 x, Int32 y, TKeyRef& hit ) const;

    /** The row at a y of the surface, -1 for none */
    Int32 RowAt( Int32 y ) const;

    void NotifySelectionChanged( void );

    CTimelineForm( const CTimelineForm& src );
    CTimelineForm& operator=( const CTimelineForm& src );

    private:

    TClipVector m_clips;
    Int32 m_selectedClip;
    Float64 m_time;
    bool m_playing;
    Float32 m_speed;
    bool m_loop;
    UInt32 m_stepInMs;
    bool m_updatingWidgets;
    bool m_frameSubscribed;
    TKeyTrackVector m_keyTracks;
    TKeyRefVector m_selectedKeys;
    bool m_keyTracksShown;
    UInt32 m_firstShownTrack;
    Int32 m_selectionShift;         /**< the offset of a move that was asked: the selection follows the keys to their new times */
    Int32 m_nameWidth;              /**< the room of the names of the rows, measured */
    Int32 m_rowHeight;
    Int32 m_drawnWidth;             /**< the width of the surface at the last drawing */
    Int32 m_laidOutRows;            /**< the rows LayoutTracks() made room for, -1 for none */
    bool m_dragging;                /**< selected keys are dragged */
    bool m_boxing;                  /**< a box is drawn over the lanes */
    bool m_pressAdds;               /**< the press of the box or drag had Shift or Ctrl */
    Int32 m_pressX;
    Int32 m_pressY;
    Int32 m_pointerX;
    Int32 m_pointerY;
    Int32 m_dragOffsetInMs;
    Int32 m_readoutRoom;            /**< the room of the readout at the end of the slider row */
    Int32 m_fitRows;                /**< the key track rows that fit in the height of the form */
    Int32 m_laidOutHeight;          /**< the height of the form LayoutTracks() fitted the rows to */
    bool m_clipListShown;
    bool m_compact;
    bool m_trackFilterShown;
    ETrackFilter m_trackFilter;
    CString m_trackFilterText;
    CString::StringVector m_selectedTrackNames;
    TUInt32Vector m_filteredTracks;  /**< the tracks that pass the filter; m_firstShownTrack is a place in it */
    UInt32 m_maxShownRows;
    bool m_scrollDragging;           /**< the thumb of the scroll bar of the rows is dragged */
    Int32 m_scrollGrab;              /**< where in the thumb it was taken */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */
