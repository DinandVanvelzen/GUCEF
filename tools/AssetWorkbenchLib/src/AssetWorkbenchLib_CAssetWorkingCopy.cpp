/*
 *  AssetWorkbenchLib: the working copy of one store asset: its adjustment files that are not published yet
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CAssetWorkingCopy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetWorkingCopy::StateEditing = "editing";
const CORE::CString CAssetWorkingCopy::StatePublishing = "publishing";
const CORE::CString CAssetWorkingCopy::ChangeNew = "new";
const CORE::CString CAssetWorkingCopy::ChangeModified = "modified";
const CORE::CString CAssetWorkingCopy::ChangeRemoved = "removed";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetWorkingCopy::SFile::SFile( void )
    : entry()
    , modifiedMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopy::SChange::SChange( void )
    : entryKey()
    , kind()
    , tier()
    , targetId()
    , relativePath()
    , change()
    , sha256()
    , sizeBytes( 0 )
    , baseSha256()
    , baseSizeBytes( 0 )
    , modifiedMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopy::CAssetWorkingCopy( void )
    : CORE::CIDataNodeSerializable()
    , serviceKey()
    , servicePath()
    , assetPath()
    , packId()
    , assetId()
    , baseRevision( -1 )
    , openedRevision( -1 )
    , identityUnchecked( false )
    , baseEntries()
    , files()
    , state( StateEditing )
    , setId()
    , jobId()
    , publishedEntries()
    , publishedRevision( 0 )
    , problem()
    , createdMs( 0 )
    , modifiedMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopy::~CAssetWorkingCopy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopy::Clear( void )
{GUCEF_TRACE;

    *this = CAssetWorkingCopy();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopy::GetAssetStem( void ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::StemOf( assetPath );
}

/*-------------------------------------------------------------------------*/

const CAssetWorkingCopy::SFile*
CAssetWorkingCopy::FindFile( const CORE::CString& entryKey ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].entry.GetEntryKey() == entryKey )
            return &files[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopy::SFile*
CAssetWorkingCopy::FindFile( const CORE::CString& entryKey )
{GUCEF_TRACE;

    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].entry.GetEntryKey() == entryKey )
            return &files[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const ASSETSTORE::CAssetRevisionEntry*
CAssetWorkingCopy::FindBaseEntry( const CORE::CString& entryKey ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<baseEntries.size(); ++i )
        if ( !baseEntries[ i ].removes && baseEntries[ i ].GetEntryKey() == entryKey )
            return &baseEntries[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopy::SetFile( const ASSETSTORE::CAssetRevisionEntry& entry, Int64 nowMs )
{GUCEF_TRACE;

    SFile* known = FindFile( entry.GetEntryKey() );
    if ( GUCEF_NULL == known )
    {
        files.push_back( SFile() );
        known = &files.back();
    }
    known->entry = entry;
    known->modifiedMs = nowMs;
    modifiedMs = nowMs;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopy::RemoveFile( const CORE::CString& entryKey )
{GUCEF_TRACE;

    for ( TFileVector::iterator i = files.begin(); i != files.end(); ++i )
    {
        if ( (*i).entry.GetEntryKey() == entryKey )
        {
            files.erase( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopy::GetChanges( TChangeVector& changes ) const
{GUCEF_TRACE;

    changes.clear();
    for ( size_t i=0; i<files.size(); ++i )
    {
        const ASSETSTORE::CAssetRevisionEntry& entry = files[ i ].entry;
        const ASSETSTORE::CAssetRevisionEntry* base = FindBaseEntry( entry.GetEntryKey() );
        if ( GUCEF_NULL != base && base->sha256 == entry.sha256 && base->sizeBytes == entry.sizeBytes && base->baseDigest == entry.baseDigest )
            continue;
        SChange change;
        change.entryKey = entry.GetEntryKey();
        change.kind = entry.kind;
        change.tier = entry.tier;
        change.targetId = entry.targetId;
        change.relativePath = entry.relativePath;
        change.change = GUCEF_NULL == base ? ChangeNew : ChangeModified;
        change.sha256 = entry.sha256;
        change.sizeBytes = entry.sizeBytes;
        if ( GUCEF_NULL != base )
        {
            change.baseSha256 = base->sha256;
            change.baseSizeBytes = base->sizeBytes;
        }
        change.modifiedMs = files[ i ].modifiedMs;
        changes.push_back( change );
    }
    for ( size_t b=0; b<baseEntries.size(); ++b )
    {
        const ASSETSTORE::CAssetRevisionEntry& base = baseEntries[ b ];
        if ( base.removes || GUCEF_NULL != FindFile( base.GetEntryKey() ) )
            continue;
        SChange change;
        change.entryKey = base.GetEntryKey();
        change.kind = base.kind;
        change.tier = base.tier;
        change.targetId = base.targetId;
        change.relativePath = base.relativePath;
        change.change = ChangeRemoved;
        change.baseSha256 = base.sha256;
        change.baseSizeBytes = base.sizeBytes;
        change.modifiedMs = modifiedMs;
        changes.push_back( change );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopy::HasChanges( void ) const
{GUCEF_TRACE;

    TChangeVector changes;
    GetChanges( changes );
    return !changes.empty();
}

/*-------------------------------------------------------------------------*/

UInt64
CAssetWorkingCopy::GetTotalBytes( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t i=0; i<files.size(); ++i )
        total += files[ i ].entry.sizeBytes;
    return total;
}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopy::GetEntries( ASSETSTORE::CAssetRevision::TEntryVector& entries ) const
{GUCEF_TRACE;

    entries.clear();
    entries.reserve( files.size() );
    for ( size_t i=0; i<files.size(); ++i )
        entries.push_back( files[ i ].entry );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopy::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    bool success = true;
    success = domRootNode.SetAttribute( "serviceKey", serviceKey ) && success;
    success = domRootNode.SetAttribute( "servicePath", servicePath ) && success;
    success = domRootNode.SetAttribute( "assetPath", assetPath ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "assetId", assetId ) && success;
    success = domRootNode.SetAttribute( "baseRevision", baseRevision ) && success;
    success = domRootNode.SetAttribute( "state", state ) && success;
    success = domRootNode.SetAttribute( "setId", setId ) && success;
    success = domRootNode.SetAttribute( "jobId", jobId ) && success;
    success = domRootNode.SetAttribute( "publishedRevision", publishedRevision ) && success;
    success = domRootNode.SetAttribute( "openedRevision", openedRevision ) && success;
    success = domRootNode.SetAttribute( "identityUnchecked", identityUnchecked ) && success;
    success = domRootNode.SetAttribute( "problem", problem ) && success;
    success = domRootNode.SetAttribute( "createdMs", createdMs ) && success;
    success = domRootNode.SetAttribute( "modifiedMs", modifiedMs ) && success;
    CORE::CDataNode* base = domRootNode.AddChild( "baseEntries", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<baseEntries.size(); ++i )
        success = baseEntries[ i ].Serialize( *base->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ), settings ) && success;
    CORE::CDataNode* published = domRootNode.AddChild( "publishedEntries", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<publishedEntries.size(); ++i )
        success = publishedEntries[ i ].Serialize( *published->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ), settings ) && success;
    CORE::CDataNode* entries = domRootNode.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CDataNode* node = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        success = files[ i ].entry.Serialize( *node, settings ) && success;
        success = node->SetAttribute( "modifiedMs", files[ i ].modifiedMs ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopy::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    Clear();
    serviceKey = domRootNode.GetAttributeValueOrChildValueByName( "serviceKey" ).AsString( CORE::CString::Empty, true );
    servicePath = domRootNode.GetAttributeValueOrChildValueByName( "servicePath" ).AsString( CORE::CString::Empty, true );
    assetPath = domRootNode.GetAttributeValueOrChildValueByName( "assetPath" ).AsString( CORE::CString::Empty, true );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true );
    assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty, true );
    baseRevision = domRootNode.GetAttributeValueOrChildValueByName( "baseRevision" ).AsInt64( -1, true );
    state = domRootNode.GetAttributeValueOrChildValueByName( "state" ).AsString( StateEditing, true );
    setId = domRootNode.GetAttributeValueOrChildValueByName( "setId" ).AsString( CORE::CString::Empty, true );
    jobId = domRootNode.GetAttributeValueOrChildValueByName( "jobId" ).AsString( CORE::CString::Empty, true );
    publishedRevision = domRootNode.GetAttributeValueOrChildValueByName( "publishedRevision" ).AsInt64( 0, true );
    openedRevision = domRootNode.GetAttributeValueOrChildValueByName( "openedRevision" ).AsInt64( -1, true );
    identityUnchecked = domRootNode.GetAttributeValueOrChildValueByName( "identityUnchecked" ).AsBool( false, true );
    problem = domRootNode.GetAttributeValueOrChildValueByName( "problem" ).AsString( CORE::CString::Empty, true );
    createdMs = domRootNode.GetAttributeValueOrChildValueByName( "createdMs" ).AsInt64( 0, true );
    modifiedMs = domRootNode.GetAttributeValueOrChildValueByName( "modifiedMs" ).AsInt64( 0, true );
    const CORE::CDataNode* base = domRootNode.FindChild( "baseEntries" );
    if ( GUCEF_NULL != base )
    {
        for ( CORE::CDataNode::const_iterator i = base->ConstBegin(); i != base->ConstEnd(); ++i )
        {
            ASSETSTORE::CAssetRevisionEntry entry;
            if ( entry.Deserialize( *(*i), settings ) )
                baseEntries.push_back( entry );
        }
    }
    const CORE::CDataNode* published = domRootNode.FindChild( "publishedEntries" );
    if ( GUCEF_NULL != published )
    {
        for ( CORE::CDataNode::const_iterator i = published->ConstBegin(); i != published->ConstEnd(); ++i )
        {
            ASSETSTORE::CAssetRevisionEntry entry;
            if ( entry.Deserialize( *(*i), settings ) )
                publishedEntries.push_back( entry );
        }
    }
    const CORE::CDataNode* entries = domRootNode.FindChild( "entries" );
    if ( GUCEF_NULL != entries )
    {
        for ( CORE::CDataNode::const_iterator i = entries->ConstBegin(); i != entries->ConstEnd(); ++i )
        {
            SFile file;
            if ( !file.entry.Deserialize( *(*i), settings ) )
                continue;
            file.modifiedMs = (*i)->GetAttributeValueOrChildValueByName( "modifiedMs" ).AsInt64( 0, true );
            files.push_back( file );
        }
    }
    return !serviceKey.IsNULLOrEmpty() && !servicePath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetWorkingCopy::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetWorkingCopy( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetWorkingCopy::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CAssetWorkingCopy";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
