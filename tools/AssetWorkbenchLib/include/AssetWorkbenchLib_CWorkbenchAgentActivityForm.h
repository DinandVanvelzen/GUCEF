/*
 *  AssetWorkbenchLib: the page Agent of the drawer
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H
#include "AssetWorkbenchLib_CWorkbenchAgentActivityLog.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H ? */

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

class CWorkbenchAgentAccess;

/**
 *  The page Agent of the drawer: what the agent does, one line per call (time in UTC, client, tool, arguments, outcome and
 *  duration), the change of the selected line beside it with Show (selects the bone or clip the call touched) and Undo to
 *  here (undoes the change of the line and every step made after it), and the switches of the person: pause, whether the
 *  agent may switch modes, release of the seat, and the settings.
 *
 *  Widgets (by name): AgentPanel, Pause, DriveView, ReleaseSeat, Settings, Status, Calls (the grid), Details, Show, UndoTo.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentActivityForm : public GUI::CFormEx
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchAgentActivityForm > TEventCallback;

    static const CORE::CEvent SettingsRequestedEvent;      /**< no data */

    static void RegisterEvents( void );

    enum EColumn
    {
        COLUMN_TIME = 0     ,
        COLUMN_CLIENT       ,
        COLUMN_TOOL         ,
        COLUMN_ARGUMENTS    ,
        COLUMN_OUTCOME      ,
        COLUMN_DURATION     ,
        COLUMN_COUNT
    };

    CWorkbenchAgentActivityForm( void );

    virtual ~CWorkbenchAgentActivityForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the widgets in the host, filling it */
    bool Build( GUI::CWidget* host );

    /** Not owned; GUCEF_NULL lets go of it */
    void SetAccess( CWorkbenchAgentAccess* access );

    /** Shows what changed since the last time; does nothing while the page is not seen unless 'always' */
    void Update( bool always = false );

    UInt32 GetRowCount( void ) const;

    CORE::CString GetCellText( UInt32 row, EColumn column ) const;

    /** The serial of the line of a row (the newest line is row 0), 0 past the end */
    UInt32 GetRowSerial( UInt32 row ) const;

    bool SelectRow( UInt32 row );

    CORE::CString GetDetailsText( void ) const;

    CORE::CString GetStatusText( void ) const;

    /** Does what the button of the name does; false when it is disabled */
    bool Press( const CORE::CString& buttonName );

    bool IsActionEnabled( const CORE::CString& buttonName ) const;

    static CORE::CString GetColumnTitle( EColumn column );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void ShowRows( void );
    void ShowState( void );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchAgentActivityForm( const CWorkbenchAgentActivityForm& src );
    CWorkbenchAgentActivityForm& operator=( const CWorkbenchAgentActivityForm& src );

    CWorkbenchAgentAccess* m_access;
    UInt32 m_shownRevision;
    UInt32 m_shownState;
    UInt32 m_selectedSerial;
    CORE::CString m_message;
    CORE::CString m_details;
    bool m_updatingWidgets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYFORM_H ? */
