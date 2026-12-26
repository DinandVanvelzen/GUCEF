/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#include "gucefASSETSTORE_CAssetManualLicenceResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline UInt32
ByteLengthOf( const CORE::CString& text )
{
    const UInt32 size = text.ByteSize();
    return size > 0 ? size - 1 : 0;
}

CORE::CString
LastPartOf( const CORE::CString& path )
{
    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    const Int32 slash = normalized.HasChar( '/', false );
    return slash >= 0 ? normalized.CutChars( (UInt32) slash + 1, true ) : normalized;
}

/** The names of the files at the root of the folder, in the order of their names */
void
ListRootFiles( const CORE::CString& folder, CORE::CString::StringVector& names )
{
    VFS::CVFS::TStringVector files;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, folder, false, false, CORE::CString::Empty );
    CORE::CString::StringSet sorted;
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString name = LastPartOf( files[ f ] );
        if ( !name.IsNULLOrEmpty() )
            sorted.insert( name );
    }
    names.assign( sorted.begin(), sorted.end() );
}

CORE::CString
FindName( const CORE::CString::StringVector& names, const char* lowercaseName )
{
    for ( size_t n=0; n<names.size(); ++n )
        if ( names[ n ].Lowercase() == lowercaseName )
            return names[ n ];
    return CORE::CString::Empty;
}

/** The text of a file, cut at 'maxBytes'; false when it cannot be read or holds bytes that no text has */
bool
ReadText( const CORE::CString& path, UInt32 maxBytes, CORE::CString& text )
{
    text.Clear();
    CORE::CDynamicBuffer content;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, path ) )
        return false;
    UInt32 length = content.GetDataSize() > maxBytes ? maxBytes : content.GetDataSize();
    const char* bytes = static_cast< const char* >( content.GetConstBufferPtr() );
    for ( UInt32 i=0; i<length; ++i )
        if ( 0 == bytes[ i ] )
            return false;
    // a cut does not split a character
    while ( length > 0 && length < content.GetDataSize() && 0x80 == ( static_cast< unsigned char >( bytes[ length ] ) & 0xC0 ) )
        --length;
    if ( length >= 3 && static_cast< unsigned char >( bytes[ 0 ] ) == 0xEF && static_cast< unsigned char >( bytes[ 1 ] ) == 0xBB && static_cast< unsigned char >( bytes[ 2 ] ) == 0xBF )
    {
        bytes += 3;
        length -= 3;
    }
    if ( length > 0 )
        text = CORE::CString( bytes, length );
    return true;
}

CORE::CString
FirstLineOf( const CORE::CString& text )
{
    const CORE::CString::StringVector lines = text.ReplaceChar( '\r', '\n' ).ParseElements( '\n', false );
    for ( size_t l=0; l<lines.size(); ++l )
    {
        CORE::CString line = lines[ l ].Trim( true ).Trim( false );
        while ( !line.IsNULLOrEmpty() && ( '#' == line.C_String()[ 0 ] || '=' == line.C_String()[ 0 ] || '*' == line.C_String()[ 0 ] ) )
            line = line.CutChars( 1, true ).Trim( true );
        if ( !line.IsNULLOrEmpty() )
            return line.Length() > 200 ? line.SubstrToIndex( 200, true ) : line;
    }
    return CORE::CString::Empty;
}

/** Gives a licence that was read or configured its class, restrictions and id by the rules of the vocabulary */
void
Complete( CAssetLicence& licence, const CORE::CString& statedClass, const CAssetVocabulary& vocabulary )
{
    const bool known = !statedClass.IsNULLOrEmpty() && vocabulary.IsLicenceClass( statedClass );
    licence.licenceClass = known ? statedClass : CORE::CString( "unknown" );
    if ( !known && !statedClass.IsNULLOrEmpty() && licence.name.IsNULLOrEmpty() )
        licence.name = statedClass;
    if ( known && licence.name.IsNULLOrEmpty() && licence.url.IsNULLOrEmpty() && licence.text.IsNULLOrEmpty() )
        licence.name = statedClass;
    licence.licenceId.Clear();
    vocabulary.ClassifyLicence( licence );
}

/** The licence that a section of a JSON licence file states */
void
FromSection( const CORE::CDataNode& section, const CORE::CString& fileName, const CORE::CString& fileText, const CAssetVocabulary& vocabulary, CAssetLicence& licence )
{
    licence = CAssetLicence();
    licence.name = section.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    licence.url = section.GetAttributeValueOrChildValueByName( "url" ).AsString( CORE::CString::Empty, true );
    licence.text = section.GetAttributeValueOrChildValueByName( "text" ).AsString( CORE::CString::Empty, true );
    section.GetValuesOfChildByName( "restrictions", licence.restrictions );
    const CORE::CString statedClass = section.GetAttributeValueOrChildValueByName( "class" ).AsString( section.GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty, true ), true );
    const bool stated = !statedClass.IsNULLOrEmpty() && vocabulary.IsLicenceClass( statedClass );
    Complete( licence, statedClass, vocabulary );
    if ( !stated && "unknown" == licence.licenceClass && licence.text.IsNULLOrEmpty() )
    {
        // recorded with what the file says
        licence.text = fileText.IsNULLOrEmpty() ? "the licence file " + fileName + " states no licence that can be read" : fileText;
        licence.licenceId = licence.MakeLicenceId();
    }
}

/** A licence file that cannot be read as what its name says: unknown, with its text */
void
Unreadable( const CORE::CString& fileName, const CORE::CString& fileText, const CAssetVocabulary& vocabulary, CAssetLicence& licence )
{
    licence = CAssetLicence();
    licence.name = fileName;
    licence.text = fileText.IsNULLOrEmpty() ? "the licence file " + fileName + " cannot be read as text" : fileText;
    Complete( licence, CORE::CString::Empty, vocabulary );
    licence.licenceClass = "unknown";
}

/** The first text licence file of the names: LICENSE*, LICENCE* that is no JSON file */
CORE::CString
FindTextFile( const CORE::CString::StringVector& names )
{
    for ( size_t n=0; n<names.size(); ++n )
    {
        const CORE::CString lower = names[ n ].Lowercase();
        if ( lower == "licence.json" || lower == "license.json" )
            continue;
        if ( 0 == lower.HasSubstr( "license", true ) || 0 == lower.HasSubstr( "licence", true ) )
            return names[ n ];
    }
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

const CORE::CString CAssetManualLicenceResolver::OriginPackJson = "pack.json";
const CORE::CString CAssetManualLicenceResolver::OriginLicenceJson = "licence.json";
const CORE::CString CAssetManualLicenceResolver::OriginTextFile = "licence text";
const CORE::CString CAssetManualLicenceResolver::OriginVendorSetting = "vendor setting";
const CORE::CString CAssetManualLicenceResolver::OriginDefault = "default";

/*-------------------------------------------------------------------------*/

bool
CAssetManualLicenceResolver::IsLicenceFileName( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    return lower == "pack.json" || 0 == lower.HasSubstr( "license", true ) || 0 == lower.HasSubstr( "licence", true );
}

/*-------------------------------------------------------------------------*/

void
CAssetManualLicenceResolver::Resolve( const CORE::CString& contentFolder, const CORE::CString& vendorFolder, const CAssetVocabulary& vocabulary,
                                      const CAssetLicenceSettings& licenceSettings, const CAssetStorageScanSettings& scanSettings,
                                      CAssetLicence& licence, CORE::CString& origin )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector names;
    ListRootFiles( contentFolder, names );

    // 1a: the licence section of pack.json
    const CORE::CString packJson = FindName( names, "pack.json" );
    if ( !packJson.IsNULLOrEmpty() )
    {
        const CORE::CString path = CPackStorageLayout::Join( contentFolder, packJson );
        CORE::CString text;
        ReadText( path, MaxTextBytes, text );
        CORE::CDataNode json;
        if ( vfs.LoadFile( json, path, "json" ) )
        {
            const CORE::CDataNode* section = json.FindChild( "licence" );
            if ( GUCEF_NULL != section )
            {
                FromSection( *section, packJson, text, vocabulary, licence );
                origin = OriginPackJson;
                return;
            }
        }
        else
        if ( text.IsNULLOrEmpty() || text.Lowercase().HasSubstr( "licen", true ) >= 0 )
        {
            Unreadable( packJson, text, vocabulary, licence );
            origin = OriginPackJson;
            return;
        }
    }

    // 1b: licence.json
    CORE::CString licenceJson = FindName( names, "licence.json" );
    if ( licenceJson.IsNULLOrEmpty() )
        licenceJson = FindName( names, "license.json" );
    if ( !licenceJson.IsNULLOrEmpty() )
    {
        const CORE::CString path = CPackStorageLayout::Join( contentFolder, licenceJson );
        CORE::CString text;
        ReadText( path, MaxTextBytes, text );
        CORE::CDataNode json;
        if ( vfs.LoadFile( json, path, "json" ) )
        {
            const CORE::CDataNode* section = json.FindChild( "licence" );
            FromSection( GUCEF_NULL != section ? *section : json, licenceJson, text, vocabulary, licence );
        }
        else
            Unreadable( licenceJson, text, vocabulary, licence );
        origin = OriginLicenceJson;
        return;
    }

    // 1c: a licence text
    const CORE::CString textFile = FindTextFile( names );
    if ( !textFile.IsNULLOrEmpty() )
    {
        CORE::CString text;
        if ( !ReadText( CPackStorageLayout::Join( contentFolder, textFile ), MaxTextBytes, text ) || FirstLineOf( text ).IsNULLOrEmpty() )
            Unreadable( textFile, CORE::CString::Empty, vocabulary, licence );
        else
        {
            licence = CAssetLicence();
            licence.name = FirstLineOf( text );
            licence.text = text;
            Complete( licence, CORE::CString::Empty, vocabulary );
        }
        origin = OriginTextFile;
        return;
    }

    // 2: the setting of the vendor folder
    CAssetStorageScanSettings::TVendorLicenceMap vendors;
    CORE::CString problem;
    CAssetStorageScanSettings::ParseVendorLicences( scanSettings.vendorLicences, vendors, problem );
    CAssetStorageScanSettings::TVendorLicenceMap::const_iterator vendor = vendors.find( vendorFolder.Lowercase() );
    if ( vendor != vendors.end() )
    {
        licence = CAssetLicence();
        licence.restrictions = (*vendor).second.restrictions;
        CORE::CString flags;
        for ( CORE::CString::StringSet::const_iterator f=licence.restrictions.begin(); f!=licence.restrictions.end(); ++f )
            flags += " " + (*f);
        licence.name = (*vendor).second.licenceClass + " (setting of the vendor " + vendorFolder + ( flags.IsNULLOrEmpty() ? CORE::CString::Empty : "," + flags ) + ")";
        Complete( licence, (*vendor).second.licenceClass, vocabulary );
        origin = OriginVendorSetting;
        return;
    }

    // 3: the default of content placed by hand
    licence = CAssetLicence();
    const CORE::CString defaultClass = licenceSettings.manualDefaultClass.IsNULLOrEmpty() ? CAssetLicenceSettings::DefaultManualClass : licenceSettings.manualDefaultClass;
    licence.name = defaultClass + " (content placed by hand)";
    Complete( licence, defaultClass, vocabulary );
    origin = OriginDefault;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetManualLicenceResolver::MakeFileBasis( const CORE::CString& contentFolder )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector names;
    ListRootFiles( contentFolder, names );
    CORE::CString basis;
    for ( size_t n=0; n<names.size(); ++n )
    {
        if ( !IsLicenceFileName( names[ n ] ) )
            continue;
        const CORE::CString path = CPackStorageLayout::Join( contentFolder, names[ n ] );
        basis += names[ n ] + ":" + CORE::UInt64ToString( vfs.GetFileSize( path ) ) + ":" +
                 CORE::UInt64ToString( vfs.GetFileModificationTime( path ).ToUnixEpochBasedTicksInMillisecs() ) + ";";
    }
    return basis;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetManualLicenceResolver::MakeSettingsBasis( const CORE::CString& vendorFolder, const CAssetLicenceSettings& licenceSettings, const CAssetStorageScanSettings& scanSettings )
{GUCEF_TRACE;

    CAssetStorageScanSettings::TVendorLicenceMap vendors;
    CORE::CString problem;
    CAssetStorageScanSettings::ParseVendorLicences( scanSettings.vendorLicences, vendors, problem );
    CAssetStorageScanSettings::TVendorLicenceMap::const_iterator vendor = vendors.find( vendorFolder.Lowercase() );
    const CORE::CString terms = licenceSettings.commercialAcquisitions ? CORE::CString( ";commercial" ) : CORE::CString::Empty;
    if ( vendor == vendors.end() )
        return "default=" + licenceSettings.manualDefaultClass + terms;
    CORE::CString basis = "vendor=" + (*vendor).second.licenceClass + ":";
    for ( CORE::CString::StringSet::const_iterator f=(*vendor).second.restrictions.begin(); f!=(*vendor).second.restrictions.end(); ++f )
        basis += (*f) + ",";
    return basis + terms;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
