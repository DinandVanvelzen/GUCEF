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

#include "gucefASSETSTORE_CAssetRecord.h"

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

CAssetRecord::CAssetRecord( void )
    : CORE::CIDataNodeSerializable()
    , m_assetId()
    , m_packId()
    , m_kind()
    , m_name()
    , m_originalPath()
    , m_convertedPath()
    , m_sourceFormat()
    , m_convertedFormat()
    , m_sizeBytes( 0 )
    , m_digest()
    , m_categoryId()
    , m_files()
    , m_keywords()
    , m_model()
    , m_texture()
    , m_material()
    , m_animation()
    , m_audio()
    , m_analysed( false )
    , m_analyzers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRecord::~CAssetRecord()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetRecord::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "assetId", m_assetId );
    success = domRootNode.SetAttribute( "packId", m_packId ) && success;
    success = domRootNode.SetAttribute( "kind", m_kind ) && success;
    success = domRootNode.SetAttribute( "name", m_name ) && success;
    success = domRootNode.SetAttribute( "originalPath", m_originalPath ) && success;
    success = domRootNode.SetAttribute( "convertedPath", m_convertedPath ) && success;
    success = domRootNode.SetAttribute( "sourceFormat", m_sourceFormat ) && success;
    success = domRootNode.SetAttribute( "convertedFormat", m_convertedFormat ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", m_sizeBytes ) && success;
    success = domRootNode.SetAttribute( "digest", m_digest ) && success;
    success = domRootNode.SetAttribute( "categoryId", m_categoryId ) && success;
    success = domRootNode.SetAttribute( "analysed", m_analysed ) && success;
    success = domRootNode.SetValuesOfChildByName( "analyzers", m_analyzers ) && success;

    CORE::CDataNode* filesNode = domRootNode.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != filesNode && i<m_files.size(); ++i )
        success = m_files[ i ].Serialize( *filesNode->AddChild( "file", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    CORE::CDataNode* keywordsNode = domRootNode.AddChild( "keywords", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; GUCEF_NULL != keywordsNode && i<m_keywords.size(); ++i )
        success = m_keywords[ i ].Serialize( *keywordsNode->AddChild( "keyword", GUCEF_DATATYPE_OBJECT ), settings ) && success;

    if ( m_model.isSet )
        success = m_model.Serialize( *domRootNode.AddChild( "model", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    if ( m_texture.isSet )
        success = m_texture.Serialize( *domRootNode.AddChild( "texture", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    if ( m_material.isSet )
        success = m_material.Serialize( *domRootNode.AddChild( "material", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    if ( m_animation.isSet )
        success = m_animation.Serialize( *domRootNode.AddChild( "animation", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    if ( m_audio.isSet )
        success = m_audio.Serialize( *domRootNode.AddChild( "audio", GUCEF_DATATYPE_OBJECT ), settings ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRecord::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    *this = CAssetRecord();
    m_assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString();
    m_packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString();
    m_kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString();
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString();
    m_originalPath = domRootNode.GetAttributeValueOrChildValueByName( "originalPath" ).AsString();
    m_convertedPath = domRootNode.GetAttributeValueOrChildValueByName( "convertedPath" ).AsString();
    m_sourceFormat = domRootNode.GetAttributeValueOrChildValueByName( "sourceFormat" ).AsString();
    m_convertedFormat = domRootNode.GetAttributeValueOrChildValueByName( "convertedFormat" ).AsString();
    m_sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsInt64( 0, true );
    m_digest = domRootNode.GetAttributeValueOrChildValueByName( "digest" ).AsString();
    m_categoryId = domRootNode.GetAttributeValueOrChildValueByName( "categoryId" ).AsString();
    m_analysed = domRootNode.GetAttributeValueOrChildValueByName( "analysed" ).AsBool( false, true );
    domRootNode.GetValuesOfChildByName( "analyzers", m_analyzers );

    const CORE::CDataNode* filesNode = domRootNode.FindChild( "files" );
    if ( GUCEF_NULL != filesNode )
    {
        CORE::CDataNode::const_iterator i = filesNode->ConstBegin();
        while ( i != filesNode->ConstEnd() )
        {
            CAssetFileRecord file;
            if ( file.Deserialize( *(*i), settings ) )
                m_files.push_back( file );
            ++i;
        }
    }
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
    const CORE::CDataNode* node = domRootNode.FindChild( "model" );
    if ( GUCEF_NULL != node )
        m_model.Deserialize( *node, settings );
    node = domRootNode.FindChild( "texture" );
    if ( GUCEF_NULL != node )
        m_texture.Deserialize( *node, settings );
    node = domRootNode.FindChild( "material" );
    if ( GUCEF_NULL != node )
        m_material.Deserialize( *node, settings );
    node = domRootNode.FindChild( "animation" );
    if ( GUCEF_NULL != node )
        m_animation.Deserialize( *node, settings );
    node = domRootNode.FindChild( "audio" );
    if ( GUCEF_NULL != node )
        m_audio.Deserialize( *node, settings );
    return !m_assetId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetRecord::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetRecord( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CAssetRecord::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CAssetRecord::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CAssetRecord";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRecord::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetRecord";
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
