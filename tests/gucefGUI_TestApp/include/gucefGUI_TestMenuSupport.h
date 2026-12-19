/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_GUI_TESTMENUSUPPORT_H
#define GUCEF_GUI_TESTMENUSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CRADIALMENU_H
#include "gucefGUI_CRadialMenu.h"
#define GUCEF_GUI_CRADIALMENU_H
#endif /* GUCEF_GUI_CRADIALMENU_H ? */

#ifndef GUCEF_GUI_CMENUEVENTDATA_H
#include "gucefGUI_CMenuEventData.h"
#define GUCEF_GUI_CMENUEVENTDATA_H
#endif /* GUCEF_GUI_CMENUEVENTDATA_H ? */

#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace MenuTest {

using namespace GUCEF;

/** Writes down every event of a menu as a line of text, in order */
class CMenuEventLog : public CORE::CObserver
{
    public:

    GUCEF::vector< CORE::CString > entries;

    explicit CMenuEventLog( CORE::CNotifier* menu )
        : CORE::CObserver()
        , entries()
    {
        SubscribeTo( menu, GUI::CRadialMenu::MenuOpenedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::MenuClosedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::FocusChangedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::ItemRefusedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::HoldStartedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::HoldCompletedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::HoldCanceledEvent );
        SubscribeTo( menu, GUI::CRadialMenu::SubMenuRequestedEvent );
        SubscribeTo( menu, GUI::CRadialMenu::SoundCueEvent );
        SubscribeTo( menu, GUI::CRadialMenu::AnnouncementEvent );
        SubscribeTo( menu, GUI::CRadialMenu::HapticRequestedEvent );
        SubscribeTo( menu, GUI::CWidget::ItemActivatedEvent );
    }

    virtual ~CMenuEventLog() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == eventData || !eventData->IsCloneableType( GUI::CMenuEventData::CloneableTypeName() ) )
            return;
        const GUI::CMenuEventData& data = *static_cast< const GUI::CMenuEventData* >( eventData );
        CORE::CString entry;
        if ( GUI::CRadialMenu::MenuOpenedEvent == id )
            entry = "opened";
        else
        if ( GUI::CRadialMenu::MenuClosedEvent == id )
            entry = "closed:" + CORE::Int32ToString( (Int32) data.GetCloseReason() );
        else
        if ( GUI::CRadialMenu::FocusChangedEvent == id )
            entry = "focus:" + CORE::Int32ToString( data.index );
        else
        if ( GUI::CRadialMenu::ItemRefusedEvent == id )
            entry = "refused:" + data.item + ":" + data.GetReason();
        else
        if ( GUI::CRadialMenu::HoldStartedEvent == id )
            entry = "hold.start:" + data.item;
        else
        if ( GUI::CRadialMenu::HoldCompletedEvent == id )
            entry = "hold.complete:" + data.item;
        else
        if ( GUI::CRadialMenu::HoldCanceledEvent == id )
            entry = "hold.cancel";
        else
        if ( GUI::CRadialMenu::SubMenuRequestedEvent == id )
            entry = "submenu:" + data.item;
        else
        if ( GUI::CRadialMenu::SoundCueEvent == id )
            entry = "sound:" + CORE::Int32ToString( (Int32) data.GetSoundCue() ) + ":" + CORE::UInt32ToString( data.GetVariation() );
        else
        if ( GUI::CRadialMenu::AnnouncementEvent == id )
            entry = "announce:" + data.GetAnnouncementText();
        else
        if ( GUI::CRadialMenu::HapticRequestedEvent == id )
            entry = "haptic:" + CORE::Int32ToString( (Int32) data.GetHapticKind() );
        else
        if ( GUI::CWidget::ItemActivatedEvent == id )
            entry = "activated:" + data.item + ":" + CORE::Int32ToString( (Int32) data.GetActivationPath() );
        entries.push_back( entry );
    }

    void Clear( void ) { entries.clear(); }

    /** The position of the first entry that is the text, -1 when there is none */
    Int32 Find( const CORE::CString& entry ) const
    {
        for ( UInt32 i=0; i<(UInt32) entries.size(); ++i )
            if ( entries[ i ] == entry )
                return (Int32) i;
        return -1;
    }

    bool Has( const CORE::CString& entry ) const { return Find( entry ) >= 0; }

    /** The number of entries that start with the text */
    UInt32 Count( const CORE::CString& prefix ) const
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<(UInt32) entries.size(); ++i )
            if ( 0 == entries[ i ].HasSubstr( prefix, 0, true, false ) )
                ++count;
        return count;
    }
};

inline CORE::CString
Activated( const char* id, GUI::TMenuActivationPath path )
{
    return CORE::CString( "activated:" ) + id + ":" + CORE::Int32ToString( (Int32) path );
}

inline CORE::CString
Closed( GUI::TMenuCloseReason reason )
{
    return "closed:" + CORE::Int32ToString( (Int32) reason );
}

inline CORE::CString
Sound( GUI::TMenuSoundCue cue, UInt32 variation = 0 )
{
    return "sound:" + CORE::Int32ToString( (Int32) cue ) + ":" + CORE::UInt32ToString( variation );
}

}; /* namespace MenuTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_TESTMENUSUPPORT_H ? */
