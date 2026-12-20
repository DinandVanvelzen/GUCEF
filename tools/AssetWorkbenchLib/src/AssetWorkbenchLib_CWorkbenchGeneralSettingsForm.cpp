/*
 *  AssetWorkbenchLib: the general settings page of the workbench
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CCOMBOBOX_H
#include "gucefGUI_CCombobox.h"
#define GUCEF_GUI_CCOMBOBOX_H
#endif /* GUCEF_GUI_CCOMBOBOX_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#include "AssetWorkbenchLib_CWorkbenchAgentAccess.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H ? */

#include "AssetWorkbenchLib_CWorkbenchGeneralSettingsForm.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A choice of a drop down list: the value of the settings and its words */
struct SChoice
{
    const char* value;
    const char* text;
};

const SChoice g_transports[] = { { "http", "HTTP" }, { "tcp", "TCP" } };
const SChoice g_profiles[] = { { "full", "All enabled tools" }, { "workflow", "The whole workflow" }, { "find", "Find and import" },
                               { "rig", "Rigging" }, { "anim", "Animation" }, { "publish", "Publishing" } };
const SChoice g_confirmations[] = { { "each-write", "Every change" }, { "publish-only", "Catalog changes and publishing" } };
const SChoice g_licences[] = { { "", "Licence..." }, { "owned", "Owned (all rights)" }, { "public-domain", "Public domain" }, { "attribution", "Attribution" },
                               { "attribution-sharealike", "Attribution, share alike" }, { "noncommercial", "Non-commercial" }, { "royalty-free", "Royalty free" },
                               { "editorial", "Editorial only" }, { "proprietary", "Proprietary" }, { "unknown", "Unknown (withheld)" } };
const UInt32 g_licenceCount = (UInt32) ( sizeof( g_licences ) / sizeof( g_licences[ 0 ] ) );

CORE::CString
ChoiceItems( const SChoice* choices, UInt32 count )
{
    CORE::CString items;
    for ( UInt32 i=0; i<count; ++i )
        items += CORE::CString( i > 0 ? "\n" : "" ) + choices[ i ].text;
    return items;
}

Int32
ChoiceIndex( const SChoice* choices, UInt32 count, const CORE::CString& value )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( value == choices[ i ].value )
            return (Int32) i;
    return 0;
}

struct SGroupName
{
    const char* group;
    const char* text;
    const char* tooltip;
};

const SGroupName g_groups[] =
{
    { "session", "Session", "Open assets, switch modes and select" },
    { "rig", "Rigging", "Change and save the rig of the open asset" },
    { "anim", "Animation", "Change the rig mapping and clips, decide on harvested clips" },
    { "publish", "Publishing", "Discard changes and publish revisions" },
    { "catalog", "Catalog", "Change metadata and tags, relocate and remove packs" },
    { "store", "Store", "Import, upload, classify and edit rules" },
    { "convert", "Conversion", "Convert packs" },
    { "author", "Authoring", "Write manifests and settings of the converters" }
};
const UInt32 g_groupCount = (UInt32) ( sizeof( g_groups ) / sizeof( g_groups[ 0 ] ) );

CORE::CDataNode*
AddRow( CORE::CDataNode& group, const char* name, const char* label )
{
    CORE::CDataNode* row = GUI::CFormLayout::AddWidgetNode( group, "Panel", name, "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *row, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    if ( GUCEF_NULL != label )
    {
        CORE::CDataNode* text = GUI::CFormLayout::AddWidgetNode( *row, "Label", CORE::CString( name ) + "Label", "0,0 0,0", "0,104 1,0" );
        GUI::CFormLayout::SetWidgetNodeProperty( *text, GUI::EWidgetProperty_Text, label );
        GUI::CFormLayout::SetWidgetNodeProperty( *text, GUI::EWidgetProperty_VTextAlign, "Center" );
    }
    return row;
}

void
SetNode( CORE::CDataNode* node, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != node )
        GUI::CFormLayout::SetWidgetNodeProperty( *node, property, value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchGeneralSettingsForm::ClearAutomaticThumbnailsRequestedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchGeneralSettingsForm::ClearAutomaticThumbnailsRequestedEvent";

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::RegisterEvents( void )
{GUCEF_TRACE;

    ClearAutomaticThumbnailsRequestedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWorkbenchGeneralSettingsForm::CWorkbenchGeneralSettingsForm( void )
    : GUI::CGeneralSettingsForm()
    , m_preferences( GUCEF_NULL )
    , m_presentationChanged( false )
    , m_resourceViewStartChanged( false )
    , m_thumbnailsChanged( false )
    , m_agentAccess( GUCEF_NULL )
    , m_agentStatus()
    , m_convertChoices()
    , m_uploadDraft()
    , m_uploadPath( GUCEF_NULL )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CWorkbenchGeneralSettingsForm::~CWorkbenchGeneralSettingsForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_uploadPath;
    m_uploadPath = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::SetPreferences( CWorkbenchPreferences* preferences )
{GUCEF_TRACE;

    m_preferences = preferences;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchGeneralSettingsForm::TakeResourceViewStartChanged( void )
{GUCEF_TRACE;

    const bool changed = m_resourceViewStartChanged;
    m_resourceViewStartChanged = false;
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchGeneralSettingsForm::TakePresentationChanged( void )
{GUCEF_TRACE;

    const bool changed = m_presentationChanged;
    m_presentationChanged = false;
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchGeneralSettingsForm::TakeThumbnailsChanged( void )
{GUCEF_TRACE;

    const bool changed = m_thumbnailsChanged;
    m_thumbnailsChanged = false;
    return changed;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::GetConvertChoices( TCookTargetsVector& choices ) const
{GUCEF_TRACE;

    // no names are every target, then each target that has a cooker, then what the settings name when that is something else
    choices.clear();
    choices.push_back( CORE::CString::StringVector() );
    CORE::CString::StringVector cookers;
    ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetCookers().GetRegisteredObjNames( cookers );
    for ( size_t c=0; c<cookers.size(); ++c )
        choices.push_back( CORE::CString::StringVector( 1, cookers[ c ] ) );
    if ( GUCEF_NULL == m_preferences )
        return;
    for ( size_t c=0; c<choices.size(); ++c )
        if ( choices[ c ] == m_preferences->cookTargets )
            return;
    choices.push_back( m_preferences->cookTargets );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchGeneralSettingsForm::ConvertItems( const TCookTargetsVector& choices )
{GUCEF_TRACE;

    CORE::CString items = "Every engine with a converter";
    for ( size_t c=1; c<choices.size(); ++c )
    {
        items += "\n";
        for ( size_t t=0; t<choices[ c ].size(); ++t )
            items += ( t > 0 ? CORE::CString( " and " ) : CORE::CString::Empty ) + CCookedOutputResolver::GetCookTargetEngineName( choices[ c ][ t ] );
    }
    return items;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::BuildLayout( CORE::CDataNode& layout )
{GUCEF_TRACE;

    CORE::CDataNode* page = GUI::CFormLayout::AddWidgetNode( layout, "Panel", "GeneralSettings", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* groups = GUI::CFormLayout::AddWidgetNode( *page, "VBox", "Groups", "0,24 0,12", "0.5,-36 1,-24" );
    GUI::CFormLayout::SetWidgetNodeProperty( *groups, GUI::EWidgetProperty_Spacing, "8" );
    CORE::CDataNode* agentColumn = GUI::CFormLayout::AddWidgetNode( *page, "VBox", "AgentColumn", "0.5,12 0,12", "0.5,-36 1,-24" );
    BuildAgentGroup( *agentColumn );

    CORE::CDataNode* logGroup = GUI::CFormLayout::AddWidgetNode( *groups, "GroupBox", "LogGroup", "0,0 0,0", "1,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *logGroup, GUI::EWidgetProperty_Caption, "Log" );
    CORE::CDataNode* logWindow = GUI::CFormLayout::AddWidgetNode( *logGroup, "Checkbox", "ConsoleLogWindow", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *logWindow, GUI::EWidgetProperty_Text, "Show the log in a console" );
    CORE::CDataNode* ownWindow = GUI::CFormLayout::AddWidgetNode( *logGroup, "Checkbox", "ConsoleLogOwnWindow", "0,0 0,0", "1,-28 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ownWindow, GUI::EWidgetProperty_HAlign, "Right" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ownWindow, GUI::EWidgetProperty_EnabledBy, "ConsoleLogWindow" );
    GUI::CFormLayout::SetWidgetNodeProperty( *ownWindow, GUI::EWidgetProperty_Text, "In a window of its own, not in the starting console" );
    CORE::CDataNode* userActionLog = GUI::CFormLayout::AddWidgetNode( *logGroup, "Checkbox", "UserActionLog", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *userActionLog, GUI::EWidgetProperty_Text, "Keep a log of what I do, for finding problems" );

    CORE::CDataNode* developerGroup = GUI::CFormLayout::AddWidgetNode( *groups, "GroupBox", "DeveloperGroup", "0,0 0,0", "1,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *developerGroup, GUI::EWidgetProperty_Caption, "Developer" );
    CORE::CDataNode* console = GUI::CFormLayout::AddWidgetNode( *developerGroup, "Checkbox", "DeveloperConsole", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *console, GUI::EWidgetProperty_Text, "Developer console, drops down with the " + GetKeyDisplayName( GetGeneralSettings().GetDeveloperConsoleKey() ) + " key" );

    // what the workbench adds: the presentation of packs and the automatic thumbnails
    CORE::CDataNode* packsGroup = GUI::CFormLayout::AddWidgetNode( *groups, "GroupBox", "PacksGroup", "0,0 0,0", "1,0 0,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *packsGroup, GUI::EWidgetProperty_Caption, "Packs and thumbnails" );
    CORE::CDataNode* presentation = GUI::CFormLayout::AddWidgetNode( *packsGroup, "Checkbox", "OpenPackPresentation", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *presentation, GUI::EWidgetProperty_Text, "Show a presentation when a pack is opened" );
    CORE::CDataNode* resourceView = GUI::CFormLayout::AddWidgetNode( *packsGroup, "Checkbox", "OpenPacksInResourceView", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *resourceView, GUI::EWidgetProperty_Text, "Open packs in the resource view" );
    CORE::CDataNode* cooked = GUI::CFormLayout::AddWidgetNode( *packsGroup, "Checkbox", "PreferCookedOutput", "0,0 0,0", "1,0 0,30" );
    GUI::CFormLayout::SetWidgetNodeProperty( *cooked, GUI::EWidgetProperty_Text, "Prefer cooked output" );
    CORE::CDataNode* convertRow = AddRow( *packsGroup, "ConvertTargetsRow", "Convert for" );
    CORE::CDataNode* convertTargets = GUI::CFormLayout::AddWidgetNode( *convertRow, "Combobox", "ConvertTargets", "0,108 0,1", "1,-108 0,28" );
    GetConvertChoices( m_convertChoices );
    SetNode( convertTargets, GUI::EWidgetProperty_Items, ConvertItems( m_convertChoices ) );
    CORE::CDataNode* thumbnailRow = AddRow( *packsGroup, "AutomaticThumbnailsRow", GUCEF_NULL );
    CORE::CDataNode* thumbnails = GUI::CFormLayout::AddWidgetNode( *thumbnailRow, "Checkbox", "AutomaticThumbnails", "0,0 0,0", "1,-224 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *thumbnails, GUI::EWidgetProperty_Text, "Create automatic thumbnails" );
    CORE::CDataNode* clear = GUI::CFormLayout::AddWidgetNode( *thumbnailRow, "Button", "ClearAutomaticThumbnails", "1,-216 0,0", "0,216 1,0" );
    GUI::CFormLayout::SetWidgetNodeProperty( *clear, GUI::EWidgetProperty_Text, "Clear automatic thumbnails" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::BuildAgentGroup( CORE::CDataNode& column )
{GUCEF_TRACE;

    CORE::CDataNode* group = GUI::CFormLayout::AddWidgetNode( column, "GroupBox", "AgentGroup", "0,0 0,0", "1,0 0,0" );
    SetNode( group, GUI::EWidgetProperty_Caption, "Agent access" );

    CORE::CDataNode* enabled = GUI::CFormLayout::AddWidgetNode( *group, "Checkbox", "AgentEnabled", "0,0 0,0", "1,0 0,30" );
    SetNode( enabled, GUI::EWidgetProperty_Text, "Let an agent on this computer work here" );
    SetNode( enabled, GUI::EWidgetProperty_Tooltip, "An agent connects over MCP on 127.0.0.1 with a token; off by default" );
    SetNode( enabled, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );

    CORE::CDataNode* connection = AddRow( *group, "AgentConnectionRow", "Connection" );
    CORE::CDataNode* transport = GUI::CFormLayout::AddWidgetNode( *connection, "Combobox", "AgentTransport", "0,108 0,1", "0,110 0,28" );
    SetNode( transport, GUI::EWidgetProperty_Items, ChoiceItems( g_transports, 2 ) );
    SetNode( transport, GUI::EWidgetProperty_Tooltip, "HTTP: streamable HTTP; TCP: line framed JSON over a socket" );
    CORE::CDataNode* portLabel = GUI::CFormLayout::AddWidgetNode( *connection, "Label", "AgentPortLabel", "0,232 0,0", "0,40 1,0" );
    SetNode( portLabel, GUI::EWidgetProperty_Text, "Port" );
    SetNode( portLabel, GUI::EWidgetProperty_VTextAlign, "Center" );
    CORE::CDataNode* port = GUI::CFormLayout::AddWidgetNode( *connection, "Editbox", "AgentPort", "0,276 0,1", "0,80 0,28" );
    SetNode( port, GUI::EWidgetProperty_Tooltip, "0 picks a free port at every start; a fixed port keeps the connection command valid" );

    CORE::CDataNode* profileRow = AddRow( *group, "AgentProfileRow", "Tools" );
    CORE::CDataNode* profile = GUI::CFormLayout::AddWidgetNode( *profileRow, "Combobox", "AgentProfile", "0,108 0,1", "1,-108 0,28" );
    SetNode( profile, GUI::EWidgetProperty_Items, ChoiceItems( g_profiles, 6 ) );
    SetNode( profile, GUI::EWidgetProperty_Tooltip, "Which tools the agent is offered: a small set suits a local model" );

    CORE::CDataNode* confirmRow = AddRow( *group, "AgentConfirmRow", "Confirm" );
    CORE::CDataNode* confirm = GUI::CFormLayout::AddWidgetNode( *confirmRow, "Combobox", "AgentConfirm", "0,108 0,1", "1,-108 0,28" );
    SetNode( confirm, GUI::EWidgetProperty_Items, ChoiceItems( g_confirmations, 2 ) );
    SetNode( confirm, GUI::EWidgetProperty_Tooltip, "Which changes of an agent you are asked about; removing a pack, moving a location and publishing are always asked" );

    CORE::CDataNode* follow = GUI::CFormLayout::AddWidgetNode( *group, "Checkbox", "AgentFollowMode", "0,0 0,0", "1,0 0,30" );
    SetNode( follow, GUI::EWidgetProperty_Text, "Offer the tools of the mode that is shown" );
    SetNode( follow, GUI::EWidgetProperty_Tooltip, "Rigging offers the rig tools, Animator the animation tools, Catalog and Import the search and import tools" );
    SetNode( follow, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );

    CORE::CDataNode* mayLabel = GUI::CFormLayout::AddWidgetNode( *group, "Label", "AgentGroupsLabel", "0,0 0,0", "1,0 0,20" );
    SetNode( mayLabel, GUI::EWidgetProperty_Text, "The agent may change things with these tools:" );
    SetNode( mayLabel, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* groupRow = GUCEF_NULL;
    for ( UInt32 i=0; i<g_groupCount; ++i )
    {
        if ( 0 == i % 4 )
            groupRow = AddRow( *group, 0 == i ? "AgentGroupRow1" : "AgentGroupRow2", GUCEF_NULL );
        const char* const positions[ 4 ] = { "0,0 0,0", "0.25,0 0,0", "0.5,0 0,0", "0.75,0 0,0" };
        CORE::CDataNode* box = GUI::CFormLayout::AddWidgetNode( *groupRow, "Checkbox", CORE::CString( "AgentGroup_" ) + g_groups[ i ].group, positions[ i % 4 ], "0.25,-6 1,0" );
        SetNode( box, GUI::EWidgetProperty_Text, g_groups[ i ].text );
        SetNode( box, GUI::EWidgetProperty_Tooltip, g_groups[ i ].tooltip );
        SetNode( box, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    }

    CORE::CDataNode* uploadRow = AddRow( *group, "AgentUploadRow", "Uploads" );
    CORE::CDataNode* uploads = GUI::CFormLayout::AddWidgetNode( *uploadRow, "Combobox", "AgentUploads", "0,108 0,1", "1,-200 0,28" );
    SetNode( uploads, GUI::EWidgetProperty_Tooltip, "The folders an agent may upload from as new packs (with the tools of Store), and the licence of each" );
    CORE::CDataNode* removeUpload = GUI::CFormLayout::AddWidgetNode( *uploadRow, "Button", "AgentUploadRemove", "1,-88 0,0", "0,88 1,0" );
    SetNode( removeUpload, GUI::EWidgetProperty_Text, "Remove" );
    SetNode( removeUpload, GUI::EWidgetProperty_Tooltip, "Takes the folder shown off the list; nothing on the disk changes" );

    CORE::CDataNode* addRow = AddRow( *group, "AgentUploadAddRow", GUCEF_NULL );
    CORE::CDataNode* path = GUI::CFormLayout::AddWidgetNode( *addRow, "Panel", "AgentUploadPath", "0,0 0,1", "1,-224 0,28" );
    SetNode( path, GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    CORE::CDataNode* licence = GUI::CFormLayout::AddWidgetNode( *addRow, "Combobox", "AgentUploadLicence", "1,-220 0,1", "0,152 0,28" );
    SetNode( licence, GUI::EWidgetProperty_Items, ChoiceItems( g_licences, g_licenceCount ) );
    SetNode( licence, GUI::EWidgetProperty_Tooltip, "The licence every pack uploaded from the folder gets; the agent cannot choose it" );
    CORE::CDataNode* addUpload = GUI::CFormLayout::AddWidgetNode( *addRow, "Button", "AgentUploadAdd", "1,-64 0,0", "0,64 1,0" );
    SetNode( addUpload, GUI::EWidgetProperty_Text, "Add" );
    SetNode( addUpload, GUI::EWidgetProperty_Tooltip, "Adds the folder with its licence to the upload folders" );

    CORE::CDataNode* buttons = AddRow( *group, "AgentButtonRow", GUCEF_NULL );
    CORE::CDataNode* copy = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "AgentCopyCommand", "0,0 0,0", "0.62,-4 1,0" );
    SetNode( copy, GUI::EWidgetProperty_Text, "Copy connection command" );
    SetNode( copy, GUI::EWidgetProperty_Tooltip, "Puts the command that connects Claude Code on the clipboard; it holds the token, so treat it as a password" );
    SetNode( copy, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    CORE::CDataNode* newToken = GUI::CFormLayout::AddWidgetNode( *buttons, "Button", "AgentNewToken", "0.62,4 0,0", "0.38,-4 1,0" );
    SetNode( newToken, GUI::EWidgetProperty_Text, "New token" );
    SetNode( newToken, GUI::EWidgetProperty_Tooltip, "Replaces the token and drops every connected agent" );
    SetNode( newToken, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );

    CORE::CDataNode* status = GUI::CFormLayout::AddWidgetNode( *group, "Label", "AgentStatus", "0,0 0,0", "1,0 0,42" );
    SetNode( status, GUI::EWidgetProperty_WordWrap, "true" );
    SetNode( status, GUI::EWidgetProperty_VTextAlign, "Top" );
    SetNode( status, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::SetAgentAccess( CWorkbenchAgentAccess* access )
{GUCEF_TRACE;

    m_agentAccess = access;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchGeneralSettingsForm::GetAgentStatusText( void ) const
{GUCEF_TRACE;

    return m_agentStatus;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ShowAgentStatus( const CORE::CString& message )
{GUCEF_TRACE;

    m_agentStatus = message;
    SetWidgetProperty( "AgentStatus", GUI::EWidgetProperty_Text, message );
    SetWidgetProperty( "AgentStatus", GUI::EWidgetProperty_Tooltip, message );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ReadAgentSettings( void )
{GUCEF_TRACE;

    const CWorkbenchAgentAccessSettings& settings = m_preferences->agentAccess;
    SetWidgetProperty( "AgentEnabled", GUI::EWidgetProperty_Checked, CORE::BoolToString( settings.enabled ) );
    GUI::CCombobox* transport = GetWidgetAs< GUI::CCombobox >( "AgentTransport" );
    if ( GUCEF_NULL != transport )
        transport->SetSelectedIndex( ChoiceIndex( g_transports, 2, settings.transport ) );
    SetWidgetProperty( "AgentPort", GUI::EWidgetProperty_Text, CORE::UInt32ToString( settings.port ) );
    GUI::CCombobox* profile = GetWidgetAs< GUI::CCombobox >( "AgentProfile" );
    if ( GUCEF_NULL != profile )
        profile->SetSelectedIndex( ChoiceIndex( g_profiles, 6, settings.profile ) );
    GUI::CCombobox* confirm = GetWidgetAs< GUI::CCombobox >( "AgentConfirm" );
    if ( GUCEF_NULL != confirm )
        confirm->SetSelectedIndex( ChoiceIndex( g_confirmations, 2, settings.confirmWrites ) );
    SetWidgetProperty( "AgentFollowMode", GUI::EWidgetProperty_Checked, CORE::BoolToString( settings.followMode ) );
    for ( UInt32 i=0; i<g_groupCount; ++i )
        SetWidgetProperty( CORE::CString( "AgentGroup_" ) + g_groups[ i ].group, GUI::EWidgetProperty_Checked, CORE::BoolToString( settings.HasGroup( g_groups[ i ].group ) ) );
    m_uploadDraft.uploadRoots = settings.uploadRoots;
    ShowUploadRoots();
    if ( GUCEF_NULL != m_uploadPath )
        m_uploadPath->SetPath( CORE::CString::Empty );
    GUI::CCombobox* licence = GetWidgetAs< GUI::CCombobox >( "AgentUploadLicence" );
    if ( GUCEF_NULL != licence )
        licence->SetSelectedIndex( 0 );

    ShowAgentState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ShowAgentState( void )
{GUCEF_TRACE;

    GUI::CWidget* copy = GetWidget( "AgentCopyCommand" );
    GUI::CWidget* newToken = GetWidget( "AgentNewToken" );
    const bool running = GUCEF_NULL != m_agentAccess && m_agentAccess->IsRunning();
    if ( GUCEF_NULL != copy )
        copy->SetEnabled( running );
    if ( GUCEF_NULL != newToken )
        newToken->SetEnabled( running );
    ShowAgentStatus( GUCEF_NULL == m_agentAccess ? CORE::CString( "This program serves no agents" ) :
                     ( running ? m_agentAccess->DescribeState() : m_agentAccess->DescribeState() + ". Apply starts it; the buttons work on the running endpoint." ) );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ApplyAgentSettings( void )
{GUCEF_TRACE;

    CWorkbenchAgentAccessSettings settings = m_preferences->agentAccess;
    settings.enabled = CORE::StringToBool( GetWidgetProperty( "AgentEnabled", GUI::EWidgetProperty_Checked ), true );
    GUI::CCombobox* transport = GetWidgetAs< GUI::CCombobox >( "AgentTransport" );
    if ( GUCEF_NULL != transport && transport->GetSelectedIndex() >= 0 && transport->GetSelectedIndex() < 2 )
        settings.transport = g_transports[ transport->GetSelectedIndex() ].value;
    const CORE::CString port = GetWidgetProperty( "AgentPort", GUI::EWidgetProperty_Text ).Trim( true ).Trim( false );
    bool number = !port.IsNULLOrEmpty() && port.Length() <= 5;
    for ( UInt32 i=0; number && i<port.Length(); ++i )
        number = port[ i ] >= '0' && port[ i ] <= '9';
    if ( number && CORE::StringToUInt32( port, 70000 ) <= 65535 )
        settings.port = CORE::StringToUInt32( port, 0 );
    GUI::CCombobox* profile = GetWidgetAs< GUI::CCombobox >( "AgentProfile" );
    if ( GUCEF_NULL != profile && profile->GetSelectedIndex() >= 0 && profile->GetSelectedIndex() < 6 )
        settings.profile = g_profiles[ profile->GetSelectedIndex() ].value;
    GUI::CCombobox* confirm = GetWidgetAs< GUI::CCombobox >( "AgentConfirm" );
    if ( GUCEF_NULL != confirm && confirm->GetSelectedIndex() >= 0 && confirm->GetSelectedIndex() < 2 )
        settings.confirmWrites = g_confirmations[ confirm->GetSelectedIndex() ].value;
    settings.followMode = CORE::StringToBool( GetWidgetProperty( "AgentFollowMode", GUI::EWidgetProperty_Checked ), true );
    for ( UInt32 i=0; i<g_groupCount; ++i )
        settings.SetGroup( g_groups[ i ].group, CORE::StringToBool( GetWidgetProperty( CORE::CString( "AgentGroup_" ) + g_groups[ i ].group, GUI::EWidgetProperty_Checked ), true ) );
    settings.uploadRoots = m_uploadDraft.uploadRoots;
    settings.Normalise();
    m_preferences->agentAccess = settings;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::OnAgentButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_agentAccess )
        return;
    CORE::CString message;
    if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( "AgentCopyCommand" ) ) )
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Settings: Copy connection command" );
        m_agentAccess->CopyConnectionCommand( message );
    }
    else
    {
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Settings: New token" );
        m_agentAccess->RotateToken( message );
    }
    ShowAgentStatus( message );
}

/*-------------------------------------------------------------------------*/

GUI::CPathFieldForm*
CWorkbenchGeneralSettingsForm::GetUploadPathField( void ) const
{GUCEF_TRACE;

    return m_uploadPath;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ShowUploadRoots( void )
{GUCEF_TRACE;

    GUI::CCombobox* uploads = GetWidgetAs< GUI::CCombobox >( "AgentUploads" );
    if ( GUCEF_NULL == uploads )
        return;
    CORE::CString items;
    CORE::CString tooltip;
    for ( size_t i=0; i<m_uploadDraft.uploadRoots.size(); ++i )
    {
        const ASSETSTORE::CAssetToolRoot& root = m_uploadDraft.uploadRoots[ i ];
        const CORE::CString licence = g_licences[ ChoiceIndex( g_licences, g_licenceCount, root.licenceClass ) ].text;
        // the name of the folder and its licence first: a long path is cut at its end
        items += CORE::CString( i > 0 ? "\n" : "" ) + CORE::ExtractFilename( root.diskPath ) + " - " + licence + " - " + root.diskPath;
        tooltip += CORE::CString( i > 0 ? "\n" : "" ) + root.id + ": " + root.diskPath + " (" + licence + ")";
    }
    const bool any = !m_uploadDraft.uploadRoots.empty();
    SetWidgetProperty( "AgentUploads", GUI::EWidgetProperty_Items, any ? items : CORE::CString( "No upload folders" ) );
    uploads->SetSelectedIndex( any ? (Int32) m_uploadDraft.uploadRoots.size() - 1 : 0 );
    SetWidgetProperty( "AgentUploads", GUI::EWidgetProperty_Tooltip, any ? tooltip :
                       CORE::CString( "The folders an agent may upload from as new packs (with the tools of Store), and the licence of each" ) );
    uploads->SetEnabled( any );
    GUI::CWidget* remove = GetWidget( "AgentUploadRemove" );
    if ( GUCEF_NULL != remove )
        remove->SetEnabled( any );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::OnUploadButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == static_cast< CORE::CNotifier* >( GetWidget( "AgentUploadRemove" ) ) )
    {
        GUI::CCombobox* uploads = GetWidgetAs< GUI::CCombobox >( "AgentUploads" );
        const Int32 selected = GUCEF_NULL == uploads ? -1 : uploads->GetSelectedIndex();
        if ( selected < 0 || selected >= (Int32) m_uploadDraft.uploadRoots.size() )
            return;
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Settings: Remove the upload folder " << m_uploadDraft.uploadRoots[ selected ].diskPath );
        m_uploadDraft.RemoveUploadRoot( m_uploadDraft.uploadRoots[ selected ].id );
        ShowAgentStatus( "The upload folder is off the list after Apply" );
    }
    else
    {
        const CORE::CString path = GUCEF_NULL == m_uploadPath ? CORE::CString::Empty : m_uploadPath->GetPath().Trim( true ).Trim( false );
        GUI::CCombobox* licence = GetWidgetAs< GUI::CCombobox >( "AgentUploadLicence" );
        const Int32 selected = GUCEF_NULL == licence ? 0 : licence->GetSelectedIndex();
        const CORE::CString licenceClass = selected > 0 && selected < (Int32) g_licenceCount ? CORE::CString( g_licences[ selected ].value ) : CORE::CString::Empty;
        CORE::CString problem;
        if ( !path.IsNULLOrEmpty() && !CORE::DirExists( CORE::RelativePath( path ) ) )
        {
            ShowAgentStatus( "There is no folder " + path );
            return;
        }
        if ( !m_uploadDraft.AddUploadRoot( path, licenceClass, problem ) )
        {
            ShowAgentStatus( problem );
            return;
        }
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Settings: Add the upload folder " << path << " with the licence class " << licenceClass );
        if ( GUCEF_NULL != m_uploadPath )
            m_uploadPath->SetPath( CORE::CString::Empty );
        if ( GUCEF_NULL != licence )
            licence->SetSelectedIndex( 0 );
        ShowAgentStatus( "Apply keeps the upload folder; the agent uploads with the tools of Store" );
    }
    ShowUploadRoots();
    // a change of the list is a change of the page, although no field of it holds it
    SetHasChanges( true );
    NotifyObservers( PageChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::OnPreLayoutLoad( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_uploadPath;
    m_uploadPath = GUCEF_NULL;
    GUI::CGeneralSettingsForm::OnPreLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CGeneralSettingsForm::OnPostLayoutLoad();
    GUI::CWidget* clear = GetWidget( "ClearAutomaticThumbnails" );
    if ( GUCEF_NULL != clear )
    {
        TEventCallback callback( this, &CWorkbenchGeneralSettingsForm::OnClearActivated );
        SubscribeTo( clear, GUI::CWidget::ActivatedEvent, callback );
    }
    GUI::CWidget* holder = GetWidget( "AgentUploadPath" );
    if ( GUCEF_NULL != holder )
    {
        m_uploadPath = GUCEF_NEW GUI::CPathFieldForm( GetContext(), GUI::CPathFieldForm::PATHKIND_DIRECTORY );
        m_uploadPath->SetDialogTitle( "Choose a folder an agent may upload from" );
        m_uploadPath->Build( holder );
    }
    const char* const uploadButtons[ 2 ] = { "AgentUploadAdd", "AgentUploadRemove" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* button = GetWidget( uploadButtons[ i ] );
        if ( GUCEF_NULL != button )
        {
            TEventCallback callback( this, &CWorkbenchGeneralSettingsForm::OnUploadButtonActivated );
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
        }
    }

    const char* const agentButtons[ 2 ] = { "AgentCopyCommand", "AgentNewToken" };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* button = GetWidget( agentButtons[ i ] );
        if ( GUCEF_NULL != button )
        {
            TEventCallback callback( this, &CWorkbenchGeneralSettingsForm::OnAgentButtonActivated );
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, callback );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::OnClearActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "Settings: Clear automatic thumbnails" );
    NotifyObservers( ClearAutomaticThumbnailsRequestedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchGeneralSettingsForm::ReadSettings( void )
{GUCEF_TRACE;

    GUI::CGeneralSettingsForm::ReadSettings();
    if ( GUCEF_NULL == GetRootWidget() || GUCEF_NULL == m_preferences )
        return;
    SetReadingSettings( true );
    SetWidgetProperty( "OpenPackPresentation", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_preferences->openPackPresentation ) );
    SetWidgetProperty( "OpenPacksInResourceView", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_preferences->openPacksInResourceView ) );
    SetWidgetProperty( "PreferCookedOutput", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_preferences->preferCookedOutput ) );
    SetWidgetProperty( "AutomaticThumbnails", GUI::EWidgetProperty_Checked, CORE::BoolToString( m_preferences->automaticThumbnails ) );
    GUI::CCombobox* convertTargets = GetWidgetAs< GUI::CCombobox >( "ConvertTargets" );
    if ( GUCEF_NULL != convertTargets )
    {
        GetConvertChoices( m_convertChoices );
        SetWidgetProperty( "ConvertTargets", GUI::EWidgetProperty_Items, ConvertItems( m_convertChoices ) );
        Int32 selected = 0;
        for ( size_t c=0; c<m_convertChoices.size(); ++c )
            if ( m_convertChoices[ c ] == m_preferences->cookTargets )
                selected = (Int32) c;
        convertTargets->SetSelectedIndex( selected );
    }
    ReadAgentSettings();
    SetReadingSettings( false );
    SetHasChanges( false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchGeneralSettingsForm::ApplySettings( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != GetRootWidget() && GUCEF_NULL != m_preferences )
    {
        const bool presentation = CORE::StringToBool( GetWidgetProperty( "OpenPackPresentation", GUI::EWidgetProperty_Checked ), true );
        const bool resourceViewStart = CORE::StringToBool( GetWidgetProperty( "OpenPacksInResourceView", GUI::EWidgetProperty_Checked ), true );
        const bool thumbnails = CORE::StringToBool( GetWidgetProperty( "AutomaticThumbnails", GUI::EWidgetProperty_Checked ), true );
        m_preferences->preferCookedOutput = CORE::StringToBool( GetWidgetProperty( "PreferCookedOutput", GUI::EWidgetProperty_Checked ), true );
        GUI::CCombobox* convertTargets = GetWidgetAs< GUI::CCombobox >( "ConvertTargets" );
        const Int32 convertChoice = GUCEF_NULL != convertTargets ? convertTargets->GetSelectedIndex() : -1;
        if ( convertChoice >= 0 && convertChoice < (Int32) m_convertChoices.size() )
            m_preferences->cookTargets = m_convertChoices[ (size_t) convertChoice ];
        m_presentationChanged = presentation != m_preferences->openPackPresentation;
        m_thumbnailsChanged = thumbnails != m_preferences->automaticThumbnails;
        m_preferences->openPackPresentation = presentation;
        m_resourceViewStartChanged = resourceViewStart != m_preferences->openPacksInResourceView;
        m_preferences->openPacksInResourceView = resourceViewStart;
        m_preferences->automaticThumbnails = thumbnails;
        ApplyAgentSettings();
    }
    return GUI::CGeneralSettingsForm::ApplySettings();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchGeneralSettingsForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchGeneralSettingsForm";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
