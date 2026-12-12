/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_AGENTIC_CDELEGATEDTASKS_H
#define GUCEF_AGENTIC_CDELEGATEDTASKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_AGENTIC_MACROS_H
#include "gucefAGENTIC_macros.h"
#define GUCEF_AGENTIC_MACROS_H
#endif /* GUCEF_AGENTIC_MACROS_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#include "gucefAGENTIC_CIAgentToolProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A kind of task that can be delegated: a profile of run_agent_task of gucefMcpLocalLlm (an agent in the sandbox of
 *  TrueForge, with the tools and the copies of sources the profile names), reached with a client that holds the
 *  caller token of that profile. What a profile may see and do is configuration of the machine that runs the agent;
 *  the person who asks only writes the task.
 */
class GUCEF_AGENTIC_EXPORT_CPP CDelegatedTaskKind
{
    public:

    CORE::CString name;                 /**< what the model picks: "code", "research" */
    CORE::CString use;                  /**< tells the model what tasks of this kind are for */
    CORE::CString profile;              /**< the profile of run_agent_task */
    COM::CMcpClientPtr client;          /**< a client with the settings of the server, its token the caller token of the profile */

    CDelegatedTaskKind( void );
};

/*-------------------------------------------------------------------------*/

/** What is known of one delegated task */
class GUCEF_AGENTIC_EXPORT_CPP CDelegatedTask
{
    public:

    static const CORE::CString StateRunning;        /**< "running" */
    static const CORE::CString StateDone;           /**< "done": the agent finished its task */
    static const CORE::CString StateFailed;         /**< "failed": it ended without finishing, outcome says how */
    static const CORE::CString StateCancelled;      /**< "cancelled" */
    static const CORE::CString StateLost;           /**< "lost": the server no longer knows it */

    CORE::CString id;                   /**< "T<n>": what the person and the model call it */
    CORE::CString owner;                /**< the account that started it; only it sees and cancels the task */
    CORE::CString kind;
    CORE::CString title;                /**< a few words of the model, for status lines and the report */
    CORE::CString::StringMap origin;    /**< where the application reports the result; kept as given */
    CORE::CString state;
    CORE::CString outcome;              /**< the outcome of run_agent_task: done, failed, time_limit, ...; empty while running */
    CORE::CString statusMessage;        /**< what the server says the run does, or how it ended */
    CORE::CString report;               /**< what the agent reported: written by an agent that may have read content from outside */
    CORE::CString changes;              /**< per source a line: what changed and the patch kept for review */
    UInt64 startedAtUnixMs;
    UInt64 endedAtUnixMs;               /**< 0 while running */
    CORE::CString remoteId;             /**< the id of the task on the server; empty when it answered at once */

    CDelegatedTask( void );

    bool IsRunning( void ) const;
};

typedef std::vector< CDelegatedTask > TDelegatedTaskVector;

/*-------------------------------------------------------------------------*/

class CDelegatedTasks;
typedef CORE::CTSharedPtr< CDelegatedTasks, MT::CMutex > CDelegatedTasksPtr;

/**
 *  Tells CDelegatedTasks of which owners nothing may be written to the state file: their tasks live in memory only.
 *  Called with the lock of CDelegatedTasks held, so an implementation takes no lock that is held while calling
 *  CDelegatedTasks.
 */
class GUCEF_AGENTIC_EXPORT_CPP IDelegatedTaskPersistence
{
    public:

    virtual ~IDelegatedTaskPersistence();

    virtual bool IsMemoryOnly( const CORE::CString& owner ) const = 0;
};

/**
 *  Tasks delegated to agents of another server (run_agent_task of gucefMcpLocalLlm, an MCP tool that the server runs as
 *  a task of the MCP tasks extension). A task is started at once and followed in the background with tasks/get; the
 *  application takes the finished ones with TakeFinished() and reports them where they came from.
 *
 *  Every task has an owner, the account that asked: only the owner sees and cancels it, and an owner has at most
 *  SetMaxPerOwner() tasks running. The report of a task is text an agent wrote, possibly after reading content from
 *  outside: it is for the person, never for a model with tools (see CDelegatedTaskTools).
 *
 *  Start(), GetTasksOf() and Cancel() are made from the threads of agent runs; Pulse() from one thread of the
 *  application. All may run at the same time.
 */
class GUCEF_AGENTIC_EXPORT_CPP CDelegatedTasks
{
    public:

    static const UInt32 MaxTaskChars;               /**< 16384 */
    static const UInt32 MaxTitleChars;              /**< 80 */
    static const UInt32 MaxReportChars;             /**< 16384: a longer report is cut */
    static const UInt32 DefaultPollIntervalInMs;    /**< 5000, unless the server asks for another */
    static const UInt32 KeptFinishedPerOwner;       /**< 10: older finished tasks are forgotten */

    CDelegatedTasks( void );
    virtual ~CDelegatedTasks();

    /** @return false when the kind has no name, profile or client, or one with the name is there */
    bool AddKind( const CDelegatedTaskKind& kind );

    std::vector< CDelegatedTaskKind > GetKinds( void ) const;

    /** Tasks an owner may have running at the same time; default 1 */
    void SetMaxPerOwner( UInt32 maxTasks );

    /**
     *  Keeps the tasks in this file (owner only), so that after a restart the running ones are followed again and
     *  finished ones that were not taken yet are still reported. Loads what the file holds.
     */
    bool SetStateFile( const CORE::CString& path );

    /**
     *  Sets who decides that the tasks of an owner are kept in memory only: they are left out of the state file. Not
     *  owned; has to outlive this object. NULL: every task is kept in the state file.
     */
    void SetPersistence( const IDelegatedTaskPersistence* persistence );

    /** Writes the state file again, for after the persistence of an owner changed: what it may no longer hold is gone from it */
    void RewriteState( void );

    /**
     *  Starts a task: the server answers with its task, which runs in the background.
     *  @param origin   where the application will report it
     *  @param started  the task as it is now
     *  @param error    why it did not start, in words for the person
     */
    bool Start( const CORE::CString& owner                  ,
                const CORE::CString::StringMap& origin      ,
                const CORE::CString& kind                   ,
                const CORE::CString& title                  ,
                const CORE::CString& task                   ,
                CDelegatedTask& started                     ,
                CORE::CString& error                        );

    /** The running tasks of an owner and the last finished ones, oldest first */
    void GetTasksOf( const CORE::CString& owner, TDelegatedTaskVector& tasks ) const;

    /** Asks the server to stop a running task of the owner. @return false with the reason */
    bool Cancel( const CORE::CString& owner, const CORE::CString& taskId, CORE::CString& message );

    /** Follows the running tasks: asks the server when they are due, without waiting for an answer */
    void Pulse( void );

    /** The tasks that finished since the last call, each once */
    void TakeFinished( TDelegatedTaskVector& finished );

    /**
     *  Removes every task of an owner, running or finished, and what the state file keeps of them; the server is asked,
     *  without waiting for its answer, to stop the ones that run. For a person who wants all of their data gone. A
     *  Start() of the owner that still waits for the server when this is called is counted: its task is dropped (and
     *  stopped on the server) when the server answers, and Start() fails.
     *  @return the tasks removed
     */
    UInt32 RemoveTasksOf( const CORE::CString& owner );

    private:

    struct SEntry
    {
        CDelegatedTask task;
        CORE::CFutureResult pending;        /**< a tasks/get under way */
        bool polling;
        UInt64 nextPollAtMs;
        UInt32 pollIntervalInMs;
        UInt32 failures;                    /**< tasks/get in a row that did not get an answer */
        bool reported;                      /**< taken by TakeFinished() */
        bool starting;                      /**< holds the place of a Start() that waits for the server; not polled or kept */
        bool removed;                       /**< starting: RemoveTasksOf() removed the owner meanwhile, the task is dropped when Start() gets its answer */

        SEntry( void );
    };
    typedef std::map< CORE::CString, SEntry > TEntryMap;

    CDelegatedTasks( const CDelegatedTasks& src );
    CDelegatedTasks& operator=( const CDelegatedTasks& src );

    const CDelegatedTaskKind* FindKind( const CORE::CString& name ) const;
    void Finish( SEntry& entry, const COM::CMcpClientToolResult& result );
    void Forget( const CORE::CString& owner );
    void DropReservation( const CORE::CString& id );
    bool Load( void );

    /** The state as text for the state file, made with m_lock held. False when there is no state file */
    bool SnapshotState( CORE::CString& path, CORE::CString& text, UInt64& sequence );

    /** Writes a snapshot, without m_lock: a snapshot older than the one written last is left out */
    bool WriteState( const CORE::CString& path, const CORE::CString& text, UInt64 sequence );

    mutable MT::CMutex m_lock;
    std::vector< CDelegatedTaskKind > m_kinds;
    TEntryMap m_entries;
    UInt32 m_maxPerOwner;
    UInt32 m_nextNumber;
    CORE::CString m_stateFile;
    const IDelegatedTaskPersistence* m_persistence;     /**< under m_lock; not owned */
    UInt64 m_snapshotSequence;          /**< of the last snapshot; under m_lock */
    MT::CMutex m_writeLock;             /**< one writer of the state file at a time */
    UInt64 m_writtenSequence;           /**< of the snapshot in the state file; under m_writeLock */
};

/*-------------------------------------------------------------------------*/

/**
 *  The delegated tasks of one person, as tools for the request of that person: task_start, task_status and
 *  task_cancel. Made per request by the application, for an owner and an origin it has checked.
 *
 *  The tools never give the model what a task reported: the report goes to the person (CDelegatedTasks::TakeFinished()),
 *  so text an agent wrote cannot set anything in motion through this model. Starting a task changes things, so
 *  CanChangeThings() is true: a request with these tools does not see answers written after content from outside, and
 *  the loop refuses them once a request read such content (CIAgentToolProvider::ReturnsUntrustedContent()).
 */
class GUCEF_AGENTIC_EXPORT_CPP CDelegatedTaskTools : public CIAgentToolProvider
{
    public:

    CDelegatedTaskTools( const CDelegatedTasksPtr& tasks, const CORE::CString& owner, const CORE::CString::StringMap& origin );
    virtual ~CDelegatedTaskTools() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ListTools( TChatToolVector& tools, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CallTool( const CToolCall& call                              ,
                           const WEB::CIHttpClientCancelQuery* cancel         ,
                           CORE::CString& result                              ) GUCEF_VIRTUAL_OVERRIDE;

    /** True: a task can change files (in its own copy) and spends the time of a model */
    virtual bool CanChangeThings( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A status line of a task for a person or a model: never its report */
    static CORE::CString DescribeTask( const CDelegatedTask& task, UInt64 nowUnixMs );

    private:

    CDelegatedTasksPtr m_tasks;
    CORE::CString m_owner;
    CORE::CString::StringMap m_origin;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CDELEGATEDTASKS_H ? */
