/*
 *  AssetWorkbenchLib: the panel of clip authoring: keys, poses, ease, events, settings and saving of a clip, as a form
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "AssetWorkbenchLib_CClipAuthoringForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CClipAuthoringForm::ActionRequestedEvent = "GUCEF::ASSETWORKBENCH::CClipAuthoringForm::ActionRequestedEvent";

const char* const CClipAuthoringForm::EaseChoices[] = { "Smooth", "Linear", "Step", "EaseInQuad", "EaseOutQuad", "EaseInOutQuad", "EaseInCubic", "EaseOutCubic",
                                                        "EaseInOutCubic", "EaseInOutSine", "EaseOutBack", "EaseOutBounce" };
const UInt32 CClipAuthoringForm::EaseChoiceCount = sizeof( CClipAuthoringForm::EaseChoices ) / sizeof( CClipAuthoringForm::EaseChoices[ 0 ] );

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The height of the row of New, Edit copy, Save and Close */
const Int32 ButtonRowHeight = 32;
const Int32 RowHeight = 30;

/** A button: its widget name, its text and its tooltip; the action is the name in lower case */
struct SButton
{
    const char* name;
    const char* text;
    const char* tooltip;
};

const SButton Buttons[] =
{
    { "Apply", "Apply settings", "Gives the clip the name, length, loop and tags of the fields above (one step of undo)" },
    { "Key", "Key posed", "Keys the joints posed with the gizmo (joint edit Pose) and the selected joints at the time of the time line; all bones when none" },
    { "KeyAll", "Key all", "Keys every bone as the model shows it at the time of the time line" },
    { "DeleteKeys", "Delete keys", "Deletes the keys selected on the time line (Delete there does the same)" },
    { "SelectAll", "Select all", "Selects every key on the time line" },
    { "Ease", "Ease", "Gives the selected keys the curve chosen at the left: an easing for the segment after each key, or Smooth, Linear or Step for their whole tracks" },
    { "CopyPose", "Copy pose", "Keeps the pose the model shows, to paste it at another time" },
    { "PastePose", "Paste pose", "Keys the copied pose at the time of the time line" },
    { "MirrorPose", "Mirror pose", "Mirrors the keys at the time of the time line across the middle of the model: left becomes right" },
    { "MirrorClip", "Mirror clip", "Mirrors every key of the clip across the middle of the model" },
    { "AddEvent", "Add event", "Adds an event with the name at the left at the time of the time line; games are told when a clip passes it" },
    { "Undo", "Undo", "Undoes the last change of the clip" },
    { "Redo", "Redo", "Does the change that was undone again" },
    { "New", "New", "Starts a new clip on this model (2 s, nothing keyed)" },
    { "Copy", "Edit copy", "Starts a clip as a copy of what plays on the time line: a clip of the model, a placeholder or a library clip" },
    { "Save", "Save", "Saves the clip into the clip library with its tags: role space per profile when the rig is mapped, so games retarget it" },
    { "Close", "Close", "Closes the clip; changes that are not saved are asked about" }
};
const UInt32 ButtonCount = sizeof( Buttons ) / sizeof( Buttons[ 0 ] );

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

const SButton*
FindButton( const CORE::CString& nameOrAction )
{
    for ( UInt32 i=0; i<ButtonCount; ++i )
        if ( nameOrAction.Equals( Buttons[ i ].name, false ) )
            return &Buttons[ i ];
    return GUCEF_NULL;
}

void
AddButton( CORE::CDataNode& parent, const char* name, const CORE::CString& position, const CORE::CString& size )
{
    const SButton* spec = FindButton( name );
    CORE::CDataNode* button = GUI::CFormLayout::AddWidgetNode( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, spec->text );
    Set( button, GUI::EWidgetProperty_Tooltip, spec->tooltip );
}

/** A row of buttons that share its width */
void
AddButtonRow( CORE::CDataNode& parent, const char* rowName, const char* const* names, UInt32 count )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", rowName, "0,0 0,0", "1,0 0," + CORE::Int32ToString( RowHeight ) );
    Set( row, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    const Float32 share = 1.0f / (Float32) count;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString position = CORE::FloatToString( share * i ) + "," + ( 0 == i ? "0" : "3" ) + " 0,0";
        // the last one a pixel short: the shares are rounded, and the row must hold them at every width
        const CORE::CString size = CORE::FloatToString( share ) + "," + ( 1 == count ? "0" : ( i + 1 == count ? "-4" : "-3" ) ) + " 1,0";
        AddButton( *row, names[ i ], position, size );
    }
}

CORE::CDataNode*
AddField( CORE::CDataNode& parent, const CORE::CString& label, const char* type, const CORE::CString& name, const CORE::CString& tooltip )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", name + "Row", "0,0 0,0", "1,0 0," + CORE::Int32ToString( RowHeight ) );
    Set( row, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *row, "Label", name + "Label", "0,0 0,0", "0.3,-4 1,0" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( text, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( *row, type, name, "0.3,4 0,0", "0.7,-5 1,0" );
    Set( widget, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    return widget;
}

/** A field with a button at its right */
CORE::CDataNode*
AddFieldWithButton( CORE::CDataNode& parent, const char* type, const CORE::CString& name, const CORE::CString& tooltip, const char* button )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( parent, "Panel", name + "Row", "0,0 0,0", "1,0 0," + CORE::Int32ToString( RowHeight ) );
    Set( row, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* widget = GUI::CFormLayout::AddWidgetNode( *row, type, name, "0,0 0,0", "0.55,-3 1,0" );
    Set( widget, GUI::EWidgetProperty_Tooltip, tooltip );
    AddButton( *row, button, "0.55,3 0,0", "0.45,-4 1,0" );
    return widget;
}

CORE::CDataNode*
AddLabel( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, Int32 height, bool wrap, const CORE::CString& tooltip )
{
    CORE::CDataNode* label = GUI::CFormLayout::AddWidgetNode( parent, "Label", name, "0,0 0,0", "1,0 0," + CORE::Int32ToString( height ) );
    Set( label, GUI::EWidgetProperty_Text, text );
    Set( label, GUI::EWidgetProperty_VTextAlign, wrap ? "Top" : "Center" );
    Set( label, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    Set( label, GUI::EWidgetProperty_Tooltip, tooltip );
    if ( wrap )
        Set( label, GUI::EWidgetProperty_WordWrap, "true" );
    return label;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CClipAuthoringForm::RegisterEvents( void )
{GUCEF_TRACE;

    ActionRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CClipAuthoringForm::CClipAuthoringForm( void )
    : GUI::CFormEx()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CClipAuthoringForm::CClipAuthoringForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CClipAuthoringForm::~CClipAuthoringForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CClipAuthoringForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CClipAuthoringForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoringForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "ClipAuthoringRoot", "0,0 0,0", "1,0 1,0" );
    Set( root, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    // everything scrolls, so a short 3D view still shows three lines of the panel
    CORE::CDataNode* scroll = GUI::CFormLayout::AddWidgetNode( *root, "ScrollPanel", "ClipAuthoring", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* content = GUI::CFormLayout::AddWidgetNode( *scroll, "VBox", "Content", "0,0 0,0", "1,0 0,0" );
    Set( content, GUI::EWidgetProperty_Padding, "8" );
    Set( content, GUI::EWidgetProperty_Spacing, "6" );
    Set( content, GUI::EWidgetProperty_AutoHeight, "true" );

    AddLabel( *content, "Title", "Clip authoring", 26, false, "Pose the model with the joint gizmo (Skeleton: Pose), key it on the time line, save the clip to the clip library" );
    AddLabel( *content, "Summary", "No clip is being authored: New starts one", 44, true, "The clip: its length, tracks, keys and events, and whether it is saved" );
    CORE::CDataNode* buttons = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "ButtonRow", "0,0 0,0", "1,0 0," + CORE::Int32ToString( ButtonRowHeight ) );
    Set( buttons, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    AddButton( *buttons, "New", "0,0 0,0", "0.22,-3 1,0" );
    AddButton( *buttons, "Copy", "0.22,3 0,0", "0.3,-6 1,0" );
    AddButton( *buttons, "Save", "0.52,3 0,0", "0.22,-6 1,0" );
    AddButton( *buttons, "Close", "0.74,3 0,0", "0.26,-3 1,0" );
    AddField( *content, "Name", "Editbox", "ClipName", "the name of the clip, also its file name in the library" );
    AddField( *content, "Length (s)", "Editbox", "ClipLength", "the length of the clip in seconds" );
    AddField( *content, "Tags", "Editbox", "ClipTags", "tag paths separated by commas, such as emote/greet; the save puts the profile in front for each role space clip" );
    CORE::CDataNode* loopRow = GUI::CFormLayout::AddWidgetNode( *content, "Panel", "LoopRow", "0,0 0,0", "1,0 0," + CORE::Int32ToString( RowHeight ) );
    Set( loopRow, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* loop = GUI::CFormLayout::AddWidgetNode( *loopRow, "Checkbox", "ClipLoop", "0,0 0,0", "0.5,-3 1,0" );
    Set( loop, GUI::EWidgetProperty_Text, "Loops" );
    Set( loop, GUI::EWidgetProperty_Tooltip, "Whether the clip is meant to loop (idle, walk) or to play once (a gesture)" );
    AddButton( *loopRow, "Apply", "0.5,3 0,0", "0.5,-4 1,0" );

    AddLabel( *content, "KeysTitle", "Keys", 26, false, "Keys at the time of the time line; select keys on the key tracks of the time line" );
    const char* const keyRow[] = { "Key", "KeyAll" };
    AddButtonRow( *content, "KeyRow", keyRow, 2 );
    const char* const selectRow[] = { "DeleteKeys", "SelectAll" };
    AddButtonRow( *content, "SelectRow", selectRow, 2 );
    CORE::CDataNode* ease = AddFieldWithButton( *content, "Combobox", "EaseChoice", "The curve of the selected keys", "Ease" );
    CORE::CString items;
    for ( UInt32 i=0; i<EaseChoiceCount; ++i )
        items += ( 0 == i ? CORE::CString::Empty : CORE::CString( "\n" ) ) + EaseChoices[ i ];
    Set( ease, GUI::EWidgetProperty_Items, items );
    Set( ease, GUI::EWidgetProperty_SelectedIndex, "0" );
    const char* const poseRow[] = { "CopyPose", "PastePose" };
    AddButtonRow( *content, "PoseRow", poseRow, 2 );
    const char* const mirrorRow[] = { "MirrorPose", "MirrorClip" };
    AddButtonRow( *content, "MirrorRow", mirrorRow, 2 );
    CORE::CDataNode* eventName = AddFieldWithButton( *content, "Editbox", "EventName", "The name of an event to add at the time of the time line", "AddEvent" );
    Set( eventName, GUI::EWidgetProperty_Text, "event" );
    AddField( *content, "Payload", "Editbox", "EventPayload", "the text of the event to add; for fx.play and fx.stop: <effect id>[@<socket>], such as burn@chest" );
    AddField( *content, "Slot", "Editbox", "EventSlot", "the number of the event to add; for fx.play and fx.stop: the slot that pairs a play with its stop" );
    const char* const historyRow[] = { "Undo", "Redo" };
    AddButtonRow( *content, "HistoryRow", historyRow, 2 );
    AddLabel( *content, "Status", CORE::CString::Empty, 66, true, "What the last action did" );

    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();
    TEventCallback callback( this, &CClipAuthoringForm::OnButtonActivated );
    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* widget = GetWidget( Buttons[ i ].name );
        if ( GUCEF_NULL != widget )
            SubscribeTo( widget, GUI::CWidget::ActivatedEvent, callback );
    }
    SetState( false, CORE::CString::Empty, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetClipSettings( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "ClipName" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, name );
    widget = GetWidget( "ClipLength" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, CORE::FloatToString( duration ) );
    widget = GetWidget( "ClipLoop" );
    if ( GUCEF_NULL != widget )
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, loop );
    CORE::CString text;
    for ( size_t t=0; t<tags.size(); ++t )
        text += ( 0 == t ? CORE::CString::Empty : CORE::CString( ", " ) ) + tags[ t ];
    widget = GetWidget( "ClipTags" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoringForm::GetClipSettings( CORE::CString& name, Float32& duration, bool& loop, CORE::CString::StringVector& tags ) const
{GUCEF_TRACE;

    CClipAuthoringForm* self = const_cast< CClipAuthoringForm* >( this );
    GUI::CWidget* widget = self->GetWidget( "ClipName" );
    name = GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
    widget = self->GetWidget( "ClipLoop" );
    loop = GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
    tags.clear();
    widget = self->GetWidget( "ClipTags" );
    if ( GUCEF_NULL != widget )
    {
        const CORE::CString::StringVector parts = widget->GetProperty( GUI::EWidgetProperty_Text ).ParseElements( ',', false );
        for ( size_t p=0; p<parts.size(); ++p )
        {
            const CORE::CString tag = parts[ p ].Trim( true ).Trim( false );
            if ( !tag.IsNULLOrEmpty() )
                tags.push_back( tag );
        }
    }
    widget = self->GetWidget( "ClipLength" );
    const CORE::CString length = GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
    duration = CORE::StringToFloat( length );
    return !length.IsNULLOrEmpty() && duration > 0.0f;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipAuthoringForm::GetEase( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CClipAuthoringForm* >( this )->GetWidget( "EaseChoice" );
    const Int32 index = GUCEF_NULL != widget ? widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : 0;
    return index >= 0 && (UInt32) index < EaseChoiceCount ? CORE::CString( EaseChoices[ index ] ) : CORE::CString( EaseChoices[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoringForm::SetEase( const CORE::CString& ease )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "EaseChoice" );
    for ( UInt32 i=0; i<EaseChoiceCount && GUCEF_NULL != widget; ++i )
        if ( ease.Equals( EaseChoices[ i ], false ) )
        {
            widget->SetProperty( GUI::EWidgetProperty_SelectedIndex, CORE::UInt32ToString( i ) );
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipAuthoringForm::GetEventName( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CClipAuthoringForm* >( this )->GetWidget( "EventName" );
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetEventName( const CORE::CString& name )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "EventName" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipAuthoringForm::GetEventPayload( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CClipAuthoringForm* >( this )->GetWidget( "EventPayload" );
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetEventPayload( const CORE::CString& payload )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "EventPayload" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, payload );
}

/*-------------------------------------------------------------------------*/

Int32
CClipAuthoringForm::GetEventSlot( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CClipAuthoringForm* >( this )->GetWidget( "EventSlot" );
    const CORE::CString text = GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ).Trim( true ).Trim( false ) : CORE::CString::Empty;
    return text.IsNULLOrEmpty() ? 0 : CORE::StringToInt32( text, 0 );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetEventSlot( Int32 slot )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "EventSlot" );
    if ( GUCEF_NULL != widget )
        widget->SetProperty( GUI::EWidgetProperty_Text, 0 == slot ? CORE::CString::Empty : CORE::Int32ToString( slot ) );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetSummary( const CORE::CString& summary )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Summary" );
    if ( GUCEF_NULL != widget )
    {
        widget->SetProperty( GUI::EWidgetProperty_Text, summary );
        widget->SetProperty( GUI::EWidgetProperty_Tooltip, summary );
    }
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( "Status" );
    if ( GUCEF_NULL != widget )
    {
        widget->SetProperty( GUI::EWidgetProperty_Text, status );
        widget->SetProperty( GUI::EWidgetProperty_Tooltip, status.IsNULLOrEmpty() ? CORE::CString( "What the last action did" ) : status );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CClipAuthoringForm::GetStatus( void ) const
{GUCEF_TRACE;

    GUI::CWidget* widget = const_cast< CClipAuthoringForm* >( this )->GetWidget( "Status" );
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::SetState( bool open, const CORE::CString& undo, const CORE::CString& redo )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        GUI::CWidget* widget = GetWidget( Buttons[ i ].name );
        if ( GUCEF_NULL == widget )
            continue;
        const CORE::CString name = Buttons[ i ].name;
        bool enabled = open;
        if ( "New" == name || "Copy" == name )
            enabled = true;
        else
        if ( "Undo" == name )
            enabled = open && !undo.IsNULLOrEmpty();
        else
        if ( "Redo" == name )
            enabled = open && !redo.IsNULLOrEmpty();
        widget->SetBoolProperty( GUI::EWidgetProperty_Enabled, enabled );
        if ( "Undo" == name || "Redo" == name )
        {
            const CORE::CString& what = "Undo" == name ? undo : redo;
            widget->SetProperty( GUI::EWidgetProperty_Tooltip, what.IsNULLOrEmpty() ? CORE::CString( Buttons[ i ].tooltip ) : CORE::CString( Buttons[ i ].text ) + ": " + what );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CClipAuthoringForm::Press( const CORE::CString& action )
{GUCEF_TRACE;

    const SButton* spec = FindButton( action );
    GUI::CWidget* widget = GUCEF_NULL != spec ? GetWidget( spec->name ) : GUCEF_NULL;
    if ( GUCEF_NULL == widget || !widget->IsEnabled() )
        return false;
    OnButtonActivated( widget, GUI::CWidget::ActivatedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::GetActionNames( CORE::CString::StringVector& actions )
{GUCEF_TRACE;

    actions.clear();
    for ( UInt32 i=0; i<ButtonCount; ++i )
        actions.push_back( CORE::CString( Buttons[ i ].name ).Lowercase() );
}

/*-------------------------------------------------------------------------*/

void
CClipAuthoringForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ButtonCount; ++i )
    {
        if ( notifier != GetWidget( Buttons[ i ].name ) )
            continue;
        CORE::TCloneableString data( CORE::CString( Buttons[ i ].name ).Lowercase() );
        NotifyObservers( ActionRequestedEvent, &data );
        return;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
