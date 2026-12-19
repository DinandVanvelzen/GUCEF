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

#ifndef GUCEF_GUI_CACTIONBINDINGROW_H
#define GUCEF_GUI_CACTIONBINDINGROW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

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
 *  A line of the input page: an action in a context, with the controls of its two slots (primary and secondary) on the
 *  device class of the page. A slot without a control has an invalid path.
 */
class GUCEF_GUI_PUBLIC_CPP CActionBindingRow
{
    public:

    static const UInt32 SlotCount = 2;

    CActionBindingRow( void );

    void SetContextName( const CString& contextName );
    const CString& GetContextName( void ) const;

    /** The name under which the mapping can be rebound */
    void SetMappableName( const CString& mappableName );
    const CString& GetMappableName( void ) const;

    void SetActionName( const CString& actionName );
    const CString& GetActionName( void ) const;

    /** The name shown to the person */
    void SetDisplayName( const CString& displayName );
    const CString& GetDisplayName( void ) const;

    void SetControl( UInt32 slot, const INPUT::CInputControlPath& control );
    const INPUT::CInputControlPath& GetControl( UInt32 slot ) const;

    /** The text of the conflict of a slot, empty for none */
    void SetConflictText( UInt32 slot, const CString& text );
    const CString& GetConflictText( UInt32 slot ) const;

    /** The keys held with the control of a slot, as the person reads them ("Shift"), empty for none */
    void SetChordText( UInt32 slot, const CString& text );
    const CString& GetChordText( UInt32 slot ) const;

    /** Whether any slot conflicts with another action */
    bool HasConflict( void ) const;

    void SetRemappable( bool remappable );
    bool IsRemappable( void ) const;

    /** The action does something that cannot be undone easily */
    void SetConsequential( bool consequential );
    bool IsConsequential( void ) const;

    /** The action cannot be left without a control on this device class */
    void SetRequired( bool required );
    bool IsRequired( void ) const;

    /** The binding differs from the shipped one */
    void SetChanged( bool changed );
    bool IsChanged( void ) const;

    private:

    CString m_contextName;
    CString m_mappableName;
    CString m_actionName;
    CString m_displayName;
    INPUT::CInputControlPath m_controls[ SlotCount ];
    CString m_conflictTexts[ SlotCount ];
    CString m_chordTexts[ SlotCount ];
    bool m_remappable;
    bool m_consequential;
    bool m_required;
    bool m_changed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CACTIONBINDINGROW_H ? */
