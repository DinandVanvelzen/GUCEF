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

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#define GUCEF_GUPPACK_CGUPPACKUPDATERUN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#include "gucefGUPPACK_CGupPackUpdateJournal.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#include "gucefGUPPACK_CGupPackUpdateSettings.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#include "gucefGUPPACK_CGupPackUpdateOutcome.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#include "gucefGUPPACK_IGupPackBlockSource.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */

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
 *  The shared part of the updates of the library, the application of a delta and the compaction: the settings, the
 *  outcome that is filled in, the recovery of a cut update, the making of a new pack from a signed index and the switch
 *  that moves the new files into place. One run is one update, on one thread.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackUpdateRun
{
    public:

    /** the settings have to outlive the run; the outcome is reset */
    CGupPackUpdateRun( const CGupPackUpdateSettings& settings, CGupPackUpdateOutcome& outcome );

    ~CGupPackUpdateRun();

    const CGupPackUpdateSettings& GetSettings( void ) const;
    CGupPackUpdateOutcome& GetOutcome( void );
    TGupPackFileAccessPtr GetFileAccess( void ) const;
    IGupPackUpdateObserver* GetObserver( void ) const;

    /** ends the update with the failure, in the outcome and in the log; always false */
    bool Fail( EGupPackUpdateFailure failure, const CORE::CString& message );

    /** tells the observer how far a stage is; false, with the outcome set, when it cancels */
    bool Progress( EGupPackUpdateStage stage, UInt64 done, UInt64 total );

    /** ends the update well, with the version that is installed now */
    bool Succeed( const CGupPackVersionId& installed );

    /** the outcome of a check of the base by CGupPackPackVersion::Match() */
    bool ReportBaseCheck( CGupPackDeltaReader::EBaseCheck check, const CORE::CString& reason );

    /** the delta that is used was loaded and accepted, and is verified when it is signed */
    bool CheckDelta( const TGupPackDeltaReaderPtr& delta );

    /** the failure of a journal operation: an observer that ended the update at a step is the outcome STOPPED and no error */
    bool JournalFailed( const CGupPackUpdateJournal& journal, const CORE::CString& what, const CORE::CString& reason );

    /** completes or takes back the journal that belongs to the path; nothing when there is none */
    bool RecoverPath( const CORE::CString& path );

    /** a failure before the switch: the work files go and the installed version is as it was; STOPPED leaves everything as a crash would */
    bool Abandon( CGupPackUpdateJournal& journal, EGupPackUpdateFailure failure, const CORE::CString& message );

    /** prepares, moves, commits and cleans up; a failure halfway takes back what was moved */
    bool Switch( CGupPackUpdateJournal& journal, const CGupPackVersionId& result );

    /**
     *  Makes the pack that a signed index describes (CGupPackPackAssembler), verifies it under the policy against the signature
     *  and the version that it has to be, and installs it at the path: the pack in place of the one that is there, and the
     *  volumes that the old pack had and the new one does not are removed, with the files in 'removePaths'.
     *  @param releaseBeforeSwitch readers that hold files of the old pack, which are let go before the files are moved
     */
    bool InstallPack( const CGupPackResultIndex& index                      ,
                      IGupPackBlockSource& blocks                           ,
                      const CORE::CString& finalPath                        ,
                      const CGupPackVersionId& base                         ,
                      const CGupPackVersionId& result                       ,
                      const GUCEF::vector< CORE::CString >& removePaths     ,
                      TGupPackReaderPtr* releaseBeforeSwitch                );

    /**
     *  Moves a pack that was made and verified in the stage of the journal into place: the files in the order that they are
     *  to be moved (the index file first in the list, moved last), and what the old pack had and the new one does not has
     *  goes, with 'removePaths'. Prepares the journal, switches, commits and cleans up.
     *  @param stagedFiles the index file of the new pack first, then its volumes
     *  @param releaseBeforeSwitch sources and readers that hold files of the old pack, let go before the files are moved
     */
    bool InstallStagedPack( CGupPackUpdateJournal& journal                   ,
                            const CORE::CString& finalPath                   ,
                            const GUCEF::vector< CORE::CString >& stagedFiles ,
                            const GUCEF::vector< UInt64 >& stagedSizes       ,
                            const CGupPackVersionId& result                  ,
                            const GUCEF::vector< CORE::CString >& removePaths ,
                            IGupPackBlockSource* releaseSource               ,
                            TGupPackReaderPtr* releaseReader                 );

    /** the pack at the path, loaded under the policy with the volumes next to it; a NULL pointer with the reason */
    static TGupPackReaderPtr LoadPack( TGupPackFileAccessPtr fileAccess, const CORE::CString& indexFilePath, const CGupPackTrustPolicy& policy, CORE::CString& error );

    static CORE::CString StripTrailingSeparators( const CORE::CString& path );
    static CORE::CString Join( const CORE::CString& directory, const CORE::CString& relative );
    static CORE::CString ParentOf( const CORE::CString& path );
    static CORE::CString LeafOf( const CORE::CString& path );
    static CORE::CString DirectoryOf( const CORE::CString& path );

    /** a path of an instruction that stays inside of a tree: no root, no drive, no step up, no empty or dot segment */
    static bool IsSafeRelativePath( const CORE::CString& path );

    private:

    CGupPackUpdateRun( const CGupPackUpdateRun& src );
    CGupPackUpdateRun& operator=( const CGupPackUpdateRun& src );

    private:

    const CGupPackUpdateSettings& m_settings;
    CGupPackUpdateOutcome& m_outcome;
    TGupPackFileAccessPtr m_fileAccess;
    IGupPackUpdateObserver* m_observer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKUPDATERUN_H ? */
