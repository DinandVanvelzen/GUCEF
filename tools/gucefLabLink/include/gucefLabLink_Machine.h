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

#ifndef GUCEF_LABLINK_MACHINE_H
#define GUCEF_LABLINK_MACHINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_COMCORE_CRPCMESSAGE_H
#include "gucefCOMCORE_CRpcMessage.h"
#define GUCEF_COMCORE_CRPCMESSAGE_H
#endif /* GUCEF_COMCORE_CRPCMESSAGE_H ? */

#include "gucefLabLink_Settings.h"
#include "gucefLabLink_Store.h"
#include "gucefLabLink_CiFiles.h"
#include "gucefLabLink_GrantFiles.h"
#include "gucefLabLink_GrantHub.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

class CNodeReporter;
class CPatchEnroller;
class CEnrollGrant;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Called, besides the pulse of the application, every time a link of a machine waits: for a test that has the cluster in the same process */
typedef void ( *TLinkWaitPump )( void* userData );

/** Sets (or, with NULL, removes) the pump; not for the program */
void SetLinkWaitPump( TLinkWaitPump pump, void* userData );

/** A cluster as its discovery entry describes it */
struct SClusterSighting
{
    GUCEF::CORE::CString name;
    GUCEF::CORE::CString address;
    GUCEF::CORE::CString key;          /**< the public key of its lab endpoint */
    GUCEF::UInt16 labPort;
    GUCEF::UInt16 accessPort;

    SClusterSighting( void ) : name(), address(), key(), labPort( 0 ), accessPort( 0 ) {}
};

/** What a machine got from the cluster in one visit */
struct SClusterAnswers
{
    GUCEF::CORE::CString cluster;
    GUCEF::CORE::CString k3sVersion;
    GUCEF::CORE::CString caCertificate;
    GUCEF::CORE::CString mcpToken;
    GUCEF::CORE::CString::StringVector nodes;   /**< "name url" */
    bool joinGiven;
    GUCEF::CORE::CString joinServer;
    GUCEF::CORE::CString joinVersion;
    GUCEF::CORE::CString joinToken;
    bool joinEphemeral;
    bool ciAsked;                               /**< whether CiConfig was called; then ciStatus is its answer */
    GUCEF::Int32 ciStatus;                      /**< a GUCEF::COMCORE::TRpcStatusCode */
    GUCEF::CORE::CString ciStatusText;
    GUCEF::CORE::CString ciRegistry;
    GUCEF::CORE::CString ciGatewayToken;
    GUCEF::CORE::CString ciCaCertificate;
    GUCEF::CORE::CString ciGatewayUrl;
    bool runnerAsked;                           /**< whether RunnerConfig was called; then runnerStatus is its answer */
    GUCEF::Int32 runnerStatus;
    GUCEF::CORE::CString runnerStatusText;
    GUCEF::vector< SRunnerEntry > runnerEntries;   /**< the CI solutions the cluster lets this machine set up a runner of */
    bool llmAsked;                              /**< whether LlmConfig was called; then llmStatus is its answer */
    GUCEF::Int32 llmStatus;
    GUCEF::CORE::CString llmStatusText;
    GUCEF::CORE::CString llmEndpoints;
    GUCEF::CORE::CString llmApiKey;

    SClusterAnswers( void ) : cluster(), k3sVersion(), caCertificate(), mcpToken(), nodes(), joinGiven( false ), joinServer(), joinVersion(),
                              joinToken(), joinEphemeral( false ), ciAsked( false ), ciStatus( 0 ), ciStatusText(), ciRegistry(),
                              ciGatewayToken(), ciCaCertificate(), ciGatewayUrl(), runnerAsked( false ), runnerStatus( 0 ), runnerStatusText(),
                              runnerEntries(), llmAsked( false ), llmStatus( 0 ),
                              llmStatusText(), llmEndpoints(), llmApiKey() {}
};

/**
 *  The machine side: finds the cluster through discovery, links to it with a token of the lab secret, of its approval,
 *  or asks for access; checks the cluster, joins it as a node when allowed and sets up Claude Code. Visits the cluster
 *  again every refresh interval, and at once when the cluster is seen anew. Runs on the pulse generator of the
 *  application; a visit pumps it while it waits.
 *
 *  A machine that links with the token of its approval also asks for the CI configuration (CiConfig, gucef.lab 1.2)
 *  on every visit, unless switched off (--no-ci), and keeps it as files for gucefMcpCi (CCiFiles). A cluster that does
 *  not know the call is not asked again for an hour; the files stay as they are. A cluster that has no CI registry,
 *  or that refuses this machine, makes it remove them.
 */
class CMachineRole : public GUCEF::CORE::CObserver
{
    public:

    CMachineRole( const SSettings& settings, CStore& store );

    virtual ~CMachineRole() GUCEF_VIRTUAL_OVERRIDE;

    bool Start( GUCEF::CORE::CString& problem );

    void Stop( void );

    /** From the main loop: visits the cluster when it is time to */
    void Update( void );

    /** One visit of the cluster, without discovery: for --once and tests. @return whether it linked */
    bool Visit( const SClusterSighting& cluster );

    /** What the last visit learned */
    const SClusterAnswers& GetLastAnswers( void ) const;

    /** What the last visit did or why it failed, for the log and tests */
    const GUCEF::CORE::CString& GetLastOutcome( void ) const;

    /** The reports of this node to the cluster; NULL before Start() and when reporting is off */
    const CNodeReporter* GetReporter( void ) const;

    /** What the last visit did with the CI configuration, for the log and tests */
    const GUCEF::CORE::CString& GetCiOutcome( void ) const;

    /** What the last visit did with the runner configuration and with the LLM servers of the cluster: written, unchanged, removed, kept, ... */
    const GUCEF::CORE::CString& GetRunnerOutcome( void ) const;
    const GUCEF::CORE::CString& GetLlmOutcome( void ) const;

    /**
     *  The call PatchEnrollment with the token given (a GUCEF::COMCORE::TRpcStatusCode in code when it failed): what a machine
     *  does with its approval; with another token, for tests of what the hub does with it
     */
    bool RequestEnrollment( const SClusterSighting& cluster, const GUCEF::CORE::CString& token, bool paired, const GUCEF::CORE::CString& fingerprint,
                            CEnrollGrant& grant, GUCEF::Int32& code, GUCEF::CORE::CString& problem );

    /** What the enrollment of the update service of this machine did last (see CPatchEnroller), for the log and tests */
    const GUCEF::CORE::CString& GetEnrollOutcome( void ) const;

    /** The enrollment of the update service; NULL before Start() and when it is switched off */
    const CPatchEnroller* GetEnroller( void ) const;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CMachineRole( const CMachineRole& src );
    CMachineRole& operator=( const CMachineRole& src );

    /** The token for the lab endpoint; asks for access when there is none. @return false when there is none (yet) */
    bool GetToken( const SClusterSighting& cluster, GUCEF::CORE::CString& token );

    /** The token for the report link, without asking anything of the cluster. @return false when this machine has none for this cluster */
    bool GetReportToken( const SClusterSighting& cluster, GUCEF::CORE::CString& token );

    bool AskForAccess( const SClusterSighting& cluster, GUCEF::CORE::CString& token );

    bool TalkToLab( const SClusterSighting& cluster, const GUCEF::CORE::CString& token, SClusterAnswers& answers );

    void RunJoin( const SClusterAnswers& answers );

    void ConfigureClaude( const SClusterAnswers& answers );

    /** Whether this visit asks for the CI configuration: with the token of the approval, unless switched off or not known by the cluster */
    bool WantsCiConfig( const GUCEF::CORE::CString& token ) const;

    /** Writes or removes the CI files after what CiConfig answered */
    void ApplyCiConfig( const SClusterAnswers& answers );

    /** Whether this visit asks for the runner configuration, or for the LLM servers: with the token of the approval, unless switched off or not known by the cluster */
    bool WantsRunnerConfig( const GUCEF::CORE::CString& token ) const;
    bool WantsLlmConfig( const GUCEF::CORE::CString& token ) const;

    /** Writes or removes the runner files, and the files of the LLM servers, after what RunnerConfig and LlmConfig answered */
    void ApplyRunnerConfig( const SClusterAnswers& answers );
    void ApplyLlmConfig( const SClusterAnswers& answers );

    bool RunClaude( const GUCEF::CORE::CProcess::TStringVector& args, std::string& output );

    /** From the main loop: the enrollment of the update service of this machine, step by step, never waiting for the programs of the service */
    void UpdateEnrollment( void );

    /** Asks the hub for the pairing code of the update service of this machine, with the token of the approval. @return false with the status of the answer in code */
    bool AskEnrollment( const SClusterSighting& cluster, bool paired, const GUCEF::CORE::CString& fingerprint, CEnrollGrant& grant,
                        GUCEF::Int32& code, GUCEF::CORE::CString& problem );

    SSettings m_settings;
    CStore& m_store;
    SIdentity m_identity;
    GUCEF::CORE::CString m_secret;
    SClusterSighting m_sighting;
    bool m_haveSighting;
    GUCEF::UInt64 m_nextVisitInMs;
    SClusterAnswers m_lastAnswers;
    GUCEF::CORE::CString m_lastOutcome;
    GUCEF::CORE::CString::StringVector m_discoveryClients;
    bool m_claudeMissingReported;               /**< that the user has no Claude Code is said once */
    CNodeReporter* m_reporter;
    SClusterSighting m_linkedSighting;          /**< the cluster the last successful visit was to: the one the reports go to */
    bool m_linked;
    CCiFiles m_ciFiles;                         /**< <mcp dir>/ci */
    GUCEF::UInt64 m_ciUnsupportedUntilInMs;     /**< a cluster that does not know CiConfig is not asked before then */
    GUCEF::CORE::CString m_ciOutcome;
    CGrantFiles m_grantFiles;                   /**< <mcp dir>/runner and <mcp dir>/lab */
    GUCEF::UInt64 m_runnerUnsupportedUntilInMs; /**< a cluster that does not know RunnerConfig is not asked before then */
    GUCEF::UInt64 m_llmUnsupportedUntilInMs;
    GUCEF::CORE::CString m_runnerOutcome;
    GUCEF::CORE::CString m_llmOutcome;
    CPatchEnroller* m_enroller;                 /**< NULL when switched off */
    GUCEF::UInt64 m_enrollUnsupportedUntilInMs; /**< a hub that does not know PatchEnrollment is not asked before then */
    GUCEF::CORE::CString m_enrollOutcome;
    bool m_enrollMissingReported;               /**< that the update service is not installed here is said once */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_MACHINE_H ? */
