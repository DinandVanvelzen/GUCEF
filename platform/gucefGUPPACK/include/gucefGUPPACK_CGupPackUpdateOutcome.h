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

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#define GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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

/** Why an update did not happen, or how a recovery ended */
enum EGupPackUpdateFailure
{
    GUPPACK_UPDATE_OK = 0,
    GUPPACK_UPDATE_BASE_UNKNOWN,            /**< the identity of the installed version is not known to the delta */
    GUPPACK_UPDATE_BASE_UNRELATED,          /**< the installed version is of another pack or title than the delta applies to */
    GUPPACK_UPDATE_BASE_WRONG_GENERATION,   /**< the same pack in another generation */
    GUPPACK_UPDATE_BASE_WRONG_DIGEST,       /**< the same generation with other content */
    GUPPACK_UPDATE_DELTA_REFUSED,           /**< the delta cannot be used: not verified, no signed index of the result, a path that is not allowed, instructions that do not fit the installed version */
    GUPPACK_UPDATE_BLOCK_MISSING,           /**< a block of the new version is neither installed nor carried by the delta */
    GUPPACK_UPDATE_NEEDS_KEY,               /**< a content key is needed and the key provider has none */
    GUPPACK_UPDATE_UNSUPPORTED,             /**< the update asks for something that this code does not do (the file access cannot modify files, the shape of the target) */
    GUPPACK_UPDATE_IO_ERROR,                /**< a file could not be read, written or moved */
    GUPPACK_UPDATE_VERIFY_FAILED,           /**< the new version does not verify against the signed index or the catalog digest of the result: nothing was installed */
    GUPPACK_UPDATE_CANCELLED,               /**< cancelled before the switch: the installed version is as it was */
    GUPPACK_UPDATE_STOPPED,                 /**< an observer ended the update at a step of the journal, as a crash would: recover from the journal */
    GUPPACK_UPDATE_RECOVERY_FAILED          /**< the journal of an earlier update cannot be completed or taken back */
};

/** What a recovery found and did */
enum EGupPackUpdateRecovery
{
    GUPPACK_RECOVERY_NOTHING = 0,           /**< there was no journal */
    GUPPACK_RECOVERY_ROLLED_BACK,           /**< the update was cut before its switch, or could not be completed: the old version is as it was */
    GUPPACK_RECOVERY_ROLLED_FORWARD,        /**< the update was cut in its switch and was completed: the new version is installed */
    GUPPACK_RECOVERY_FINISHED               /**< the update was committed and only its clean up was cut: it was finished */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an update (the application of a delta, or a compaction, or a recovery) came to.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackUpdateOutcome
{
    public:

    CGupPackUpdateOutcome( void );

    ~CGupPackUpdateOutcome();

    /** the update was done, or the recovery ended well */
    bool GetSuccess( void ) const;
    void SetSuccess( bool value );

    /** why it did not succeed */
    EGupPackUpdateFailure GetFailure( void ) const;
    void SetFailure( EGupPackUpdateFailure value );

    /** why it did not succeed, in words */
    const CORE::CString& GetReason( void ) const;
    void SetReason( const CORE::CString& value );

    /** what a recovery that ran first (or on its own) did */
    EGupPackUpdateRecovery GetRecovery( void ) const;
    void SetRecovery( EGupPackUpdateRecovery value );

    /** the version that is installed now, when the update or the recovery says */
    const CGupPackVersionId& GetInstalledVersion( void ) const;
    void SetInstalledVersion( const CGupPackVersionId& value );

    /** the bytes of the new version that were written beside the old one */
    UInt64 GetBytesWritten( void ) const;
    void SetBytesWritten( UInt64 value );

    /** the blocks of the new version that were taken from the installed pack */
    UInt32 GetBlocksCopied( void ) const;
    void SetBlocksCopied( UInt32 value );

    /** the blocks of the new version that the delta carries */
    UInt32 GetBlocksFromDelta( void ) const;
    void SetBlocksFromDelta( UInt32 value );

    /** the files that were made beside the installed ones */
    UInt32 GetFilesWritten( void ) const;
    void SetFilesWritten( UInt32 value );

    /** the steps of the journal that were passed */
    UInt32 GetJournalSteps( void ) const;
    void SetJournalSteps( UInt32 value );

    private:

    bool m_success;
    EGupPackUpdateFailure m_failure;
    CORE::CString m_reason;
    EGupPackUpdateRecovery m_recovery;
    CGupPackVersionId m_installedVersion;
    UInt64 m_bytesWritten;
    UInt32 m_blocksCopied;
    UInt32 m_blocksFromDelta;
    UInt32 m_filesWritten;
    UInt32 m_journalSteps;
};

typedef CORE::CTSharedPtr< CGupPackUpdateOutcome, MT::CMutex > TGupPackUpdateOutcomePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H ? */
