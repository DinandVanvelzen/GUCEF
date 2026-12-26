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

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#define GUCEF_GUPPACK_CGUPPACKLOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#include "gucefGUPPACK_IGupPackVolumeOpener.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSET_H
#include "gucefGUPPACK_CGupPackSet.h"
#define GUCEF_GUPPACK_CGUPPACKSET_H
#endif /* GUCEF_GUPPACK_CGUPPACKSET_H ? */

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
 *  Opens packs: the one place that turns the location of a pack, or an access to it, into a reader or a set of
 *  readers that is ready to use, with the options of the consumer. A consumer that has a VFS or a path calls the same
 *  functions as any other, so there is one way in which a pack is loaded.
 *
 *  What the loader does for every pack that it loads: the options are given to the reader (the cache of decoded
 *  blocks, verification of every block), the trust policy of the application is looked up in the policy registry
 *  by the policy path (a pack that is signed or protected is refused when there is none), the volumes of a pack in
 *  the split layout are opened as files next to the index file, and the patch packs of a base are loaded as files in
 *  the directory of the base and added to the set in the order of the chain, which checks that they belong to it.
 *
 *  All files are reached through the IGupPackFileAccess of the loader. A loader is used by one thread at a time.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackLoader
{
    public:

    /** loads through the native file access */
    CGupPackLoader( void );

    explicit CGupPackLoader( const TGupPackFileAccessPtr& fileAccess );

    ~CGupPackLoader();

    TGupPackFileAccessPtr GetFileAccess( void ) const;

    /** the byte budget of the cache of decoded blocks of the readers that are made; without a call the default of the reader holds */
    void SetBlockCacheBytes( UInt64 bytes );

    /** verifies the block id of every block that a reader fetches, default off */
    void SetVerifyBlocks( bool verify );

    /** refuses a pack whose blocks do not open with the content key that the key provider gives, default off: then the reads fail */
    void SetCheckContentKeys( bool check );

    /**
     *  The path under which the policy registry is asked for the policy of the packs that are loaded: the mount path of
     *  the application's mount, by the rules of CGupPackPolicyRegistry. An empty path is the root, which only a policy
     *  that was set for the root applies to.
     */
    void SetPolicyPath( const CORE::CString& path );

    const CORE::CString& GetPolicyPath( void ) const;

    /** The policy of the packs that are loaded, instead of the one that the policy registry has for the policy path */
    void SetPolicy( const CGupPackTrustPolicy& policy );

    /** a reader of the pack that the access gives; a NULL pointer, with the reason in GetErrorMessage(), if the pack is not accepted */
    TGupPackReaderPtr LoadReader( CORE::IOAccessPtr access                            ,
                                  TGupPackVolumeOpenerPtr opener = TGupPackVolumeOpenerPtr() );

    /** a reader of the pack file with the volumes next to it, a NULL pointer if the file cannot be opened or the pack is not accepted */
    TGupPackReaderPtr LoadReaderFromFile( const CORE::CString& indexFilePath );

    /** makes the set hold only the pack that the access gives, without volumes unless an opener is given */
    bool LoadBase( CORE::IOAccessPtr access             ,
                   TGupPackVolumeOpenerPtr opener       ,
                   CGupPackSet& set                     );

    /**
     *  Adds the patch packs to the set, in the order given. A patch pack is named as a file in the directory of the
     *  pack file of the base, never as a path: a name that holds a separator or is a relative reference is refused.
     */
    bool LoadPatches( const CORE::CString& baseIndexFilePath               ,
                      const CORE::CString::StringVector& patchPackNames    ,
                      CGupPackSet& set                                     );

    /** LoadBase() of the pack file and its volumes and LoadPatches(); on a failure the set is left empty */
    bool LoadSet( const CORE::CString& baseIndexFilePath               ,
                  const CORE::CString::StringVector& patchPackNames    ,
                  CGupPackSet& set                                     );

    /** why the last load failed */
    const CORE::CString& GetErrorMessage( void ) const;

    private:

    CGupPackLoader( const CGupPackLoader& src );
    CGupPackLoader& operator=( const CGupPackLoader& src );

    private:

    TGupPackFileAccessPtr m_fileAccess;
    bool m_haveBlockCacheBytes;
    UInt64 m_blockCacheBytes;
    bool m_verifyBlocks;
    bool m_checkContentKeys;
    CORE::CString m_policyPath;
    bool m_havePolicy;                /**< a policy was set and the registry is not asked */
    CGupPackTrustPolicy m_policy;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */
