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

#include "gucefASSETSTORE_CAssetPackRecord.h"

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

CAssetPackRecord::CAssetPackRecord( void )
    : CORE::CIDataNodeSerializable()
    , m_packId()
    , m_sourceId()
    , m_sourceItemId()
    , m_sourceVersion()
    , m_sourceUrl()
    , m_title()
    , m_seller()
    , m_description()
    , m_sourceCategories()
    , m_sourceTags()
    , m_categories()
    , m_unmappedCategories()
    , m_kinds()
    , m_themes()
    , m_artStyles()
    , m_pbrRoles()
    , m_keywords()
    , m_licence()
    , m_formatsOriginal()
    , m_formatsConverted()
    , m_keep( ASSETKEEP_BOTH )
    , m_locationId()
    , m_rootPath()
    , m_sizeBytes( 0 )
    , m_fileCount( 0 )
    , m_assetCount( 0 )
    , m_ingestedAtMs( 0 )
    , m_normalizer()
    , m_analyzers()
    , m_conversion()
    , m_state( ASSETPACK_STATE_STAGED )
    , m_stateReason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPackRecord::~CAssetPackRecord()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetPackRecord::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "packId", m_packId );
    success = domRootNode.SetAttribute( "sourceId", m_sourceId ) && success;
    success = domRootNode.SetAttribute( "sourceItemId", m_sourceItemId ) && success;
    success = domRootNode.SetAttribute( "sourceVersion", m_sourceVersion ) && success;
    success = domRootNode.SetAttribute( "sourceUrl", m_sourceUrl ) && success;
    success = domRootNode.SetAttribute( "title", m_title ) && success;
    success = domRootNode.SetAttribute( "seller", m_seller ) && success;
    success = domRootNode.SetAttribute( "description", m_description ) && success;
    success = domRootNode.SetValuesOfChildByName( "sourceCategories", m_sourceCategories ) && success;
    success = domRootNode.SetValuesOfChildByName( "sourceTags", m_sourceTags ) && success;
    success = domRootNode.SetValuesOfChildByName( "categories", m_categories ) && success;
    success = domRootNode.SetValuesOfChildByName( "unmappedCategories", m_unmappedCategories ) && success;
    success = domRootNode.SetValuesOfChildByName( "kinds", m_kinds ) && success;
    success = domRootNode.SetValuesOfChildByName( "themes", m_themes ) && success;
    success = domRootNode.SetValuesOfChildByName( "artStyles", m_artStyles ) && success;
    success = domRootNode.SetValuesOfChildByName( "pbrRoles", m_pbrRoles ) && success;
    CORE::CDataNode* keywordsNode = domRootNode.AddChild( "keywords", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != keywordsNode && i<m_keywords.size(); ++i )
        success = m_keywords[ i ].Serialize( *keywordsNode->AddChild( "keyword", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    success = m_licence.Serialize( *domRootNode.AddChild( "licence", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    success = domRootNode.SetValuesOfChildByName( "formatsOriginal", m_formatsOriginal ) && success;
    success = domRootNode.SetValuesOfChildByName( "formatsConverted", m_formatsConverted ) && success;
    success = domRootNode.SetAttribute( "keep", CORE::CString( AssetKeepPolicyToString( m_keep ) ) ) && success;
    success = domRootNode.SetAttribute( "locationId", m_locationId ) && success;
    success = domRootNode.SetAttribute( "rootPath", m_rootPath ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", m_sizeBytes ) && success;
    success = domRootNode.SetAttribute( "fileCount", m_fileCount ) && success;
    success = domRootNode.SetAttribute( "assetCount", m_assetCount ) && success;
    success = domRootNode.SetAttribute( "ingestedAtMs", m_ingestedAtMs ) && success;
    success = domRootNode.SetAttribute( "normalizer", m_normalizer ) && success;
    success = domRootNode.SetValuesOfChildByName( "analyzers", m_analyzers ) && success;
    success = m_conversion.Serialize( *domRootNode.AddChild( "conversion", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    success = domRootNode.SetAttribute( "state", CORE::CString( AssetPackStateToString( m_state ) ) ) && success;
    success = domRootNode.SetAttribute( "stateReason", m_stateReason ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackRecord::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    *this = CAssetPackRecord();
    m_packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString();
    m_sourceId = domRootNode.GetAttributeValueOrChildValueByName( "sourceId" ).AsString();
    m_sourceItemId = domRootNode.GetAttributeValueOrChildValueByName( "sourceItemId" ).AsString();
    m_sourceVersion = domRootNode.GetAttributeValueOrChildValueByName( "sourceVersion" ).AsString();
    m_sourceUrl = domRootNode.GetAttributeValueOrChildValueByName( "sourceUrl" ).AsString();
    m_title = domRootNode.GetAttributeValueOrChildValueByName( "title" ).AsString();
    m_seller = domRootNode.GetAttributeValueOrChildValueByName( "seller" ).AsString();
    m_description = domRootNode.GetAttributeValueOrChildValueByName( "description" ).AsString();
    domRootNode.GetValuesOfChildByName( "sourceCategories", m_sourceCategories );
    domRootNode.GetValuesOfChildByName( "sourceTags", m_sourceTags );
    domRootNode.GetValuesOfChildByName( "categories", m_categories );
    domRootNode.GetValuesOfChildByName( "unmappedCategories", m_unmappedCategories );
    domRootNode.GetValuesOfChildByName( "kinds", m_kinds );
    domRootNode.GetValuesOfChildByName( "themes", m_themes );
    domRootNode.GetValuesOfChildByName( "artStyles", m_artStyles );
    domRootNode.GetValuesOfChildByName( "pbrRoles", m_pbrRoles );
    const CORE::CDataNode* keywordsNode = domRootNode.FindChild( "keywords" );
    if ( GUCEF_NULL != keywordsNode )
    {
        CORE::CDataNode::const_iterator i = keywordsNode->ConstBegin();
        while ( i != keywordsNode->ConstEnd() )
        {
            CAssetKeyword keyword;
            if ( keyword.Deserialize( *(*i), settings ) )
                m_keywords.push_back( keyword );
            ++i;
        }
    }
    const CORE::CDataNode* licenceNode = domRootNode.FindChild( "licence" );
    if ( GUCEF_NULL != licenceNode )
        m_licence.Deserialize( *licenceNode, settings );
    domRootNode.GetValuesOfChildByName( "formatsOriginal", m_formatsOriginal );
    domRootNode.GetValuesOfChildByName( "formatsConverted", m_formatsConverted );
    m_keep = AssetKeepPolicyFromString( domRootNode.GetAttributeValueOrChildValueByName( "keep" ).AsString() );
    m_locationId = domRootNode.GetAttributeValueOrChildValueByName( "locationId" ).AsString();
    m_rootPath = domRootNode.GetAttributeValueOrChildValueByName( "rootPath" ).AsString();
    m_sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsInt64( 0, true );
    m_fileCount = domRootNode.GetAttributeValueOrChildValueByName( "fileCount" ).AsInt64( 0, true );
    m_assetCount = domRootNode.GetAttributeValueOrChildValueByName( "assetCount" ).AsInt64( 0, true );
    m_ingestedAtMs = domRootNode.GetAttributeValueOrChildValueByName( "ingestedAtMs" ).AsInt64( 0, true );
    m_normalizer = domRootNode.GetAttributeValueOrChildValueByName( "normalizer" ).AsString();
    domRootNode.GetValuesOfChildByName( "analyzers", m_analyzers );
    const CORE::CDataNode* conversionNode = domRootNode.FindChild( "conversion" );
    if ( GUCEF_NULL != conversionNode )
        m_conversion.Deserialize( *conversionNode, settings );
    m_state = AssetPackStateFromString( domRootNode.GetAttributeValueOrChildValueByName( "state" ).AsString() );
    m_stateReason = domRootNode.GetAttributeValueOrChildValueByName( "stateReason" ).AsString();
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetPackRecord::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetPackRecord( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CAssetPackRecord::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CAssetPackRecord::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CAssetPackRecord";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetPackRecord::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetPackRecord";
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
