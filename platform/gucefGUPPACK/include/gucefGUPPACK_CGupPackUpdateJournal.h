/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#define GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H
#include "gucefGUPPACK_IGupPackUpdateObserver.h"
#define GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H
#endif /* GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H
#include "gucefGUPPACK_CGupPackUpdateItem.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEITEM_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The journal of an update, and the crash safe switch that it drives. An update makes the new version beside the
 *  installed one (the stage), checks it, and only then moves it into place. The journal is one small file next to what is
 *  updated, written whole and atomically each time its state changes, so it is always a complete earlier or later state:
 *
 *    begun      the update started and nothing that is installed has changed: a recovery removes the work files
 *    prepared   the new version is complete and verified in the stage, and the list of files to move is in the journal:
 *               a recovery carries the switch to its end (or, when the stage is damaged, takes back what was moved)
 *    committed  every file is in place: a recovery only removes what is left of the old version and of the work files
 *
 *  The paths that belong together are derived from the path of what is updated: "<path>.guppackjournal",
 *  "<path>.guppackstage" and "<path>.guppackbackup". The steps of the switch look at which files exist and are
 *  repeatable, so a recovery after any cut ends in the old version or in the new one, never in a mixture.
 *  Every step that writes the journal or moves a file is announced to the observer first (OnJournalStep()).
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackUpdateJournal
{
    public:

    enum EState
    {
        STATE_BEGUN = 1,
        STATE_PREPARED = 2,
        STATE_COMMITTED = 3
    };

    /** what is updated: one pack (an index file and its volumes) or a directory tree */
    enum ETarget
    {
        TARGET_PACK = 1,
        TARGET_TREE = 2
    };

    CGupPackUpdateJournal( const TGupPackFileAccessPtr& fileAccess, IGupPackUpdateObserver* observer );

    ~CGupPackUpdateJournal();

    static CORE::CString MakeJournalPath( const CORE::CString& finalPath );
    static CORE::CString MakeStagePath( const CORE::CString& finalPath );
    static CORE::CString MakeBackupPath( const CORE::CString& finalPath );

    /** the journal that belongs to the path exists */
    bool Exists( const CORE::CString& finalPath ) const;

    /** reads the journal of the path; false with the reason when it is not there or is damaged */
    bool Load( const CORE::CString& finalPath, CORE::CString& error );

    /** starts an update: writes the journal in the state begun. Nothing that is installed has changed yet */
    bool Begin( ETarget target, const CORE::CString& finalPath, const CGupPackVersionId& base, const CGupPackVersionId& result, CORE::CString& error );

    /** the files to move; before Prepare() */
    void AddItem( const CGupPackUpdateItem& item );
    void AddDirectoryToCreate( const CORE::CString& path );
    void AddDirectoryToRemove( const CORE::CString& path );

    /** the new version is complete in the stage: writes the journal in the state prepared with the list of files */
    bool Prepare( CORE::CString& error );

    /** carries the switch to its end: moves the files, commits and cleans up. Completes a journal that was cut */
    bool RollForward( CORE::CString& error );

    /** takes back what was moved and removes the work files; not possible once the only file of an atomic update was replaced */
    bool RollBack( CORE::CString& error );

    /** removes the work files and the journal of an update that has not switched anything */
    bool Discard( CORE::CString& error );

    /** removes what is left of the old version and the work files, and the journal, of a committed update */
    bool Finish( CORE::CString& error );

    /** whether the switch of a prepared journal can be completed: the new files are in the stage or in place, as the journal says */
    bool CanRollForward( void ) const;

    /** whether an atomic replacement was already made, after which only a roll forward is possible */
    bool HasAtomicReplacementBeenMade( void ) const;

    /** announces a step to the observer; false when the observer ends the update here (a simulated crash) */
    bool Step( const CORE::CString& description );

    bool WasStopped( void ) const;

    UInt32 GetStepCount( void ) const;

    EState GetState( void ) const;
    ETarget GetTarget( void ) const;
    const CORE::CString& GetFinalPath( void ) const;
    const CORE::CString& GetStagePath( void ) const;
    const CORE::CString& GetBackupPath( void ) const;
    const CORE::CString& GetJournalPath( void ) const;
    const CGupPackVersionId& GetBaseVersion( void ) const;
    const CGupPackVersionId& GetResultVersion( void ) const;
    UInt32 GetItemCount( void ) const;
    const CGupPackUpdateItem& GetItem( UInt32 index ) const;

    private:

    CGupPackUpdateJournal( const CGupPackUpdateJournal& src );
    CGupPackUpdateJournal& operator=( const CGupPackUpdateJournal& src );

    bool Write( CORE::CString& error );
    bool FileHasSize( const CORE::CString& path, UInt64 size ) const;
    bool SwitchItem( const CGupPackUpdateItem& item, CORE::CString& error );
    bool RestoreItem( const CGupPackUpdateItem& item, CORE::CString& error );
    bool MoveStep( const CORE::CString& from, const CORE::CString& to, const CORE::CString& what, CORE::CString& error );
    bool RemoveWorkFiles( CORE::CString& error );

    private:

    mutable TGupPackFileAccessPtr m_fileAccess;
    IGupPackUpdateObserver* m_observer;
    EState m_state;
    ETarget m_target;
    CORE::CString m_finalPath;
    CORE::CString m_stagePath;
    CORE::CString m_backupPath;
    CORE::CString m_journalPath;
    CGupPackVersionId m_base;
    CGupPackVersionId m_result;
    GUCEF::vector< CGupPackUpdateItem > m_items;
    GUCEF::vector< CORE::CString > m_createDirectories;
    GUCEF::vector< CORE::CString > m_removeDirectories;
    UInt32 m_steps;
    bool m_stopped;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H ? */
