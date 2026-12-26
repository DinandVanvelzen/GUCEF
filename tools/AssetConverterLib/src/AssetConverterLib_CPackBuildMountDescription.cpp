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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CARCHIVESETTINGS_H
#include "gucefVFS_CArchiveSettings.h"
#define GUCEF_VFS_CARCHIVESETTINGS_H
#endif /* GUCEF_VFS_CARCHIVESETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetConverterLib_CPackBuildMountDescription.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackBuildMountDescription::FormatName = "gucef-pack-mount";
const UInt32 CPackBuildMountDescription::FormatVersion;
const CORE::CString CPackBuildMountDescription::FileExtension = "mount.json";
const CORE::CString CPackBuildMountDescription::SettingPatches = "guppack.patches";
const CORE::CString CPackBuildMountDescription::SettingRequiredProfile = "guppack.requiredProfile";
const CORE::CString CPackBuildMountDescription::SettingTrustAnchors = "guppack.trustAnchors";
const CORE::CString CPackBuildMountDescription::SettingTitleId = "guppack.titleId";
const CORE::CString CPackBuildMountDescription::SettingPackId = "guppack.packId";
const CORE::CString CPackBuildMountDescription::SettingMinimumGeneration = "guppack.minimumGeneration";
const CORE::CString CPackBuildMountDescription::SettingKeyProvider = "guppack.keyProvider";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildMountDescription::CPackBuildMountDescription( void )
    : m_archiveType( "guppack" )
    , m_fileName()
    , m_settings()
    , m_contentKeyId()
    , m_contentDomain()
    , m_contentKeyGeneration( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMountDescription::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode node;
    return CCanonicalJson::Load( vfsPath, node ) && Deserialize( node );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMountDescription::Store( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    CORE::CDataNode node;
    return Serialize( node ) && CCanonicalJson::Store( vfsPath, node );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildMountDescription::ApplyTo( VFS::CArchiveSettings& archiveSettings ) const
{GUCEF_TRACE;

    archiveSettings.SetArchiveType( m_archiveType );
    CORE::CValueList& specific = archiveSettings.GetArchiveSpecificSettings();
    CORE::CDataNode::TAttributeMap::const_iterator i = m_settings.AttributeBegin();
    while ( i != m_settings.AttributeEnd() )
    {
        specific.Delete( (*i).first );
        specific.Set( (*i).first, CORE::CVariant( (*i).second.AsString() ) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMountDescription::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", FormatName );
    node.SetAttribute( "formatVersion", FormatVersion );
    node.SetAttribute( "archiveType", m_archiveType );
    node.SetAttribute( "file", m_fileName );
    CPackProject::WriteObject( node, "settings", m_settings );
    if ( !m_contentKeyId.IsNULLOrEmpty() )
    {
        CORE::CDataNode* key = node.AddChild( "contentKey", GUCEF_DATATYPE_OBJECT );
        key->SetAttribute( "keyId", m_contentKeyId );
        key->SetAttribute( "domain", m_contentDomain );
        key->SetAttribute( "keyGeneration", m_contentKeyGeneration );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildMountDescription::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( CPackProject::ReadText( node, "format" ) != FormatName || CPackProject::ReadNumber( node, "formatVersion", 0 ) != FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildMountDescription: The document is not a mount description of version " << FormatVersion );
        return false;
    }
    m_archiveType = CPackProject::ReadText( node, "archiveType" );
    m_fileName = CPackProject::ReadText( node, "file" );
    CPackProject::ReadObject( node, "settings", m_settings );
    m_contentKeyId.Clear();
    m_contentDomain.Clear();
    m_contentKeyGeneration = 0;
    const CORE::CDataNode* key = node.FindChild( "contentKey" );
    if ( GUCEF_NULL != key )
    {
        m_contentKeyId = CPackProject::ReadText( *key, "keyId" );
        m_contentDomain = CPackProject::ReadText( *key, "domain" );
        m_contentKeyGeneration = (UInt32) CPackProject::ReadNumber( *key, "keyGeneration", 0 );
    }
    return !m_archiveType.IsNULLOrEmpty() && !m_fileName.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
