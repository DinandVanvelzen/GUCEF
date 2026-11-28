/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#include "vfspluginPATCHER_CPatcherViewSettings.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWSETTINGS_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H
#include "vfspluginPATCHER_CPatcherViewLoadResult.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H
#include "vfspluginPATCHER_CPatcherViewRelease.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns the settings of a mount into a verified release, or into the reason why there is none. The order is that of
 *  design section 5.4: every document is verified (PATCHER::CSignedDocument::Verify() against the trusted keys, at the
 *  current UTC time) before it is parsed; then the pointer is checked (its product and channel, where it was read from, the
 *  sequence floor), the manifest is checked against the pointer (the SHA-256 of its bytes and
 *  PATCHER::CChannelPointer::IsConsistentWith()), validated (PATCHER::CReleaseManifest::Validate()), checked for expiry and for
 *  paths in the reserved directory, and only then the index is built. Nothing of a release that fails a check is used.
 *
 *  Documents are read through the URI layer (CPatcherViewUriReader); the trusted keys file through the VFS. Blocks the
 *  calling thread. No state: the functions may be called from several threads at once.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewReleaseLoader
{
    public:

    /**
     *  Fetches, verifies and indexes the release the settings name.
     *
     *  @param current          for a refresh: the release served now. The pointer is fetched first; when its bytes are the ones
     *                          of 'current' the result is LOADRESULT_UNCHANGED and nothing else is fetched. A release is taken
     *                          only with a sequence above that of 'current' (the same sequence with another manifest is refused
     *                          as a reuse); NULL for a mount
     *  @param release          the verified release, for LOADRESULT_OK
     *  @param manifestBytes    the manifest as it was verified, for LOADRESULT_OK
     */
    static CPatcherViewLoadResult Load( const CPatcherViewSettings& settings     ,
                                        const CPatcherViewRelease* current       ,
                                        CPatcherViewReleasePtr& release          ,
                                        CORE::CDynamicBuffer& manifestBytes      );

    /** The keys of trustedKeys and of the file trustedKeysFile; LOADRESULT_NO_TRUSTED_KEYS when a key is malformed or there is none */
    static CPatcherViewLoadResult LoadTrustedKeys( const CPatcherViewSettings& settings, ::GUCEF::PATCHER::CTrustedKeySet& keys );

    /** The SHA-256 of bytes as 64 lower case hex digits */
    static CORE::CString Sha256Hex( const CORE::CDynamicBuffer& bytes );

    private:

    CPatcherViewReleaseLoader( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWRELEASELOADER_H ? */
