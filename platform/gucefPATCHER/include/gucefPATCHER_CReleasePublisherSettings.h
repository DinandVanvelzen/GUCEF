/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#define GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H
#include "gucefPATCHER_CPackDeltaPublishSettings.h"
#define GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H
#endif /* GUCEF_PATCHER_CPACKDELTAPUBLISHSETTINGS_H ? */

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
 *  What CReleasePublisher publishes and how: the source tree and the repository (paths of the VFS), the identity of
 *  the release, the rules that select the files and put them in components, the encoding policy of the blobs and the
 *  limits of the work (chunk size, files in flight, thread pools).
 *
 *  The rules are glob patterns of CORE::CGlobPattern over the path of a file relative to the source directory, '/'
 *  separated: "**" for every file, "**.so" for the libraries anywhere. A file is published when it matches an include
 *  rule (no include rules: every file) and no exclude rule. The engine's own top level directory ".patch" is never
 *  published. Components are tried in order: a file goes to the first component one of whose rules it matches; a
 *  component without rules takes every file. A file that no component takes fails the publish.
 *
 *  The settings serialise to and from a data node, so a publisher can read them from a JSON file. Numbers are written as
 *  decimal text, as in the release documents.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePublisherSettings : public CORE::CIDataNodeSerializable
{
    public:

    /** A component of the release and the files it takes */
    struct GUCEF_PATCHER_EXPORT_CPP SComponentRule
    {
        CORE::CString name;                         /**< identifier, unique */
        CORE::CString ownership;                    /**< CReleaseComponent::OwnershipLauncher or OwnershipStore */
        bool optional;
        CORE::CString::StringVector includes;       /**< glob patterns; empty: every file */

        SComponentRule( void );
        SComponentRule( const CORE::CString& name, const CORE::CString& ownership, bool optional );
    };
    typedef GUCEF::vector< SComponentRule > TComponentRuleVector;

    /** What the publisher does with a symbolic link in the source tree */
    enum TSymlinkPolicy
    {
        SYMLINKS_COPY = 0       ,   /**< the link is published as what it leads to: a file link as a file, a directory link as a copy of the tree below it */
        SYMLINKS_SKIP           ,   /**< the link is left out, and named in the skipped entries of the result */
        SYMLINKS_ERROR              /**< a link in the source stops the publish, the error names its path */
    };

    static const CORE::CString DefaultComponentName;        /**< "base" */
    static const CORE::CString DefaultCpuThreadPoolName;    /**< "patcher.cpu": hashing and encoding */
    static const CORE::CString DefaultJobThreadPoolName;    /**< "patcher.io": the job of PublishAsync() */
    static const CORE::CString DefaultDocumentCodec;        /**< "json" */
    static const UInt64 DefaultZlibBelowBytes;              /**< 8 MiB */
    static const UInt64 DefaultTreeSidecarFromBytes;        /**< 8 MiB */
    static const UInt32 DefaultReadChunkBytes;              /**< 1 MiB */
    static const UInt32 DefaultLeavesPerTask;               /**< 256 leaves of 64 KiB: 16 MiB per hashing task */
    static const UInt64 NeverBytes;                         /**< a size threshold that no file reaches */
    static const UInt32 DefaultMaxLinkDepth;                /**< 16 directory links one inside the other */

    // what
    CORE::CString sourcePath;                       /**< VFS directory of the tree to publish */
    CORE::CString repositoryPath;                   /**< VFS directory of the repository, on a writeable mount */

    // the release
    CORE::CString product;                          /**< identifier */
    CORE::CString channel;                          /**< identifier */
    UInt64 sequence;                                /**< above the sequence of the channel's pointer; 0: one above it */
    CORE::CString version;                          /**< display text; empty: the sequence */
    UInt64 createdUtc;                              /**< milliseconds since 1970-01-01 UTC; 0: the time of the publish */
    UInt64 expiresUtc;                              /**< 0: never */
    CReleaseManifest::TPlatformVector platforms;    /**< "requires": empty for every platform */
    CORE::CString minimumEngineVersion;

    // selection
    CORE::CString::StringVector includes;           /**< empty: every file */
    CORE::CString::StringVector excludes;
    bool caseSensitiveRules;                        /**< default false */
    TComponentRuleVector components;                /**< empty: one component DefaultComponentName, launcher owned, with every file */

    // symbolic links of the source
    TSymlinkPolicy symlinkPolicy;                   /**< default SYMLINKS_COPY */
    UInt32 maxLinkDepth;                            /**< directory links followed one inside the other; a deeper one is skipped with a warning */
    // packs
    CPackDeltaPublishSettings packDelta;            /**< deltas of the packs of the source against the previous release (notes of the delta packs, section 12.7); the child "packDelta" */

    // blobs
    UInt64 zlibBelowBytes;                          /**< files smaller than this are zlib encoded (unless denied); 0: none */
    CORE::CString::StringSet zlibDenyExtensions;    /**< lower case, without the dot: stored as identity, already compressed */
    UInt64 treeSidecarFromBytes;                    /**< files of at least this size get blobs/<aa>/<sha>.tree; NeverBytes: none */

    // the work
    UInt32 readChunkBytes;                          /**< bytes read at once, a multiple of 64 KiB: the memory bound per task */
    UInt32 leavesPerTask;                           /**< a file of more leaves is hashed by several tasks in parallel */
    UInt32 maxFilesInFlight;                        /**< 0: twice the threads of the pool */
    CORE::CString cpuThreadPoolName;
    UInt32 cpuThreads;                              /**< threads of the pool; 0: leave the pool as it is (logical cores when new) */
    CORE::CString jobThreadPoolName;
    CORE::CString documentCodec;                    /**< the data store codec of the manifest and the pointer */

    CReleasePublisherSettings( void );

    CReleasePublisherSettings( const CReleasePublisherSettings& src );

    virtual ~CReleasePublisherSettings();

    CReleasePublisherSettings& operator=( const CReleasePublisherSettings& src );

    static const char* SymlinkPolicyToString( TSymlinkPolicy policy );

    /** "copy", "skip" or "error" (case is ignored); false for anything else */
    static bool SymlinkPolicyFromString( const CORE::CString& text, TSymlinkPolicy& policy );

    /** The deny list of the defaults: archive, image, audio and video formats that are compressed already */
    static void GetDefaultZlibDenyExtensions( CORE::CString::StringSet& extensions );

    /** The component rules in effect: the configured ones, or the default single component */
    void GetEffectiveComponents( TComponentRuleVector& rules ) const;

    /** Whether the settings can be used; the first problem in words when not */
    bool IsValid( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads what the node has; absent fields keep their value. False for a field that is there but malformed */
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

#endif /* GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H ? */
