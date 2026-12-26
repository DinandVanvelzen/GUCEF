/*
 *  AssetConverterLib: how an application mounts an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H
#define ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

namespace GUCEF { namespace VFS { class CArchiveSettings; } }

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

/**
 *  What an application needs to mount an output: the archive type and the settings of the mount
 *  (CArchiveSettings::GetArchiveSpecificSettings()), without any secret. The names of the settings are those the plugin
 *  of the archive type reads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildMountDescription
{
    public:

    static const CORE::CString FormatName;      /**< "gucef-pack-mount" */
    static const UInt32 FormatVersion = 1;
    static const CORE::CString FileExtension;   /**< "mount.json", after the whole name of the output */

    static const CORE::CString SettingRequiredProfile;   /**< open, signed, protected or protectedHidden */
    static const CORE::CString SettingTrustAnchors;   /**< "<64 hex digits>[@<channel>]", several separated by "," */
    static const CORE::CString SettingTitleId;
    static const CORE::CString SettingPackId;
    static const CORE::CString SettingMinimumGeneration;
    static const CORE::CString SettingKeyProvider;   /**< the name of a provider the application registers */
    static const CORE::CString SettingPatches;   /**< the patch packs over the file, in their order, separated by "," */

    CPackBuildMountDescription( void );

    const CORE::CString& GetArchiveType( void ) const { return m_archiveType; }
    void SetArchiveType( const CORE::CString& value ) { m_archiveType = value; }

    const CORE::CString& GetFileName( void ) const { return m_fileName; }
    void SetFileName( const CORE::CString& value ) { m_fileName = value; }

    /** An attribute per setting */
    const CORE::CDataNode& GetSettings( void ) const { return m_settings; }
    CORE::CDataNode& GetSettings( void ) { return m_settings; }
    void SetSettings( const CORE::CDataNode& value ) { m_settings = value; }

    /** What the provider has to answer for */
    const CORE::CString& GetContentKeyId( void ) const { return m_contentKeyId; }
    void SetContentKeyId( const CORE::CString& value ) { m_contentKeyId = value; }

    const CORE::CString& GetContentDomain( void ) const { return m_contentDomain; }
    void SetContentDomain( const CORE::CString& value ) { m_contentDomain = value; }

    UInt32 GetContentKeyGeneration( void ) const { return m_contentKeyGeneration; }
    void SetContentKeyGeneration( UInt32 value ) { m_contentKeyGeneration = value; }

    bool Load( const CORE::CString& vfsPath );

    bool Store( const CORE::CString& vfsPath ) const;

    /** Puts the archive type and the settings into those of a mount; the paths are up to the caller */
    void ApplyTo( VFS::CArchiveSettings& archiveSettings ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_archiveType;
    CORE::CString m_fileName;
    CORE::CDataNode m_settings;
    CORE::CString m_contentKeyId;
    CORE::CString m_contentDomain;
    UInt32 m_contentKeyGeneration;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDMOUNTDESCRIPTION_H ? */
