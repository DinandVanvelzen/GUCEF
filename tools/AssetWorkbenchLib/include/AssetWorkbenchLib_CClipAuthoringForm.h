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

#ifndef ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H
#define ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The clip authoring panel of the 3D view: the settings of the clip (name, length, loop, tags, applied together), the key
 *  actions (key the posed or the selected joints, key all bones, delete or select keys of the time line, ease the selected keys,
 *  copy and paste a pose, mirror the pose or the clip), an event at the current time, undo and redo, and the buttons New, Edit
 *  copy, Save and Close. It knows nothing of the clip: every button raises ActionRequestedEvent with the name of its action
 *  (GetActionNames()), and the owner reads the fields with the getters. The setters raise no events.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CClipAuthoringForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString: the action of the button */
    static void RegisterEvents( void );

    /** The easing choices, in the order of the list */
    static const char* const EaseChoices[];
    static const UInt32 EaseChoiceCount;

    CClipAuthoringForm( void );
    explicit CClipAuthoringForm( GUI::CIGUIContext* context );
    virtual ~CClipAuthoringForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** Shows the settings of the clip in the fields */
    void SetClipSettings( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags );

    /** The fields as the user left them; false for a length that is not a number */
    bool GetClipSettings( CORE::CString& name, Float32& duration, bool& loop, CORE::CString::StringVector& tags ) const;

    CORE::CString GetEase( void ) const;
    bool SetEase( const CORE::CString& ease );

    CORE::CString GetEventName( void ) const;
    void SetEventName( const CORE::CString& name );

    /** The string payload of an event to add ("<effect id>[@<socket>]" for "fx.play"); empty for none */
    CORE::CString GetEventPayload( void ) const;
    void SetEventPayload( const CORE::CString& payload );

    /** The integer payload of an event to add (the slot that pairs an "fx.play" with its "fx.stop"); 0 when the field is empty or no number */
    Int32 GetEventSlot( void ) const;
    void SetEventSlot( Int32 slot );

    /** What the clip is (Describe() of the session) and what happened last */
    void SetSummary( const CORE::CString& summary );
    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Enables the actions on a clip (else only New and Edit copy) and Undo and Redo with what they would do */
    void SetState( bool open, const CORE::CString& undo, const CORE::CString& redo );

    /** Presses a button by its action as a click does (tests, scripts); false for an unknown or disabled one */
    bool Press( const CORE::CString& action );

    /** The actions of the buttons */
    static void GetActionNames( CORE::CString::StringVector& actions );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CClipAuthoringForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CClipAuthoringForm( const CClipAuthoringForm& src );
    CClipAuthoringForm& operator=( const CClipAuthoringForm& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCLIPAUTHORINGFORM_H ? */
