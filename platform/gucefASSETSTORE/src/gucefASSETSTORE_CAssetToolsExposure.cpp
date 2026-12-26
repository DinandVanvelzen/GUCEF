/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H
#include "gucefASSETSTORE_CAssetStrictConfigReader.h"
#define GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H
#endif /* GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#include "gucefASSETSTORE_CAssetToolsExposure.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetToolsExposure::FormatName = "GUCEF.AssetTools.McpExposure";
const CORE::CString CAssetToolsExposure::GroupRead = "read";
const CORE::CString CAssetToolsExposure::GroupConvert = "convert";
const CORE::CString CAssetToolsExposure::GroupAuthor = "author";
const CORE::CString CAssetToolsExposure::GroupStore = "store";
const CORE::CString CAssetToolsExposure::GroupSession = "session";
const CORE::CString CAssetToolsExposure::GroupRig = "rig";
const CORE::CString CAssetToolsExposure::GroupAnim = "anim";
const CORE::CString CAssetToolsExposure::GroupCatalog = "catalog";
const CORE::CString CAssetToolsExposure::GroupPublish = "publish";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsInList( const CORE::CString::StringVector& list, const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == name )
            return true;
    return false;
}

/** The members a file of version 1 does not have */
const char* const g_version2Members[] =
{
    "profile", "maxImportsPerDay", "maxSessionEditsPerHour", "maxPublishesPerDay", "maxCapturesPerMinute", "unattendedPublish", GUCEF_NULL
};

const char* const g_version2Groups[] = { "session", "rig", "anim", "catalog", "publish", GUCEF_NULL };

bool
HasMember( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return GUCEF_NULL != node.GetAttribute( name ) || GUCEF_NULL != node.FindChild( name );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetToolsExposure::CAssetToolsExposure( void )
    : m_mcpEnabled( true )
    , m_convertEnabled( false )
    , m_authorEnabled( false )
    , m_storeEnabled( false )
    , m_sessionEnabled( false )
    , m_rigEnabled( false )
    , m_animEnabled( false )
    , m_catalogEnabled( false )
    , m_publishEnabled( false )
    , m_allowedWriteTools()
    , m_deniedTools()
    , m_exposePurchaseDetails( false )
    , m_maxWritesPerHour( 0 )
    , m_maxJobsPerDay( 0 )
    , m_maxRows( 100 )
    , m_maxUntrustedTextChars( 500 )
    , m_profile( CAssetToolsProfile::ProfileFull )
    , m_maxImportsPerDay( 0 )
    , m_maxSessionEditsPerHour( 0 )
    , m_maxPublishesPerDay( 0 )
    , m_maxCapturesPerMinute( 0 )
    , m_unattendedPublish( false )
    , m_formatVersion( FormatVersion )
    , m_origin( "defaults" )
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::IsGroupEnabled( const CORE::CString& group ) const
{GUCEF_TRACE;

    if ( GroupRead == group )
        return true;
    if ( GroupConvert == group )
        return m_convertEnabled;
    if ( GroupAuthor == group )
        return m_authorEnabled;
    if ( GroupStore == group )
        return m_storeEnabled;
    if ( GroupSession == group )
        return m_sessionEnabled;
    if ( GroupRig == group )
        return m_rigEnabled;
    if ( GroupAnim == group )
        return m_animEnabled;
    if ( GroupCatalog == group )
        return m_catalogEnabled;
    if ( GroupPublish == group )
        return m_publishEnabled;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::IsDenied( const CORE::CString& toolName ) const
{GUCEF_TRACE;

    return IsInList( m_deniedTools, toolName );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::IsAllowedWriteTool( const CORE::CString& toolName ) const
{GUCEF_TRACE;

    return IsInList( m_allowedWriteTools, toolName );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::LoadStrict( const CORE::CDataNode& node, CORE::CString& problemText )
{GUCEF_TRACE;

    CAssetToolsExposure loaded;
    CAssetStrictConfigReader reader( node, "the exposure file" );
    CORE::CString format;
    reader.ReadString( "format", format );
    UInt32 version = 0;
    reader.ReadUInt32( "version", 0, 1000, version );
    if ( !reader.HasProblem() && FormatName != format )
        reader.Fail( "\"format\" must be \"" + FormatName + "\"" );
    if ( !reader.HasProblem() && 1 != version && 2 != version )
        reader.Fail( "\"version\" must be 1 or 2" );
    loaded.m_formatVersion = version;
    if ( !reader.HasProblem() && 1 == version )
    {
        // a member of version 2 in a file of version 1 is named, rather than refused as an unknown member
        for ( UInt32 i=0; GUCEF_NULL != g_version2Members[ i ]; ++i )
            if ( HasMember( node, g_version2Members[ i ] ) )
                reader.Fail( CORE::CString( "\"" ) + g_version2Members[ i ] + "\" needs \"version\" 2" );
    }
    reader.ReadBool( "mcpEnabled", loaded.m_mcpEnabled );
    const CORE::CDataNode* groups = reader.ReadObject( "toolGroups" );
    if ( GUCEF_NULL != groups && !reader.HasProblem() )
    {
        CAssetStrictConfigReader groupReader( *groups, "toolGroups" );
        groupReader.ReadBool( GroupConvert, loaded.m_convertEnabled );
        groupReader.ReadBool( GroupAuthor, loaded.m_authorEnabled );
        groupReader.ReadBool( GroupStore, loaded.m_storeEnabled );
        if ( 2 == version )
        {
            groupReader.ReadBool( GroupSession, loaded.m_sessionEnabled );
            groupReader.ReadBool( GroupRig, loaded.m_rigEnabled );
            groupReader.ReadBool( GroupAnim, loaded.m_animEnabled );
            groupReader.ReadBool( GroupCatalog, loaded.m_catalogEnabled );
            groupReader.ReadBool( GroupPublish, loaded.m_publishEnabled );
        }
        else
        {
            for ( UInt32 i=0; GUCEF_NULL != g_version2Groups[ i ]; ++i )
                if ( HasMember( *groups, g_version2Groups[ i ] ) )
                    groupReader.Fail( CORE::CString( "the group \"" ) + g_version2Groups[ i ] + "\" needs \"version\" 2" );
        }
        CORE::CString groupProblem;
        if ( !groupReader.Finish( groupProblem ) )
            reader.Fail( groupProblem );
    }
    reader.ReadStringList( "allowedWriteTools", loaded.m_allowedWriteTools, 256 );
    reader.ReadStringList( "deniedTools", loaded.m_deniedTools, 256 );
    reader.ReadBool( "exposePurchaseDetails", loaded.m_exposePurchaseDetails );
    reader.ReadUInt32( "maxWritesPerHour", 0, HardMaxWritesPerHour, loaded.m_maxWritesPerHour );
    reader.ReadUInt32( "maxJobsPerDay", 0, HardMaxJobsPerDay, loaded.m_maxJobsPerDay );
    reader.ReadUInt32( "maxRows", 1, HardMaxRows, loaded.m_maxRows );
    reader.ReadUInt32( "maxUntrustedTextChars", 16, HardMaxUntrustedTextChars, loaded.m_maxUntrustedTextChars );
    if ( 2 == version )
    {
        reader.ReadChoice( "profile", CAssetToolsProfile::GetChoices(), loaded.m_profile );
        reader.ReadUInt32( "maxImportsPerDay", 0, HardMaxImportsPerDay, loaded.m_maxImportsPerDay );
        reader.ReadUInt32( "maxSessionEditsPerHour", 0, HardMaxSessionEditsPerHour, loaded.m_maxSessionEditsPerHour );
        reader.ReadUInt32( "maxPublishesPerDay", 0, HardMaxPublishesPerDay, loaded.m_maxPublishesPerDay );
        reader.ReadUInt32( "maxCapturesPerMinute", 0, HardMaxCapturesPerMinute, loaded.m_maxCapturesPerMinute );
        reader.ReadBool( "unattendedPublish", loaded.m_unattendedPublish );
    }
    if ( !reader.Finish( problemText ) )
        return false;
    loaded.m_origin = "file";
    loaded.m_problem.Clear();
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::LoadFromFile( const CORE::CString& path, CORE::CString& problemText, bool& missing )
{GUCEF_TRACE;

    missing = false;
    if ( path.IsNULLOrEmpty() || !CORE::FileExists( path ) )
    {
        missing = true;
        problemText = "there is no exposure file";
        return false;
    }
    CORE::CDynamicBuffer content;
    if ( !content.LoadContentFromFile( path, 0, 1048576 ) )
    {
        problemText = "the exposure file cannot be read";
        return false;
    }
    CORE::CString text;
    text.Set( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
    CORE::CDataNode root;
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( text, root ) )
    {
        problemText = "the exposure file is no JSON object";
        return false;
    }
    return LoadStrict( root, problemText );
}

/*-------------------------------------------------------------------------*/

void
CAssetToolsExposure::ToDataNode( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.Clear();
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "mcpEnabled", m_mcpEnabled );
    CORE::CDataNode* groups = node.AddChild( "toolGroups", GUCEF_DATATYPE_OBJECT );
    groups->SetAttribute( GroupRead, true );
    groups->SetAttribute( GroupConvert, m_convertEnabled );
    groups->SetAttribute( GroupAuthor, m_authorEnabled );
    groups->SetAttribute( GroupStore, m_storeEnabled );
    groups->SetAttribute( GroupSession, m_sessionEnabled );
    groups->SetAttribute( GroupRig, m_rigEnabled );
    groups->SetAttribute( GroupAnim, m_animEnabled );
    groups->SetAttribute( GroupCatalog, m_catalogEnabled );
    groups->SetAttribute( GroupPublish, m_publishEnabled );
    node.SetValuesOfChildByName( "allowedWriteTools", m_allowedWriteTools );
    node.SetValuesOfChildByName( "deniedTools", m_deniedTools );
    node.SetAttribute( "exposePurchaseDetails", m_exposePurchaseDetails );
    node.SetAttribute( "maxWritesPerHour", m_maxWritesPerHour );
    node.SetAttribute( "maxJobsPerDay", m_maxJobsPerDay );
    node.SetAttribute( "maxRows", m_maxRows );
    node.SetAttribute( "maxUntrustedTextChars", m_maxUntrustedTextChars );
    node.SetAttribute( "profile", m_profile );
    node.SetAttribute( "maxImportsPerDay", m_maxImportsPerDay );
    node.SetAttribute( "maxSessionEditsPerHour", m_maxSessionEditsPerHour );
    node.SetAttribute( "maxPublishesPerDay", m_maxPublishesPerDay );
    node.SetAttribute( "maxCapturesPerMinute", m_maxCapturesPerMinute );
    node.SetAttribute( "unattendedPublish", m_unattendedPublish );
    node.SetAttribute( "version", m_formatVersion );
    node.SetAttribute( "origin", m_origin );
    if ( m_problem.IsNULLOrEmpty() )
        node.SetAttribute( "problem", CORE::CVariant() );
    else
        node.SetAttribute( "problem", m_problem );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::operator==( const CAssetToolsExposure& other ) const
{GUCEF_TRACE;

    return m_mcpEnabled == other.m_mcpEnabled && m_convertEnabled == other.m_convertEnabled && m_authorEnabled == other.m_authorEnabled &&
           m_storeEnabled == other.m_storeEnabled && m_sessionEnabled == other.m_sessionEnabled && m_rigEnabled == other.m_rigEnabled &&
           m_animEnabled == other.m_animEnabled && m_catalogEnabled == other.m_catalogEnabled && m_publishEnabled == other.m_publishEnabled &&
           m_profile == other.m_profile && m_maxImportsPerDay == other.m_maxImportsPerDay && m_maxSessionEditsPerHour == other.m_maxSessionEditsPerHour &&
           m_maxPublishesPerDay == other.m_maxPublishesPerDay && m_maxCapturesPerMinute == other.m_maxCapturesPerMinute &&
           m_unattendedPublish == other.m_unattendedPublish && m_formatVersion == other.m_formatVersion && m_allowedWriteTools == other.m_allowedWriteTools && m_deniedTools == other.m_deniedTools &&
           m_exposePurchaseDetails == other.m_exposePurchaseDetails && m_maxWritesPerHour == other.m_maxWritesPerHour &&
           m_maxJobsPerDay == other.m_maxJobsPerDay && m_maxRows == other.m_maxRows && m_maxUntrustedTextChars == other.m_maxUntrustedTextChars &&
           m_origin == other.m_origin && m_problem == other.m_problem;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolsExposure::operator!=( const CAssetToolsExposure& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
