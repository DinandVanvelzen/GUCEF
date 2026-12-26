/*
 *  AssetConverterLib: the record of a build of an output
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildRecord.h"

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

const CORE::CString CPackBuildRecord::FormatName = "gucef-pack-build-record";
const UInt32 CPackBuildRecord::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::map< CORE::CString, const CORE::CDataNode* > TNodeMap;

/*-------------------------------------------------------------------------*/

/** The files of a record by their path in the pack */
void
CollectFiles( const CPackBuildRecord& record, TNodeMap& files, TNodeMap& itemOfFile )
{GUCEF_TRACE;

    CORE::CDataNode::const_iterator i = record.GetItems().ConstBegin();
    while ( i != record.GetItems().ConstEnd() )
    {
        const CORE::CDataNode* list = (*i)->FindChild( "files" );
        if ( GUCEF_NULL != list )
        {
            CORE::CDataNode::const_iterator f = list->ConstBegin();
            while ( f != list->ConstEnd() )
            {
                const CORE::CString path = CPackProject::ReadText( *(*f), "path" );
                files[ path ] = *f;
                itemOfFile[ path ] = *i;
                ++f;
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode&
AddDifference( CORE::CDataNode& list, const CORE::CString& what, const CORE::CString& name, const CORE::CString& item, const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    CORE::CDataNode* entry = list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "what", what );
    CPackProject::WriteText( *entry, "name", name );
    CPackProject::WriteText( *entry, "item", item );
    CPackProject::WriteText( *entry, "first", first );
    CPackProject::WriteText( *entry, "second", second );
    return *entry;
}

/*-------------------------------------------------------------------------*/

void
AddSizes( CORE::CDataNode& sizes, const CORE::CString& name, UInt64 first, UInt64 second )
{GUCEF_TRACE;

    CORE::CDataNode* entry = sizes.AddChild( name, GUCEF_DATATYPE_OBJECT );
    entry->SetAttribute( "first", first );
    entry->SetAttribute( "second", second );
}

/*-------------------------------------------------------------------------*/

void
CompareValues( const CORE::CDataNode& first, const CORE::CDataNode& second, const CORE::CString& what, CORE::CDataNode& list )
{GUCEF_TRACE;

    CORE::CDataNode::TAttributeMap::const_iterator a = first.AttributeBegin();
    while ( a != first.AttributeEnd() )
    {
        const CORE::CString other = CPackProject::ReadText( second, (*a).first );
        if ( other != (*a).second.AsString() )
            AddDifference( list, what, (*a).first, CORE::CString::Empty, (*a).second.AsString(), other );
        ++a;
    }
    a = second.AttributeBegin();
    while ( a != second.AttributeEnd() )
    {
        if ( GUCEF_NULL == first.GetAttribute( (*a).first ) )
            AddDifference( list, what, (*a).first, CORE::CString::Empty, CORE::CString::Empty, (*a).second.AsString() );
        ++a;
    }
}

}

/*-------------------------------------------------------------------------*/

CPackBuildRecord::CPackBuildRecord( void )
    : m_projectName()
    , m_projectDigest()
    , m_packId()
    , m_variant()
    , m_profileId()
    , m_profileFacts()
    , m_toolVersions()
    , m_items()
    , m_contentClasses()
    , m_output()
    , m_isDevelopment( false )
    , m_problems()
    , m_timing()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRecord::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode node;
    return CCanonicalJson::Load( vfsPath, node ) && Deserialize( node );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRecord::Store( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    CORE::CDataNode node( "record", GUCEF_DATATYPE_OBJECT );
    if ( !Serialize( node ) )
        return false;
    CORE::CDynamicBuffer text( 4096, true );
    CCanonicalJson::ToJson( node, text );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = CVfsPaths::FolderOf( vfsPath );
    if ( !folder.IsNULLOrEmpty() )
        vfs.CreateDir( folder );
    if ( vfs.StoreAsFileAtomically( vfsPath, text, true ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildRecord: Cannot write \"" << vfsPath << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRecord::Compare( const CPackBuildRecord& first, const CPackBuildRecord& second, CORE::CDataNode& differences )
{GUCEF_TRACE;

    differences = CORE::CDataNode( "comparison", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode& list = *differences.AddChild( "differences", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode& sizes = *differences.AddChild( "sizes", GUCEF_DATATYPE_OBJECT );

    if ( first.m_projectDigest != second.m_projectDigest )
        AddDifference( list, "project", CORE::CString::Empty, CORE::CString::Empty, first.m_projectDigest, second.m_projectDigest );
    if ( first.m_packId != second.m_packId )
        AddDifference( list, "pack", CORE::CString::Empty, CORE::CString::Empty, first.m_packId, second.m_packId );
    if ( first.m_variant != second.m_variant )
        AddDifference( list, "variant", CORE::CString::Empty, CORE::CString::Empty, first.m_variant, second.m_variant );
    if ( first.m_profileId != second.m_profileId )
        AddDifference( list, "profile", CORE::CString::Empty, CORE::CString::Empty, first.m_profileId, second.m_profileId );
    CompareValues( first.m_toolVersions, second.m_toolVersions, "tool", list );

    TNodeMap firstFiles;
    TNodeMap firstItems;
    TNodeMap secondFiles;
    TNodeMap secondItems;
    CollectFiles( first, firstFiles, firstItems );
    CollectFiles( second, secondFiles, secondItems );
    TNodeMap::const_iterator f = firstFiles.begin();
    while ( f != firstFiles.end() )
    {
        const CORE::CString& path = (*f).first;
        const CORE::CDataNode& file = *(*f).second;
        const CORE::CString item = CPackProject::ReadText( *firstItems[ path ], "id" );
        TNodeMap::const_iterator other = secondFiles.find( path );
        if ( other == secondFiles.end() )
            AddDifference( list, "removed", path, item, CPackProject::ReadText( file, "sha256" ), CORE::CString::Empty );
        else
        if ( CPackProject::ReadText( file, "sha256" ) != CPackProject::ReadText( *(*other).second, "sha256" ) )
        {
            CORE::CDataNode& entry = AddDifference( list, "changed", path, item, CPackProject::ReadText( file, "sha256" ), CPackProject::ReadText( *(*other).second, "sha256" ) );
            entry.SetAttribute( "firstSize", CPackProject::ReadNumber( file, "size", 0 ) );
            entry.SetAttribute( "secondSize", CPackProject::ReadNumber( *(*other).second, "size", 0 ) );
        }
        ++f;
    }
    f = secondFiles.begin();
    while ( f != secondFiles.end() )
    {
        if ( firstFiles.end() == firstFiles.find( (*f).first ) )
            AddDifference( list, "added", (*f).first, CPackProject::ReadText( *secondItems[ (*f).first ], "id" ), CORE::CString::Empty, CPackProject::ReadText( *(*f).second, "sha256" ) );
        ++f;
    }

    AddSizes( sizes, "content", first.m_output.GetContentSize(), second.m_output.GetContentSize() );
    AddSizes( sizes, "packed", first.m_output.GetPackedSize(), second.m_output.GetPackedSize() );
    CORE::CDataNode& classes = *sizes.AddChild( "contentClasses", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringSet names;
    CORE::CDataNode::const_iterator c = first.m_contentClasses.ConstBegin();
    for ( ; c != first.m_contentClasses.ConstEnd(); ++c )
        names.insert( (*c)->GetName() );
    c = second.m_contentClasses.ConstBegin();
    for ( ; c != second.m_contentClasses.ConstEnd(); ++c )
        names.insert( (*c)->GetName() );
    CORE::CString::StringSet::const_iterator n = names.begin();
    for ( ; n != names.end(); ++n )
    {
        const CORE::CDataNode* a = first.m_contentClasses.FindChild( *n );
        const CORE::CDataNode* b = second.m_contentClasses.FindChild( *n );
        CORE::CDataNode* entry = classes.AddChild( *n, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "first", GUCEF_NULL != a ? CPackProject::ReadNumber( *a, "size", 0 ) : (UInt64) 0 );
        entry->SetAttribute( "second", GUCEF_NULL != b ? CPackProject::ReadNumber( *b, "size", 0 ) : (UInt64) 0 );
        const CORE::CString firstRate = GUCEF_NULL != a ? CPackProject::ReadText( *a, "reachedRate" ) : CORE::CString::Empty;
        const CORE::CString secondRate = GUCEF_NULL != b ? CPackProject::ReadText( *b, "reachedRate" ) : CORE::CString::Empty;
        CPackProject::WriteText( *entry, "firstRate", firstRate );
        CPackProject::WriteText( *entry, "secondRate", secondRate );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRecord::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", FormatName );
    node.SetAttribute( "version", (UInt32) FormatVersion );
    CPackProject::WriteText( node, "project", m_projectName );
    CPackProject::WriteText( node, "projectDigest", m_projectDigest );
    CPackProject::WriteText( node, "pack", m_packId );
    CPackProject::WriteText( node, "variant", m_variant );
    CPackProject::WriteText( node, "profile", m_profileId );
    CPackProject::WriteObject( node, "profileFacts", m_profileFacts );
    CPackProject::WriteObject( node, "tools", m_toolVersions );
    CPackProject::WriteObject( node, "items", m_items );
    CPackProject::WriteObject( node, "contentClasses", m_contentClasses );
    node.SetAttribute( "development", m_isDevelopment );
    bool written = m_output.Serialize( *node.AddChild( "output", GUCEF_DATATYPE_OBJECT ) );
    if ( !m_problems.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_problems.size(); ++i )
            written = m_problems[ i ].Serialize( *list->AddChild( CORE::CString::Empty ) ) && written;
    }
    CPackProject::WriteObject( node, "timing", m_timing );
    return written;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildRecord::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackBuildRecord();
    if ( CPackProject::ReadText( node, "format" ) != FormatName || CPackProject::ReadNumber( node, "version", 0 ) != FormatVersion )
        return false;
    m_projectName = CPackProject::ReadText( node, "project" );
    m_projectDigest = CPackProject::ReadText( node, "projectDigest" );
    m_packId = CPackProject::ReadText( node, "pack" );
    m_variant = CPackProject::ReadText( node, "variant" );
    m_profileId = CPackProject::ReadText( node, "profile" );
    CPackProject::ReadObject( node, "profileFacts", m_profileFacts );
    CPackProject::ReadObject( node, "tools", m_toolVersions );
    CPackProject::ReadObject( node, "items", m_items );
    CPackProject::ReadObject( node, "contentClasses", m_contentClasses );
    m_isDevelopment = CPackProject::ReadFlag( node, "development", false );
    CPackProject::ReadObject( node, "timing", m_timing );
    const CORE::CDataNode* made = node.FindChild( "output" );
    bool read = GUCEF_NULL != made && m_output.Deserialize( *made );
    const CORE::CDataNode* list = node.FindChild( "problems" );
    if ( GUCEF_NULL == list )
        return read;
    CORE::CDataNode::const_iterator i = list->ConstBegin();
    while ( i != list->ConstEnd() )
    {
        m_problems.push_back( CPackProjectProblem() );
        read = m_problems.back().Deserialize( *(*i) ) && read;
        ++i;
    }
    return read;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
