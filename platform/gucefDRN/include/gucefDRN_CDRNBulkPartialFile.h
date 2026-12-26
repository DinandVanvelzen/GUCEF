/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNBULKPARTIALFILE_H
#define GUCEF_DRN_CDRNBULKPARTIALFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The file a bulk transfer is received into, so that the file of the application is only ever the old one or the
 *  complete new one.
 *
 *  The bytes go into "<target>.drnbulkpart". "<target>.drnbulkrecord" says which content that is (size and SHA-256) and
 *  how much of it is there from the start. The record only ever counts bytes that were handed to the operating system
 *  before it was written, so it holds after the process ended at any moment. A later transfer of the same content goes
 *  on there, anything else starts again. Publish() renames the part file over the target in one step.
 *
 *  A record does not promise that the bytes survive a loss of power: the receiver checks the hash of the whole file
 *  before Publish(), and Discard()s what has another one.
 *
 *  Both files are removed by Publish() and Discard() only. After Open() nothing allocates for Write() and Keep().
 *  Not thread safe, and one process only may receive into a target at a time.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBulkPartialFile
{
    public:

    /** Magic, version, size, SHA-256 of the content, bytes there, SHA-256 of all before */
    static const UInt32 RecordSize = 4 + 1 + 8 + CORE::CSha256::DigestSize + 8 + CORE::CSha256::DigestSize;

    /** A record is due after so many further bytes */
    static const UInt32 RecordInterval = 1024 * 1024;

    static CORE::CString GetPartPath( const CORE::CString& targetPath );
    static CORE::CString GetRecordPath( const CORE::CString& targetPath );

    /**
     *  @return bytes of this content that Open() of the target would go on with. Only reads
     */
    static UInt64 PeekResumeOffset( const CORE::CString& targetPath, UInt64 size, const UInt8* sha256 );

    CDRNBulkPartialFile( void );
    ~CDRNBulkPartialFile();

    /**
     *  Opens both files, making the folder of the target when it is not there
     *  @param resumeOffset bytes of this content that are there from the start, 0 when it starts again
     *  @return false when the target is a folder or the files cannot be written
     */
    bool Open( const CORE::CString& targetPath, UInt64 size, const UInt8* sha256, UInt64& resumeOffset );

    bool IsOpen( void ) const;

    bool Write( UInt64 offset, const void* data, UInt32 size );

    /**
     *  Records that the bytes before 'prefix' are there
     *  @return false when they did not all reach the file: the record stays as it was
     */
    bool Keep( UInt64 prefix );

    /** Bytes the record counts */
    UInt64 GetKept( void ) const;

    /** Closes the files, which stay */
    void Close( void );

    /**
     *  Renames the part file over the target and removes the record. The files have to be closed and complete.
     *  @return false when the target cannot be replaced, then everything stays as it was
     */
    bool Publish( void );

    /** Removes both files */
    void Discard( void );

    const CORE::CString& GetPartPath( void ) const;

    private:

    CDRNBulkPartialFile( const CDRNBulkPartialFile& src );             /**< not implemented */
    CDRNBulkPartialFile& operator=( const CDRNBulkPartialFile& src );  /**< not implemented */

    /** The bytes there as the record on disk says, 0 when it is not about this content */
    UInt64 ReadRecord( void ) const;
    bool WriteRecord( UInt64 prefix );
    void EncodeRecord( UInt64 prefix, UInt8* record ) const;

    CORE::CString m_targetPath;
    CORE::CString m_partPath;
    CORE::CString m_recordPath;
    CORE::CFileAccess m_part;
    CORE::CFileAccess m_record;
    UInt64 m_size;
    UInt8 m_sha256[ CORE::CSha256::DigestSize ];
    UInt64 m_kept;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNBULKPARTIALFILE_H ? */
