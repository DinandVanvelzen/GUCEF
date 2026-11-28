/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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


#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CAPPLYJOURNAL_H
#include "gucefPATCHER_CApplyJournal.h"
#define GUCEF_PATCHER_CAPPLYJOURNAL_H
#endif /* GUCEF_PATCHER_CAPPLYJOURNAL_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The apply transaction (design section 6.5): it changes an install on disk from what it is to the target of a plan,
 *  as a journaled set of renames, so that a failure or a crash at any moment ends in the install as it was or the
 *  install as the target, never a mixture. All file access goes through the VFS; the install root is a path of a
 *  writeable mount whose archive renames atomically (a file system mount), and everything the engine keeps for
 *  itself (journal, stage, backups, install state) is below <install root>/.patch, so every rename stays on one volume.
 *
 *  The machine runs in steps, each of which leaves a journal that says how to go on:
 *  - Begin() checks the plan (no conflicts, every path safe, the stage holds every file the plan needs with the
 *    right size), gives the staged files their executable bit and writes the journal (PHASE_STAGED).
 *  - Apply() carries out the actions in order with a journal update before each one (PHASE_APPLYING), ending in
 *    PHASE_APPLIED: the files are in place, their health is not known. A failure rolls back.
 *  - The caller decides on the health (CHealthGate) and calls Commit() with the new install state, which stores it
 *    (CInstallStateStore) and finishes (PHASE_COMMITTED), or Rollback(), which reverses the actions in reverse order.
 *  - Recover() is what a start calls: no journal is nothing to do; PHASE_STAGED discards the stage; PHASE_APPLYING
 *    and PHASE_ROLLING_BACK roll back; PHASE_APPLIED needs a decision of the caller (RECOVER_NEEDS_DECISION, then
 *    Commit() or Rollback() on this object), unless the commit had stored the new state already; PHASE_COMMITTED and
 *    PHASE_ROLLED_BACK clear what is left.
 *
 *  Modes:
 *  - MODE_IN_PLACE: the files of the install are at <root>/<path>. A replaced or deleted file is renamed to
 *    <root>/.patch/backup/<target sequence>/<path>, a staged file is renamed from the stage into place; moves and the
 *    executable bit follow the plan. The stage holds the content of the FETCH and LOCAL_COPY operations at
 *    <stage>/<path>. PruneBackups() removes the backup directories of older applies.
 *  - MODE_SIDE_BY_SIDE: the active release is the directory <root>/current; previous releases are kept as
 *    <root>/versions/<sequence>. The stage is a complete tree of the target. Apply renames current to
 *    versions/<previous sequence>, then the stage to current; the caller has stopped the target before (Windows
 *    cannot rename a directory with a running executable in it). Rollback renames them back. PruneBackups() keeps
 *    the newest versions. The engine makes no 'current' link of its own. A link of others (a package's "current" to
 *    a version directory) stays a link: Apply removes the link (CVFS::DeleteLink, only the link goes) and the
 *    version directory it led to stays where the package put it; the journal holds the target text of the link, and a
 *    rollback makes the link again with that text (CORE::CreateSymbolicLink) after the stage is moved out of current.
 *    A "current" that is a directory of others is moved to versions/external-<time> like a release.
 *
 *  Safety rules: Begin() refuses when a journal exists (Recover() first) and when the plan has a conflict (a file of a
 *  protected component among them); every path is checked with CReleaseDocumentRules::CheckRelativePath before it is
 *  joined to the root, so nothing leaves the install root and nothing of a plan reaches .patch; no file is deleted:
 *  what the plan replaces or deletes is renamed to the backup, and no file outside the plan is touched. Everything is
 *  checked before anything changes, so a refused Begin() leaves the install as it was.
 *
 *  For tests the machine can be stopped as if the process died: SetTestCrashAfterSteps(n) makes every call return
 *  false right after the n-th change on disk (a journal write, a rename, a directory or attribute change), without
 *  any cleanup. A new object then Recover()s.
 *
 *  One object handles one apply at a time and is not thread-safe; the apply is sequential by design (section 7).
 */
class GUCEF_PATCHER_EXPORT_CPP CApplyTransaction
{
    public:

    typedef CApplyJournal::TMode TApplyMode;
    typedef CApplyJournal::TPhase TPhase;

    static const CORE::CString JournalFileName;         /**< "journal.json" */
    static const CORE::CString ProgressFileName;        /**< "journal.progress.json" */
    static const CORE::CString StageDirName;            /**< "stage" */
    static const CORE::CString BackupDirName;           /**< "backup" */
    static const CORE::CString CurrentDirName;          /**< "current" */
    static const CORE::CString VersionsDirName;         /**< "versions" */
    static const CORE::CString ExternalKeptPrefix;      /**< "external-": the names under which the engine keeps an install it did not make */
    static const UInt32 DefaultKeepVersions = 3;

    enum TRecoverResult
    {
        RECOVER_NOTHING_TO_DO = 0   ,   /**< no journal */
        RECOVER_DISCARDED_STAGE     ,   /**< an apply had begun but not changed anything: its stage is gone */
        RECOVER_ROLLED_BACK         ,   /**< an unfinished apply is rolled back: the install is as before it */
        RECOVER_NEEDS_DECISION      ,   /**< the files are in place but the health is unknown: call Commit() or Rollback() */
        RECOVER_FINISHED_COMMIT     ,   /**< the apply was committed; what was left of it is cleared */
        RECOVER_FAILED                  /**< the journal cannot be read, or an action failed: see GetLastError() */
    };

    CApplyTransaction( void );

    virtual ~CApplyTransaction();

    /** The data store codec of the journal and the install state; "json" by default */
    void SetCodec( const CORE::CString& codecName );

    const CORE::CString& GetCodec( void ) const;

    /**
     *  Checks the plan and writes the journal of the apply.
     *
     *  @param plan         from CReleasePlanner::Plan() for the target, without conflicts
     *  @param target       the manifest the plan leads to: product, channel and sequence of the journal
     *  @param installed    what is installed: the previous sequence
     *  @param installRoot  the VFS path of the install
     *  @param stagingDir   the VFS path of the stage, below <installRoot>/.patch; empty for GetDefaultStagingDir()
     *  @param mode         in place or side by side
     */
    bool Begin( const CReleasePlanner::SPlan& plan      ,
                const CReleaseManifest& target          ,
                const CInstallState& installed          ,
                const CORE::CString& installRoot        ,
                const CORE::CString& stagingDir         ,
                TApplyMode mode = CApplyJournal::MODE_IN_PLACE );

    /** Carries out the actions of the journal. A failure rolls back and answers false with the reason in GetLastError() */
    bool Apply( void );

    /**
     *  Makes the apply final: stores the new install state atomically and marks the journal committed, then clears the
     *  stage and the journal. The state must be of the product, channel and sequence of the journal
     */
    bool Commit( const CInstallState& newInstallState );

    /** Reverses the apply from the journal, in reverse order. Idempotent: an apply rolled back already stays so */
    bool Rollback( void );

    /** What a start calls for the install: see the class description */
    TRecoverResult Recover( const CORE::CString& installRoot );

    /** PruneBackups() for the install and mode of the journal of this object: of a Begin(), or of a Recover() that found one */
    bool PruneBackups( UInt32 keepCount );

    /**
     *  Removes the backups of older applies: in place the directories .patch/backup/<sequence>, side by side the
     *  directories versions/<sequence>; the newest keepCount stay, and so does any of the apply a journal is for
     */
    bool PruneBackups( const CORE::CString& installRoot, TApplyMode mode, UInt32 keepCount );

    bool HasJournal( void ) const;

    const CApplyJournal& GetJournal( void ) const;

    TPhase GetPhase( void ) const;

    const CORE::CString& GetInstallRoot( void ) const;

    const CORE::CString& GetLastError( void ) const;

    /** The test hook: every call fails right after the given number of changes on disk, as if the process died. 0 is off */
    void SetTestCrashAfterSteps( UInt32 stepCount );

    /** The changes on disk made so far by this object */
    UInt32 GetStepCount( void ) const;

    bool HasCrashed( void ) const;

    static CORE::CString GetPatchDir( const CORE::CString& installRoot );

    static CORE::CString GetJournalPath( const CORE::CString& installRoot );

    static CORE::CString GetProgressPath( const CORE::CString& installRoot );

    static CORE::CString GetDefaultStagingDir( const CORE::CString& installRoot, UInt64 sequence );

    static CORE::CString GetBackupDir( const CORE::CString& installRoot, UInt64 sequence );

    static CORE::CString GetCurrentDir( const CORE::CString& installRoot );

    static CORE::CString GetVersionDir( const CORE::CString& installRoot, UInt64 sequence );

    /** Where the files of the release are: the root in place, <root>/current side by side */
    static CORE::CString GetContentRoot( const CORE::CString& installRoot, TApplyMode mode );

    static const char* RecoverResultToString( TRecoverResult result );

    /** The name below versions/ for an install of others the apply retires: "external-<ms since 1970, 13 digits>[-<8 hex digits of the fingerprint>]" */
    static CORE::CString MakeExternalKeptName( const CInstallState& installed );

    /** Whether a name below versions/ is of that form */
    static bool IsExternalKeptName( const CORE::CString& name );

    private:

    CApplyTransaction( const CApplyTransaction& src );
    CApplyTransaction& operator=( const CApplyTransaction& src );

    void Reset( const CORE::CString& installRoot );
    bool Fail( const CORE::CString& reason );
    bool Mutated( void );
    bool WriteProgress( void );
    bool JoinInstallPath( const CORE::CString& relativePath, CORE::CString& vfsPath );
    bool JoinEnginePath( const CORE::CString& relativePath, CORE::CString& vfsPath );
    void NoteDirectoriesOf( const CORE::CString& relativePath );
    bool SetExecutable( const CORE::CString& vfsPath, bool executable );
    bool RemoveEmptyParents( const CORE::CString& relativePath );
    bool RemoveCreatedParents( const CORE::CString& relativePath );
    bool RemoveCreatedDirectory( const CORE::CString& relativePath );
    bool RestoreDirectories( void );
    bool ClearReadOnly( const CORE::CString& vfsDirPath );
    bool DeleteEngineDir( const CORE::CString& vfsDirPath );
    bool RemoveJournalFiles( void );
    bool CleanupAfterCommit( void );
    bool CleanupAfterRollback( void );
    bool DoOperation( UInt32 index );
    bool UndoOperation( UInt32 index );

    CApplyJournal m_journal;
    bool m_hasJournal;
    CORE::CString m_installRoot;
    CORE::CString m_codecName;
    CInstallStateStore m_stateStore;
    CORE::CString m_lastError;
    UInt32 m_crashAfterSteps;
    UInt32 m_stepCount;
    bool m_crashed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */
