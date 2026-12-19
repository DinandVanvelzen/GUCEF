/*
 *  AssetWorkbenchLib: the preferences of the owner that the settings window keeps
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetWorkbenchLib_CWorkbenchPreferences.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CWorkbenchPreferences::PrivatePluginsDirName = "PrivatePluginsDir";
const CORE::CString CWorkbenchPreferences::DisabledStoresName = "DisabledStores";
const CORE::CString CWorkbenchPreferences::ShortcutsName = "Shortcuts";
const CORE::CString CWorkbenchPreferences::SettingsVersionName = "SettingsVersion";
const CORE::CString CWorkbenchPreferences::OpenPackPresentationName = "OpenPackPresentation";
const CORE::CString CWorkbenchPreferences::OpenPacksInResourceViewName = "OpenPacksInResourceView";
const CORE::CString CWorkbenchPreferences::ResourceViewShownName = "ResourceViewShown";
const CORE::CString CWorkbenchPreferences::AutomaticThumbnailsName = "AutomaticThumbnails";
const CORE::CString CWorkbenchPreferences::PreferCookedOutputName = "PreferCookedOutput";
const CORE::CString CWorkbenchPreferences::CookTargetsName = "CookTargets";
const CORE::CString CWorkbenchPreferences::PackPresentationsName = "PackPresentations";
const CORE::CString CWorkbenchPreferences::BulkTemplatesName = "BulkTemplates";
const CORE::CString CWorkbenchPreferences::MaxSceneSecondsName = "MaxSceneSeconds";
const CORE::CString CWorkbenchPreferences::RemoteEndpointName = "RemoteEndpoint";
const CORE::CString CWorkbenchPreferences::RemotePairingPortName = "RemotePairingPort";
const CORE::CString CWorkbenchPreferences::RemoteLanDiscoveryName = "RemoteLanDiscovery";
const CORE::CString CWorkbenchPreferences::RemoteConnectAtStartName = "RemoteConnectAtStart";
const CORE::CString CWorkbenchPreferences::RemoteReconnectName = "RemoteReconnect";
const CORE::CString CWorkbenchPreferences::RemoteLastConnectedName = "RemoteLastConnected";
const CORE::CString CWorkbenchPreferences::RemoteLastEndpointName = "RemoteLastEndpoint";
const CORE::CString CWorkbenchPreferences::LightRigsName = "LightRigs";
const CORE::CString CWorkbenchPreferences::ActiveLightRigName = "ActiveLightRig";
const CORE::CString CWorkbenchPreferences::DefaultRemoteEndpoint = "worker.lan:47400";
const UInt32 CWorkbenchPreferences::DefaultRemotePairingPort;
const UInt32 CWorkbenchPreferences::DefaultMaxSceneSeconds;

/*-------------------------------------------------------------------------*/

CWorkbenchPreferences::CWorkbenchPreferences( void )
    : settingsVersion( 0 )
    , privatePluginsDir()
    , disabledStores()
    , shortcuts()
    , openPackPresentation( true )
    , maxSceneSeconds( DefaultMaxSceneSeconds )
    , automaticThumbnails( true )
    , preferCookedOutput( true )
    , cookTargets()
    , openPacksInResourceView( true )
    , resourceViewShown( false )
    , remoteEndpoint( DefaultRemoteEndpoint )
    , remotePairingPort( DefaultRemotePairingPort )
    , remoteLanDiscovery( true )
    , remoteConnectAtStart( false )
    , remoteReconnect( true )
    , remoteLastConnected( false )
    , remoteLastEndpoint()
    , packPresentations()
    , bulkTemplates()
    , lightRigs()
    , activeLightRig( CStageLightRig::GetSeededRigName( 0 ) )
    , photobooth()
    , agentAccess()
{GUCEF_TRACE;

    AddMissingSeededLightRigs();
}

/*-------------------------------------------------------------------------*/

const CStageLightRig*
CWorkbenchPreferences::FindLightRig( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<lightRigs.size(); ++i )
        if ( lightRigs[ i ].name == name )
            return &lightRigs[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::SetLightRig( const CStageLightRig& rig )
{GUCEF_TRACE;

    if ( rig.name.IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<lightRigs.size(); ++i )
    {
        if ( lightRigs[ i ].name == rig.name )
        {
            lightRigs[ i ] = rig;
            return true;
        }
    }
    lightRigs.push_back( rig );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::GetLightRigNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t i=0; i<lightRigs.size(); ++i )
        names.push_back( lightRigs[ i ].name );
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPreferences::AddMissingSeededLightRigs( UInt32 firstIndex )
{GUCEF_TRACE;

    UInt32 added = 0;
    for ( UInt32 i=firstIndex; i<CStageLightRig::SeededRigCount; ++i )
    {
        CStageLightRig rig;
        if ( GUCEF_NULL == FindLightRig( CStageLightRig::GetSeededRigName( i ) ) && CStageLightRig::MakeSeeded( i, rig ) )
        {
            lightRigs.push_back( rig );
            ++added;
        }
    }
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::GetPackPresentation( const CORE::CString& packKey, CORE::CString& presentationId ) const
{GUCEF_TRACE;

    const CORE::CString prefix = packKey + "=";
    for ( size_t i=0; i<packPresentations.size(); ++i )
    {
        if ( 0 == packPresentations[ i ].HasSubstr( prefix ) )
        {
            presentationId = packPresentations[ i ].SubstrFromRange( prefix.Length(), packPresentations[ i ].Length() );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::ClearPackPresentation( const CORE::CString& packKey )
{GUCEF_TRACE;

    const CORE::CString prefix = packKey + "=";
    CORE::CString::StringVector kept;
    for ( size_t i=0; i<packPresentations.size(); ++i )
        if ( 0 != packPresentations[ i ].HasSubstr( prefix ) )
            kept.push_back( packPresentations[ i ] );
    packPresentations = kept;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::SetPackPresentation( const CORE::CString& packKey, const CORE::CString& presentationId )
{GUCEF_TRACE;

    ClearPackPresentation( packKey );
    packPresentations.push_back( packKey + "=" + presentationId );
    // the list does not grow without bound: the choices of the oldest packs go first
    while ( packPresentations.size() > MaxPackPresentations )
        packPresentations.erase( packPresentations.begin() );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::IsStoreEnabled( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<disabledStores.size(); ++i )
        if ( disabledStores[ i ] == storeId )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::SetStoreEnabled( const CORE::CString& storeId, bool enabled )
{GUCEF_TRACE;

    CORE::CString::StringVector kept;
    for ( size_t i=0; i<disabledStores.size(); ++i )
        if ( disabledStores[ i ] != storeId )
            kept.push_back( disabledStores[ i ] );
    if ( !enabled )
        kept.push_back( storeId );
    disabledStores = kept;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::CaptureShortcuts( const GUI::CKeyboardShortcutMap& map, const CORE::CString::StringVector& leaveOut )
{GUCEF_TRACE;

    shortcuts.clear();
    CORE::CString::StringVector ids;
    map.GetActionIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        bool skip = false;
        for ( size_t l=0; l<leaveOut.size(); ++l )
            skip = skip || leaveOut[ l ] == ids[ i ];
        INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
        UInt32 modifiers = 0;
        if ( !skip && map.GetChord( ids[ i ], key, modifiers ) )
            shortcuts.push_back( ids[ i ] + "=" + GUI::CKeyboardShortcutMap::DescribeChord( key, modifiers ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::AddCapturedShortcuts( const GUI::CKeyboardShortcutMap& map )
{GUCEF_TRACE;

    CORE::CString::StringVector ids;
    map.GetActionIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        INPUT::KeyCode key = INPUT::KEYCODE_UNASSIGNED;
        UInt32 modifiers = 0;
        if ( map.GetChord( ids[ i ], key, modifiers ) )
            shortcuts.push_back( ids[ i ] + "=" + GUI::CKeyboardShortcutMap::DescribeChord( key, modifiers ) );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchPreferences::ApplyShortcuts( GUI::CKeyboardShortcutMap& map, const CORE::CString& scope ) const
{GUCEF_TRACE;

    const CORE::CString prefix = scope.IsNULLOrEmpty() ? CORE::CString::Empty : scope + ".";
    CORE::CDataNode node( "Shortcuts" );
    for ( size_t i=0; i<shortcuts.size(); ++i )
    {
        const Int32 equals = shortcuts[ i ].HasChar( '=' );
        if ( equals <= 0 )
            continue;
        const CORE::CString actionId = shortcuts[ i ].SubstrToIndex( (UInt32) equals, true );
        const bool modeAction = actionId.HasChar( '.' ) >= 0;
        if ( prefix.IsNULLOrEmpty() ? modeAction : 0 != actionId.HasSubstr( prefix, true ) )
            continue;
        node.SetAttribute( actionId, shortcuts[ i ].SubstrToIndex( (UInt32) equals + 1, false ) );
    }
    return map.LoadBindings( node );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::GetBulkTemplate( const CORE::CString& name, CBulkConversionSettings& settings ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<bulkTemplates.size(); ++i )
    {
        if ( bulkTemplates[ i ].name == name )
        {
            settings = bulkTemplates[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::SetBulkTemplate( const CBulkConversionSettings& settings )
{GUCEF_TRACE;

    if ( settings.name.IsNULLOrEmpty() )
        return false;
    for ( size_t i=0; i<bulkTemplates.size(); ++i )
    {
        if ( bulkTemplates[ i ].name == settings.name )
        {
            bulkTemplates[ i ] = settings;
            return true;
        }
    }
    if ( bulkTemplates.size() >= (size_t) MaxBulkTemplates )
        return false;
    bulkTemplates.push_back( settings );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::RemoveBulkTemplate( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<bulkTemplates.size(); ++i )
    {
        if ( bulkTemplates[ i ].name == name )
        {
            bulkTemplates.erase( bulkTemplates.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::GetBulkTemplateNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t i=0; i<bulkTemplates.size(); ++i )
        names.push_back( bulkTemplates[ i ].name );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchPreferences::ShouldReconnectAtStart( void ) const
{GUCEF_TRACE;

    return remoteReconnect && remoteLastConnected;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::Save( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    section.SetAttribute( SettingsVersionName, settingsVersion );
    section.SetAttribute( PrivatePluginsDirName, privatePluginsDir );
    section.DelChild( DisabledStoresName );
    section.SetValuesOfChildByName( DisabledStoresName, disabledStores );
    section.DelChild( ShortcutsName );
    section.SetValuesOfChildByName( ShortcutsName, shortcuts );
    section.SetAttribute( OpenPackPresentationName, openPackPresentation );
    section.SetAttribute( OpenPacksInResourceViewName, openPacksInResourceView );
    section.SetAttribute( ResourceViewShownName, resourceViewShown );
    section.SetAttribute( AutomaticThumbnailsName, automaticThumbnails );
    section.SetAttribute( PreferCookedOutputName, preferCookedOutput );
    section.DelChild( CookTargetsName );
    section.SetValuesOfChildByName( CookTargetsName, cookTargets );
    section.SetAttribute( MaxSceneSecondsName, maxSceneSeconds );
    section.SetAttribute( RemoteEndpointName, remoteEndpoint );
    section.SetAttribute( RemotePairingPortName, remotePairingPort );
    section.SetAttribute( RemoteLanDiscoveryName, remoteLanDiscovery );
    section.SetAttribute( RemoteConnectAtStartName, remoteConnectAtStart );
    section.SetAttribute( RemoteReconnectName, remoteReconnect );
    section.SetAttribute( RemoteLastConnectedName, remoteLastConnected );
    section.SetAttribute( RemoteLastEndpointName, remoteLastEndpoint );
    section.DelChild( PackPresentationsName );
    section.SetValuesOfChildByName( PackPresentationsName, packPresentations );
    section.DelChild( BulkTemplatesName );
    CORE::CDataNode* templates = section.AddChild( BulkTemplatesName, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<bulkTemplates.size(); ++i )
        bulkTemplates[ i ].Serialize( *templates->AddChild( "Template", GUCEF_DATATYPE_OBJECT ), CORE::CDataNodeSerializableSettings() );
    section.SetAttribute( ActiveLightRigName, activeLightRig );
    section.DelChild( LightRigsName );
    CORE::CDataNode* rigs = section.AddChild( LightRigsName, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<lightRigs.size(); ++i )
        lightRigs[ i ].SaveConfig( *rigs->AddChild( CStageLightRig::RigNodeName, GUCEF_DATATYPE_OBJECT ) );
    photobooth.SaveConfig( section );
    agentAccess.Save( section );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchPreferences::Load( const CORE::CDataNode& section )
{GUCEF_TRACE;

    settingsVersion = section.GetAttributeValueOrChildValueByName( SettingsVersionName ).AsUInt32( 0, true );
    privatePluginsDir = section.GetAttributeValueOrChildValueByName( PrivatePluginsDirName ).AsString( CORE::CString::Empty, true );
    disabledStores.clear();
    section.GetValuesOfChildByName( DisabledStoresName, disabledStores );
    shortcuts.clear();
    section.GetValuesOfChildByName( ShortcutsName, shortcuts );
    openPackPresentation = section.GetAttributeValueOrChildValueByName( OpenPackPresentationName ).AsBool( true, true );
    openPacksInResourceView = section.GetAttributeValueOrChildValueByName( OpenPacksInResourceViewName ).AsBool( true, true );
    resourceViewShown = section.GetAttributeValueOrChildValueByName( ResourceViewShownName ).AsBool( false, true );
    automaticThumbnails = section.GetAttributeValueOrChildValueByName( AutomaticThumbnailsName ).AsBool( true, true );
    preferCookedOutput = section.GetAttributeValueOrChildValueByName( PreferCookedOutputName ).AsBool( true, true );
    cookTargets.clear();
    section.GetValuesOfChildByName( CookTargetsName, cookTargets );
    maxSceneSeconds = section.GetAttributeValueOrChildValueByName( MaxSceneSecondsName ).AsUInt32( DefaultMaxSceneSeconds, true );
    remoteEndpoint = section.GetAttributeValueOrChildValueByName( RemoteEndpointName ).AsString( DefaultRemoteEndpoint, true );
    remotePairingPort = section.GetAttributeValueOrChildValueByName( RemotePairingPortName ).AsUInt32( DefaultRemotePairingPort, true );
    if ( 0 == remotePairingPort || remotePairingPort > 65535 )
        remotePairingPort = DefaultRemotePairingPort;
    remoteLanDiscovery = section.GetAttributeValueOrChildValueByName( RemoteLanDiscoveryName ).AsBool( true, true );
    remoteConnectAtStart = section.GetAttributeValueOrChildValueByName( RemoteConnectAtStartName ).AsBool( false, true );
    remoteReconnect = section.GetAttributeValueOrChildValueByName( RemoteReconnectName ).AsBool( true, true );
    remoteLastConnected = section.GetAttributeValueOrChildValueByName( RemoteLastConnectedName ).AsBool( false, true );
    remoteLastEndpoint = section.GetAttributeValueOrChildValueByName( RemoteLastEndpointName ).AsString( CORE::CString::Empty, true );
    if ( 0 == maxSceneSeconds )
        maxSceneSeconds = DefaultMaxSceneSeconds;
    packPresentations.clear();
    section.GetValuesOfChildByName( PackPresentationsName, packPresentations );
    bulkTemplates.clear();
    const CORE::CDataNode* templates = section.FindChild( BulkTemplatesName );
    if ( GUCEF_NULL != templates )
    {
        CORE::CDataNode::const_iterator t = templates->ConstBegin();
        for ( ; t != templates->ConstEnd() && bulkTemplates.size() < (size_t) MaxBulkTemplates; ++t )
        {
            CBulkConversionSettings loaded;
            if ( loaded.Deserialize( *(*t), CORE::CDataNodeSerializableSettings() ) && !loaded.name.IsNULLOrEmpty() )
                bulkTemplates.push_back( loaded );
        }
    }
    const CORE::CDataNode* rigs = section.FindChild( LightRigsName );
    if ( GUCEF_NULL != rigs )
    {
        lightRigs.clear();
        CORE::CDataNode::const_iterator r = rigs->ConstBegin();
        for ( ; r != rigs->ConstEnd(); ++r )
        {
            // the members of the list are rigs, whatever a codec calls the members of an array
            CORE::CDataNode node( *(*r) );
            node.SetName( CStageLightRig::RigNodeName );
            CStageLightRig loaded;
            loaded.LoadConfig( node );
            if ( !loaded.name.IsNULLOrEmpty() && GUCEF_NULL == FindLightRig( loaded.name ) )
                lightRigs.push_back( loaded );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchPreferences: A light rig of the settings without a name of its own is left out" );
        }
    }
    // settings of a version below 3 get the built-in light rigs added, those of version 3 only the one that version 4 brought: a
    // rig that the user deleted does not come back
    if ( settingsVersion < 3 )
        AddMissingSeededLightRigs();
    else if ( settingsVersion < 4 )
        AddMissingSeededLightRigs( 4 );
    activeLightRig = section.GetAttributeValueOrChildValueByName( ActiveLightRigName ).AsString( activeLightRig, true );
    if ( GUCEF_NULL != section.FindChild( CPhotoboothSettings::ConfigSectionName ) )
        photobooth.LoadConfig( section );
    agentAccess.Load( section );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
