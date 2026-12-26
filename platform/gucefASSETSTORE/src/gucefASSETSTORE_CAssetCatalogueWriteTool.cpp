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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CREDACTOR_H
#include "gucefCORE_CRedactor.h"
#define GUCEF_CORE_CREDACTOR_H
#endif /* GUCEF_CORE_CREDACTOR_H ? */

#ifndef GUCEF_COM_CMCPJOBINFO_H
#include "gucefCOM_CMcpJobInfo.h"
#define GUCEF_COM_CMCPJOBINFO_H
#endif /* GUCEF_COM_CMCPJOBINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#include "gucefASSETSTORE_CAssetCatalogueCuration.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#include "gucefASSETSTORE_CAssetPipelineChangeTool.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINECHANGETOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#include "gucefASSETSTORE_CAssetToolContext.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */

#include "gucefASSETSTORE_CAssetCatalogueWriteTool.h"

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

void
SetList( CORE::CDataNode& object, const char* name, const CORE::CString::StringSet& values )
{
    object.SetValuesOfChildByName( name, CORE::CString::StringVector( values.begin(), values.end() ) );
}

/** The tags of an asset record: its keywords of the field "tag" as they were given */
CORE::CString::StringSet
TagsOf( const CAssetRecord& asset )
{
    CORE::CString::StringSet tags;
    for ( size_t k=0; k<asset.m_keywords.size(); ++k )
        if ( CAssetCatalogueCuration::TagField == asset.m_keywords[ k ].field && !asset.m_keywords[ k ].original.IsNULLOrEmpty() )
            tags.insert( asset.m_keywords[ k ].original );
    return tags;
}

/** A VFS root a location may move to: not empty, no part "..", no control characters */
bool
IsSafeRoot( const CORE::CString& root, CORE::CString& problem )
{
    if ( root.IsNULLOrEmpty() )
    {
        problem = "the new root is empty";
        return false;
    }
    const CORE::CString::StringVector parts = root.ReplaceChar( '\\', '/' ).ParseElements( '/', false );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        if ( ".." == parts[ p ] )
        {
            problem = "the new root has a part \"..\"";
            return false;
        }
    }
    const char* text = root.C_String();
    for ( UInt32 i=0; i+1<root.ByteSize(); ++i )
    {
        if ( (unsigned char) text[ i ] < 0x20 )
        {
            problem = "the new root holds a control character";
            return false;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCatalogueWriteTool::CAssetCatalogueWriteTool( CAssetToolContext& context, const CORE::CString& name )
    : CAssetToolBase( context, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetCatalogueWriteTool::~CAssetCatalogueWriteTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::IsAlwaysConfirmed( const CORE::CString& toolName )
{GUCEF_TRACE;

    return "pack_remove" == toolName || "location_relocate" == toolName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetCatalogueWriteTool::DigestOfChange( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    CORE::CDataNode copy( arguments );
    copy.DelAttribute( "apply" );
    copy.DelAttribute( "changeToken" );
    copy.DelAttribute( "requestKey" );
    return CAssetToolContext::DigestArguments( copy );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::CheckOperation( const CORE::CString& operation, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetServiceInfo info;
    const TAssetStoreStatus status = m_context.GetService().GetServiceInfo( info );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "The service cannot say what it offers", GUCEF_NULL );
        return false;
    }
    CORE::CString refusal;
    if ( !info.CanUseOperation( operation, refusal ) )
    {
        m_context.SetError( result, "unsupported", "unsupported: " + refusal, false );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetCatalogueWriteTool::BuildHarvestRequest( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, bool apply, CAssetPipelineRequest& request ) const
{GUCEF_TRACE;

    request.Clear();
    request.operation = CAssetPipelineOperations::HarvestDecide;
    request.machineCaller = true;
    request.apply = apply;
    request.arguments.SetName( "arguments" );
    request.arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
    request.arguments.SetAttribute( "candidateId", GetStringArgument( arguments, "candidateId" ) );
    request.arguments.SetAttribute( "action", GetStringArgument( arguments, "decision" ) );
    // who decided is the host's to say: the agent of this session
    request.arguments.SetAttribute( "principal", "mcp:" + principal.subject );
    CORE::CString::StringVector tags;
    GetStringListArgument( arguments, "tags", tags );
    if ( !tags.empty() )
        request.arguments.SetValuesOfChildByName( "tags", tags );
    if ( HasArgument( arguments, "source" ) )
        request.arguments.SetAttribute( "source", GetUInt32Argument( arguments, "source", 0 ) );
    if ( HasArgument( arguments, "threshold" ) )
        request.arguments.SetAttribute( "mappingThreshold", CORE::CVariant( GetFloat64Argument( arguments, "threshold", 0.8 ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::PreviewPackMetadata( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
    if ( !HasArgument( arguments, "title" ) && !HasArgument( arguments, "description" ) && !HasArgument( arguments, "sourceTags" ) )
    {
        m_context.SetError( result, "invalid-arguments", "Give title, description or sourceTags", false );
        return false;
    }
    CAssetPackRecord pack;
    TAssetStoreStatus status = m_context.GetService().GetPack( packId, pack );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no pack " + packId + " in the store", GUCEF_NULL );
        return false;
    }
    CAssetRecordPage page;
    status = m_context.GetService().GetAssets( packId, CORE::CString::Empty, 1, page );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "The catalogue cannot be read", GUCEF_NULL );
        return false;
    }
    const UInt64 expected = arguments.GetAttributeValueOrChildValueByName( "expectedRevision" ).AsUInt64( 0, true );
    if ( 0 != expected && expected != page.revision )
    {
        m_context.SetError( result, "conflict", "The catalogue is at revision " + CORE::ToString( page.revision ) + ", not " + CORE::ToString( expected ) +
                            ": read the pack again with store_pack and use its catalogueRevision", false );
        return false;
    }
    CORE::CString::StringVector tags;
    GetStringListArgument( arguments, "sourceTags", tags );
    for ( size_t t=0; t<tags.size(); ++t )
    {
        CORE::CString normalized;
        CORE::CString problem;
        if ( !CAssetCatalogueCuration::NormalizeTag( tags[ t ], normalized, problem ) )
        {
            m_context.SetError( result, "invalid-arguments", "The tags are refused: " + problem, false );
            return false;
        }
    }
    if ( HasArgument( arguments, "title" ) && GetStringArgument( arguments, "title" ).Trim( true ).Trim( false ).IsNULLOrEmpty() )
    {
        m_context.SetError( result, "invalid-arguments", "A pack keeps a title", false );
        return false;
    }
    document.SetAttribute( "storePackId", packId );
    document.SetAttribute( "catalogueRevision", page.revision );
    CORE::CDataNode* current = document.AddChild( "current", GUCEF_DATATYPE_OBJECT );
    current->AddChild( MakeUntrusted( "store-title", pack.m_title ) )->SetName( "title" );
    if ( HasArgument( arguments, "description" ) )
        current->AddChild( MakeUntrusted( "store-description", pack.m_description ) )->SetName( "description" );
    if ( HasArgument( arguments, "sourceTags" ) )
        current->SetValuesOfChildByName( "sourceTags", pack.m_sourceTags );
    CORE::CDataNode* proposed = document.AddChild( "new", GUCEF_DATATYPE_OBJECT );
    if ( HasArgument( arguments, "title" ) )
        proposed->SetAttribute( "title", GetStringArgument( arguments, "title" ) );
    if ( HasArgument( arguments, "description" ) )
        proposed->SetAttribute( "descriptionChars", GetStringArgument( arguments, "description" ).Length() );
    if ( HasArgument( arguments, "sourceTags" ) )
        proposed->SetValuesOfChildByName( "sourceTags", tags );
    what = "Change the metadata of pack " + packId + " (" + pack.m_title.SubstrToIndex( 60, true ) + ")?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::PreviewAssetTags( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    if ( !CheckOperation( CAssetServiceOperations::SetAssetTags, result ) )
        return false;
    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    CORE::CString::StringVector add;
    CORE::CString::StringVector remove;
    GetStringListArgument( arguments, "add", add );
    GetStringListArgument( arguments, "remove", remove );
    if ( add.empty() && remove.empty() )
    {
        m_context.SetError( result, "invalid-arguments", "Give tags to add or to remove", false );
        return false;
    }
    CAssetRecord asset;
    const TAssetStoreStatus status = m_context.GetService().GetAsset( assetId, asset );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no asset " + assetId + " in the store", GUCEF_NULL );
        return false;
    }
    const CORE::CString::StringSet before = TagsOf( asset );
    CORE::CString::StringSet after( before );
    CORE::CString::StringSet added;
    CORE::CString problem;
    for ( size_t r=0; r<remove.size(); ++r )
    {
        CORE::CString tag;
        if ( !CAssetCatalogueCuration::NormalizeTag( remove[ r ], tag, problem ) )
        {
            m_context.SetError( result, "invalid-arguments", "The tags are refused: " + problem, false );
            return false;
        }
        after.erase( tag );
    }
    for ( size_t a=0; a<add.size(); ++a )
    {
        CORE::CString tag;
        if ( !CAssetCatalogueCuration::NormalizeTag( add[ a ], tag, problem ) )
        {
            m_context.SetError( result, "invalid-arguments", "The tags are refused: " + problem, false );
            return false;
        }
        for ( size_t r=0; r<remove.size(); ++r )
        {
            if ( remove[ r ].Trim( true ).Trim( false ) == tag )
            {
                m_context.SetError( result, "invalid-arguments", "The tag " + tag + " is both added and removed", false );
                return false;
            }
        }
        after.insert( tag );
    }
    if ( after.size() > CAssetCatalogueCuration::MaxTagsPerAsset )
    {
        m_context.SetError( result, "invalid-arguments", "An asset has at most " + CORE::ToString( CAssetCatalogueCuration::MaxTagsPerAsset ) + " tags", false );
        return false;
    }
    document.SetAttribute( "storeAssetId", assetId );
    SetList( document, "before", before );
    SetList( document, "after", after );
    document.SetAttribute( "changes", before != after );
    what = "Change the tags of asset " + assetId + " (" + asset.m_name.SubstrToIndex( 60, true ) + ")?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::PreviewPackRemoval( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
    const bool deleteFiles = GetBoolArgument( arguments, "deleteFiles", false );
    CAssetPackRecord pack;
    const TAssetStoreStatus status = m_context.GetService().GetPack( packId, pack );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no pack " + packId + " in the store", GUCEF_NULL );
        return false;
    }
    document.SetAttribute( "storePackId", packId );
    document.AddChild( MakeUntrusted( "store-title", pack.m_title ) )->SetName( "title" );
    document.SetAttribute( "store", pack.m_sourceId );
    document.SetAttribute( "assetCount", pack.m_assetCount );
    document.SetAttribute( "fileCount", pack.m_fileCount );
    document.SetAttribute( "sizeBytes", pack.m_sizeBytes );
    document.SetAttribute( "deleteFiles", deleteFiles );
    document.SetAttribute( "removes", deleteFiles ? CORE::CString( "the rows of the catalogue, the files of the pack and every revision of its assets" )
                                                  : CORE::CString( "the rows of the catalogue (the files stay where they are; revisions are no longer listed)" ) );

    // the revisions of its assets: what a deletion of the files takes with it
    CAssetServiceInfo info;
    CORE::CString refusal;
    if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetServiceInfo( info ) && info.CanUseRevisionOperation( CAssetServiceOperations::GetAssetRevisions, refusal ) )
    {
        CAssetRecordPage assets;
        if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetAssets( packId, CORE::CString::Empty, MaxAssetsCounted, assets ) )
        {
            UInt32 adjusted = 0;
            UInt64 revisions = 0;
            UInt64 storedBytes = 0;
            for ( size_t a=0; a<assets.entries.size(); ++a )
            {
                CAssetServiceDocument history;
                if ( ASSETSTORE_STATUS_OK != m_context.GetService().GetAssetRevisions( assets.entries[ a ].m_assetId, 0, 1, history ) )
                    continue;
                const UInt64 total = history.document.GetAttributeValueOrChildValueByName( "total" ).AsUInt64( 0, true );
                if ( total > 0 )
                    ++adjusted;
                revisions += total;
                const UInt64 bytes = history.document.GetAttributeValueOrChildValueByName( "packStoredBytes" ).AsUInt64( 0, true );
                if ( bytes > storedBytes )
                    storedBytes = bytes;
            }
            CORE::CDataNode* node = document.AddChild( "revisions", GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "assetsWithRevisions", adjusted );
            node->SetAttribute( "revisions", revisions );
            node->SetAttribute( "storedBytes", storedBytes );
            node->SetAttribute( "assetsCounted", (UInt32) assets.entries.size() );
            node->SetAttribute( "assetsTotal", assets.total );
        }
    }
    what = "Remove pack " + packId + " (" + pack.m_title.SubstrToIndex( 60, true ) + ", " + CORE::ToString( pack.m_assetCount ) + " assets) from the catalogue" +
           ( deleteFiles ? CORE::CString( " and delete its files and revisions" ) : CORE::CString::Empty ) + "?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::PreviewRelocation( const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString locationId = GetStringArgument( arguments, "locationId" );
    const CORE::CString newRoot = GetStringArgument( arguments, "newRoot" );
    CORE::CString problem;
    if ( !IsSafeRoot( newRoot, problem ) )
    {
        m_context.SetError( result, "path-refused", "The root is refused: " + problem, false );
        return false;
    }
    CAssetLocationPage locations;
    const TAssetStoreStatus status = m_context.GetService().GetLocations( locations );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, CORE::CString::Empty, GUCEF_NULL );
        return false;
    }
    const CAssetLocationInfo* found = GUCEF_NULL;
    for ( size_t l=0; l<locations.entries.size(); ++l )
        if ( locations.entries[ l ].location.locationId == locationId )
            found = &locations.entries[ l ];
    if ( GUCEF_NULL == found )
    {
        m_context.SetError( result, "not-found", "There is no storage location " + locationId + " (store_locations)", false );
        return false;
    }
    document.SetAttribute( "locationId", locationId );
    document.SetAttribute( "name", found->location.name );
    document.SetAttribute( "online", found->online );
    document.SetAttribute( "currentRoot", CORE::CRedactor::ForUrl().RedactUrl( found->location.vfsRoot ) );
    document.SetAttribute( "newRoot", CORE::CRedactor::ForUrl().RedactUrl( newRoot ) );
    what = "Point the storage location " + locationId + " at " + CORE::CRedactor::ForUrl().RedactUrl( newRoot ) + "?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::PreviewHarvestDecision( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, CORE::CDataNode& document,
                                                  CORE::CString& what, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetPipelineRequest request;
    BuildHarvestRequest( principal, arguments, false, request );
    CAssetServiceDocument answer;
    const TAssetStoreStatus status = m_context.GetService().RunPipelineQuery( request, answer );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, answer.message, &answer.document );
        return false;
    }
    CORE::CDataNode* preview = document.AddChild( "preview", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode::TAttributeMap::const_iterator a = answer.document.AttributeBegin();
    while ( a != answer.document.AttributeEnd() )
    {
        preview->SetAttribute( (*a).first, (*a).second );
        ++a;
    }
    SetTextOrNull( document, "message", m_context.GetRedaction().ForResult( answer.message ).SubstrToIndex( 400, true ) );
    document.SetAttribute( "candidateId", GetStringArgument( arguments, "candidateId" ) );
    document.SetAttribute( "decision", GetStringArgument( arguments, "decision" ) );
    what = "Decide " + GetStringArgument( arguments, "decision" ) + " on the clip candidate " + GetStringArgument( arguments, "candidateId" ) + "?";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::Preview( const COM::CMcpPrincipal& principal, const CORE::CDataNode& arguments, CORE::CDataNode& document, CORE::CString& what,
                                   COM::CMcpToolResult& result )
{GUCEF_TRACE;

    if ( "pack_metadata_set" == m_name )
        return PreviewPackMetadata( arguments, document, what, result );
    if ( "asset_tags_set" == m_name )
        return PreviewAssetTags( arguments, document, what, result );
    if ( "pack_remove" == m_name )
        return PreviewPackRemoval( arguments, document, what, result );
    if ( "location_relocate" == m_name )
        return PreviewRelocation( arguments, document, what, result );
    if ( "harvest_decide" == m_name )
        return PreviewHarvestDecision( principal, arguments, document, what, result );
    m_context.SetError( result, "unsupported", "unsupported: the tool " + m_name + " is not a write of the catalogue", false );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueWriteTool::Apply( const COM::CMcpPrincipal& principal, const CORE::CString& commandId, const CORE::CDataNode& arguments,
                                 CORE::CDataNode& document, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CIAssetStoreService& service = m_context.GetService();
    if ( "pack_metadata_set" == m_name )
    {
        const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
        CAssetPackRecord pack;
        TAssetStoreStatus status = service.GetPack( packId, pack );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, "There is no pack " + packId + " in the store", GUCEF_NULL );
            return false;
        }
        if ( HasArgument( arguments, "title" ) )
            pack.m_title = GetStringArgument( arguments, "title" );
        if ( HasArgument( arguments, "description" ) )
            pack.m_description = GetStringArgument( arguments, "description" );
        if ( HasArgument( arguments, "sourceTags" ) )
            GetStringListArgument( arguments, "sourceTags", pack.m_sourceTags );
        const UInt64 expected = arguments.GetAttributeValueOrChildValueByName( "expectedRevision" ).AsUInt64( 0, true );
        CAssetServiceResult outcome;
        status = service.UpdatePackMetadata( commandId, pack, expected, outcome );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            if ( 0 == outcome.message.HasSubstr( "conflict" ) )
                m_context.SetError( result, "conflict", outcome.message, false );
            else
                m_context.SetServiceError( result, status, outcome.message, GUCEF_NULL );
            return false;
        }
        document.SetAttribute( "storePackId", packId );
        document.SetAttribute( "catalogueRevision", outcome.revision );
        SetTextOrNull( document, "target", packId );
        return true;
    }
    if ( "asset_tags_set" == m_name )
    {
        if ( !CheckOperation( CAssetServiceOperations::SetAssetTags, result ) )
            return false;
        const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
        CORE::CString::StringSet add;
        CORE::CString::StringSet remove;
        GetStringSetArgument( arguments, "add", add );
        GetStringSetArgument( arguments, "remove", remove );
        CAssetServiceDocument answer;
        const TAssetStoreStatus status = service.SetAssetTags( commandId, assetId, add, remove, answer );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, answer.message, GUCEF_NULL );
            return false;
        }
        CORE::CString::StringVector tags;
        answer.document.GetValuesOfChildByName( "tags", tags );
        document.SetAttribute( "storeAssetId", assetId );
        document.SetValuesOfChildByName( "tags", tags );
        SetTextOrNull( document, "target", assetId );
        return true;
    }
    if ( "pack_remove" == m_name )
    {
        const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
        const bool deleteFiles = GetBoolArgument( arguments, "deleteFiles", false );
        CAssetServiceResult outcome;
        const TAssetStoreStatus status = service.RemovePack( commandId, packId, deleteFiles, outcome );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, outcome.message, GUCEF_NULL );
            return false;
        }
        document.SetAttribute( "storePackId", packId );
        document.SetAttribute( "filesDeleted", deleteFiles );
        SetTextOrNull( document, "target", packId );
        return true;
    }
    if ( "location_relocate" == m_name )
    {
        const CORE::CString locationId = GetStringArgument( arguments, "locationId" );
        CAssetServiceResult outcome;
        const TAssetStoreStatus status = service.RelocateLocation( commandId, locationId, GetStringArgument( arguments, "newRoot" ), CORE::CString::Empty, outcome );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, outcome.message, GUCEF_NULL );
            return false;
        }
        document.SetAttribute( "locationId", locationId );
        SetTextOrNull( document, "target", locationId );
        return true;
    }
    if ( "harvest_decide" == m_name )
    {
        CAssetPipelineRequest request;
        BuildHarvestRequest( principal, arguments, true, request );
        CAssetServiceDocument answer;
        const TAssetStoreStatus status = service.ApplyPipelineChange( commandId, request, answer );
        if ( ASSETSTORE_STATUS_OK != status )
        {
            m_context.SetServiceError( result, status, answer.message, &answer.document );
            return false;
        }
        CORE::CDataNode::TAttributeMap::const_iterator a = answer.document.AttributeBegin();
        while ( a != answer.document.AttributeEnd() )
        {
            document.SetAttribute( (*a).first, (*a).second );
            ++a;
        }
        SetTextOrNull( document, "message", m_context.GetRedaction().ForResult( answer.message ).SubstrToIndex( 400, true ) );
        SetTextOrNull( document, "target", GetStringArgument( arguments, "candidateId" ) );
        return true;
    }
    m_context.SetError( result, "unsupported", "unsupported: the tool " + m_name + " is not a write of the catalogue", false );
    return false;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetCatalogueWriteTool::Compute( COM::CMcpRequestContext& context      ,
                                   const CORE::CDataNode& arguments      ,
                                   COM::CMcpToolResult& result           ,
                                   COM::CMcpInputRequired& inputRequired ,
                                   SCallState& state                     )
{GUCEF_TRACE;

    const COM::CMcpPrincipal& principal = context.GetPrincipal();
    const bool always = IsAlwaysConfirmed( m_name );
    const bool unattended = m_context.GetExposure().m_unattendedPublish;

    if ( !GetBoolArgument( arguments, "apply", false ) )
    {
        CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
        CORE::CString what;
        if ( !Preview( principal, arguments, document, what, result ) )
            return COM::MCP_EXECUTE_COMPLETE;
        Int64 expires = 0;
        const CORE::CString token = m_context.AddPendingChange( principal.subject, m_name, DigestOfChange( arguments ), CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), expires );
        if ( token.IsNULLOrEmpty() )
        {
            m_context.SetError( result, "failed", "No change token could be made", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        document.SetAttribute( "changeToken", token );
        document.SetAttribute( "expiresUtc", COM::CMcpJobInfo::UnixEpochUtcMsToText( expires ) );
        document.SetAttribute( "written", false );
        if ( GUCEF_NULL == document.GetAttribute( "target" ) )
            SetNull( document, "target" );
        if ( always )
            document.SetAttribute( "confirmation", unattended ? "change-token" : "form" );
        document.SetAttribute( "hint", always ? "Nothing is written yet. Show this to the owner; apply with apply true and this changeToken, with the same arguments; the owner confirms."
                                              : "Nothing is written yet. Show the change to the owner; apply with apply true and this changeToken, with the same arguments." );
        SetStructured( result, document );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    const CORE::CString requestKey = GetStringArgument( arguments, "requestKey" );
    const CORE::CString digest = CAssetToolContext::DigestArguments( arguments );
    if ( !requestKey.IsNULLOrEmpty() )
    {
        CORE::CDataNode outcome;
        const CORE::TCommandIdempotencyLookup found = m_context.FindWrite( principal.subject, m_name, requestKey, digest, outcome );
        if ( CORE::COMMANDIDEMPOTENCY_HIT == found )
        {
            SetStructured( result, outcome );
            result.structuredContent.SetAttribute( "replayed", true );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( CORE::COMMANDIDEMPOTENCY_CONFLICT == found )
        {
            m_context.SetError( result, "invalid-arguments", "The requestKey was used before with other arguments: use a new key", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
    }
    const CORE::CString token = GetStringArgument( arguments, "changeToken" );
    if ( token.IsNULLOrEmpty() )
    {
        m_context.SetError( result, "change-token-invalid", "An apply needs the changeToken of a preview: call without apply first", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    // the text of the confirmation names what changes: from the arguments, with the names the service has for the ids
    CORE::CString what;
    if ( "pack_remove" == m_name )
        what = "Remove pack " + m_context.DescribePackForPerson( GetStringArgument( arguments, "storePackId" ) ) + " from the catalogue" +
               ( GetBoolArgument( arguments, "deleteFiles", false ) ? CORE::CString( " and delete its files and revisions" ) : CORE::CString::Empty ) + "?";
    else
    if ( "location_relocate" == m_name )
        what = "Point the storage location " + GetStringArgument( arguments, "locationId" ) + " at " + CORE::CRedactor::ForUrl().RedactUrl( GetStringArgument( arguments, "newRoot" ) ) + "?";
    else
    if ( "harvest_decide" == m_name )
        what = "Decide " + GetStringArgument( arguments, "decision" ) + " on the clip candidate " + GetStringArgument( arguments, "candidateId" ) + "?";
    else
    if ( "asset_tags_set" == m_name )
        what = "Change the tags of asset " + m_context.DescribeAssetForPerson( GetStringArgument( arguments, "storeAssetId" ) ) + "?";
    else
        what = "Change the metadata of pack " + m_context.DescribePackForPerson( GetStringArgument( arguments, "storePackId" ) ) + "?";

    bool confirmed = false;
    COM::EMcpExecuteResult confirmation = COM::MCP_EXECUTE_COMPLETE;
    if ( always )
    {
        CORE::CString outcome;
        confirmation = CAssetPipelineChangeTool::ConfirmAlways( m_context, context, m_name, what, unattended, result, inputRequired, confirmed, outcome );
        m_context.AddAuditNote( context, "elicitationOutcome", outcome );
    }
    else
    {
        confirmation = CAssetPipelineChangeTool::Confirm( m_context, context, m_name, what, result, inputRequired, confirmed );
    }
    if ( !confirmed )
        return confirmation;
    CORE::CDataNode payload;
    CORE::CString problem;
    if ( !m_context.TakePendingChange( token, principal.subject, m_name, DigestOfChange( arguments ), payload, problem ) )
    {
        m_context.SetError( result, "change-token-invalid", problem, false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CString nextAllowed;
    if ( !m_context.TakeWriteQuota( principal.subject, nextAllowed ) )
    {
        m_context.SetError( result, "busy", "The writes of this hour are used up; the next one is allowed at " + nextAllowed, true );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    m_context.AddAuditNote( context, "changeTokenDigest", CAssetToolContext::Sha256Hex( token ).SubstrToIndex( 16, true ) );
    if ( HasArgument( arguments, "storePackId" ) )
        m_context.AddAuditNote( context, "packIds", GetStringArgument( arguments, "storePackId" ) );

    const CORE::CString commandId = CAssetToolContext::MakeCommandId( principal.subject, m_name, requestKey );
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    if ( !Apply( principal, commandId, arguments, document, result ) )
        return COM::MCP_EXECUTE_COMPLETE;
    document.SetAttribute( "written", true );
    SetNull( document, "changeToken" );
    if ( GUCEF_NULL == document.GetAttribute( "target" ) )
        SetNull( document, "target" );
    SetStructured( result, document );
    if ( !requestKey.IsNULLOrEmpty() )
        m_context.StoreWrite( principal.subject, m_name, requestKey, digest, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
