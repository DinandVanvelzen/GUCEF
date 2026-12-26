/*
 *  AssetConverterLib: the protection of a pack configuration
 *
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H
#define ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How an output is protected and the names of the keys for it. It never holds a secret. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildSecurityConfiguration
{
    public:

    CPackBuildSecurityConfiguration( void );

    TPackProtection GetProtection( void ) const { return m_protection; }
    void SetProtection( TPackProtection value ) { m_protection = value; }

    /** The name of the key */
    const CORE::CString& GetSigningKey( void ) const { return m_signingKey; }
    CORE::CString& GetSigningKey( void ) { return m_signingKey; }
    void SetSigningKey( const CORE::CString& value ) { m_signingKey = value; }

    /** 64 hex digits */
    const CORE::CString& GetSigningPublicKey( void ) const { return m_signingPublicKey; }
    CORE::CString& GetSigningPublicKey( void ) { return m_signingPublicKey; }
    void SetSigningPublicKey( const CORE::CString& value ) { m_signingPublicKey = value; }

    /** The name of the key */
    const CORE::CString& GetContentKey( void ) const { return m_contentKey; }
    CORE::CString& GetContentKey( void ) { return m_contentKey; }
    void SetContentKey( const CORE::CString& value ) { m_contentKey = value; }

    /** 32 hex digits */
    const CORE::CString& GetContentKeyId( void ) const { return m_contentKeyId; }
    CORE::CString& GetContentKeyId( void ) { return m_contentKeyId; }
    void SetContentKeyId( const CORE::CString& value ) { m_contentKeyId = value; }

    /** 32 hex digits */
    const CORE::CString& GetContentDomain( void ) const { return m_contentDomain; }
    CORE::CString& GetContentDomain( void ) { return m_contentDomain; }
    void SetContentDomain( const CORE::CString& value ) { m_contentDomain = value; }

    UInt32 GetContentKeyGeneration( void ) const { return m_contentKeyGeneration; }
    void SetContentKeyGeneration( UInt32 value ) { m_contentKeyGeneration = value; }

    /** The release channel the pack is signed for */
    UInt32 GetChannel( void ) const { return m_channel; }
    void SetChannel( UInt32 value ) { m_channel = value; }

    /** The keys are development keys, which a release build refuses */
    bool IsDevelopment( void ) const { return m_isDevelopment; }
    void SetIsDevelopment( bool value ) { m_isDevelopment = value; }

    /** Reads exactly 'size' bytes from 2 * 'size' hexadecimal digits; false, and undefined bytes, for any other text */
    static bool ReadHex( const char* text, UInt32 textSize, UInt8* bytes, UInt32 size );

    bool Serialize( CORE::CDataNode& node ) const;

    /** The members of "security" of a pack configuration; a group that is absent keeps its values */
    bool Deserialize( const CORE::CDataNode& node );

    private:

    TPackProtection m_protection;
    CORE::CString m_signingKey;
    CORE::CString m_signingPublicKey;
    CORE::CString m_contentKey;
    CORE::CString m_contentKeyId;
    CORE::CString m_contentDomain;
    UInt32 m_contentKeyGeneration;
    UInt32 m_channel;
    bool m_isDevelopment;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSECURITYCONFIGURATION_H ? */
