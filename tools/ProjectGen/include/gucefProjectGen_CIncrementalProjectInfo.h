/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#define GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a CIncrementalProjectInfo::Refresh() did
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CIncrementalRefreshReport
{
    public:

    bool fullGather;                            /**< everything was gathered again */
    bool rediscovered;                          /**< the module dirs were searched for again */
    bool projectInfoRebuilt;                    /**< the project information changed: there is a new revision */
    CORE::CStringSet addedModuleDirs;           /**< module dirs that appeared */
    CORE::CStringSet removedModuleDirs;         /**< module dirs that went */
    CORE::CStringSet regatheredModuleDirs;      /**< module dirs of which the module information was read again, new ones included */
    UInt32 modulesChecked;                      /**< module dirs of which the fingerprint was compared with the one of the stored information */
    UInt64 revision;                            /**< the revision of the project information after the refresh */

    CIncrementalRefreshReport( void );
    void Clear( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  The project information of a tree of modules that is kept up to date for the changes made to the tree, for programs
 *  that run for a long time (see tools/gupProjectGeneratorSvc). A change to a file below a module dir makes only that
 *  module dir get read again; the project information of the whole project is then derived again from the module
 *  information that is kept per module dir, as the dependencies and the build order depend on all modules.
 *
 *  Per module dir the module information is kept as read from disk, with a fingerprint of everything it was read from.
 *  A change that does not alter the fingerprint (such as a build file that was written by a generator) causes no new
 *  reading. A change to the definition of a module dir or a dir (module, platform dir or other) appearing or going
 *  causes the module dirs to be searched for again; a change to processing instructions or exclude lists causes all
 *  module dirs to be read again, as those apply to dirs of other modules too.
 *
 *  The gathered result is identical to that of CDirCrawlingProjectInfoGatherer::GatherInfo() over the same tree.
 *
 *  Thread safety: MarkPathChanged(), MarkEverythingChanged(), HasPendingChanges(), GetProjectInfo() and the other
 *  getters can be used from any thread at any time. Initialize(), Refresh() and BuildProjectInfo() can also be used from
 *  any thread but one at a time: they are serialized. The project information handed out is not changed afterwards: a
 *  refresh makes a new one.
 *
 *  A refresh that fails keeps the changes it took pending, for the next refresh. The changes noted while a refresh runs
 *  are resolved again against the module dirs it found, so that a change in a module dir that is new in that refresh
 *  is not lost.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CIncrementalProjectInfo
{
    public:

    CIncrementalProjectInfo( void );
    virtual ~CIncrementalProjectInfo();

    /** The config as ProjectGenerator.ini loads it (platform definitions and so on), see CProjectInfo::ApplyConfig() */
    void SetConfig( const CORE::CDataNode& config );

    /** The settings as the params of ProjectGenerator (dirsToIgnore, disabledPlatforms, ...), see CProjectInfo::SetSetttings() */
    void SetParams( const CORE::CValueList& params );

    void SetRootDirs( const TStringVector& rootDirs );

    /** Gathers everything, which makes the first project information */
    bool Initialize( const CORE::CString& threadPoolToUse = CORE::CString::Empty );

    /**
     *  Notes that something changed at the path, which is absolute or relative to the working dir. Cheap: nothing is read.
     *  Paths that are not below a root dir and paths in dirs that are excluded globally are ignored.
     */
    void MarkPathChanged( const CORE::CString& path, bool isDir );

    /** The next Refresh() compares the fingerprints of all module dirs and searches for module dirs again, to catch what the notes missed */
    void MarkVerifyAll( void );

    /** The next Refresh() reads all module dirs again */
    void MarkEverythingChanged( void );

    bool HasPendingChanges( void ) const;

    /** Reads the module dirs that changed since the last refresh again and derives the project information anew when any module information changed */
    bool Refresh( CIncrementalRefreshReport* report = GUCEF_NULL, const CORE::CString& threadPoolToUse = CORE::CString::Empty );

    /** The current project information, shared: it is not changed any more. Null before Initialize() succeeded */
    CProjectInfoPtr GetProjectInfo( void ) const;

    /** Goes up with each new project information, 0 before the first */
    UInt64 GetRevision( void ) const;

    /**
     *  Derives project information from the stored module information, the same way as is done for the current project
     *  information. With alternate root dirs, one for each root dir, the module dirs below a root dir are mapped to
     *  the same place below the alternate root dir: for generating into a scratch copy of the tree.
     */
    CProjectInfoPtr BuildProjectInfo( const TStringVector* alternateRootDirs = GUCEF_NULL ) const;

    TStringVector GetResolvedRootDirs( void ) const;
    CORE::CStringSet GetModuleDirs( void ) const;
    CORE::CStringSet GetPackageFeedDirs( void ) const;

    /** The number of module dirs; does not wait for a gathering that is going on */
    UInt32 GetModuleDirCount( void ) const;

    /** The module dir the path is in, the deepest one; empty when it is not in one. Does not wait for a gathering that is going on */
    CORE::CString FindModuleDirForPath( const CORE::CString& path ) const;

    /** How many times the module information of the module dir was read: for tests and statistics */
    UInt32 GetGatherCount( const CORE::CString& moduleDir ) const;

    /** How many times the module information of any module dir was read since Initialize() */
    UInt64 GetTotalGatherCount( void ) const;

    protected:

    /**
     *  Called by Initialize() and Refresh() with the module dirs whose module information was just read, before it is
     *  stored, with the gathering serialized. Lets a derived class (a test) act in the middle of a refresh. Returning
     *  false makes the reading count as failed. Returns true by default.
     */
    virtual bool OnModuleDirsRead( const CORE::CStringSet& moduleDirs );

    private:

    CIncrementalProjectInfo( const CIncrementalProjectInfo& src );
    CIncrementalProjectInfo& operator=( const CIncrementalProjectInfo& src );

    class CModuleState
    {
        public:
        CORE::CString fingerprint;
        TStringToModuleInfoEntryPtrMap entries;
        UInt32 gatherCount;
        CModuleState( void ) : fingerprint(), entries(), gatherCount( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, CModuleState > TModuleStateMap;

    /** What a refresh takes from the pending changes, given back when it fails */
    class CPendingChanges
    {
        public:
        CORE::CStringSet dirtyModuleDirs;
        bool rediscover;
        bool instructionsChanged;
        bool everythingChanged;
        bool verifyAll;
        CPendingChanges( void ) : dirtyModuleDirs(), rediscover( false ), instructionsChanged( false ), everythingChanged( false ), verifyAll( false ) {}
        bool IsEmpty( void ) const { return dirtyModuleDirs.empty() && !rediscover && !instructionsChanged && !everythingChanged && !verifyAll; }
    };

    /** A change noted while a gathering ran */
    class CNote
    {
        public:
        CORE::CString path;     // normalized
        bool isDir;
        CNote( const CORE::CString& p, bool d ) : path( p ), isDir( d ) {}
    };
    typedef GUCEF::vector< CNote > TNoteVector;

    CProjectInfoPtr NewGatherProjectInfo( void ) const;
    bool FullGather( const CORE::CString& threadPoolToUse, CIncrementalRefreshReport& report );
    bool GatherAndStore( const CORE::CStringSet& dirs, const CORE::CString& threadPoolToUse, CIncrementalRefreshReport& report, TModuleStateMap& modules );
    void PublishProjectInfo( CIncrementalRefreshReport& report );
    void UpdateMarkData( void );

    /** Takes the pending changes and starts keeping the changes noted from then on; with m_pendingLock held */
    void TakePendingAndStartRecordingLocked( CPendingChanges& taken );

    /**
     *  Stops keeping the noted changes and resolves those noted during the gathering again, against the module dirs as
     *  they are now; when the gathering failed the changes it took are made pending again. A module dir of readModuleDirs
     *  with a change noted during the gathering loses its fingerprint, so it is read again instead of compared: the
     *  change may have happened between its fingerprint and its reading. Call after UpdateMarkData(), with m_stateLock held
     */
    void StopRecording( const CPendingChanges* takenToRestore, const CORE::CStringSet& readModuleDirs );

    /**
     *  Notes the change of the path (normalized, below a root dir and not excluded); with m_pendingLock held.
     *  Returns the module dir the path is in, empty when it is in none
     */
    CORE::CString NotePathLocked( const CORE::CString& normalizedPath, bool isDir );

    private:

    mutable MT::CMutex m_pendingLock;
    mutable MT::CMutex m_stateLock;
    mutable MT::CMutex m_snapshotLock;
    mutable MT::CMutex m_refreshLock;

    CORE::CDataNode m_config;
    CORE::CValueList m_params;
    TStringVector m_rootDirs;
    TStringVector m_resolvedRootDirs;

    // pending, guarded by m_pendingLock
    CORE::CStringSet m_dirtyModuleDirs;
    bool m_rediscover;
    bool m_instructionsChanged;
    bool m_everythingChanged;
    bool m_verifyAll;

    // what MarkPathChanged() needs, a copy so that noting a change never waits for a gathering; guarded by m_pendingLock
    TStringVector m_markRoots;
    TStringVector m_markExcludedDirs;
    CORE::CStringSet m_markModuleDirs;

    // the changes noted while a gathering runs, resolved again once it is done; guarded by m_pendingLock
    bool m_recordNotes;
    TNoteVector m_recordedNotes;
    bool m_recordedNotesOverflowed;             // too many to keep: all module dirs are verified instead

    // the stored module information changed but no project information was made of it yet (a failed refresh); guarded by m_refreshLock
    bool m_publishPending;

    // the stored module information, guarded by m_stateLock
    CProjectInfoPtr m_gatherInfo;               // settings and processing instructions, no modules
    TModuleStateMap m_modules;
    CORE::CStringSet m_packageFeedDirs;
    UInt64 m_totalGatherCount;

    // the current result, guarded by m_snapshotLock
    CProjectInfoPtr m_projectInfo;
    UInt64 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H ? */
