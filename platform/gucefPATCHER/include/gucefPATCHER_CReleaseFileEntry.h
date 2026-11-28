/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CRELEASEFILEENTRY_H
#define GUCEF_PATCHER_CRELEASEFILEENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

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
 *  One file of a release (design section 5.2): where it goes, what it is (size, SHA-256, the root of its
 *  DRN::CDRNResourceHashTree) and where its bytes come from (the blob, its encoding and stored size), plus the
 *  executable bit and optional attributes. Inert data: nothing in it is executed or interpreted beyond these fields.
 *
 *  The blob of a file is named by the SHA-256 of its decoded content, so blob equals sha256; the stored form (identity
 *  or zlib) and its size are separate fields. Numbers are written as decimal text so every codec keeps them exact.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseFileEntry : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString EncodingIdentity;    /**< "identity": the blob is the file */
    static const CORE::CString EncodingZlib;        /**< "zlib": the blob is the file through codecspluginZLIB */
    static const UInt32 MaxAttributes = 32;

    CORE::CString path;                             /**< relative, '/' separated (CReleaseDocumentRules::CheckRelativePath) */
    UInt64 size;                                    /**< of the decoded content */
    CORE::CString sha256;                           /**< of the decoded content, 64 lower case hex digits */
    CORE::CString merkleRoot;                       /**< root of the DRN resource hash tree of the content, 64 hex digits */
    CORE::CString blob;                             /**< the content address of the blob: equals sha256 */
    CORE::CString encoding;                         /**< EncodingIdentity or EncodingZlib */
    UInt64 storedSize;                              /**< of the blob as stored: equals size for identity */
    bool executable;
    CORE::CString::StringMap attributes;            /**< optional: identifier names, display text values */
    CORE::CString btv2Root;                         /**< optional BitTorrent v2 (BEP 52) root, 64 hex digits or empty */

    CReleaseFileEntry( void );

    CReleaseFileEntry( const CReleaseFileEntry& src );

    virtual ~CReleaseFileEntry();

    CReleaseFileEntry& operator=( const CReleaseFileEntry& src );

    bool operator==( const CReleaseFileEntry& other ) const;

    bool operator!=( const CReleaseFileEntry& other ) const;

    /** Whether the executable bit and the attributes are those of the other entry */
    bool HasSameAttributes( bool otherExecutable, const CORE::CString::StringMap& otherAttributes ) const;

    /** The rules of one entry; the rules across entries (duplicates, blobs) are those of CReleaseManifest::Validate() */
    void Validate( CReleaseValidationReport& report ) const;

    void Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False for a field that is there but malformed (a size that is not a number) or a missing size */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CReleaseFileEntry > TReleaseFileEntryVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEFILEENTRY_H ? */
