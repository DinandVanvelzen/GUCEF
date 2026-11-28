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


#ifndef GUCEF_PATCHER_CAPPLYJOURNAL_H
#define GUCEF_PATCHER_CAPPLYJOURNAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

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
 *  The journal of one apply (design section 6.5): what is applied (product, channel, the target and the previous
 *  sequence, the mode), the ordered actions with their stage and backup paths, and how far the apply got (the phase,
 *  the cursor of the action in progress, a done flag per action).
 *
 *  Every path in the journal is relative to the install root ('/' separated), so the journal stays valid when the
 *  install is mounted elsewhere; it is checked again (CReleaseDocumentRules::CheckRelativePath) before it is joined to
 *  the root. The paths of the engine (stage, backup) are below the reserved ".patch" directory.
 *
 *  The journal is kept as two documents. The full document, with the actions, is written once when the apply begins.
 *  The progress document is small (phase, cursor, revision) and is replaced after every state change. Both are stored
 *  atomically (CVfsDocumentFile), so a crash at any moment leaves a readable journal; reading takes the progress
 *  document when it belongs to the same apply (applyId) and is newer (revision). The actions run strictly in order:
 *  the ones before the cursor are done, the one at the cursor may be partly done, the ones after it are untouched.
 *  Keeping the progress apart keeps the cost of a state change independent of the size of the plan.
 */
class GUCEF_PATCHER_EXPORT_CPP CApplyJournal : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-patcher-applyjournal-v1" */
    static const CORE::CString ProgressFormatName;  /**< "gucef-patcher-applyprogress-v1" */

    enum TPhase
    {
        PHASE_STAGED = 0        ,   /**< the stage is complete and checked; nothing of the install has changed */
        PHASE_APPLYING          ,   /**< the actions are being carried out; the cursor says which one */
        PHASE_APPLIED           ,   /**< every action is done; the health of the result is not known yet */
        PHASE_COMMITTED         ,   /**< the new install state is stored: the apply is final */
        PHASE_ROLLING_BACK      ,   /**< the actions are being reversed */
        PHASE_ROLLED_BACK           /**< the install is as it was before the apply */
    };

    enum TMode
    {
        MODE_IN_PLACE = 0       ,   /**< journaled renames of single files inside the install (design section 6.5) */
        MODE_SIDE_BY_SIDE           /**< the release is a complete tree that takes the place of the directory "current" */
    };

    enum TAction
    {
        ACTION_MOVE = 0         ,   /**< in place: rename sourcePath to path, then give it the target executable bit */
        ACTION_DELETE           ,   /**< in place: rename path to backupPath */
        ACTION_PLACE            ,   /**< in place: rename what is at path to backupPath, then stagePath to path */
        ACTION_SET_ATTRIBUTES   ,   /**< in place: give path the target executable bit */
        ACTION_RETIRE_CURRENT   ,   /**< side by side: rename "current" to "versions/<previous sequence>"; with a linkTarget "current" is a link of others, which is removed, and a reversal makes it again */
        ACTION_ACTIVATE_STAGE       /**< side by side: rename the stage to "current" */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SOperation
    {
        TAction action;
        CReleasePlanner::TOperationType planOperation;  /**< the operation of the plan the action carries out */
        CORE::CString path;                             /**< relative to the install root */
        CORE::CString sourcePath;                       /**< ACTION_MOVE: the file that is moved */
        CORE::CString stagePath;                        /**< ACTION_PLACE: the staged content; side by side: the stage */
        CORE::CString backupPath;                       /**< ACTION_PLACE, ACTION_DELETE: where the old file goes */
        CORE::CString linkTarget;                       /**< ACTION_RETIRE_CURRENT of a link: the target text of the link, as the reversal makes it again */
        UInt64 size;                                    /**< the target size of the file */
        bool executable;                                /**< the target executable bit */
        bool hadFile;                                   /**< whether a file was at path when the apply began */
        bool hasPreviousExecutable;                     /**< whether the file system reported the executable bit at the start */
        bool previousExecutable;                        /**< ACTION_MOVE, ACTION_SET_ATTRIBUTES: the bit before the apply */
        bool done;

        SOperation( void );
        bool operator==( const SOperation& other ) const;
    };
    typedef GUCEF::vector< SOperation > TOperationVector;

    /** A directory (relative to the install root) the apply may create or remove, and whether it was there at the start */
    typedef GUCEF::map< CORE::CString, bool, CReleaseDocumentRules::SPathLess > TDirectoryStateMap;

    CORE::CString format;
    CORE::CString applyId;                          /**< unique per apply: ties the progress document to this journal */
    CORE::CString product;
    CORE::CString channel;
    UInt64 targetSequence;
    UInt64 previousSequence;                        /**< 0 when nothing was installed */
    TMode mode;
    UInt64 createdUtc;
    CORE::CString stageDir;                         /**< relative to the install root, below ".patch" */
    CORE::CString backupDir;                        /**< relative to the install root, below ".patch"; empty side by side */
    TOperationVector operations;
    TDirectoryStateMap directoriesAtBegin;

    // progress
    TPhase phase;
    UInt64 revision;                                /**< rises with every stored state change */
    UInt32 cursor;                                  /**< the action in progress; the count of actions when all are done */
    UInt32 rollbackCursor;                          /**< while rolling back: the actions below it still have to be reversed */
    CORE::CString commitStateSha256;                /**< set by a commit before it stores the install state: the digest of its bytes */

    CApplyJournal( void );

    CApplyJournal( const CApplyJournal& src );

    virtual ~CApplyJournal();

    CApplyJournal& operator=( const CApplyJournal& src );

    bool operator==( const CApplyJournal& other ) const;

    /** Clears everything, as a new journal */
    void Clear( void );

    /** Whether the action at the index is done */
    bool IsOperationDone( UInt32 index ) const;

    /** Sets the done flags from the cursor: the actions before it are done */
    void UpdateDoneFlags( void );

    /** The progress part only: phase, revision, cursor, rollback cursor, commit digest */
    bool SerializeProgress( CORE::CDataNode& domRootNode ) const;

    /** Takes the progress part from a progress document of the same apply. False (and nothing changes) for another apply or a malformed one */
    bool DeserializeProgress( const CORE::CDataNode& domRootNode );

    /** Stores the full journal atomically */
    bool Store( VFS::CVFS& vfs, const CORE::CString& journalPath, const CORE::CString& codecName ) const;

    /** Stores the progress document atomically */
    bool StoreProgress( VFS::CVFS& vfs, const CORE::CString& progressPath, const CORE::CString& codecName ) const;

    /**
     *  Reads the full journal and, when it is there and belongs to it with a higher revision, the progress document.
     *  A progress document that is missing, corrupt or of another apply is not used: the full journal stands alone
     */
    CVfsDocumentFile::TLoadResult Load( VFS::CVFS& vfs                      ,
                                        const CORE::CString& journalPath    ,
                                        const CORE::CString& progressPath   ,
                                        const CORE::CString& codecName      );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False for another format and malformed fields */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* PhaseToString( TPhase phase );

    static bool StringToPhase( const CORE::CString& text, TPhase& phase );

    static const char* ModeToString( TMode mode );

    static bool StringToMode( const CORE::CString& text, TMode& mode );

    static const char* ActionToString( TAction action );

    static bool StringToAction( const CORE::CString& text, TAction& action );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CAPPLYJOURNAL_H ? */
