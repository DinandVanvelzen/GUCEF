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

#include "gucefASSETSTORE_CAssetSearchQuery.h"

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

const Int64 CAssetSearchQuery::MaxFilePageSize = 1000;
const Int64 CAssetSearchQuery::MaxFileResultWindow = 100000;

/*-------------------------------------------------------------------------*/

CAssetSearchQuery::CAssetSearchQuery( void )
    : CORE::CIDataNodeSerializable()
    , m_text()
    , m_prefixLastWord( false )
    , m_kinds()
    , m_categories()
    , m_themes()
    , m_artStyles()
    , m_sources()
    , m_sellers()
    , m_licenceClasses()
    , m_requireLicenceRestrictions()
    , m_excludeLicenceRestrictions()
    , m_formats()
    , m_packFormatsOnly()
    , m_minAssetBytes( -1 )
    , m_maxAssetBytes( -1 )
    , m_minPackBytes( -1 )
    , m_maxPackBytes( -1 )
    , m_minTriangles( -1 )
    , m_maxTriangles( -1 )
    , m_minVertices( -1 )
    , m_maxVertices( -1 )
    , m_minTextureResolution( -1 )
    , m_maxTextureResolution( -1 )
    , m_minAnimationSeconds( -1.0 )
    , m_maxAnimationSeconds( -1.0 )
    , m_rigged( -1 )
    , m_animated( -1 )
    , m_hasLods( -1 )
    , m_hasCollision( -1 )
    , m_pbrRoles()
    , m_packStates()
    , m_unclassified( false )
    , m_packIds()
    , m_sourceItemIds()
    , m_groups()
    , m_subGroups()
    , m_adjusted( -1 )
    , m_needsReview( false )
    , m_filePatterns()
    , m_filePatternsOnPath( false )
    , m_fileExtensions()
    , m_minFileBytes( -1 )
    , m_maxFileBytes( -1 )
    , m_fileRoles()
    , m_fileDigests()
    , m_resultKind( "assets" )
    , m_sort( "relevance" )
    , m_pageIndex( 0 )
    , m_pageSize( 50 )
    , m_withFacets( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSearchQuery::~CAssetSearchQuery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetSearchQuery::Clear( void )
{GUCEF_TRACE;

    *this = CAssetSearchQuery();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchQuery::IsFileSearch( void ) const
{GUCEF_TRACE;

    return m_resultKind.Equals( "files", false );
}

/*-------------------------------------------------------------------------*/

void
CAssetSearchQuery::GetFileFilter( CAssetFileFilter& filter ) const
{GUCEF_TRACE;

    filter = CAssetFileFilter();
    filter.m_namePatterns = m_filePatterns;
    filter.m_patternsOnPath = m_filePatternsOnPath;
    filter.m_extensions = m_fileExtensions;
    filter.m_minSizeBytes = m_minFileBytes;
    filter.m_maxSizeBytes = m_maxFileBytes;
    filter.m_roles = m_fileRoles;
    filter.m_digests = m_fileDigests;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchQuery::Validate( CORE::CString& message ) const
{GUCEF_TRACE;

    message.Clear();
    const bool files = IsFileSearch();
    if ( !files && !m_resultKind.IsNULLOrEmpty() && !m_resultKind.Equals( "assets", false ) && !m_resultKind.Equals( "packs", false ) )
    {
        message = "there is no result kind \"" + m_resultKind.SubstrToIndex( 64, true ) + "\"; a search gives \"assets\", \"packs\" or \"files\"";
        return false;
    }
    if ( !files )
    {
        if ( m_filePatterns.empty() && m_fileExtensions.empty() && m_minFileBytes < 0 && m_maxFileBytes < 0 && m_fileRoles.empty() && m_fileDigests.empty() )
            return true;
        message = "the file filters are for a search with the result kind \"files\"";
        return false;
    }
    const CORE::CString order = m_sort.Lowercase();
    if ( !order.IsNULLOrEmpty() && order != "relevance" && order != "name" && order != "path" && order != "size" )
    {
        message = "files are sorted by \"relevance\", \"name\", \"path\" or \"size\"";
        return false;
    }
    const Int64 size = m_pageSize <= 0 ? 50 : ( m_pageSize < MaxFilePageSize ? m_pageSize : MaxFilePageSize );
    if ( m_pageIndex >= MaxFileResultWindow / size )
    {
        message = "a search for files gives the first " + CORE::ToString( MaxFileResultWindow ) + " files; narrow the search to reach the others";
        return false;
    }
    CAssetFileFilter filter;
    GetFileFilter( filter );
    return filter.Validate( message );
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchQuery::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "text", m_text ) && success;
    success = domRootNode.SetAttribute( "prefixLastWord", m_prefixLastWord ) && success;
    success = domRootNode.SetValuesOfChildByName( "kinds", m_kinds ) && success;
    success = domRootNode.SetValuesOfChildByName( "categories", m_categories ) && success;
    success = domRootNode.SetValuesOfChildByName( "themes", m_themes ) && success;
    success = domRootNode.SetValuesOfChildByName( "artStyles", m_artStyles ) && success;
    success = domRootNode.SetValuesOfChildByName( "sources", m_sources ) && success;
    success = domRootNode.SetValuesOfChildByName( "sellers", m_sellers ) && success;
    success = domRootNode.SetValuesOfChildByName( "licenceClasses", m_licenceClasses ) && success;
    success = domRootNode.SetValuesOfChildByName( "requireLicenceRestrictions", m_requireLicenceRestrictions ) && success;
    success = domRootNode.SetValuesOfChildByName( "excludeLicenceRestrictions", m_excludeLicenceRestrictions ) && success;
    success = domRootNode.SetValuesOfChildByName( "formats", m_formats ) && success;
    success = domRootNode.SetValuesOfChildByName( "packFormatsOnly", m_packFormatsOnly ) && success;
    success = domRootNode.SetAttribute( "minAssetBytes", m_minAssetBytes ) && success;
    success = domRootNode.SetAttribute( "maxAssetBytes", m_maxAssetBytes ) && success;
    success = domRootNode.SetAttribute( "minPackBytes", m_minPackBytes ) && success;
    success = domRootNode.SetAttribute( "maxPackBytes", m_maxPackBytes ) && success;
    success = domRootNode.SetAttribute( "minTriangles", m_minTriangles ) && success;
    success = domRootNode.SetAttribute( "maxTriangles", m_maxTriangles ) && success;
    success = domRootNode.SetAttribute( "minVertices", m_minVertices ) && success;
    success = domRootNode.SetAttribute( "maxVertices", m_maxVertices ) && success;
    success = domRootNode.SetAttribute( "minTextureResolution", m_minTextureResolution ) && success;
    success = domRootNode.SetAttribute( "maxTextureResolution", m_maxTextureResolution ) && success;
    success = domRootNode.SetAttribute( "minAnimationSeconds", CORE::CVariant( m_minAnimationSeconds ) ) && success;
    success = domRootNode.SetAttribute( "maxAnimationSeconds", CORE::CVariant( m_maxAnimationSeconds ) ) && success;
    success = domRootNode.SetAttribute( "rigged", m_rigged ) && success;
    success = domRootNode.SetAttribute( "animated", m_animated ) && success;
    success = domRootNode.SetAttribute( "hasLods", m_hasLods ) && success;
    success = domRootNode.SetAttribute( "hasCollision", m_hasCollision ) && success;
    success = domRootNode.SetValuesOfChildByName( "pbrRoles", m_pbrRoles ) && success;
    success = domRootNode.SetValuesOfChildByName( "packStates", m_packStates ) && success;
    success = domRootNode.SetAttribute( "unclassified", m_unclassified ) && success;
    success = domRootNode.SetValuesOfChildByName( "packIds", m_packIds ) && success;
    if ( !m_sourceItemIds.empty() )
        success = domRootNode.SetValuesOfChildByName( "sourceItemIds", m_sourceItemIds ) && success;
    success = domRootNode.SetValuesOfChildByName( "groups", m_groups ) && success;
    success = domRootNode.SetValuesOfChildByName( "subGroups", m_subGroups ) && success;
    if ( m_adjusted >= 0 )
        success = domRootNode.SetAttribute( "adjusted", m_adjusted ) && success;
    if ( m_needsReview )
        success = domRootNode.SetAttribute( "needsReview", m_needsReview ) && success;
    // the file members only when set, so the form of a query without them is the one an older reader knows
    if ( !m_filePatterns.empty() )
        success = domRootNode.SetValuesOfChildByName( "filePatterns", m_filePatterns ) && success;
    if ( m_filePatternsOnPath )
        success = domRootNode.SetAttribute( "filePatternsOnPath", m_filePatternsOnPath ) && success;
    if ( !m_fileExtensions.empty() )
        success = domRootNode.SetValuesOfChildByName( "fileExtensions", m_fileExtensions ) && success;
    if ( m_minFileBytes >= 0 )
        success = domRootNode.SetAttribute( "minFileBytes", m_minFileBytes ) && success;
    if ( m_maxFileBytes >= 0 )
        success = domRootNode.SetAttribute( "maxFileBytes", m_maxFileBytes ) && success;
    if ( !m_fileRoles.empty() )
        success = domRootNode.SetValuesOfChildByName( "fileRoles", m_fileRoles ) && success;
    if ( !m_fileDigests.empty() )
        success = domRootNode.SetValuesOfChildByName( "fileDigests", m_fileDigests ) && success;
    success = domRootNode.SetAttribute( "resultKind", m_resultKind ) && success;
    success = domRootNode.SetAttribute( "sort", m_sort ) && success;
    success = domRootNode.SetAttribute( "pageIndex", m_pageIndex ) && success;
    success = domRootNode.SetAttribute( "pageSize", m_pageSize ) && success;
    success = domRootNode.SetAttribute( "withFacets", m_withFacets ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchQuery::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetSearchQuery defaults;
    m_text = domRootNode.GetAttributeValueOrChildValueByName( "text" ).AsString( defaults.m_text );
    m_prefixLastWord = domRootNode.GetAttributeValueOrChildValueByName( "prefixLastWord" ).AsBool( defaults.m_prefixLastWord, true );
    m_kinds.clear();
    domRootNode.GetValuesOfChildByName( "kinds", m_kinds );
    m_categories.clear();
    domRootNode.GetValuesOfChildByName( "categories", m_categories );
    m_themes.clear();
    domRootNode.GetValuesOfChildByName( "themes", m_themes );
    m_artStyles.clear();
    domRootNode.GetValuesOfChildByName( "artStyles", m_artStyles );
    m_sources.clear();
    domRootNode.GetValuesOfChildByName( "sources", m_sources );
    m_sellers.clear();
    domRootNode.GetValuesOfChildByName( "sellers", m_sellers );
    m_licenceClasses.clear();
    domRootNode.GetValuesOfChildByName( "licenceClasses", m_licenceClasses );
    m_requireLicenceRestrictions.clear();
    domRootNode.GetValuesOfChildByName( "requireLicenceRestrictions", m_requireLicenceRestrictions );
    m_excludeLicenceRestrictions.clear();
    domRootNode.GetValuesOfChildByName( "excludeLicenceRestrictions", m_excludeLicenceRestrictions );
    m_formats.clear();
    domRootNode.GetValuesOfChildByName( "formats", m_formats );
    m_packFormatsOnly.clear();
    domRootNode.GetValuesOfChildByName( "packFormatsOnly", m_packFormatsOnly );
    m_minAssetBytes = domRootNode.GetAttributeValueOrChildValueByName( "minAssetBytes" ).AsInt64( defaults.m_minAssetBytes, true );
    m_maxAssetBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxAssetBytes" ).AsInt64( defaults.m_maxAssetBytes, true );
    m_minPackBytes = domRootNode.GetAttributeValueOrChildValueByName( "minPackBytes" ).AsInt64( defaults.m_minPackBytes, true );
    m_maxPackBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxPackBytes" ).AsInt64( defaults.m_maxPackBytes, true );
    m_minTriangles = domRootNode.GetAttributeValueOrChildValueByName( "minTriangles" ).AsInt64( defaults.m_minTriangles, true );
    m_maxTriangles = domRootNode.GetAttributeValueOrChildValueByName( "maxTriangles" ).AsInt64( defaults.m_maxTriangles, true );
    m_minVertices = domRootNode.GetAttributeValueOrChildValueByName( "minVertices" ).AsInt64( defaults.m_minVertices, true );
    m_maxVertices = domRootNode.GetAttributeValueOrChildValueByName( "maxVertices" ).AsInt64( defaults.m_maxVertices, true );
    m_minTextureResolution = domRootNode.GetAttributeValueOrChildValueByName( "minTextureResolution" ).AsInt64( defaults.m_minTextureResolution, true );
    m_maxTextureResolution = domRootNode.GetAttributeValueOrChildValueByName( "maxTextureResolution" ).AsInt64( defaults.m_maxTextureResolution, true );
    m_minAnimationSeconds = domRootNode.GetAttributeValueOrChildValueByName( "minAnimationSeconds" ).AsFloat64( defaults.m_minAnimationSeconds, true );
    m_maxAnimationSeconds = domRootNode.GetAttributeValueOrChildValueByName( "maxAnimationSeconds" ).AsFloat64( defaults.m_maxAnimationSeconds, true );
    m_rigged = domRootNode.GetAttributeValueOrChildValueByName( "rigged" ).AsInt64( defaults.m_rigged, true );
    m_animated = domRootNode.GetAttributeValueOrChildValueByName( "animated" ).AsInt64( defaults.m_animated, true );
    m_hasLods = domRootNode.GetAttributeValueOrChildValueByName( "hasLods" ).AsInt64( defaults.m_hasLods, true );
    m_hasCollision = domRootNode.GetAttributeValueOrChildValueByName( "hasCollision" ).AsInt64( defaults.m_hasCollision, true );
    m_pbrRoles.clear();
    domRootNode.GetValuesOfChildByName( "pbrRoles", m_pbrRoles );
    m_packStates.clear();
    domRootNode.GetValuesOfChildByName( "packStates", m_packStates );
    m_unclassified = domRootNode.GetAttributeValueOrChildValueByName( "unclassified" ).AsBool( defaults.m_unclassified, true );
    m_packIds.clear();
    domRootNode.GetValuesOfChildByName( "packIds", m_packIds );
    m_sourceItemIds.clear();
    domRootNode.GetValuesOfChildByName( "sourceItemIds", m_sourceItemIds );
    m_groups.clear();
    domRootNode.GetValuesOfChildByName( "groups", m_groups );
    m_subGroups.clear();
    domRootNode.GetValuesOfChildByName( "subGroups", m_subGroups );
    m_adjusted = domRootNode.GetAttributeValueOrChildValueByName( "adjusted" ).AsInt64( defaults.m_adjusted, true );
    m_needsReview = domRootNode.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( defaults.m_needsReview, true );
    m_filePatterns.clear();
    domRootNode.GetValuesOfChildByName( "filePatterns", m_filePatterns );
    m_filePatternsOnPath = domRootNode.GetAttributeValueOrChildValueByName( "filePatternsOnPath" ).AsBool( defaults.m_filePatternsOnPath, true );
    m_fileExtensions.clear();
    domRootNode.GetValuesOfChildByName( "fileExtensions", m_fileExtensions );
    m_minFileBytes = domRootNode.GetAttributeValueOrChildValueByName( "minFileBytes" ).AsInt64( defaults.m_minFileBytes, true );
    m_maxFileBytes = domRootNode.GetAttributeValueOrChildValueByName( "maxFileBytes" ).AsInt64( defaults.m_maxFileBytes, true );
    m_fileRoles.clear();
    domRootNode.GetValuesOfChildByName( "fileRoles", m_fileRoles );
    m_fileDigests.clear();
    domRootNode.GetValuesOfChildByName( "fileDigests", m_fileDigests );
    m_resultKind = domRootNode.GetAttributeValueOrChildValueByName( "resultKind" ).AsString( defaults.m_resultKind );
    m_sort = domRootNode.GetAttributeValueOrChildValueByName( "sort" ).AsString( defaults.m_sort );
    m_pageIndex = domRootNode.GetAttributeValueOrChildValueByName( "pageIndex" ).AsInt64( defaults.m_pageIndex, true );
    m_pageSize = domRootNode.GetAttributeValueOrChildValueByName( "pageSize" ).AsInt64( defaults.m_pageSize, true );
    m_withFacets = domRootNode.GetAttributeValueOrChildValueByName( "withFacets" ).AsBool( defaults.m_withFacets, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetSearchQuery::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetSearchQuery( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetSearchQuery::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetSearchQuery";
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
