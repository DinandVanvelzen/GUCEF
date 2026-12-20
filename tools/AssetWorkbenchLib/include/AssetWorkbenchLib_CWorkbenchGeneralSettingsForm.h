/*
 *  AssetWorkbenchLib: the general settings page of the workbench: the shared general options and the options of the presentation of packs and the automatic thumbnails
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H
#define ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CGENERALSETTINGSFORM_H
#include "gucefGUI_CGeneralSettingsForm.h"
#define GUCEF_GUI_CGENERALSETTINGSFORM_H
#endif /* GUCEF_GUI_CGENERALSETTINGSFORM_H ? */

#ifndef GUCEF_GUI_CPATHFIELDFORM_H
#include "gucefGUI_CPathFieldForm.h"
#define GUCEF_GUI_CPATHFIELDFORM_H
#endif /* GUCEF_GUI_CPATHFIELDFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#define ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHPREFERENCES_H ? */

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
 *  The page General of the workbench: what the shared general page has (the log, the developer console) and a group of the workbench:
 *  whether a pack that is opened shows its presentation, whether automatic thumbnails are made, and the action to clear them.
 *
 *  Beside them the group Agent access (CWorkbenchPreferences::agentAccess, applied with the page): the switch, the transport
 *  and the port, the tool profile, which writes are confirmed, whether the tools follow the mode, the tool groups, the folders
 *  an agent may upload from with the licence of each, and for the running endpoint (SetAgentAccess()) Copy connection command and New token with what they did.
 *
 *  Widgets (by name) besides those of the shared page: OpenPackPresentation, OpenPacksInResourceView, PreferCookedOutput,
 *  ConvertTargets, AutomaticThumbnails, ClearAutomaticThumbnails, AgentEnabled, AgentTransport, AgentPort, AgentProfile, AgentConfirm,
 *  AgentFollowMode, AgentGroup_<group>, AgentUploads, AgentUploadRemove, AgentUploadPath (a path field), AgentUploadLicence,
 *  AgentUploadAdd, AgentCopyCommand, AgentNewToken, AgentStatus.
 */
class CWorkbenchAgentAccess;

class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchGeneralSettingsForm : public GUI::CGeneralSettingsForm
{
    public:

    /** Raised (no data) when Clear automatic thumbnails was pressed */
    static const CORE::CEvent ClearAutomaticThumbnailsRequestedEvent;
    static void RegisterEvents( void );

    CWorkbenchGeneralSettingsForm( void );
    virtual ~CWorkbenchGeneralSettingsForm() GUCEF_VIRTUAL_OVERRIDE;

    /** The preferences the group shows and changes at Apply (not owned) */
    void SetPreferences( CWorkbenchPreferences* preferences );

    /** Whether the last Apply changed the switch of the presentation (the value in the preferences is then the new one); reading it resets it */
    bool TakePresentationChanged( void );
    /** Whether "Open packs in the resource view" was changed by the last apply; reading it clears it */
    bool TakeResourceViewStartChanged( void );
    bool TakeThumbnailsChanged( void );

    /** The running agent access that the buttons of the group work on (not owned, GUCEF_NULL when the program has none) */
    void SetAgentAccess( CWorkbenchAgentAccess* access );

    /** Shows the state of the endpoint as it is now: its status line and whether its buttons work */
    void ShowAgentState( void );

    /** The line below the group: the state of the endpoint, or what the last button did */
    CORE::CString GetAgentStatusText( void ) const;

    /** The path field of the upload folder to add, GUCEF_NULL before the page is built */
    GUI::CPathFieldForm* GetUploadPathField( void ) const;

    virtual void ReadSettings( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ApplySettings( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void BuildLayout( CORE::CDataNode& layout ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPreLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchGeneralSettingsForm > TEventCallback;
    typedef GUCEF::vector< CORE::CString::StringVector > TCookTargetsVector;
    void OnClearActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAgentButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnUploadButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ShowUploadRoots( void );
    void GetConvertChoices( TCookTargetsVector& choices ) const;
    static CORE::CString ConvertItems( const TCookTargetsVector& choices );
    void BuildAgentGroup( CORE::CDataNode& column );
    void ReadAgentSettings( void );
    void ApplyAgentSettings( void );
    void ShowAgentStatus( const CORE::CString& message );

    CWorkbenchGeneralSettingsForm( const CWorkbenchGeneralSettingsForm& src );
    CWorkbenchGeneralSettingsForm& operator=( const CWorkbenchGeneralSettingsForm& src );

    private:

    CWorkbenchPreferences* m_preferences;
    bool m_presentationChanged;
    bool m_resourceViewStartChanged;
    bool m_thumbnailsChanged;
    CWorkbenchAgentAccess* m_agentAccess;
    CORE::CString m_agentStatus;
    TCookTargetsVector m_convertChoices;            /**< the cook targets of each choice of ConvertTargets, in the order of its items */
    CWorkbenchAgentAccessSettings m_uploadDraft;    /**< the upload folders as the page shows them, taken at Apply */
    GUI::CPathFieldForm* m_uploadPath;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHGENERALSETTINGSFORM_H ? */
