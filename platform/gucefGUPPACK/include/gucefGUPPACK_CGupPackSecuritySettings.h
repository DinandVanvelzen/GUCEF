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


#ifndef GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKSIGNER_H
#include "gucefGUPPACK_IGupPackSigner.h"
#define GUCEF_GUPPACK_IGUPPACKSIGNER_H
#endif /* GUCEF_GUPPACK_IGUPPACKSIGNER_H ? */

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
 *  The security settings of a pack or of a delta pack: signing, encryption and hidden names.
 *  The signing seed and the content key are wiped from memory when the object is destroyed.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackSecuritySettings
{
    public:

    CGupPackSecuritySettings( void );
    CGupPackSecuritySettings( const CGupPackSecuritySettings& src );
    CGupPackSecuritySettings& operator=( const CGupPackSecuritySettings& src );
    ~CGupPackSecuritySettings();

    /** sign the index: profile 1 and up */
    bool GetSign( void ) const;
    void SetSign( bool value );

    /** the Ed25519 seed to sign with, unless a signer is given */
    const UInt8* GetSigningSeed( void ) const;
    void SetSigningSeed( const UInt8* value32 );

    /** not owned; signs instead of the seed */
    IGupPackSigner* GetSigner( void ) const;
    void SetSigner( IGupPackSigner* value );

    /** the release channel in the signed root */
    UInt32 GetChannel( void ) const;
    void SetChannel( UInt32 value );

    /** 0 to 4, informative only */
    UInt32 GetClaimedProfile( void ) const;
    void SetClaimedProfile( UInt32 value );

    /** profile 2 and up */
    bool GetEncryptBlocks( void ) const;
    void SetEncryptBlocks( bool value );

    /** profile 3: the entry table, the names and the extensions are encrypted */
    bool GetProtectSections( void ) const;
    void SetProtectSections( bool value );

    /** profile 3: path tags are keyed, the pack is not listable unless listable is set */
    bool GetHiddenNames( void ) const;
    void SetHiddenNames( bool value );

    /** with hidden names: keep the names in a protected section so that a key holder can list */
    bool GetListable( void ) const;
    void SetListable( bool value );

    /** identifies the content key at the key provider */
    const UInt8* GetKeyId( void ) const;
    void SetKeyId( const UInt8* value16 );

    /** groups content that shares a key schedule */
    const UInt8* GetContentDomainId( void ) const;
    void SetContentDomainId( const UInt8* value16 );

    UInt32 GetKeyGeneration( void ) const;
    void SetKeyGeneration( UInt32 value );

    /** the content key; wiped when the settings object is destroyed or Wipe() is called */
    const UInt8* GetContentKey( void ) const;
    void SetContentKey( const UInt8* value32 );

    /** wipes the content key, which is needed only to derive the keys of a pack */
    void WipeContentKey( void );

    /** wipes the signing seed and the content key */
    void Wipe( void );

    private:

    bool m_sign;
    UInt8 m_signingSeed[ 32 ];
    IGupPackSigner* m_signer;
    UInt32 m_channel;
    UInt32 m_claimedProfile;
    bool m_encryptBlocks;
    bool m_protectSections;
    bool m_hiddenNames;
    bool m_listable;
    UInt8 m_keyId[ 16 ];
    UInt8 m_contentDomainId[ 16 ];
    UInt32 m_keyGeneration;
    UInt8 m_contentKey[ 32 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H ? */
