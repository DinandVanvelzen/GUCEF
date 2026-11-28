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

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#define GUCEF_PATCHER_CRELEASEMANIFEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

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
 *  The release manifest (design section 5.2): the desired state of an install of one release of a product on a
 *  channel, as an inert, declarative document. It holds no scripts and no commands.
 *
 *  The sequence is the anti-rollback key: monotonic per product and channel, never reused, starting at 1. Times are
 *  milliseconds since 1970-01-01 UTC; an expiry of 0 is never. The platform list of "requires" is empty for a
 *  release that runs anywhere.
 *
 *  A manifest is signed as the bytes it is published as (CSignedDocument); this model is what those bytes parse to.
 *  Deserialize() reads the structure and refuses malformed fields; Validate() checks every rule of the document, so
 *  a manifest from the network is used only after both. Neither touches files, the network or threads.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseManifest : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-patcher-manifest-v1" */

    /** A platform the release runs on: an os such as "linux", "mswin" or "macos" and an arch such as "x86_64"; empty arch is any */
    struct GUCEF_PATCHER_EXPORT_CPP SPlatform
    {
        CORE::CString os;
        CORE::CString arch;

        SPlatform( void );
        SPlatform( const CORE::CString& os, const CORE::CString& arch );
        bool operator==( const SPlatform& other ) const;
    };
    typedef GUCEF::vector< SPlatform > TPlatformVector;

    CORE::CString format;
    CORE::CString product;                          /**< identifier */
    CORE::CString channel;                          /**< identifier */
    UInt64 sequence;
    CORE::CString version;                          /**< display text */
    UInt64 createdUtc;
    UInt64 expiresUtc;                              /**< 0 = never */
    TPlatformVector platforms;                      /**< the platforms of "requires"; empty = any */
    CORE::CString minimumEngineVersion;             /**< of "requires": display text, empty when there is none */
    TReleaseComponentVector components;
    bool hasDeclaredTotalSize;                      /**< whether the document read stated a total size */
    UInt64 declaredTotalSize;

    CReleaseManifest( void );

    CReleaseManifest( const CReleaseManifest& src );

    virtual ~CReleaseManifest();

    CReleaseManifest& operator=( const CReleaseManifest& src );

    /** Every rule of section 5.2 and of CReleaseDocumentRules, over the whole document */
    void Validate( CReleaseValidationReport& report ) const;

    /** Validate() with other stops than the defaults of CReleaseDocumentRules */
    void Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const;

    bool IsValid( void ) const;

    /** Whether the expiry has passed at the given time */
    bool IsExpired( UInt64 nowUtc ) const;

    /** Whether the release runs on the platform: an empty list is every platform */
    bool SupportsPlatform( const CORE::CString& os, const CORE::CString& arch ) const;

    UInt32 GetFileCount( void ) const;

    /** The sum of the sizes of all files, the size limit when it passes it */
    UInt64 GetTotalSize( void ) const;

    /** The sum of the stored sizes of all blobs, without deduplication */
    UInt64 GetTotalStoredSize( void ) const;

    /**
     *  Every entry whose blob a client may need: the files of all components, and the delta files of their packs (in that
     *  order). Whoever walks the blobs of a release (the verifier, the pruner, the promoter) takes them from here
     */
    void CollectBlobEntries( TReleaseFileEntryVector& entries ) const;

    const CReleaseComponent* FindComponent( const CORE::CString& name ) const;

    /** The entry of the path and its component, GUCEF_NULL when the manifest has no such file. Linear in the file count */
    const CReleaseFileEntry* FindFile( const CORE::CString& path, const CReleaseComponent** component = GUCEF_NULL ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False for another format, malformed fields and lists beyond the limits of CReleaseDocumentRules */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */
