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

#include "gucefASSETSTORE_CAssetEarlierDocuments.h"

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

CORE::CString
LastPartOf( const CORE::CString& path )
{
    const CORE::CString normalized = path.ReplaceChar( '\\', '/' );
    const Int32 slash = normalized.HasChar( '/', false );
    return slash >= 0 ? normalized.CutChars( (UInt32) slash + 1, true ) : normalized;
}

bool
LoadJson( const CORE::CString& path, CORE::CDataNode& node )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return vfs.FileExists( path ) && vfs.LoadFile( node, path, "json" );
}

CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/** The class a licence record made by the converter hook of the store names in its notes: "(licence class <class>)" */
CORE::CString
ClassOfNotes( const CORE::CString& notes )
{
    static const char* marker = "(licence class ";
    const Int32 at = notes.HasSubstr( marker, true );
    if ( at < 0 )
        return CORE::CString::Empty;
    const CORE::CString rest = notes.CutChars( (UInt32) at + 15, true );
    const Int32 end = rest.HasChar( ')', true );
    return end > 0 ? rest.SubstrToIndex( (UInt32) end, true ) : CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CAssetEarlierDocuments::CAssetEarlierDocuments( void )
    : packId()
    , title()
    , sourceId()
    , sourceItemId()
    , sourceVersion()
    , sourceUrl()
    , licence()
    , hasLicence( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetEarlierDocuments::~CAssetEarlierDocuments()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetEarlierDocuments::Read( const CORE::CString& intermediateFolder, const CAssetVocabulary& vocabulary )
{GUCEF_TRACE;

    *this = CAssetEarlierDocuments();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( intermediateFolder ) )
        return false;

    CORE::CString recordId;
    CORE::CDataNode manifest;
    if ( LoadJson( CPackStorageLayout::Join( intermediateFolder, "pack.assetpack.json" ), manifest ) )
    {
        packId = TextOf( manifest, "id" );
        title = TextOf( manifest, "title" );
        sourceId = TextOf( manifest, "store" );
        recordId = TextOf( manifest, "licenceRecord" );
    }

    CORE::CDataNode index;
    const bool hasIndex = LoadJson( CPackStorageLayout::Join( intermediateFolder, "pack-index.json" ), index );
    CORE::CString indexClass;
    CORE::CString indexLicenceId;
    CORE::CString::StringSet indexRestrictions;
    const CORE::CDataNode* indexLicence = GUCEF_NULL;
    if ( hasIndex )
    {
        const CORE::CDataNode* identity = index.FindChild( "identity" );
        if ( GUCEF_NULL != identity )
        {
            if ( !TextOf( *identity, "storePackId" ).IsNULLOrEmpty() )
                packId = TextOf( *identity, "storePackId" );
            if ( title.IsNULLOrEmpty() )
                title = TextOf( *identity, "title" );
            const CORE::CDataNode* source = identity->FindChild( "source" );
            if ( GUCEF_NULL != source )
            {
                if ( sourceId.IsNULLOrEmpty() )
                    sourceId = TextOf( *source, "storeId" );
                sourceItemId = TextOf( *source, "itemId" );
                sourceVersion = TextOf( *source, "version" );
                sourceUrl = TextOf( *source, "url" );
            }
        }
        indexLicence = index.FindChild( "licence" );
        if ( GUCEF_NULL != indexLicence )
        {
            if ( recordId.IsNULLOrEmpty() )
                recordId = TextOf( *indexLicence, "recordId" );
            indexClass = TextOf( *indexLicence, "class" );
            indexLicenceId = TextOf( *indexLicence, "licenceId" );
            indexLicence->GetValuesOfChildByName( "restrictions", indexRestrictions );
        }
    }

    // the licence record: the one the documents name, else the only one there is
    const CORE::CString licenceFolder = CPackStorageLayout::Join( intermediateFolder, "licence" );
    CORE::CString recordPath = recordId.IsNULLOrEmpty() ? CORE::CString::Empty : CPackStorageLayout::Join( licenceFolder, recordId + ".licence.json" );
    if ( recordPath.IsNULLOrEmpty() || !vfs.FileExists( recordPath ) )
    {
        recordPath.Clear();
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, licenceFolder, false, false, CORE::CString::Empty );
        CORE::CString::StringSet records;
        for ( size_t f=0; f<files.size(); ++f )
        {
            const CORE::CString name = LastPartOf( files[ f ] );
            if ( name.Length() > 13 && name.CutChars( name.Length() - 13, true ) == ".licence.json" )
                records.insert( name );
        }
        if ( 1 == records.size() )
            recordPath = CPackStorageLayout::Join( licenceFolder, *records.begin() );
    }

    CORE::CDataNode record;
    const bool hasRecord = !recordPath.IsNULLOrEmpty() && LoadJson( recordPath, record );
    if ( hasRecord )
    {
        if ( !TextOf( record, "store" ).IsNULLOrEmpty() )
            sourceId = TextOf( record, "store" );
        if ( title.IsNULLOrEmpty() )
            title = TextOf( record, "product" );
        licence.m_licenceId = TextOf( record, "id" );
        licence.m_name = TextOf( record, "licence" );
        licence.m_url = TextOf( record, "licenceUrl" );
        record.GetValuesOfChildByName( "restrictions", licence.m_restrictions );
        static const char* const flags[] = { "ueOnly", "referenceOnly", "restrictedOrNonStandard", "humbleOneSeat", "reviewed" };
        for ( UInt32 f=0; f<sizeof( flags ) / sizeof( flags[ 0 ] ); ++f )
            if ( record.GetAttributeValueOrChildValueByName( flags[ f ] ).AsBool( false, true ) )
                licence.m_restrictions.insert( flags[ f ] );
        licence.m_licenceClass = !indexClass.IsNULLOrEmpty() ? indexClass : ClassOfNotes( TextOf( record, "notes" ) );
        if ( licence.m_licenceClass.IsNULLOrEmpty() && vocabulary.IsLicenceClass( licence.m_name ) )
            licence.m_licenceClass = licence.m_name;
        hasLicence = true;
    }
    else
    if ( !indexClass.IsNULLOrEmpty() || !indexRestrictions.empty() )
    {
        licence.m_licenceId = indexLicenceId;
        licence.m_licenceClass = indexClass;
        licence.m_name = indexClass;
        hasLicence = true;
    }
    if ( hasLicence )
    {
        licence.m_restrictions.insert( indexRestrictions.begin(), indexRestrictions.end() );
        vocabulary.ClassifyLicence( licence );
    }
    return hasIndex || hasRecord;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
