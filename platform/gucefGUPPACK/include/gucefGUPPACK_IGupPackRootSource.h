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

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTENTRY_H
#include "gucefGUPPACK_CGupPackRootEntry.h"
#define GUCEF_GUPPACK_CGUPPACKROOTENTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTENTRY_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKROOTBLOCK_H
#include "gucefGUPPACK_SGupPackRootBlock.h"
#define GUCEF_GUPPACK_SGUPPACKROOTBLOCK_H
#endif /* GUCEF_GUPPACK_SGUPPACKROOTBLOCK_H ? */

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
 *  A root of a comparison: a directory, a set of files or a pack, however it is reached. The delta generator reads
 *  both of its roots only through this interface, so the files can come from the operating system, from a VFS or from
 *  a pack, and the library depends on none of them.
 *
 *  A root that is a pack tells the generator its block table, so that blocks that are unchanged are compared by their
 *  ids and are not read again.
 */
class GUCEF_GUPPACK_EXPORT_CPP IGupPackRootSource
{
    public:

    typedef GUCEF::vector< CGupPackRootEntry >  TEntryVector;
    typedef GUCEF::vector< SGupPackRootBlock >  TBlockVector;

    virtual ~IGupPackRootSource() {}

    /**
     *  Adds the files and the directories of the root to the list: paths in the canonical form of the pack format (no
     *  leading slash, "/" as the separator). Directories that only hold files need not be reported, the empty ones
     *  must be. A root that cannot list its entries (a pack with hidden names) fails.
     */
    virtual bool Enumerate( TEntryVector& entries ) = 0;

    /** the content of a file, from its start; a NULL pointer if there is no such file */
    virtual CORE::IOAccessPtr OpenFile( const CORE::CString& path ) = 0;

    /** the SHA-256 of the content of a file. A pack answers from its extensions when it has the digest, else it reads the file */
    virtual bool GetContentDigest( const CORE::CString& path, UInt8* digest32 ) = 0;

    /** whether OpenFile() and GetContentDigest() can be called from several threads at once */
    virtual bool AllowsParallelReads( void ) const = 0;

    /** the pack, when the root is one pack: the generator then works on its blocks. A NULL pointer for the other roots */
    virtual TGupPackReaderPtr GetPackReader( void ) = 0;

    /**
     *  The blocks of the content of a file of a root that is a pack, in order. 'offsetInFirstBlock' is the start of the
     *  file in its first block, which is not zero in solid blocks. False for a root that is not a pack and for a path
     *  that has no blocks.
     */
    virtual bool GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, UInt32& offsetInFirstBlock ) = 0;

    /** the stored bytes of a block of a root that is a pack, checked against the block id; false for the other roots */
    virtual bool ReadStoredBlock( UInt32 blockIndex, CORE::CDynamicBuffer& stored ) = 0;

    /** a description of the root for messages: a directory or a pack file */
    virtual CORE::CString GetDescription( void ) const = 0;

    /** why the last call failed */
    virtual const CORE::CString& GetErrorMessage( void ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */
