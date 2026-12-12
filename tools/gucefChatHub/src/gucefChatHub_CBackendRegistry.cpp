/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#include <set>

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefChatHub_CBackendRegistry.h"
#include "gucefChatHub_BackendPlugin.h"
#include "gucefChatHub_CIrcBackend.h"
#include "gucefChatHub_CMatrixBackend.h"
#include "gucefChatHub_CMatrixWiper.h"
#include "gucefChatHub_CScopedChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Attribute( const CORE::CDataNode& node, const char* name, const CORE::CString& defaultValue = CORE::CString::Empty )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    return value.IsInitialized() ? value.AsString( defaultValue ) : defaultValue;
}

/*-------------------------------------------------------------------------*/

/** The value of the environment variable named by the attribute; empty when the attribute or the variable is not set */
CORE::CString
SecretFromEnv( const CORE::CDataNode& node, const char* name )
{
    const CORE::CString variable = Attribute( node, name );
    return variable.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::GetEnv( variable );
}

/*-------------------------------------------------------------------------*/

/** The attribute of the section of the backend, else that of the hub wide section, else the default */
CORE::CString
Layered( const CORE::CDataNode* own, const CORE::CDataNode& hub, const char* name, const CORE::CString& defaultValue = CORE::CString::Empty )
{
    if ( GUCEF_NULL != own && own->GetAttributeValue( name ).IsInitialized() )
        return Attribute( *own, name, defaultValue );
    return Attribute( hub, name, defaultValue );
}

/*-------------------------------------------------------------------------*/

/** The section that holds the settings of the backend: the entry, or the whole configuration for the single form */
const CORE::CDataNode&
SectionOf( const SBackendConfig& config )
{
    return config.node;
}

/*-------------------------------------------------------------------------*/

/** "irc": an IRC server, one connection per bot (CIrcBackend) */
class CIrcBackendInstance : public CBackendInstance
{
    public:

    explicit CIrcBackendInstance( const SBackendConfig& config ) : CBackendInstance( config ), m_server(), m_operName(), m_operPassword() {}

    static CBackendInstance* Make( const SBackendConfig& config ) { return GUCEF_NEW CIrcBackendInstance( config ); }

    virtual bool Open( const SBackendHubContext& hub, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CDataNode& node = SectionOf( m_config );
        m_server.server = Attribute( node, "server" );
        m_server.port = (UInt16) node.GetAttributeValue( "port" ).AsUInt32( 6697 );
        m_server.useTls = node.GetAttributeValue( "tls" ).AsBool( true );
        const CORE::CString caFile = Attribute( node, "caFile" );
        if ( !caFile.IsNULLOrEmpty() )
            m_server.tls.SetCaBundlePath( caFile );
        const CORE::CString tlsServerName = Attribute( node, "tlsServerName" );
        if ( !tlsServerName.IsNULLOrEmpty() )
            m_server.tls.SetServerName( tlsServerName );
        m_operName = Attribute( node, "operName" );
        m_operPassword = SecretFromEnv( node, "operPasswordEnv" );
        if ( m_server.server.IsNULLOrEmpty() )
        {
            error = "the configuration has no server";
            return false;
        }
        return true;
    }

    virtual IChatBackend* CreateBackend( const SBotSettings& bot, const CORE::CString::StringVector& otherBots, const CORE::CString& threadPoolName ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NEW CIrcBackend( bot, m_server, m_operName, m_operPassword, otherBots );
    }

    private:

    COM::CIrcClientSettings m_server;
    CORE::CString m_operName;
    CORE::CString m_operPassword;
};

/*-------------------------------------------------------------------------*/

/** "matrix": a Matrix homeserver (CMatrixBackend), with the server part of !wipe and an audio call socket */
class CMatrixBackendInstance : public CBackendInstance
{
    public:

    explicit CMatrixBackendInstance( const SBackendConfig& config )
        : CBackendInstance( config ), m_matrix(), m_index( GUCEF_NULL ), m_wiper( GUCEF_NULL ), m_audioCalls(), m_audioCallsEnabled( false ) {}

    virtual ~CMatrixBackendInstance() GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF_DELETE m_wiper;
        m_wiper = GUCEF_NULL;
        GUCEF_DELETE m_index;
        m_index = GUCEF_NULL;
    }

    static CBackendInstance* Make( const SBackendConfig& config ) { return GUCEF_NEW CMatrixBackendInstance( config ); }

    virtual bool Open( const SBackendHubContext& hub, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CDataNode& node = SectionOf( m_config );
        const CORE::CDataNode* matrix = node.FindChild( "matrix" );
        if ( GUCEF_NULL != matrix )
        {
            m_matrix.homeserverUrl = Attribute( *matrix, "homeserverUrl" );
            m_matrix.serverName = Attribute( *matrix, "serverName" );
            m_matrix.syncTimeoutInMs = matrix->GetAttributeValue( "syncTimeoutSecs" ).AsUInt32( m_matrix.syncTimeoutInMs / 1000 ) * 1000;
        }
        if ( m_matrix.homeserverUrl.IsNULLOrEmpty() || m_matrix.serverName.IsNULLOrEmpty() )
        {
            error = "the configuration has no matrix.homeserverUrl and matrix.serverName";
            return false;
        }
        const CORE::CString label = "the Matrix backend " + m_config.name;

        // !wipe: the section of the backend, with the defaults of the hub wide one; that of the single form is the hub wide one
        const CORE::CDataNode* wipe = m_config.singleForm ? GUCEF_NULL : node.FindChild( "wipe" );
        CORE::CString indexFile;
        if ( !hub.sessionsDir.IsNULLOrEmpty() )
            indexFile = CORE::CombinePath( hub.sessionsDir, m_config.scope.IsNULLOrEmpty() ? CORE::CString( "wipe-events.txt" ) : "wipe-events." + m_config.name + ".txt" );
        if ( GUCEF_NULL != wipe && wipe->GetAttributeValue( "indexFile" ).IsInitialized() )
            indexFile = Attribute( *wipe, "indexFile" );
        else
        if ( m_config.scope.IsNULLOrEmpty() )
            indexFile = Attribute( hub.wipe, "indexFile", indexFile );
        m_index = GUCEF_NEW CMatrixEventIndex( indexFile );
        m_index->Load();
        m_index->SetVolatileAccounts( hub.volatileAccounts );
        m_index->SetAccountScope( m_config.scope );

        const bool wipeServer = GUCEF_NULL != wipe && wipe->GetAttributeValue( "enabled" ).IsInitialized() ? wipe->GetAttributeValue( "enabled" ).AsBool( true )
                                                                                                              : hub.wipe.GetAttributeValue( "enabled" ).AsBool( true );
        SMatrixWipeSettings wipeSettings;
        wipeSettings.adminAccount = Layered( wipe, hub.wipe, "adminAccount", "hub-admin" );
        CORE::CString passwordEnv = Layered( wipe, hub.wipe, "passwordEnv" );
        wipeSettings.adminPassword = passwordEnv.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::GetEnv( passwordEnv );
        if ( !wipeServer )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: !wipe clears the memory of the hub only for " + label + ": removal from the Matrix server is off" );
        }
        else
        if ( wipeSettings.adminPassword.IsNULLOrEmpty() )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: !wipe clears the memory of the hub only for " + label +
                               ": wipe.passwordEnv names no variable with the password of " + wipeSettings.adminAccount );
        }
        else
        {
            wipeSettings.homeserverUrl = m_matrix.homeserverUrl;
            wipeSettings.serverName = m_matrix.serverName;
            wipeSettings.requestTimeoutInMs = m_matrix.requestTimeoutInMs;
            m_wiper = GUCEF_NEW CMatrixWiper( wipeSettings, m_index );
        }

        // the audio call socket: the section of the backend; for the single form the hub wide one
        const CORE::CDataNode* audioCalls = m_config.singleForm ? &hub.audioCalls : node.FindChild( "audioCalls" );
        if ( GUCEF_NULL != audioCalls )
        {
            m_audioCallsEnabled = audioCalls->GetAttributeValue( "enabled" ).AsBool( false );
            m_audioCalls.port = (UInt16) audioCalls->GetAttributeValue( "port" ).AsUInt32( 0 );
            m_audioCalls.tokenFile = Attribute( *audioCalls, "tokenFile" );
            m_audioCalls.tokenFileMode = Attribute( *audioCalls, "tokenFileMode", m_audioCalls.tokenFileMode );
            m_audioCalls.accountsVerified = audioCalls->GetAttributeValue( "accountsVerified" ).AsBool( m_audioCalls.accountsVerified );
            m_audioCalls.serverName = m_matrix.serverName;
            m_audioCalls.accountScope = m_config.scope;
        }
        return true;
    }

    virtual IChatBackend* CreateBackend( const SBotSettings& bot, const CORE::CString::StringVector& otherBots, const CORE::CString& threadPoolName ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CMatrixBackend* backend = GUCEF_NEW CMatrixBackend( bot, m_matrix, otherBots, threadPoolName );
        backend->SetEventIndex( m_index );
        return backend;
    }

    /** One thread waits for what happens in the rooms of a bot, another sends what it says */
    virtual UInt32 GetThreadsPerBot( void ) const GUCEF_VIRTUAL_OVERRIDE { return 2; }

    virtual CMatrixWiper* GetServerWiper( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_wiper; }

    virtual CMatrixEventIndex* GetEventIndex( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_index; }

    virtual bool GetAudioCallSettings( SAudioCallSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_audioCallsEnabled )
            return false;
        settings = m_audioCalls;
        return true;
    }

    private:

    SMatrixSettings m_matrix;
    CMatrixEventIndex* m_index;
    CMatrixWiper* m_wiper;
    SAudioCallSettings m_audioCalls;
    bool m_audioCallsEnabled;
};

/*-------------------------------------------------------------------------*/

/**
 *  "plugin": a chat system from a shared library ("backendPlugin": { "library": ... }, IChatBackendPlugin). The library
 *  stays loaded until the process ends
 */
class CPluginBackendInstance : public CBackendInstance
{
    public:

    explicit CPluginBackendInstance( const SBackendConfig& config ) : CBackendInstance( config ), m_plugin( GUCEF_NULL ) {}

    virtual ~CPluginBackendInstance() GUCEF_VIRTUAL_OVERRIDE
    {
        Close();
    }

    static CBackendInstance* Make( const SBackendConfig& config ) { return GUCEF_NEW CPluginBackendInstance( config ); }

    virtual bool Open( const SBackendHubContext& hub, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CORE::CDataNode* plugin = SectionOf( m_config ).FindChild( "backendPlugin" );
        const CORE::CString library = GUCEF_NULL != plugin ? Attribute( *plugin, "library" ) : CORE::CString::Empty;
        if ( library.IsNULLOrEmpty() )
        {
            error = "the configuration has no backendPlugin.library";
            return false;
        }
        CORE::CString reason;
        void* module = CORE::LoadModuleDynamicly( CORE::ResolveVars( library ), reason );
        if ( GUCEF_NULL == module )
        {
            error = "the backend plugin library \"" + library + "\" cannot be loaded: " + reason;
            return false;
        }
        TChatBackendPluginFactory factory = (TChatBackendPluginFactory) CORE::GetFunctionAddress( module, ChatBackendPluginEntryPoint, 0 ).funcPtr;
        if ( GUCEF_NULL == factory )
        {
            error = "the library \"" + library + "\" has no " + CORE::CString( ChatBackendPluginEntryPoint );
            return false;
        }
        m_plugin = factory( ChatBackendPluginApiVersion );
        if ( GUCEF_NULL == m_plugin )
        {
            error = "the library \"" + library + "\" does not speak backend plugin api version " + CORE::UInt32ToString( ChatBackendPluginApiVersion );
            return false;
        }
        if ( !m_plugin->Open( *plugin, error ) )
        {
            error = "the backend plugin \"" + library + "\" does not open: " + error;
            GUCEF_DELETE m_plugin;
            m_plugin = GUCEF_NULL;
            return false;
        }
        return true;
    }

    virtual IChatBackend* CreateBackend( const SBotSettings& bot, const CORE::CString::StringVector& otherBots, const CORE::CString& threadPoolName ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_plugin ? m_plugin->CreateBackend( bot.nick, otherBots, threadPoolName ) : GUCEF_NULL;
    }

    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_plugin )
            return;
        m_plugin->Close();
        GUCEF_DELETE m_plugin;
        m_plugin = GUCEF_NULL;
    }

    private:

    IChatBackendPlugin* m_plugin;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SBackendConfig::SBackendConfig( void )
    : name()
    , type()
    , scope()
    , node()
    , singleForm( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SBackendHubContext::SBackendHubContext( void )
    : threadPoolName()
    , sessionsDir()
    , wipe()
    , audioCalls()
    , volatileAccounts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBackendInstance::CBackendInstance( const SBackendConfig& config )
    : m_config( config )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBackendInstance::~CBackendInstance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const SBackendConfig&
CBackendInstance::GetConfig( void ) const
{GUCEF_TRACE;

    return m_config;
}

/*-------------------------------------------------------------------------*/

UInt32
CBackendInstance::GetThreadsPerBot( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

CMatrixWiper*
CBackendInstance::GetServerWiper( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CMatrixEventIndex*
CBackendInstance::GetEventIndex( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBackendInstance::GetAudioCallSettings( SAudioCallSettings& settings ) const
{GUCEF_TRACE;

    (void) settings;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CBackendInstance::Close( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBackendRegistry::CBackendRegistry( void )
    : m_factories()
{GUCEF_TRACE;

    Register( "irc", &CIrcBackendInstance::Make );
    Register( "matrix", &CMatrixBackendInstance::Make );
    Register( "plugin", &CPluginBackendInstance::Make );
}

/*-------------------------------------------------------------------------*/

CBackendRegistry&
CBackendRegistry::Instance( void )
{GUCEF_TRACE;

    static CBackendRegistry registry;
    return registry;
}

/*-------------------------------------------------------------------------*/

void
CBackendRegistry::Register( const CORE::CString& type, TBackendFactory factory )
{GUCEF_TRACE;

    m_factories[ type ] = factory;
}

/*-------------------------------------------------------------------------*/

bool
CBackendRegistry::IsKnown( const CORE::CString& type ) const
{GUCEF_TRACE;

    return m_factories.end() != m_factories.find( type );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CBackendRegistry::GetTypes( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector types;
    for ( std::map< CORE::CString, TBackendFactory >::const_iterator i = m_factories.begin(); i != m_factories.end(); ++i )
        types.push_back( (*i).first );
    return types;
}

/*-------------------------------------------------------------------------*/

CBackendInstance*
CBackendRegistry::Create( const SBackendConfig& config, CORE::CString& problem ) const
{GUCEF_TRACE;

    std::map< CORE::CString, TBackendFactory >::const_iterator i = m_factories.find( config.type );
    if ( i == m_factories.end() )
    {
        problem = "the backend " + config.name + " has the type \"" + config.type + "\", which is not known";
        return GUCEF_NULL;
    }
    return (*i).second( config );
}

/*-------------------------------------------------------------------------*/

bool
LoadBackendConfigs( const CORE::CDataNode& root, TBackendConfigVector& backends, CORE::CString& problem )
{GUCEF_TRACE;

    backends.clear();
    const CBackendRegistry& registry = CBackendRegistry::Instance();
    CORE::CString knownTypes;
    const CORE::CString::StringVector types = registry.GetTypes();
    for ( size_t i=0; i<types.size(); ++i )
        knownTypes += ( i > 0 ? ( i + 1 == types.size() ? " or " : ", " ) : "" ) + types[ i ];

    const CORE::CDataNode* list = root.FindChild( "backends" );
    if ( GUCEF_NULL == list )
    {
        // the single form: one backend, the top level sections are its settings, its ids are not scoped
        SBackendConfig single;
        single.type = Attribute( root, "backend", "irc" );
        single.name = single.type;
        single.node = root;
        single.singleForm = true;
        if ( !registry.IsKnown( single.type ) )
        {
            problem = "the backend is \"" + single.type + "\", it has to be " + knownTypes;
            return false;
        }
        backends.push_back( single );
        return true;
    }
    if ( root.GetAttributeValue( "backend" ).IsInitialized() )
    {
        problem = "the configuration has both \"backend\" and \"backends\": use one of them";
        return false;
    }

    std::set< CORE::CString > names;
    std::set< CORE::CString > scopes;
    UInt32 unscoped = 0;
    for ( const CORE::CDataNode* node = list->GetFirstChild(); GUCEF_NULL != node; node = node->GetNext() )
    {
        SBackendConfig entry;
        entry.name = Attribute( *node, "name" );
        entry.type = Attribute( *node, "type" );
        entry.scope = node->GetAttributeValue( "scope" ).IsInitialized() ? Attribute( *node, "scope" ) : entry.name;
        entry.node = *node;
        if ( !IsValidAccountScope( entry.name ) )
        {
            problem = "a backend has the name \"" + entry.name + "\": a name is 1 to 32 letters, digits, '-' or '_'";
            return false;
        }
        if ( !names.insert( entry.name.Lowercase() ).second )
        {
            problem = "two backends have the name " + entry.name;
            return false;
        }
        if ( !registry.IsKnown( entry.type ) )
        {
            problem = "the backend " + entry.name + " has the type \"" + entry.type + "\", it has to be " + knownTypes;
            return false;
        }
        if ( entry.scope.IsNULLOrEmpty() )
        {
            if ( ++unscoped > 1 )
            {
                problem = "more than one backend has the empty scope: only one can keep its account ids as they are";
                return false;
            }
        }
        else
        if ( !IsValidAccountScope( entry.scope ) || !scopes.insert( entry.scope.Lowercase() ).second )
        {
            problem = "the backend " + entry.name + " has the scope \"" + entry.scope + "\": a scope is 1 to 32 letters, digits, '-' or '_', and unique";
            return false;
        }
        backends.push_back( entry );
    }
    if ( backends.empty() )
    {
        problem = "the list \"backends\" is empty";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
