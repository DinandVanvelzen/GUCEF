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

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H
#include "gucefGUPPACK_SGupPackSectionEntry.h"
#define GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H
#endif /* GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H ? */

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
 *  The signed index of a pack as a delta pack carries it for the result (spec section 14.12): the header of the pack
 *  and the stored bytes of all its sections except the local state. With it a patcher can build the index file of the
 *  new version and verify it against the trust anchors without any other input.
 *
 *  Blob layout: u32 headerSize, the header bytes, u32 sectionCount, then sectionCount section table entries of 48 bytes
 *  as in the pack format whose offset field is the position of the stored bytes in the blob, then the stored bytes of
 *  every section, each starting at a multiple of 8.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackResultIndex
{
    public:

    CGupPackResultIndex( void );
    ~CGupPackResultIndex();

    /** makes the blob of the index of a pack that is signed and verified */
    static bool Build( const TGupPackReaderPtr& reader, CORE::CDynamicBuffer& blob, CORE::CString& error );

    /** reads the structure of a blob; the sections are not checked yet */
    bool Parse( const CORE::CDynamicBuffer& blob, CORE::CString& error );

    /**
     *  Checks the index like a pack reader checks the index of a signed pack: a signature of the signature table
     *  verifies against a trust anchor of the policy (for the channel of the signed root), the signed root names the
     *  pack, the title and the generation that are expected and has the expected digest, and the stored bytes of every
     *  section match their row of the signed root.
     */
    bool Verify( const CGupPackVersionId& expected, const CGupPackTrustPolicy& policy, CORE::CString& error ) const;

    const UInt8* GetHeaderBytes( void ) const;
    UInt32 GetHeaderSize( void ) const;
    UInt32 GetSectionCount( void ) const;
    const SGupPackSectionEntry& GetSection( UInt32 index ) const;

    /** the stored bytes of a section; the size is the storedSize of the section */
    const UInt8* GetSectionBytes( UInt32 index ) const;

    /** finds the section of a type of the section table of the carried index */
    bool FindSectionIndex( UInt32 typeId, UInt32& index ) const;

    private:

    CGupPackResultIndex( const CGupPackResultIndex& src );
    CGupPackResultIndex& operator=( const CGupPackResultIndex& src );

    const SGupPackSectionEntry* Find( UInt32 typeId ) const;

    private:

    CORE::CDynamicBuffer m_blob;
    UInt32 m_headerSize;
    GUCEF::vector< SGupPackSectionEntry > m_sections;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */
