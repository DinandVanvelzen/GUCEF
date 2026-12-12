/*
 *  gupProjectGeneratorSvc: always-on ProjectGen with the project information in memory and an MCP interface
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

#ifndef GUP_PROJECTGENERATORSVC_CSERVICE_H
#define GUP_PROJECTGENERATORSVC_CSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#include "gucefProjectGen_CIncrementalProjectInfo.h"
#define GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#include "gucefProjectGen_CScratchGeneration.h"
#define GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#endif /* GUCEF_PROJECTGEN_CSCRATCHGENERATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUPProjectGeneratorSvc {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How the service runs: what it watches, where it listens, who it lets in and whether it may write to the tree */
struct SServiceSettings
{
    typedef GUCEF::CORE::CString CString;
    static const char* DefaultListen;           /**< "127.0.0.1:38797" */
    static const char* TokenLabel;              /**< "projectgen": the principal of the token is "bearer:projectgen" */
    static const char* DefaultGenerators;       /**< "cmake;premake4;premake5;androidmake;conan;cihelper;xml" */

    CString listen;                             /**< ADDRESS:PORT; port 0 takes a free one */
    bool allowNonLoopback;                      /**< plain HTTP on an address other machines reach */
    CString::StringVector allowedHosts;         /**< host names clients reach the server by, besides localhost */
    CString tokenFile;                          /**< the bearer token clients present */
    CString tokenFileMode;                      /**< owner-only (made when missing) or mounted-secret */
    CString tlsCert;
    CString tlsKey;

    GUCEF::PROJECTGEN::TStringVector rootDirs;  /**< the dirs the modules are below */
    GUCEF::CORE::CValueList params;             /**< the params of ProjectGenerator: outputDir, generators, dirsToIgnore, disabledPlatforms, cmakegen:... */
    GUCEF::CORE::CDataNode config;              /**< the config of ProjectGenerator.ini: the platform definitions */
    CString::StringVector generators;           /**< the generators regenerate and generated_files_stale compare; empty: the param "generators", or DefaultGenerators */
    bool allowTreeWrites;                       /**< regenerate writes to the tree; without it only to the scratch dir. Off by default */
    CString scratchDir;                         /**< where generated files are made before they are compared or copied; emptied by each generation */
    bool watch;                                 /**< follow the changes on disk; without it the project information is refreshed when a client asks for it */
    GUCEF::UInt32 debounceMs;                   /**< changes are read after the tree was quiet this long */
    GUCEF::UInt32 verifyIntervalSecs;           /**< how often all module dirs are checked for changes that were missed; 0: never */
    CString::StringSet ignoredDirs;             /**< dirs that are not watched: names (at any depth) or paths relative to a root dir */
    CString gitExecutable;                      /**< for diff_since_commit */

    SServiceSettings( void );

    /** Whether the settings can work; the reason when not */
    bool IsUsable( CString& problem ) const;

    /** The generators that are used: 'generators', else the param "generators", else DefaultGenerators */
    CString::StringVector GetEffectiveGenerators( void ) const;

    /** The dir the aggregate files are written to: the param "outputDir", else the first root dir */
    CString GetEffectiveOutputDir( void ) const;
};

/*-------------------------------------------------------------------------*/

/** A snapshot of how the service is doing */
struct SServiceStatus
{
    bool ready;                                 /**< the first project information exists */
    bool initialGatherFailed;
    GUCEF::UInt64 revision;
    GUCEF::UInt32 moduleDirCount;
    bool pendingChanges;
    bool watching;
    bool treeWritesAllowed;
    GUCEF::UInt64 eventsSeen;                   /**< change events of the watchers that concerned a root dir */
    GUCEF::UInt64 rescansNeeded;                /**< times a watcher reported that changes may have been missed, each makes the next refresh verify all module dirs */
    GUCEF::UInt64 refreshCount;                 /**< refreshes that ran, with or without change */
    GUCEF::UInt64 rebuildCount;                 /**< new project information after a refresh */
    GUCEF::UInt64 regatheredModuleDirTotal;     /**< module dirs read again by refreshes since the first gathering */
    GUCEF::UInt64 lastRegatheredModuleDirs;
    GUCEF::UInt64 lastRefreshDurationMs;
    GUCEF::UInt64 initialGatherDurationMs;
    GUCEF::UInt64 totalGatherCount;
    GUCEF::CORE::CString lastProblem;

    SServiceStatus( void );
};

/*-------------------------------------------------------------------------*/

class CRootWatcher;
class CRefreshWorker;

/**
 *  ProjectGen as a service: it keeps the project information of the tree in memory, follows the changes on disk, reads
 *  again only the modules that changed (GUCEF::PROJECTGEN::CIncrementalProjectInfo) and answers questions about the
 *  project through MCP over streamable HTTP with a bearer token (see gupProjectGeneratorSvc_Tools.h).
 *
 *  Nothing is written to the tree unless the setting allowTreeWrites says so.
 */
class CService
{
    public:

    explicit CService( GUCEF::CORE::PulseGeneratorPtr pulseGenerator = GUCEF::CORE::PulseGeneratorPtr() );
    ~CService();

    /** Loads the XML codec (module definitions), the JSON codec (MCP) and the sha1 codec; false with the reason when one is missing */
    static bool LoadPlugins( GUCEF::CORE::CString& problem );

    /** Starts the MCP server, the watching and the first gathering, which goes on in the background; false with the reason when something does not work */
    bool Start( const SServiceSettings& settings, GUCEF::CORE::CString& problem );

    void Stop( void );

    GUCEF::UInt16 GetBoundPort( void ) const;
    GUCEF::COM::CMcpServer& GetServer( void );
    const SServiceSettings& GetSettings( void ) const;

    bool IsReady( void ) const;

    /** Waits for the first project information; false when it takes longer than the time or failed */
    bool WaitUntilReady( GUCEF::UInt32 timeoutInMs ) const;

    /** Waits until there are no changes to read and no refresh runs; false when that takes longer than the time */
    bool WaitUntilUpToDate( GUCEF::UInt32 timeoutInMs ) const;

    SServiceStatus GetStatus( void ) const;

    GUCEF::PROJECTGEN::CIncrementalProjectInfo& GetProjectState( void );
    GUCEF::PROJECTGEN::CProjectInfoPtr GetProjectInfo( void ) const;

    /**
     *  Has the refresh worker read the changes now, with 'verifyAll' also checking all module dirs for changes that were
     *  missed, and waits until it did
     */
    bool RefreshNow( bool verifyAll, GUCEF::UInt32 timeoutInMs, GUCEF::PROJECTGEN::CIncrementalRefreshReport& report );

    /** Generates into the scratch dir and compares with the tree; one at a time, the tree is not written */
    bool GenerateToScratch( GUCEF::PROJECTGEN::CScratchGenerationResult& result, GUCEF::CORE::CString& problem );

    /** Writes what GenerateToScratch() found different to the tree; refused without allowTreeWrites */
    bool WriteToTree( const GUCEF::PROJECTGEN::CScratchGenerationResult& result    ,
                      const GUCEF::CORE::CStringSet* onlyModuleDirs                ,
                      GUCEF::CORE::CString::StringVector& writtenPaths             ,
                      GUCEF::CORE::CString& problem                                );

    /** Runs git in the first root dir with the arguments; the output when it ended well */
    bool RunGit( const GUCEF::CORE::CString::StringVector& args, GUCEF::CORE::CString& output, GUCEF::CORE::CString& problem ) const;

    /** The path relative to the root dir it is in, with '/'; the path as given when it is in none */
    GUCEF::CORE::CString RelativeToRoot( const GUCEF::CORE::CString& path ) const;

    // for the watchers and the worker
    void OnPathChanged( const GUCEF::CORE::CString& rootDir, const GUCEF::CORE::CString& relativeName, bool isDir );
    /** A watcher may have missed changes below the dir (absolute): the next refresh verifies all module dirs */
    void OnRescanNeeded( const GUCEF::CORE::CString& rootDir, const GUCEF::CORE::CString& dir );
    bool WorkerCycle( void );

    private:

    CService( const CService& src );                 /**< not implemented */
    CService& operator=( const CService& src );      /**< not implemented */

    bool MakeTransport( const SServiceSettings& settings, GUCEF::CORE::CString& problem );
    bool IsIgnoredPath( const GUCEF::CORE::CString& relativeName ) const;

    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::COM::CMcpServer m_server;
    GUCEF::COM::CIMcpTransportPtr m_transport;
    SServiceSettings m_settings;
    GUCEF::PROJECTGEN::CIncrementalProjectInfo m_state;

    mutable GUCEF::MT::CMutex m_lock;                       // the fields below
    GUCEF::MT::CMutex m_generationLock;             // one generation at a time
    bool m_started;
    bool m_toolsRegistered;
    bool m_ready;
    bool m_initialGatherFailed;
    bool m_initialGatherStarted;
    bool m_forceRefresh;
    bool m_forceVerify;
    bool m_refreshRunning;
    GUCEF::UInt64 m_lastEventTick;
    GUCEF::UInt64 m_lastVerifyTick;
    GUCEF::UInt64 m_eventsSeen;
    GUCEF::UInt64 m_rescansNeeded;
    GUCEF::UInt64 m_retryAfterTick;                 // a refresh that failed is not tried again before this
    GUCEF::UInt64 m_lastRescanLogTick;
    GUCEF::UInt64 m_refreshCount;
    GUCEF::UInt64 m_rebuildCount;
    GUCEF::UInt64 m_regatheredTotal;
    GUCEF::UInt64 m_lastRegathered;
    GUCEF::UInt64 m_lastRefreshDurationMs;
    GUCEF::UInt64 m_initialGatherDurationMs;
    GUCEF::PROJECTGEN::CIncrementalRefreshReport m_lastReport;
    GUCEF::CORE::CString m_lastProblem;

    GUCEF::vector< CRootWatcher* > m_watchers;
    CRefreshWorker* m_worker;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPProjectGeneratorSvc */

/*-------------------------------------------------------------------------*/

#endif /* GUP_PROJECTGENERATORSVC_CSERVICE_H ? */
