/*
 *  AssetWorkbenchLib: the agent access of the running workbench: the GUI host of the MCP server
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#include "AssetWorkbenchLib_CIWorkbenchSessionHost.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H
#include "AssetWorkbenchLib_CWorkbenchToolRoots.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLROOTS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H
#include "AssetWorkbenchLib_CWorkbenchAgentAccessSettings.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESSSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H
#include "AssetWorkbenchLib_CWorkbenchAgentActivityLog.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACTIVITYLOG_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H
#include "AssetWorkbenchLib_CWorkbenchAgentConfirmation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H ? */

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

class CWorkbenchShell;
class CWorkbenchAutomation;
class CWorkbenchAutomationInbox;
class CWorkbenchMcpHost;
class CWorkbenchToolCommand;
class CWorkbenchAgentActivityForm;
class CWorkbenchAgentConfirmForm;

/**
 *  Lets an agent work in the running workbench with the person who sits at it. It owns the MCP host of the GUI (the same
 *  CWorkbenchMcpHost the headless workbench uses, over streamable HTTP or TCP on 127.0.0.1 with the token of the
 *  owner-only file <stateDir>/agent-access.token), writes the exposure file <stateDir>/agent-exposure.json from the settings
 *  (ASSETSTORE::CAssetToolsExposure), and is what the person has of it:
 *
 *    - the turn rules of the calls that change something (CIWorkbenchSessionHost): held while paused, while the person has
 *      a modal dialog open and while the person edits (a gizmo drag, a weight stroke, a drag of keys, an open bone tool, a
 *      text field with the focus in Rigging or Animator); mode_set refused with user-active while the person works in
 *      another mode unless the person lets the agent switch modes;
 *    - the confirmations (CWorkbenchAgentConfirmForm): session edits when confirmWrites is each-write, catalog changes and
 *      publications always; without an answer within confirmTimeoutMs a change is refused;
 *    - the cell of the status strip (CWorkbenchShell::StatusCellAgent) with Pause, and the page Agent of the drawer
 *      (CWorkbenchAgentActivityForm) with the calls, Show and Undo to here;
 *    - follow mode: the tool profile follows the mode that is shown.
 *
 *  The store asset that is shown, also one the person opened, is the open asset of the session tools: the content gate
 *  checks its licence. Without access (off) nothing listens. Main thread; Update() every frame.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentAccess : public CORE::CObservingNotifier
                                                         , public CIWorkbenchSessionHost
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchAgentAccess > TEventCallback;

    static const CORE::CString TokenFileName;           /**< "agent-access.token" */
    static const CORE::CString ExposureFileName;        /**< "agent-exposure.json" */
    static const CORE::CString EndpointFileName;        /**< "agent-access.json": transport, host, port and token file; only while listening */
    static const CORE::CString ConnectionName;          /**< "gucef-workbench": the name in the connection command */

    static const UInt32 MaxWaitingCalls = 8;            /**< calls held or asked about at a time; one more is answered busy */
    static const UInt32 WorkerThreads = 16;             /**< of the pool of the server: every waiting call keeps one */

    class ASSETWORKBENCHLIB_PUBLIC_CPP SOptions
    {
        public:

        CORE::CString stateDir;                 /**< "$APPDATADIR$/AssetWorkbench/agent" */
        UInt32 inboxWaitMs;                     /**< how long a held write waits before it answers busy: 5000 */
        UInt32 confirmTimeoutMs;                /**< how long a question waits before the change is refused: 240000 */
        UInt32 userActiveMs;                    /**< how long after an input the person counts as working: 30000 */
        UInt32 presenceMs;                      /**< how long after its last call an HTTP agent counts as connected: 120000 */
        CORE::PulseGeneratorPtr pulseGenerator; /**< of the main thread; empty: that of CCoreGlobal */

        SOptions( void );
    };

    enum EState
    {
        STATE_OFF = 0       ,
        STATE_FAILED        ,   /**< the endpoint did not start, see GetProblem() */
        STATE_LISTENING     ,
        STATE_CONNECTED         /**< a channel is open or an agent called lately */
    };

    /** 'shell' is not owned, it is initialised and outlives this */
    CWorkbenchAgentAccess( CWorkbenchShell& shell, const SOptions& options );

    virtual ~CWorkbenchAgentAccess() GUCEF_VIRTUAL_OVERRIDE;

    /** Starts, changes or stops the access: a change of the switch, the transport or the port makes the endpoint anew */
    bool ApplySettings( const CWorkbenchAgentAccessSettings& settings );

    const CWorkbenchAgentAccessSettings& GetSettings( void ) const;

    /** Every frame, after the shell: held calls, questions, the open asset, the strip and the page */
    void Update( void );

    /** Stops the access and lets go of the shell: before the shell shuts down */
    void Shutdown( void );

    /*
     *  What is there
     */

    EState GetState( void ) const;

    bool IsRunning( void ) const;

    const CORE::CString& GetProblem( void ) const;

    /** The client that called last, empty when none did since the start */
    const CORE::CString& GetClientName( void ) const;

    UInt16 GetPort( void ) const;

    /** "http://127.0.0.1:<port>/mcp" or "127.0.0.1:<port>"; empty while not listening */
    CORE::CString GetEndpoint( void ) const;

    CORE::CString GetTokenFile( void ) const;

    CORE::CString GetEndpointFile( void ) const;

    CORE::CString GetExposureFile( void ) const;

    /** The state in words, without the token */
    CORE::CString DescribeState( void ) const;

    bool IsBusy( void ) const;

    UInt32 GetHeldCount( void ) const;

    UInt32 GetPendingConfirmationCount( void ) const;

    CWorkbenchMcpHost* GetMcpHost( void ) const;

    CWorkbenchAgentActivityLog& GetActivity( void );

    CWorkbenchAgentActivityForm* GetActivityForm( void ) const;

    CWorkbenchAgentConfirmForm* GetConfirmForm( void ) const;

    /*
     *  What the person does
     */

    void SetPaused( bool paused );
    bool IsPaused( void ) const;

    /** Whether the agent may switch modes while the person works in another one */
    void SetDriveView( bool drive );
    bool IsDrivingView( void ) const;

    /** The client that holds the seat of the session, empty when none does */
    CORE::CString GetSeatHolder( void ) const;

    bool ReleaseSeat( void );

    /** A new token in the token file; the endpoint is made anew, which drops every connected agent. The message says what happened */
    bool RotateToken( CORE::CString& message );

    /**
     *  The command (or for TCP the endpoint) that connects an agent. It holds the token of the HTTP endpoint: never log
     *  it. False with the reason while not listening
     */
    bool MakeConnectionCommand( CORE::CString& command, CORE::CString& problem ) const;

    /** MakeConnectionCommand() onto the clipboard; the message says what happened and never holds the token */
    bool CopyConnectionCommand( CORE::CString& message );

    /** Switches to where a call worked and selects what it touched */
    bool ShowActivityEntry( UInt32 serial, CORE::CString& message );

    bool CanUndoToActivityEntry( UInt32 serial ) const;

    /** Undoes the change of a call and every step made after it, as the person would step by step */
    bool UndoToActivityEntry( UInt32 serial, CORE::CString& message );

    /*
     *  CIWorkbenchSessionHost
     */

    virtual CORE::CString GetWriteHold( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void HoldCommand( const CWorkbenchToolCommand& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool NeedsConfirmation( const CWorkbenchToolCommand& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ConfirmCommand( const CWorkbenchToolCommand& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool MayRun( const CORE::CString& toolName, const CORE::CDataNode& arguments, CORE::CString& code, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTurnStarting( const CWorkbenchToolCommand& command ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTurnEnded( const CWorkbenchToolCommand& command, const COM::CMcpToolResult* result ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DescribeSession( CORE::CDataNode& document ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EHold
    {
        HOLD_NONE = 0       ,
        HOLD_PAUSED         ,
        HOLD_MODAL          ,
        HOLD_EDITING
    };

    /** A change that waits for the answer of the person: a session command or a call of the pool */
    class SQuestion
    {
        public:

        CWorkbenchToolCommand* command;                     /**< owned, GUCEF_NULL for a call of the pool */
        CWorkbenchAgentConfirmation::SRequest request;      /**< of a call of the pool */
        CORE::CString key;                                  /**< of its line of the activity */
        CORE::CString tool;
        CORE::CString clientName;
        CORE::CString change;
        CORE::CString assetPath;                            /**< shown when it was asked */
        UInt64 askedMs;
        UInt64 blockedSinceMs;                              /**< 0 while nothing keeps the question from being shown */

        SQuestion( void );
    };
    typedef GUCEF::vector< SQuestion > TQuestionVector;
    typedef GUCEF::vector< CWorkbenchToolCommand* > TCommandVector;
    typedef GUCEF::vector< CWorkbenchAgentConfirmation::SRequest > TRequestVector;
    typedef GUCEF::vector< CORE::CFutureResult > TFutureVector;
    typedef GUCEF::map< UInt64, CORE::CString > TChannelNameMap;

    bool StartHost( void );
    void StopHost( const CORE::CString& reason );
    bool WriteExposure( CORE::CString& problem );
    /** Mounts the upload folders of the settings; those that cannot be used are left out and named in m_rootProblem */
    void MountUploadRoots( void );
    /** The mounted upload folders and the folder of the open pack project */
    ASSETSTORE::TAssetToolRootVector GetToolRoots( void );
    /** Gives the tools the folder of the pack project when another one is open */
    void SyncPackProjectRoot( void );
    CORE::CString GetProfileInForce( void ) const;
    void CancelWaiting( const CORE::CString& reason );
    void CompleteRequestWithError( const COM::CMcpRequestContextPtr& context, const CORE::CString& code, const CORE::CString& reason );

    EHold GetHold( bool withEditing ) const;
    bool IsWaitingFull( void ) const;
    static const char* HoldName( EHold hold );
    bool IsUserModalOpen( void ) const;
    bool IsUserEditing( void ) const;
    bool IsUserActive( void ) const;

    void NoteUserInput( void );
    void TakeStartedCalls( void );
    void TakeDeferredCalls( void );
    void ProcessPoolHolds( void );
    void ProcessHeldCommands( void );
    void ProcessQuestions( void );
    void ShowQuestion( void );
    void AnswerQuestion( bool allow );
    void DeleteQuestion( size_t index );
    void Resume( const CWorkbenchAgentConfirmation::SRequest& request );
    void AwaitResumes( void );
    void SyncOpenAsset( void );
    void UpdateIndicator( bool force );
    void SetOutcome( const CORE::CString& key, const CORE::CString& outcome );

    void OnChannelOpened( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnChannelClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRequestStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnAudit( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTransportError( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnToolSetsReleasing( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnConfirmAnswered( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStripAction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSettingsRequested( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchAgentAccess( const CWorkbenchAgentAccess& src );
    CWorkbenchAgentAccess& operator=( const CWorkbenchAgentAccess& src );

    CWorkbenchShell* m_shell;
    SOptions m_options;
    CWorkbenchAgentAccessSettings m_settings;
    bool m_applied;
    CWorkbenchToolRoots m_roots;                /**< the upload folders while the endpoint is there */
    CORE::CString m_rootProblem;
    CORE::CString m_packProjectFolder;          /**< of the open pack project as the tools have it, empty for none */
    CWorkbenchAutomation* m_automation;
    CWorkbenchAutomationInbox* m_inbox;
    CWorkbenchMcpHost* m_host;
    CWorkbenchAgentConfirmation m_confirmation;
    CWorkbenchAgentActivityLog m_activity;
    CWorkbenchAgentActivityForm* m_form;
    CWorkbenchAgentConfirmForm* m_confirmForm;
    CORE::CString m_problem;
    CORE::CString m_stateDir;
    CORE::CString m_endpointFile;
    const void* m_localService;                 /**< the local service the host was given, to notice another one */
    bool m_paused;
    bool m_driveView;
    EHold m_publishedHold;

    TCommandVector m_held;
    TQuestionVector m_questions;                /**< the first one is shown when m_asking */
    bool m_asking;
    TRequestVector m_poolHolds;
    TFutureVector m_resumes;

    TChannelNameMap m_channels;                 /**< the open channels of stream transports by id */
    CORE::CString m_clientName;
    UInt64 m_lastCallMs;

    UInt32 m_inputSerial;
    UInt64 m_lastInputMs;

    CORE::CString m_shownPath;                  /**< the shown asset the open asset of the session was last set from */
    CORE::CString m_modeId;                     /**< the mode the exposure was last written for */
    CORE::CFutureResult m_packOfShown;
    CORE::CString m_shownAssetPath;

    CORE::CString m_turnKey;
    UInt32 m_turnRigCursor;
    UInt64 m_turnClipSerial;

    UInt32 m_indicator;                         /**< what the cell shows, as a number: nothing is made unless it changes */
    UInt32 m_indicatorClientRevision;
    UInt32 m_clientRevision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTACCESS_H ? */
