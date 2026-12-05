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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#define GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H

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
 *  What a delta generation found and what the delta pack holds: counts of the entries by kind of change, the blocks
 *  that travel and the blocks that are reused from the base, and the saving that this gives.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaStatistics
{
    public:

    CGupPackDeltaStatistics( void );
    CGupPackDeltaStatistics( const CGupPackDeltaStatistics& src );
    CGupPackDeltaStatistics& operator=( const CGupPackDeltaStatistics& src );
    ~CGupPackDeltaStatistics();

    UInt32 GetFilesAdded( void ) const;
    void SetFilesAdded( UInt32 value );

    UInt32 GetFilesDeleted( void ) const;
    void SetFilesDeleted( UInt32 value );

    /** files whose content differs */
    UInt32 GetFilesChanged( void ) const;
    void SetFilesChanged( UInt32 value );

    /** files with the same content and other attributes */
    UInt32 GetFilesAttributesOnly( void ) const;
    void SetFilesAttributesOnly( UInt32 value );

    UInt32 GetFilesUnchanged( void ) const;
    void SetFilesUnchanged( UInt32 value );

    UInt32 GetDirectoriesAdded( void ) const;
    void SetDirectoriesAdded( UInt32 value );

    UInt32 GetDirectoriesDeleted( void ) const;
    void SetDirectoriesDeleted( UInt32 value );

    /** distinct blocks that the delta carries */
    UInt32 GetBlocksNew( void ) const;
    void SetBlocksNew( UInt32 value );

    /** block references of added and changed files that point to a block of the base */
    UInt32 GetBlocksReused( void ) const;
    void SetBlocksReused( UInt32 value );

    /** block references of added and changed files that point to a block that the delta carries */
    UInt32 GetBlockRefsNew( void ) const;
    void SetBlockRefsNew( UInt32 value );

    /** stored bytes of the carried blocks */
    UInt64 GetBytesNewStored( void ) const;
    void SetBytesNewStored( UInt64 value );

    /** plain bytes of the carried blocks */
    UInt64 GetBytesNewPlain( void ) const;
    void SetBytesNewPlain( UInt64 value );

    /** stored bytes of the referenced blocks of the base */
    UInt64 GetBytesReusedStored( void ) const;
    void SetBytesReusedStored( UInt64 value );

    /** plain bytes of the referenced blocks of the base */
    UInt64 GetBytesReusedPlain( void ) const;
    void SetBytesReusedPlain( UInt64 value );

    /** the content of all files of the result; only the generator knows it */
    UInt64 GetBytesResultPlain( void ) const;
    void SetBytesResultPlain( UInt64 value );

    /** the content of the files that the delta adds or changes */
    UInt64 GetBytesChangedPlain( void ) const;
    void SetBytesChangedPlain( UInt64 value );

    /** the content of all files of the base */
    UInt64 GetBytesBasePlain( void ) const;
    void SetBytesBasePlain( UInt64 value );

    /** files that were compared through the block tables of two packs, without reading their content */
    UInt32 GetFilesComparedByBlocks( void ) const;
    void SetFilesComparedByBlocks( UInt32 value );

    /** files that were compared by their content digest */
    UInt32 GetFilesComparedByContent( void ) const;
    void SetFilesComparedByContent( UInt32 value );

    /** bytes of file content that were read from the roots */
    UInt64 GetBytesRead( void ) const;
    void SetBytesRead( UInt64 value );

    /** the size of the delta pack */
    UInt64 GetDeltaFileSize( void ) const;
    void SetDeltaFileSize( UInt64 value );

    /** the share, 0 to 1, of the plain bytes of the blocks of added and changed files that is reused from the base */
    double GetReuseRatio( void ) const;

    /** the share, 0 to 1, of the content of the result that the delta pack does not hold: 1 - delta size / result content */
    double GetSavingsRatio( void ) const;

    /** a multi line text for tools and logs */
    CORE::CString Describe( void ) const;

    private:

    UInt32 m_filesAdded;
    UInt32 m_filesDeleted;
    UInt32 m_filesChanged;
    UInt32 m_filesAttributesOnly;
    UInt32 m_filesUnchanged;
    UInt32 m_directoriesAdded;
    UInt32 m_directoriesDeleted;
    UInt32 m_blocksNew;
    UInt32 m_blocksReused;
    UInt32 m_blockRefsNew;
    UInt64 m_bytesNewStored;
    UInt64 m_bytesNewPlain;
    UInt64 m_bytesReusedStored;
    UInt64 m_bytesReusedPlain;
    UInt64 m_bytesResultPlain;
    UInt64 m_bytesChangedPlain;
    UInt64 m_bytesBasePlain;
    UInt32 m_filesComparedByBlocks;
    UInt32 m_filesComparedByContent;
    UInt64 m_bytesRead;
    UInt64 m_deltaFileSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H ? */
