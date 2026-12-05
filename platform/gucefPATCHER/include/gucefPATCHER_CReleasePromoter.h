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

#ifndef GUCEF_PATCHER_CRELEASEPROMOTER_H
#define GUCEF_PATCHER_CRELEASEPROMOTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Promotes a release from one channel to another of a product (design section 5.1): the release that a channel
 *  names, usually the one of a testing channel such as beta, becomes the release of another, such as stable, without
 *  building it again. Blobs are named by their content and are shared by every release, so a promotion within one
 *  repository writes no blob: it writes the manifest of the release for the target channel and then the pointer of the
 *  target channel.
 *
 *  Why a manifest is written: a manifest names its channel and a pointer is consistent with a manifest only when they
 *  name the same channel (CChannelPointer::IsConsistentWith), as every client and the repository check require. The
 *  manifest of the target is therefore the manifest of the source with the channel (and, when asked, the sequence)
 *  changed, signed with the key of the promotion; every other field and every file entry is the one of the source, so
 *  it names the same blobs. Promoting the same release again gives the same bytes and so the same manifest name.
 *
 *  A promotion between two repositories (a staging host to a production host) first copies the blobs the target lacks.
 *  Each copy is written under a temporary name, read back and compared with the SHA-256 and the root of the hash tree
 *  of the manifest, and only then renamed into place; a copy that does not verify is removed and stops the promotion.
 *
 *  The order of the writes, as for a publish: blobs and their leaf hash files, the manifest and its signature, and last
 *  the pointer and its signature. Everything before the pointer is checked, so a promotion that fails or is stopped
 *  leaves the pointer of the target channel as it was.
 *
 *  Rules (anti-rollback, as for a publish):
 *   - the source pointer and manifest verify with the trusted keys (and the keys their key statements add) and agree;
 *     the manifest has not expired and is valid;
 *   - the sequence of the new release of the target channel is above the sequence of the pointer of the target channel.
 *     It is the sequence of the release, or the one asked for when the target channel is further on than the release is;
 *     the same release promoted again to the same sequence is no change, another release at that sequence is refused;
 *   - every blob of the release is there with the stored size of the manifest (with 'deep': read, decoded and compared).
 *
 *  A dry run does all the checks, and in a promotion between repositories counts what would be copied, and writes nothing.
 *
 *  Promote() works on the calling thread; the copies of a promotion between repositories run on the pool of the
 *  settings, a bounded number at a time.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePromoter
{
    public:

    static const CORE::CString DefaultCopyThreadPoolName;           /**< "patcher.cpu" */
    static const UInt32 DefaultMaxParallelCopies;                   /**< 4 */

    struct GUCEF_PATCHER_EXPORT_CPP SSettings
    {
        CORE::CString product;
        CORE::CString sourceChannel;
        CORE::CString targetChannel;
        CORE::CString sourceRepositoryPath;         /**< VFS directory of the repository that holds the release */
        CORE::CString targetRepositoryPath;         /**< VFS directory of the repository that gets it; empty: the source repository */
        UInt64 sequence;                            /**< of the release on the target channel; 0: the sequence of the release */
        bool deep;                                  /**< read and hash every blob of the release in the source and in the target */
        bool dryRun;
        UInt64 createdUtc;                          /**< the time of the new pointer; 0: now */
        UInt64 atUtc;                               /**< the time the keys and the expiry are checked at; 0: now */
        CORE::CString documentCodec;
        UInt32 readChunkBytes;                      /**< a multiple of 64 KiB */
        UInt32 maxParallelCopies;
        CORE::CString copyThreadPoolName;

        SSettings( void );

        bool IsValid( CORE::CString& problem ) const;

        bool IsAcrossRepositories( void ) const;
    };

    struct GUCEF_PATCHER_EXPORT_CPP SResult
    {
        bool success;
        bool dryRun;
        bool unchanged;                             /**< the target channel names this release already: nothing was written */
        CORE::CString::StringVector errors;         /**< the first one first */
        CORE::CString::StringVector warnings;

        CORE::CString product;
        CORE::CString sourceChannel;
        CORE::CString targetChannel;
        UInt64 sourceSequence;                      /**< of the release on the source channel */
        UInt64 sequence;                            /**< of the release on the target channel */
        UInt64 previousTargetSequence;              /**< of the pointer of the target channel before, 0 when it had none */
        CORE::CString sourceManifestName;
        CORE::CString manifestName;                 /**< of the manifest for the target channel */
        CORE::CString manifestSha256;
        CORE::CString manifestPath;                 /**< VFS path in the target repository */
        CORE::CString pointerPath;                  /**< VFS path in the target repository */
        UInt32 blobsInRelease;                      /**< distinct blobs of the release */
        UInt32 blobsCopied;                         /**< across repositories: copied (with a dry run: that would be) */
        UInt32 blobsPresent;                        /**< across repositories: the target had them */
        UInt64 bytesCopied;
        UInt64 bytesHashed;

        SResult( void );

        void Clear( void );

        CORE::CString GetFirstError( void ) const;
    };

    CReleasePromoter( void );

    /** The VFS of the promoter; the global one of CVfsGlobal by default */
    explicit CReleasePromoter( VFS::CVFS& vfs );

    /**
     *  Promotes the release of the source channel
     *
     *  @param trustedKeys      the keys the source documents verify with; the key statements of the source repository
     *                          extend them, as for a client. The key of the promotion is not added by this call
     *  @param privateKeySeed   the 32 byte Ed25519 seed that signs the manifest and the pointer of the target channel
     *  @return whether the pointer of the target channel names the release now (a dry run: whether it would)
     */
    bool Promote( const SSettings& settings          ,
                  const CTrustedKeySet& trustedKeys  ,
                  const UInt8* privateKeySeed        ,
                  SResult& result                    );

    private:

    CReleasePromoter( const CReleasePromoter& src );                /**< not implemented */
    CReleasePromoter& operator=( const CReleasePromoter& src );     /**< not implemented */

    VFS::CVFS* m_vfs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPROMOTER_H ? */
