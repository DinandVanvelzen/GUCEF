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

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the guppack strategy trusts and signs with (notes of the delta packs, sections 5 and 12.10): the public keys of
 *  the pack key (a different key pair than the release key: it protects what the game mounts, the release key protects
 *  the delivery), the channel and the profile that the packs are accepted under, and on the publishing side the file with
 *  the private key that signs the deltas. The configuration is the child "contentUpdate" of the settings of the application.
 *
 *  The private key is never an option on a command line: it is a file in the format of the release signing keys
 *  (CReleaseSigningKey). Plain data, no locks. The settings are free of the types of the pack library; the strategy turns them
 *  into the trust policy of the library.
 */
class GUCEF_PATCHER_EXPORT_CPP CGupPackContentUpdateSettings : public CORE::CIConfigurable
{
    public:

    static const UInt32 DefaultChannel = 1;
    static const UInt32 DefaultProfile = 1;

    CORE::CString::StringVector trustedPackKeys;    /**< Ed25519 public keys of the pack key, 64 hex digits each */
    UInt32 channel;                                 /**< the channel the keys are trusted for; default 1 */
    UInt32 requiredProfile;                         /**< the profile that a pack has to claim; default 1 */
    CORE::CString signingKeyFile;                   /**< a file with the private pack key, for the deltas that the publisher makes; empty: the deltas are not signed */
    CORE::CString creatorTool;                      /**< named in the deltas that are made */
    bool useWorkers;                                /**< digests and verification on the workers of the library; default true */

    CGupPackContentUpdateSettings( void );
    CGupPackContentUpdateSettings( const CGupPackContentUpdateSettings& src );
    virtual ~CGupPackContentUpdateSettings();

    CGupPackContentUpdateSettings& operator=( const CGupPackContentUpdateSettings& src );

    /** Whether every key is 64 hex digits; the first problem in words when not */
    bool IsValid( CORE::CString& problem ) const;

    /** Reads a 64 hex digit key into 32 bytes */
    static bool ParseKey( const CORE::CString& hex, UInt8* key32 );

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */
