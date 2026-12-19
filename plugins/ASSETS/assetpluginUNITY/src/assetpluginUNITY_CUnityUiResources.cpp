/*
 *  assetpluginUNITY: the images and fonts a UI layout names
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiResources.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiResources::CUnityUiResources( void )
    : m_images()
    , m_fonts()
    , m_imageByKey()
    , m_fontByKey()
    , m_aliases()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiResources::MakeAlias( const CORE::CString& wanted )
{GUCEF_TRACE;

    // letters, digits, '_', '-' and '.' stay; the rest becomes '_'
    CORE::CString clean;
    for ( UInt32 c=0; c<wanted.Length(); ++c )
    {
        const char ch = wanted[ c ];
        const bool plain = ( ch >= 'a' && ch <= 'z' ) || ( ch >= 'A' && ch <= 'Z' ) || ( ch >= '0' && ch <= '9' ) || '_' == ch || '-' == ch || '.' == ch || ( (unsigned char) ch ) >= 0x80;
        clean += plain ? ch : '_';
    }
    if ( clean.IsNULLOrEmpty() )
        clean = "image";
    CORE::CString alias = clean;
    UInt32 number = 2;
    while ( m_aliases.find( alias ) != m_aliases.end() )
        alias = clean + "_" + CORE::UInt32ToString( number++ );
    m_aliases.insert( alias );
    return alias;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiResources::AddImage( const CUnityUiSprite& sprite, const CORE::CString& packPath )
{GUCEF_TRACE;

    if ( sprite.isBuiltin || !sprite.isResolved )
        return CORE::CString::Empty;

    // one entry per picture: a sprite of a sprite sheet is a rectangle of the picture of its entry, which the widget names (SubRect)
    const CORE::CString key = sprite.textureVfsPath;
    CORE::CString::StringMap::const_iterator known = m_imageByKey.find( key );
    if ( known != m_imageByKey.end() )
        return (*known).second;

    CImageEntry entry;
    entry.alias = MakeAlias( ASSETCONVERTER::CVfsPaths::StemOf( sprite.textureVfsPath ) );
    entry.packPath = packPath;
    entry.vfsPath = sprite.textureVfsPath;
    entry.guid = sprite.textureGuid;
    m_images.push_back( entry );
    m_imageByKey[ key ] = entry.alias;
    return entry.alias;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiResources::AddFont( const CORE::CString& packPath, const CORE::CString& vfsPath, const CORE::CString& guid )
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator known = m_fontByKey.find( packPath );
    if ( known != m_fontByKey.end() )
        return (*known).second;

    CFontEntry entry;
    entry.alias = MakeAlias( ASSETCONVERTER::CVfsPaths::StemOf( packPath ) );
    entry.packPath = packPath;
    entry.vfsPath = vfsPath;
    entry.guid = guid;
    m_fonts.push_back( entry );
    m_fontByKey[ packPath ] = entry.alias;
    return entry.alias;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiResources::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_images.empty() && m_fonts.empty();
}

/*-------------------------------------------------------------------------*/

void
CUnityUiResources::WriteTo( CORE::CDataNode& layoutRoot ) const
{GUCEF_TRACE;

    if ( IsEmpty() )
        return;
    CORE::CDataNode* resources = layoutRoot.FindOrAddChild( "Resources", GUCEF_DATATYPE_OBJECT );
    for ( size_t i=0; i<m_images.size(); ++i )
    {
        const CImageEntry& image = m_images[ i ];
        CORE::CDataNode* node = resources->AddChild( "Image", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "alias", image.alias );
        node->SetAttribute( "path", image.packPath );
        node->SetAttribute( "kind", ASSETCONVERTER::CAssetKindRegistry::GetKindId( ASSETCONVERTER::ASSETKIND_IMAGE ) );
    }
    for ( size_t f=0; f<m_fonts.size(); ++f )
    {
        const CFontEntry& font = m_fonts[ f ];
        CORE::CDataNode* node = resources->AddChild( "Font", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "name", font.alias );
        node->SetAttribute( "path", font.packPath );
        node->SetAttribute( "kind", ASSETCONVERTER::CAssetKindRegistry::GetKindId( ASSETCONVERTER::ASSETKIND_FONT ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiResources::GetReferences( ASSETCONVERTER::CAssetReference::TReferenceVector& references ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_images.size(); ++i )
        references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindUsesTexture, m_images[ i ].vfsPath, CUnityProject::GuidVia( m_images[ i ].guid ), true ) );
    for ( size_t f=0; f<m_fonts.size(); ++f )
        references.push_back( ASSETCONVERTER::CAssetReference( ASSETCONVERTER::CAssetReference::KindDependsOn, m_fonts[ f ].vfsPath, CUnityProject::GuidVia( m_fonts[ f ].guid ), true ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
