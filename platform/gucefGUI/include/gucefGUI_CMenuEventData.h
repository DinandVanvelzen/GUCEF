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

#ifndef GUCEF_GUI_CMENUEVENTDATA_H
#define GUCEF_GUI_CMENUEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef GUCEF_GUI_MENUTYPES_H
#include "gucefGUI_MenuTypes.h"
#define GUCEF_GUI_MENUTYPES_H
#endif /* GUCEF_GUI_MENUTYPES_H ? */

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
 *  The data of the events of the menus (CRadialMenu, CListMenu). It is a CItemEventData, so code that handles the
 *  ItemActivatedEvent of any widget finds the index of the item and its id ('item'). Which of the other values are filled
 *  depends on the event:
 *
 *  MenuOpenedEvent: size class, style, open trigger, whether the ring moved.
 *  FocusChangedEvent: index and id (or -1), focus source, input device.
 *  ItemActivatedEvent: index, id, label, user tag, activation path, input device.
 *  ItemRefusedEvent: index, id, reason.
 *  HoldStartedEvent, HoldCompletedEvent, HoldCanceledEvent: index, id, hold seconds.
 *  SubMenuRequestedEvent: index, id.
 *  MenuClosedEvent: close reason.
 *  SoundCueEvent: cue, sound id, variation (0, 1, 2 for the focus cue).
 *  AnnouncementEvent: text, announcement kind, whether it interrupts the one before.
 *  HapticRequestedEvent: haptic kind, input device.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuEventData : public CItemEventData
{
    public:

    CMenuEventData( void );
    virtual ~CMenuEventData();

    /** Sets every value back to its default */
    void Reset( void );

    void SetLabel( const CString& label );
    const CString& GetLabel( void ) const;

    void SetUserTag( UInt64 tag );
    UInt64 GetUserTag( void ) const;

    /** The reason of a disabled item (ItemRefusedEvent) */
    void SetReason( const CString& reason );
    const CString& GetReason( void ) const;

    void SetActivationPath( TMenuActivationPath path );
    TMenuActivationPath GetActivationPath( void ) const;

    void SetCloseReason( TMenuCloseReason reason );
    TMenuCloseReason GetCloseReason( void ) const;

    void SetFocusSource( TMenuFocusSource source );
    TMenuFocusSource GetFocusSource( void ) const;

    void SetInputDevice( TMenuInputDevice device );
    TMenuInputDevice GetInputDevice( void ) const;

    void SetSizeClass( TMenuSizeClass sizeClass );
    TMenuSizeClass GetSizeClass( void ) const;

    void SetStyle( TRadialMenuStyle style );
    TRadialMenuStyle GetStyle( void ) const;

    void SetOpenTrigger( TMenuOpenTrigger trigger );
    TMenuOpenTrigger GetOpenTrigger( void ) const;

    void SetMoved( bool moved );
    bool IsMoved( void ) const;

    void SetSoundCue( TMenuSoundCue cue );
    TMenuSoundCue GetSoundCue( void ) const;

    /** The sound id of the property of the cue (OpenSound, FocusSound, ...); may be empty */
    void SetSoundId( const CString& soundId );
    const CString& GetSoundId( void ) const;

    void SetVariation( UInt32 variation );
    UInt32 GetVariation( void ) const;

    void SetAnnouncement( const CString& text, TMenuAnnouncementKind kind, bool interrupt );
    const CString& GetAnnouncementText( void ) const;
    TMenuAnnouncementKind GetAnnouncementKind( void ) const;
    bool IsInterrupting( void ) const;

    void SetHoldSeconds( Float32 seconds );
    Float32 GetHoldSeconds( void ) const;

    void SetHapticKind( TMenuHapticKind kind );
    TMenuHapticKind GetHapticKind( void ) const;

    virtual MT::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name GetCloneableTypeName() says, see MT::CICloneable::CloneableAs() */
    static const char* CloneableTypeName( void );

    private:

    CString m_label;
    CString m_reason;
    CString m_soundId;
    CString m_announcementText;
    UInt64 m_userTag;
    Float32 m_holdSeconds;
    UInt32 m_variation;
    TMenuActivationPath m_activationPath;
    TMenuCloseReason m_closeReason;
    TMenuFocusSource m_focusSource;
    TMenuInputDevice m_inputDevice;
    TMenuSizeClass m_sizeClass;
    TRadialMenuStyle m_style;
    TMenuOpenTrigger m_openTrigger;
    TMenuSoundCue m_soundCue;
    TMenuAnnouncementKind m_announcementKind;
    TMenuHapticKind m_hapticKind;
    bool m_moved;
    bool m_interrupt;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUEVENTDATA_H ? */
