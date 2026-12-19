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

#ifndef GUCEF_GUI_CMENUITEM_H
#define GUCEF_GUI_CMENUITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

class CMenuModel;

/**
 *  One command of a menu (CMenuModel) as the application describes it: an id the events report, the label that is always
 *  shown, an icon name the skin resolves, a longer description, the fixed compass direction in a compass ring, the action
 *  whose binding the key badge shows, enabled or disabled with the reason, a role, how a consequential item is confirmed,
 *  a check mark, a separator before it in a list, a sub-menu and a number of the application.
 *
 *  A disabled item can take the focus, shows its reason and refuses to run. A primary item is never consequential: an item
 *  whose confirm mode asks for a hold or a second press does not become primary, and a primary item does not take such a
 *  confirm mode (the call keeps the old value and logs a warning), so a quick accept after opening never runs an item that
 *  needs a confirmation.
 */
class GUCEF_GUI_PUBLIC_CPP CMenuItem
{
    public:

    enum ECompassDirection
    {
        COMPASS_AUTO    = 0 ,   /**< placed by the layout: the next free direction clockwise from north, or evenly */
        COMPASS_N       = 1 ,
        COMPASS_NE      = 2 ,
        COMPASS_E       = 3 ,
        COMPASS_SE      = 4 ,
        COMPASS_S       = 5 ,
        COMPASS_SW      = 6 ,
        COMPASS_W       = 7 ,
        COMPASS_NW      = 8
    };

    enum ERole
    {
        ROLE_NORMAL         = 0 ,
        ROLE_PRIMARY        = 1 ,   /**< the default of the subject: opening focus and double activation */
        ROLE_CONSEQUENTIAL  = 2 ,   /**< cannot be undone: protected on every fast path */
        ROLE_CLOSE          = 3     /**< the close item a radial menu adds */
    };

    enum EConfirmMode
    {
        CONFIRM_BY_ROLE     = 0 ,   /**< consequential items confirm as the input form asks, others run at once */
        CONFIRM_NONE        = 1 ,
        CONFIRM_HOLD        = 2 ,   /**< always a hold (or a second press when the preferences ask for it) */
        CONFIRM_PRESS_TWICE = 3
    };

    CMenuItem( void );

    CMenuItem( const CString& id, const CString& label, const CString& icon = CString::Empty, ECompassDirection direction = COMPASS_AUTO );

    void SetId( const CString& id );
    const CString& GetId( void ) const;

    void SetLabel( const CString& label );
    const CString& GetLabel( void ) const;

    void SetIcon( const CString& iconName );
    const CString& GetIcon( void ) const;

    void SetDescription( const CString& text );
    const CString& GetDescription( void ) const;

    void SetDirection( ECompassDirection direction );
    ECompassDirection GetDirection( void ) const;

    void SetShortcutActionId( const CString& actionId );
    const CString& GetShortcutActionId( void ) const;

    void SetShortcutText( const CString& text );
    const CString& GetShortcutText( void ) const;

    void SetEnabled( bool enabled, const CString& disabledReason = CString::Empty );
    bool IsEnabled( void ) const;
    const CString& GetDisabledReason( void ) const;

    /** False (and the role stays) for ROLE_PRIMARY on an item whose confirm mode asks for a confirmation */
    bool SetRole( ERole role );
    ERole GetRole( void ) const;

    /** False (and the mode stays) for a hold or press twice on a primary item */
    bool SetConfirmMode( EConfirmMode mode );
    EConfirmMode GetConfirmMode( void ) const;

    /** Whether running the item needs a confirmation on the protected paths: ROLE_CONSEQUENTIAL with CONFIRM_BY_ROLE, or CONFIRM_HOLD or CONFIRM_PRESS_TWICE */
    bool IsConsequential( void ) const;

    void SetChecked( bool checked );
    bool IsChecked( void ) const;

    void SetSeparatorBefore( bool separator );
    bool HasSeparatorBefore( void ) const;

    /** A model of the application that opens from this item; not owned, it must live while the menu shows it */
    void SetSubMenu( const CMenuModel* subMenu );
    const CMenuModel* GetSubMenu( void ) const;

    /** The sub-menu is made when it is about to open: the menu raises SubMenuRequestedEvent and the application calls SetSubMenu() */
    void SetSubMenuDeferred( bool deferred );
    bool IsSubMenuDeferred( void ) const;

    /** Whether the item opens a sub-menu (one set, or a deferred one) */
    bool HasSubMenu( void ) const;

    void SetUserTag( UInt64 tag );
    UInt64 GetUserTag( void ) const;

    /** The name of a direction: "N", "NE" ... "NW", "" for COMPASS_AUTO */
    static const char* GetDirectionName( ECompassDirection direction );

    /** The direction of a name ("N" .. "NW", any case); COMPASS_AUTO for anything else */
    static ECompassDirection ParseDirection( const CString& name );

    /** The angle of a direction in radians, 0 is north and the angle grows clockwise; 0 for COMPASS_AUTO */
    static Float32 GetDirectionAngle( ECompassDirection direction );

    private:

    CString m_id;
    CString m_label;
    CString m_icon;
    CString m_description;
    CString m_shortcutActionId;
    CString m_shortcutText;
    CString m_disabledReason;
    ECompassDirection m_direction;
    ERole m_role;
    EConfirmMode m_confirmMode;
    const CMenuModel* m_subMenu;
    UInt64 m_userTag;
    bool m_enabled;
    bool m_checked;
    bool m_separatorBefore;
    bool m_subMenuDeferred;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CMENUITEM_H ? */
