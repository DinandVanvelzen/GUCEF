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

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#include "gucefASSETSTORE_CAssetRevisionSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevisionSet::KindPublish = "publish";
const CORE::CString CAssetRevisionSet::KindMakeCurrent = "make-current";
const CORE::CString CAssetRevisionSet::KindRollback = "rollback";
const CORE::CString CAssetRevisionSet::StatePending = "pending";
const CORE::CString CAssetRevisionSet::StateCooking = "cooking";
const CORE::CString CAssetRevisionSet::StateApplied = "applied";
const CORE::CString CAssetRevisionSet::StateFailed = "failed";
const CORE::CString CAssetRevisionSet::AuthorOwner = "owner";
const CORE::CString CAssetRevisionSet::AuthorAgent = "agent";

/*-------------------------------------------------------------------------*/

CAssetRevisionSet::CAssetRevisionSet( void )
    : CORE::CIDataNodeSerializable()
    , setId()
    , packId()
    , groupId()
    , kind( KindPublish )
    , state( StatePending )
    , authorKind()
    , authorDevice()
    , authorClient()
    , authorCaller()
    , notes()
    , createdUtcMs( 0 )
    , finishedUtcMs( 0 )
    , appliedSequence( 0 )
    , jobId()
    , commandId()
    , problem()
    , reportPath()
    , baseRevisions()
    , revisions()
    , assetPaths()
    , needsReviewAssets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevisionSet::~CAssetRevisionSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionSet::Clear( void )
{GUCEF_TRACE;

    *this = CAssetRevisionSet();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionSet::MakeSetId( const CORE::CString& packId, Int64 createdUtcMs )
{GUCEF_TRACE;

    UInt32 random[ 2 ] = { 0, 0 };
    if ( !CORE::CRandom::GetRandomBytes( random, sizeof( random ) ) )
    {
        random[ 0 ] = CORE::CRandom::GetRandomUInt32();
        random[ 1 ] = CORE::CRandom::GetRandomUInt32();
    }
    const CORE::CString text = packId + "\n" + CORE::ToString( createdUtcMs ) + "\n" + CORE::ToString( random[ 0 ] ) + "-" + CORE::ToString( random[ 1 ] );
    CAssetDigest digest( CAssetDigest::Sha256 );
    digest.Update( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
    return "rs" + digest.FinalHex().SubstrFromRange( 0, 20 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionSet::IsAppliedBefore( const CAssetRevisionSet& a, const CAssetRevisionSet& b )
{GUCEF_TRACE;

    if ( a.appliedSequence != b.appliedSequence )
        return a.appliedSequence < b.appliedSequence;
    if ( a.createdUtcMs != b.createdUtcMs )
        return a.createdUtcMs < b.createdUtcMs;
    return a.setId < b.setId;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionSet::IsValidSetId( const CORE::CString& setId )
{GUCEF_TRACE;

    const UInt32 bytes = setId.ByteSize() > 0 ? setId.ByteSize() - 1 : 0;
    if ( 22 != bytes || 'r' != setId.C_String()[ 0 ] || 's' != setId.C_String()[ 1 ] )
        return false;
    const char* chars = setId.C_String();
    for ( UInt32 i=2; i<bytes; ++i )
    {
        const char c = chars[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionSet::CleanNotes( const CORE::CString& notes, CORE::CString& cleaned, CORE::CString& problem )
{GUCEF_TRACE;

    cleaned.Clear();
    problem.Clear();
    const UInt32 bytes = notes.ByteSize() > 0 ? notes.ByteSize() - 1 : 0;
    const char* chars = notes.C_String();
    GUCEF::vector< char > kept;
    kept.reserve( bytes );
    bool hasText = false;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const unsigned char c = (unsigned char) chars[ i ];
        if ( ( c < 0x20 && '\n' != c && '\t' != c ) || 0x7F == c )
            continue;
        if ( ' ' != c && '\n' != c && '\t' != c )
            hasText = true;
        kept.push_back( (char) c );
    }
    if ( !hasText )
    {
        problem = "the notes are empty";
        return false;
    }
    if ( kept.size() > MaxNotesBytes )
    {
        problem = "the notes are longer than " + CORE::ToString( MaxNotesBytes ) + " bytes";
        return false;
    }
    cleaned = CORE::CString( &kept[ 0 ], (UInt32) kept.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionSet::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "setId", setId ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "groupId", groupId ) && success;
    success = domRootNode.SetAttribute( "kind", kind ) && success;
    success = domRootNode.SetAttribute( "state", state ) && success;
    success = domRootNode.SetAttribute( "authorKind", authorKind ) && success;
    success = domRootNode.SetAttribute( "authorDevice", authorDevice ) && success;
    success = domRootNode.SetAttribute( "authorClient", authorClient ) && success;
    success = domRootNode.SetAttribute( "authorCaller", authorCaller ) && success;
    success = domRootNode.SetAttribute( "notes", notes ) && success;
    success = domRootNode.SetAttribute( "createdUtcMs", createdUtcMs ) && success;
    success = domRootNode.SetAttribute( "finishedUtcMs", finishedUtcMs ) && success;
    if ( appliedSequence > 0 )
        success = domRootNode.SetAttribute( "appliedSequence", appliedSequence ) && success;
    success = domRootNode.SetAttribute( "jobId", jobId ) && success;
    success = domRootNode.SetAttribute( "commandId", commandId ) && success;
    success = domRootNode.SetAttribute( "problem", problem ) && success;
    success = domRootNode.SetAttribute( "reportPath", reportPath ) && success;

    // one object per asset: the revisions maps share their keys
    CORE::CString::StringSet assetIds;
    for ( TRevisionMap::const_iterator i=baseRevisions.begin(); i!=baseRevisions.end(); ++i )
        assetIds.insert( (*i).first );
    for ( TRevisionMap::const_iterator i=revisions.begin(); i!=revisions.end(); ++i )
        assetIds.insert( (*i).first );
    CORE::CDataNode* assetsNode = domRootNode.AddChild( "assets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == assetsNode )
        return false;
    for ( CORE::CString::StringSet::const_iterator a=assetIds.begin(); a!=assetIds.end(); ++a )
    {
        CORE::CDataNode* assetNode = assetsNode->AddChild( "asset", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == assetNode )
            return false;
        TRevisionMap::const_iterator base = baseRevisions.find( (*a) );
        TRevisionMap::const_iterator made = revisions.find( (*a) );
        CORE::CString::StringMap::const_iterator path = assetPaths.find( (*a) );
        success = assetNode->SetAttribute( "assetId", (*a) ) && success;
        success = assetNode->SetAttribute( "assetPath", path == assetPaths.end() ? CORE::CString::Empty : (*path).second ) && success;
        success = assetNode->SetAttribute( "baseRevision", base == baseRevisions.end() ? (Int64) -1 : (*base).second ) && success;
        success = assetNode->SetAttribute( "revision", made == revisions.end() ? (Int64) -1 : (*made).second ) && success;
        success = assetNode->SetAttribute( "needsReview", needsReviewAssets.end() != needsReviewAssets.find( (*a) ) ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionSet::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetRevisionSet defaults;
    setId = domRootNode.GetAttributeValueOrChildValueByName( "setId" ).AsString( defaults.setId );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( defaults.packId );
    groupId = domRootNode.GetAttributeValueOrChildValueByName( "groupId" ).AsString( defaults.groupId );
    kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( defaults.kind );
    state = domRootNode.GetAttributeValueOrChildValueByName( "state" ).AsString( defaults.state );
    authorKind = domRootNode.GetAttributeValueOrChildValueByName( "authorKind" ).AsString( defaults.authorKind );
    authorDevice = domRootNode.GetAttributeValueOrChildValueByName( "authorDevice" ).AsString( defaults.authorDevice );
    authorClient = domRootNode.GetAttributeValueOrChildValueByName( "authorClient" ).AsString( defaults.authorClient );
    authorCaller = domRootNode.GetAttributeValueOrChildValueByName( "authorCaller" ).AsString( defaults.authorCaller );
    notes = domRootNode.GetAttributeValueOrChildValueByName( "notes" ).AsString( defaults.notes );
    createdUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "createdUtcMs" ).AsInt64( defaults.createdUtcMs, true );
    finishedUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "finishedUtcMs" ).AsInt64( defaults.finishedUtcMs, true );
    appliedSequence = domRootNode.GetAttributeValueOrChildValueByName( "appliedSequence" ).AsInt64( defaults.appliedSequence, true );
    jobId = domRootNode.GetAttributeValueOrChildValueByName( "jobId" ).AsString( defaults.jobId );
    commandId = domRootNode.GetAttributeValueOrChildValueByName( "commandId" ).AsString( defaults.commandId );
    problem = domRootNode.GetAttributeValueOrChildValueByName( "problem" ).AsString( defaults.problem );
    reportPath = domRootNode.GetAttributeValueOrChildValueByName( "reportPath" ).AsString( defaults.reportPath );
    baseRevisions.clear();
    revisions.clear();
    assetPaths.clear();
    needsReviewAssets.clear();
    const CORE::CDataNode* assetsNode = domRootNode.FindChild( "assets" );
    if ( GUCEF_NULL != assetsNode )
    {
        CORE::CDataNode::const_iterator i = assetsNode->ConstBegin();
        while ( i != assetsNode->ConstEnd() )
        {
            const CORE::CDataNode& assetNode = *(*i);
            const CORE::CString assetId = assetNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString();
            if ( !assetId.IsNULLOrEmpty() )
            {
                const Int64 base = assetNode.GetAttributeValueOrChildValueByName( "baseRevision" ).AsInt64( -1, true );
                const Int64 made = assetNode.GetAttributeValueOrChildValueByName( "revision" ).AsInt64( -1, true );
                if ( base >= 0 )
                    baseRevisions[ assetId ] = base;
                if ( made >= 0 )
                    revisions[ assetId ] = made;
                const CORE::CString path = assetNode.GetAttributeValueOrChildValueByName( "assetPath" ).AsString();
                if ( !path.IsNULLOrEmpty() )
                    assetPaths[ assetId ] = path;
                if ( assetNode.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( false, true ) )
                    needsReviewAssets.insert( assetId );
            }
            ++i;
        }
    }
    return !setId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetRevisionSet::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetRevisionSet( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRevisionSet::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetRevisionSet";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
