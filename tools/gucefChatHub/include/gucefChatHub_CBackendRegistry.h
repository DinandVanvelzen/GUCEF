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

#ifndef GUCEF_CHATHUB_CBACKENDREGISTRY_H
#define GUCEF_CHATHUB_CBACKENDREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefChatHub_IChatBackend.h"
#include "gucefChatHub_BotSettings.h"
#include "gucefChatHub_CAudioCallServer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

class CMatrixWiper;
class CMatrixEventIndex;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One chat system the hub serves, as the configuration names it */
struct SBackendConfig
{
    GUCEF::CORE::CString name;          /**< unique; what bots[].backends refers to */
    GUCEF::CORE::CString type;          /**< the kind of backend: "irc", "matrix", "plugin", or one registered later */
    GUCEF::CORE::CString scope;         /**< the account scope (CScopedChatBackend); empty: the ids as the backend gives them */
    GUCEF::CORE::CDataNode node;        /**< the entry of "backends"; for the single "backend" form the whole configuration */
    bool singleForm;                    /**< from "backend": the top level sections of the configuration belong to it */

    SBackendConfig( void );
};
typedef std::vector< SBackendConfig > TBackendConfigVector;

/*-------------------------------------------------------------------------*/

/** What the hub gives every backend when it opens */
struct SBackendHubContext
{
    GUCEF::CORE::CString threadPoolName;
    GUCEF::CORE::CString sessionsDir;           /**< where files of the hub are kept by default; empty: none */
    GUCEF::CORE::CDataNode wipe;                /**< the top level "wipe" section: the defaults of that of a backend; may be empty */
    GUCEF::CORE::CDataNode audioCalls;          /**< the top level "audioCalls" section: for the backend of the single form only; may be empty */
    TVolatileAccountsPtr volatileAccounts;      /**< empty: none */

    SBackendHubContext( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One configured backend of the hub: it reads its section, makes the connection of each bot that is on it, and offers
 *  what is particular to its chat system to the parts of the hub that can use it (a server wipe part, the account form
 *  of the audio call socket). A kind of backend is a subclass registered in CBackendRegistry.
 */
class CBackendInstance
{
    public:

    explicit CBackendInstance( const SBackendConfig& config );

    virtual ~CBackendInstance();

    const SBackendConfig& GetConfig( void ) const;

    /** Reads the settings and makes what the bots on it share. False with the reason */
    virtual bool Open( const SBackendHubContext& hub, GUCEF::CORE::CString& error ) = 0;

    /**
     *  The connection of one bot, logged in as the bot. The caller owns it (and wraps it in a CScopedChatBackend).
     *  @param otherBots  the nicks of the other bots on this backend
     *  @return NULL when the backend cannot make one
     */
    virtual IChatBackend* CreateBackend( const SBotSettings& bot, const GUCEF::CORE::CString::StringVector& otherBots, const GUCEF::CORE::CString& threadPoolName ) = 0;

    /** Threads of the pool a bot on this backend holds for as long as it runs */
    virtual GUCEF::UInt32 GetThreadsPerBot( void ) const;

    /** The Matrix part of !wipe and of the end of !volatile; NULL: none. Owned by the instance */
    virtual CMatrixWiper* GetServerWiper( void ) const;

    /** The ids of the messages the bots posted per account, for the server wipe; NULL: none. Owned by the instance */
    virtual CMatrixEventIndex* GetEventIndex( void ) const;

    /** The settings of an audio call socket for the accounts of this backend, when one is enabled for it */
    virtual bool GetAudioCallSettings( SAudioCallSettings& settings ) const;

    /** The hub stops: the backends of the bots are gone */
    virtual void Close( void );

    protected:

    SBackendConfig m_config;

    private:

    CBackendInstance( const CBackendInstance& src );
    CBackendInstance& operator=( const CBackendInstance& src );
};

/*-------------------------------------------------------------------------*/

/**
 *  The kinds of backend the hub knows, by the type name of the configuration: "irc", "matrix" and "plugin" are there
 *  from the start. Used while the configuration is read, on one thread.
 */
class CBackendRegistry
{
    public:

    typedef CBackendInstance* ( *TBackendFactory )( const SBackendConfig& config );

    static CBackendRegistry& Instance( void );

    void Register( const GUCEF::CORE::CString& type, TBackendFactory factory );

    bool IsKnown( const GUCEF::CORE::CString& type ) const;

    GUCEF::CORE::CString::StringVector GetTypes( void ) const;

    /** A new instance of the kind of config.type; NULL with the reason when the kind is not known */
    CBackendInstance* Create( const SBackendConfig& config, GUCEF::CORE::CString& problem ) const;

    private:

    CBackendRegistry( void );
    CBackendRegistry( const CBackendRegistry& src );
    CBackendRegistry& operator=( const CBackendRegistry& src );

    std::map< GUCEF::CORE::CString, TBackendFactory > m_factories;
};

/*-------------------------------------------------------------------------*/

/**
 *  Reads the backends of the configuration: the list "backends", or the single "backend" (default "irc") as a list of
 *  one, named after its type, with the empty scope. Checks names, types and scopes; the settings of each kind are
 *  read when it opens.
 */
bool LoadBackendConfigs( const GUCEF::CORE::CDataNode& root, TBackendConfigVector& backends, GUCEF::CORE::CString& problem );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CBACKENDREGISTRY_H ? */
