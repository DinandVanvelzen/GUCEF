/*
 *  AssetWorkbenchLib: the settings of the agent access of the workbench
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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H
#include "gucefASSETSTORE_CAssetToolsExposure.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURE_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentAccessSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CWorkbenchAgentAccessSettings::SectionName = "AgentAccess";
const CORE::CString CWorkbenchAgentAccessSettings::TransportHttp = "http";
const CORE::CString CWorkbenchAgentAccessSettings::TransportTcp = "tcp";
const CORE::CString CWorkbenchAgentAccessSettings::ConfirmEachWrite = "each-write";
const CORE::CString CWorkbenchAgentAccessSettings::ConfirmPublishOnly = "publish-only";

/*-------------------------------------------------------------------------*/

CWorkbenchAgentAccessSettings::CWorkbenchAgentAccessSettings( void )
    : enabled( false )
    , transport( TransportHttp )
    , port( 0 )
    , profile( ASSETSTORE::CAssetToolsProfile::ProfileFull )
    , followMode( false )
    , confirmWrites( ConfirmEachWrite )
    , groups()
    , uploadRoots()
{GUCEF_TRACE;

    groups.insert( ASSETSTORE::CAssetToolsExposure::GroupSession );
    groups.insert( ASSETSTORE::CAssetToolsExposure::GroupRig );
    groups.insert( ASSETSTORE::CAssetToolsExposure::GroupAnim );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::GetGroupNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupSession );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupRig );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupAnim );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupPublish );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupCatalog );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupStore );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupConvert );
    names.push_back( ASSETSTORE::CAssetToolsExposure::GroupAuthor );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::GetLicenceClasses( CORE::CString::StringVector& classes )
{GUCEF_TRACE;

    // the classes of the vocabulary of the primary store
    static const char* const known[] = { "owned", "public-domain", "attribution", "attribution-sharealike", "noncommercial", "royalty-free", "editorial", "proprietary", "unknown" };
    classes.clear();
    for ( size_t i=0; i<sizeof( known ) / sizeof( known[ 0 ] ); ++i )
        classes.push_back( known[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::AddUploadRoot( const CORE::CString& diskPath, const CORE::CString& licenceClass, CORE::CString& problem )
{GUCEF_TRACE;

    if ( diskPath.IsNULLOrEmpty() )
    {
        problem = "Name the folder to upload from";
        return false;
    }
    CORE::CString::StringVector classes;
    GetLicenceClasses( classes );
    bool known = false;
    for ( size_t i=0; i<classes.size(); ++i )
        known = known || classes[ i ] == licenceClass;
    if ( !known )
    {
        problem = "Choose the licence of what is uploaded from the folder";
        return false;
    }
    if ( uploadRoots.size() >= MaxUploadRoots )
    {
        problem = "There are " + CORE::UInt32ToString( MaxUploadRoots ) + " upload folders already";
        return false;
    }
    for ( size_t i=0; i<uploadRoots.size(); ++i )
    {
        if ( uploadRoots[ i ].diskPath == diskPath )
        {
            problem = "The folder is an upload folder already";
            return false;
        }
    }
    ASSETSTORE::CAssetToolRoot root;
    root.id = "uploads";
    for ( UInt32 n=2; GUCEF_NULL != ASSETSTORE::CAssetToolRoot::Find( uploadRoots, root.id ); ++n )
        root.id = "uploads-" + CORE::UInt32ToString( n );
    root.kind = ASSETSTORE::CAssetToolRoot::KindUpload;
    root.diskPath = diskPath;
    root.licenceClass = licenceClass;
    uploadRoots.push_back( root );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::RemoveUploadRoot( const CORE::CString& id )
{GUCEF_TRACE;

    for ( size_t i=0; i<uploadRoots.size(); ++i )
    {
        if ( uploadRoots[ i ].id == id )
        {
            uploadRoots.erase( uploadRoots.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::HasSameUploadRoots( const CWorkbenchAgentAccessSettings& other ) const
{GUCEF_TRACE;

    if ( uploadRoots.size() != other.uploadRoots.size() )
        return false;
    for ( size_t i=0; i<uploadRoots.size(); ++i )
        if ( uploadRoots[ i ].id != other.uploadRoots[ i ].id || uploadRoots[ i ].diskPath != other.uploadRoots[ i ].diskPath ||
             uploadRoots[ i ].licenceClass != other.uploadRoots[ i ].licenceClass )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::HasGroup( const CORE::CString& group ) const
{GUCEF_TRACE;

    return groups.end() != groups.find( group );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::SetGroup( const CORE::CString& group, bool isEnabled )
{GUCEF_TRACE;

    if ( isEnabled )
        groups.insert( group );
    else
        groups.erase( group );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::Normalise( void )
{GUCEF_TRACE;

    if ( TransportHttp != transport && TransportTcp != transport )
        transport = TransportHttp;
    if ( port > 65535 )
        port = 0;
    if ( !ASSETSTORE::CAssetToolsProfile::IsKnown( profile ) )
        profile = ASSETSTORE::CAssetToolsProfile::ProfileFull;
    if ( ConfirmEachWrite != confirmWrites && ConfirmPublishOnly != confirmWrites )
        confirmWrites = ConfirmEachWrite;
    CORE::CString::StringVector known;
    GetGroupNames( known );
    CORE::CString::StringSet kept;
    for ( size_t i=0; i<known.size(); ++i )
        if ( HasGroup( known[ i ] ) )
            kept.insert( known[ i ] );
    groups = kept;
    // an upload folder that is not complete or has an id twice goes
    CWorkbenchAgentAccessSettings roots;
    for ( size_t i=0; i<uploadRoots.size() && roots.uploadRoots.size() < MaxUploadRoots; ++i )
    {
        ASSETSTORE::CAssetToolRoot root = uploadRoots[ i ];
        CORE::CString problem;
        if ( !roots.AddUploadRoot( root.diskPath, root.licenceClass, problem ) )
            continue;
        if ( !root.id.IsNULLOrEmpty() && GUCEF_NULL == ASSETSTORE::CAssetToolRoot::Find( roots.uploadRoots, root.id ) )
            roots.uploadRoots.back().id = root.id;
    }
    uploadRoots = roots.uploadRoots;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::NeedsRestart( const CWorkbenchAgentAccessSettings& other ) const
{GUCEF_TRACE;

    return enabled != other.enabled || transport != other.transport || port != other.port;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::operator==( const CWorkbenchAgentAccessSettings& other ) const
{GUCEF_TRACE;

    return !NeedsRestart( other ) && profile == other.profile && followMode == other.followMode &&
           confirmWrites == other.confirmWrites && groups == other.groups && HasSameUploadRoots( other );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentAccessSettings::operator!=( const CWorkbenchAgentAccessSettings& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::Save( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    section.DelChild( SectionName );
    CORE::CDataNode* node = section.AddChild( SectionName );
    if ( GUCEF_NULL == node )
        return;
    node->SetAttribute( "enabled", CORE::BoolToString( enabled ) );
    node->SetAttribute( "transport", transport );
    node->SetAttribute( "port", CORE::UInt32ToString( port ) );
    node->SetAttribute( "profile", profile );
    node->SetAttribute( "followMode", CORE::BoolToString( followMode ) );
    node->SetAttribute( "confirmWrites", confirmWrites );
    CORE::CString list;
    for ( CORE::CString::StringSet::const_iterator g=groups.begin(); g!=groups.end(); ++g )
        list += ( list.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "," ) ) + (*g);
    node->SetAttribute( "groups", list );
    for ( size_t i=0; i<uploadRoots.size(); ++i )
    {
        CORE::CDataNode* root = node->AddChild( "UploadRoot" );
        if ( GUCEF_NULL == root )
            continue;
        root->SetAttribute( "id", uploadRoots[ i ].id );
        root->SetAttribute( "path", uploadRoots[ i ].diskPath );
        root->SetAttribute( "licenceClass", uploadRoots[ i ].licenceClass );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentAccessSettings::Load( const CORE::CDataNode& section )
{GUCEF_TRACE;

    const CORE::CDataNode* node = section.FindChild( SectionName );
    if ( GUCEF_NULL == node )
        return;
    enabled = node->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled, true );
    transport = node->GetAttributeValueOrChildValueByName( "transport" ).AsString( transport, true );
    port = node->GetAttributeValueOrChildValueByName( "port" ).AsUInt32( port, true );
    profile = node->GetAttributeValueOrChildValueByName( "profile" ).AsString( profile, true );
    followMode = node->GetAttributeValueOrChildValueByName( "followMode" ).AsBool( followMode, true );
    confirmWrites = node->GetAttributeValueOrChildValueByName( "confirmWrites" ).AsString( confirmWrites, true );
    const CORE::CVariant list = node->GetAttributeValueOrChildValueByName( "groups" );
    if ( list.IsInitialized() )
    {
        groups.clear();
        const CORE::CString::StringVector names = list.AsString( CORE::CString::Empty, true ).ParseElements( ',', false );
        for ( size_t i=0; i<names.size(); ++i )
            if ( !names[ i ].IsNULLOrEmpty() )
                groups.insert( names[ i ] );
    }
    uploadRoots.clear();
    for ( CORE::CDataNode::const_iterator i = node->ConstBegin(); i != node->ConstEnd(); ++i )
    {
        if ( "UploadRoot" != (*i)->GetName() )
            continue;
        ASSETSTORE::CAssetToolRoot root;
        root.id = (*i)->GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
        root.kind = ASSETSTORE::CAssetToolRoot::KindUpload;
        root.diskPath = (*i)->GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty, true );
        root.licenceClass = (*i)->GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty, true );
        uploadRoots.push_back( root );
    }
    Normalise();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
