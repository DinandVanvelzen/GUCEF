/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_GRANTHUB_H
#define GUCEF_LABLINK_GRANTHUB_H

#ifndef GUCEF_COMCORE_CRPCSTATUS_H
#include "gucefCOMCORE_CRpcStatus.h"
#define GUCEF_COMCORE_CRPCSTATUS_H
#endif /* GUCEF_COMCORE_CRPCSTATUS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#include "gucefLabLink_Settings.h"
#include "gucefLabLink_Store.h"

namespace GUCEFLabLink {

/** One CI solution RunnerConfig hands an approved machine */
struct SRunnerEntry
{
    GUCEF::CORE::CString name;
    GUCEF::CORE::CString url;
    GUCEF::CORE::CString registrationToken;
    GUCEF::CORE::CString::StringVector labels;
    GUCEF::CORE::CString caCertificate;     /**< the authority of an https instance (tls/ca.crt of the MCP directory), may be empty */

    SRunnerEntry( void ) : name(), url(), registrationToken(), labels(), caCertificate() {}
};

/** What RunnerConfig hands an approved machine: the solutions it may set up a runner of, none at all is NOT_FOUND */
struct SRunnerConfigAnswer
{
    GUCEF::vector< SRunnerEntry > runners;
};

/** What LlmConfig hands an approved machine */
struct SLlmConfigAnswer
{
    GUCEF::CORE::CString endpoints;         /**< the text of the endpoints file of the MCP directory */
    GUCEF::CORE::CString apiKey;            /**< the content of llm-api-key of the MCP directory, may be empty */
};

/**
 *  What the hub gives an approved machine besides the CI configuration: what it needs to set up a build runner of each of
 *  the CI solutions it is allowed (0 to N, by name: forgejo, jenkins, ...), and the LLM servers of the lab for its local
 *  LLM MCP server. Both answer only a token of an approval, like
 *  CiConfig: a token of the lab secret names a machine id its maker chose.
 *
 *  The registration token of a solution is one for the whole CI instance. Taking an approval back stops the hub
 *  from handing it out again, and a machine that is still approved but no longer allowed has the files removed on its
 *  next visit; a runner that registered already keeps the credentials of its own registration, and a copied token keeps
 *  working: delete the runner in Forgejo and make a new registration token for that.
 */
class CGrantHub
{
    public:

    /** The statuses' texts: the machine removes what it had on these */
    static const char* NoRunnerConfigured;
    static const char* NoLlmKnown;

    CGrantHub( const SSettings& settings, CStore& store );

    /** Logs what the hub hands out */
    void Start( void );

    /**
     *  The answer to RunnerConfig.
     *  @return OK with the solutions this machine is allowed (those whose settings are valid); PERMISSION_DENIED for a token
     *          that is not of a current approval; NOT_FOUND (NoRunnerConfigured) when there is no solution for this machine
     *          (none configured, none allowed, or none whose token, address and labels are valid); UNAVAILABLE when the approvals cannot be read
     */
    GUCEF::COMCORE::CRpcStatus AnswerRunner( const GUCEF::CORE::CString& subject            ,
                                             const GUCEF::CORE::CString::StringSet& roles   ,
                                             const GUCEF::CORE::CString& peerAddress        ,
                                             SRunnerConfigAnswer& answer                    );

    /** The answer to LlmConfig; NOT_FOUND (NoLlmKnown) when the endpoints file of the MCP directory is missing or empty */
    GUCEF::COMCORE::CRpcStatus AnswerLlm( const GUCEF::CORE::CString& subject               ,
                                          const GUCEF::CORE::CString::StringSet& roles      ,
                                          const GUCEF::CORE::CString& peerAddress           ,
                                          SLlmConfigAnswer& answer                          );

    /** Whether the name or machine id is on the list of machines of the solution, or the list holds "*" */
    static bool RunnerAllowed( const SRunnerSettings& runner, const GUCEF::CORE::CString& machineId, const GUCEF::CORE::CString& name );

    /** Whether text is the name of a solution: 1 to 32 of a-z, A-Z, 0-9, - and _ */
    static bool IsRunnerName( const GUCEF::CORE::CString& text );

    /** Whether text is a usable registration token: one line of 8 to 512 printable characters without spaces */
    static bool IsRegistrationToken( const GUCEF::CORE::CString& text );

    /** Whether text is the address of an instance, http:// or https:// followed by characters of a host and a path */
    static bool IsInstanceUrl( const GUCEF::CORE::CString& text );

    /** Whether text is a runner label: letters, digits and _ . : / - */
    static bool IsRunnerLabel( const GUCEF::CORE::CString& text );

    private:

    CGrantHub( const CGrantHub& src );
    CGrantHub& operator=( const CGrantHub& src );

    /** The approved machine of subject: its id and name; a status of refusal when it is none */
    GUCEF::COMCORE::CRpcStatus Authorize( const char* what, const GUCEF::CORE::CString& subject, const GUCEF::CORE::CString::StringSet& roles,
                                          const GUCEF::CORE::CString& peerAddress, GUCEF::CORE::CString& machineId, GUCEF::CORE::CString& name );

    void SaidOnce( const GUCEF::CORE::CString& key, const GUCEF::CORE::CString& text );

    SSettings m_settings;
    CStore& m_store;
    GUCEF::CORE::CString::StringSet m_said;
    GUCEF::MT::CMutex m_lock;
};

}; /* namespace GUCEFLabLink */

#endif /* GUCEF_LABLINK_GRANTHUB_H ? */
