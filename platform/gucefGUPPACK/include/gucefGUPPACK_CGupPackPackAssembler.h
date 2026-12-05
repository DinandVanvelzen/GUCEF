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

#ifndef GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H
#define GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#include "gucefGUPPACK_IGupPackBlockSource.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#include "gucefGUPPACK_CGupPackUpdateJournal.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H ? */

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
 *  Writes a pack from the signed index of its version and the stored bytes of its blocks: the index file (and the
 *  volumes of a pack in the split layout) that a reader of the format accepts under the signature of the publisher.
 *  The sections of the signed index are written as they are, so the signed root, the block table, the entry table and
 *  the other signed sections are the ones that were signed; what the assembler adds is what is not signed and is local:
 *  where the blocks lie (the location map of the local state) and the offsets of the sections. A reader then verifies
 *  the new pack against the signature like any pack, and the version that it is has the digest of the signed root.
 *  Every block is taken from the block source by its block id, which has checked the stored bytes against that id, and
 *  has the size that the signed block table gives.
 *  The assembler needs no content key: blocks are moved sealed. A pack whose entry table is protected and that has
 *  passthrough blocks is refused, because the places where the blocks of a passthrough entry have to be contiguous are
 *  in the entry table.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackPackAssembler
{
    public:

    explicit CGupPackPackAssembler( const TGupPackFileAccessPtr& fileAccess );

    ~CGupPackPackAssembler();

    /**
     *  Makes the pack at the path (and its volumes next to it, named from it).
     *  @param observer told about the progress, can cancel; not owned, may be a NULL pointer
     *  @param journal a step of the journal is announced before every file that is made; not owned, may be a NULL pointer
     */
    bool Assemble( const CGupPackResultIndex& index        ,
                   IGupPackBlockSource& blocks             ,
                   const CORE::CString& indexFilePath      ,
                   IGupPackUpdateObserver* observer        ,
                   CGupPackUpdateJournal* journal          );

    /** whether the blocks that the signed index needs are all available from the source: the check before anything is written */
    static bool CheckBlocks( const CGupPackResultIndex& index, const IGupPackBlockSource& blocks, CORE::CString& error );

    /** the files that were made: the index file first, then the volumes */
    UInt32 GetStagedFileCount( void ) const;
    const CORE::CString& GetStagedFilePath( UInt32 index ) const;
    UInt64 GetStagedFileSize( UInt32 index ) const;

    UInt32 GetBlockCount( void ) const;
    UInt64 GetBytesWritten( void ) const;

    /** why the last call failed */
    const CORE::CString& GetErrorMessage( void ) const;

    /** the call failed because the observer cancelled, or ended the update at a step of the journal */
    bool WasCancelled( void ) const;
    bool WasStopped( void ) const;

    private:

    CGupPackPackAssembler( const CGupPackPackAssembler& src );
    CGupPackPackAssembler& operator=( const CGupPackPackAssembler& src );

    /** a section of the signed index in the new file: the entry of the signed index and where it lies now */
    struct SPlaced
    {
        SGupPackSectionEntry entry;
        UInt64 offset;
    };

    struct SBlockRow
    {
        UInt8 id[ 32 ];
        UInt32 storedSize;
        UInt32 flags;
        bool followsInRun;
    };

    bool Fail( const CORE::CString& message );
    bool WriteAll( CORE::CIOAccess& output, const void* data, UInt64 size );
    bool WritePadding( CORE::CIOAccess& output, UInt64 count );
    bool BeginFile( const CORE::CString& path, CORE::IOAccessPtr& output, CGupPackUpdateJournal* journal );

    private:

    TGupPackFileAccessPtr m_fileAccess;
    GUCEF::vector< CORE::CString > m_files;
    GUCEF::vector< UInt64 > m_fileSizes;
    UInt32 m_blockCount;
    UInt64 m_bytesWritten;
    CORE::CString m_error;
    bool m_cancelled;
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

#endif /* GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H ? */
