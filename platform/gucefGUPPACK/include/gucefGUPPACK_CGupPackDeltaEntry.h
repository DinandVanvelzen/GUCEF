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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H
#define GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#include "gucefGUPPACK_CGupPackDeltaFormat.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */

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
 *  One instruction of a delta pack: an entry that is added, deleted or changed, or whose attributes change.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaEntry
{
    public:

    CGupPackDeltaEntry( void );
    CGupPackDeltaEntry( const CGupPackDeltaEntry& src );
    CGupPackDeltaEntry& operator=( const CGupPackDeltaEntry& src );
    ~CGupPackDeltaEntry();

    /** the canonical path of the entry */
    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& value );

    /** what the instruction does */
    CGupPackDeltaFormat::EOperation GetOperation( void ) const;
    void SetOperation( CGupPackDeltaFormat::EOperation value );

    /** the entry is a directory */
    bool GetDirectory( void ) const;
    void SetDirectory( bool value );

    /** the result has a directory entry for this path: an empty directory */
    bool GetExplicitDirectory( void ) const;
    void SetExplicitDirectory( bool value );

    /** the entry flags of the pack format that the entry has in the result, 0 for a deletion */
    UInt32 GetResultEntryFlags( void ) const;
    void SetResultEntryFlags( UInt32 value );

    /** the first row of the block reference table that belongs to this entry */
    UInt32 GetFirstBlockRef( void ) const;
    void SetFirstBlockRef( UInt32 value );

    /** the number of rows: the blocks of the result content in order */
    UInt32 GetBlockRefCount( void ) const;
    void SetBlockRefCount( UInt32 value );

    /** where the entry starts in its first block, non zero only in solid blocks */
    UInt32 GetOffsetInFirstBlock( void ) const;
    void SetOffsetInFirstBlock( UInt32 value );

    /** the size of the content in the result */
    UInt64 GetResultSize( void ) const;
    void SetResultSize( UInt64 value );

    /** the size of the content in the base */
    UInt64 GetBaseSize( void ) const;
    void SetBaseSize( UInt64 value );

    /** the extension items (pack format section 4.14) the entry has in the result */
    const CORE::CDynamicBuffer& GetExtensions( void ) const;
    void SetExtensions( const CORE::CDynamicBuffer& value );

    /** the compression codec of the entry in the codec table of the delta, 0xFFFF = none */
    UInt16 GetCodecIdx( void ) const;
    void SetCodecIdx( UInt16 value );

    /** 1 based ordinal in the archive type items of the manifest, 0xFFFF = none */
    UInt16 GetArchiveTypeIdx( void ) const;
    void SetArchiveTypeIdx( UInt16 value );

    bool GetHasContentDigest( void ) const;
    void SetHasContentDigest( bool value );

    /** the SHA-256 of the content of the entry in the result */
    const UInt8* GetContentDigest( void ) const;
    void SetContentDigest( const UInt8* value32 );

    private:

    CORE::CString m_name;
    CGupPackDeltaFormat::EOperation m_operation;
    bool m_directory;
    bool m_explicitDirectory;
    UInt32 m_resultEntryFlags;
    UInt32 m_firstBlockRef;
    UInt32 m_blockRefCount;
    UInt32 m_offsetInFirstBlock;
    UInt64 m_resultSize;
    UInt64 m_baseSize;
    CORE::CDynamicBuffer m_extensions;
    UInt16 m_codecIdx;
    UInt16 m_archiveTypeIdx;
    bool m_hasContentDigest;
    UInt8 m_contentDigest[ 32 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H ? */
