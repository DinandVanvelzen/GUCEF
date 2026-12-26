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

#include "gucefASSETSTORE_CAssetRevisionRequest.h"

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

const CORE::CString CAssetRevisionRequest::ModePreview = "preview";
const CORE::CString CAssetRevisionRequest::ModeApply = "apply";

/*-------------------------------------------------------------------------*/

CAssetRevisionRequest::CAssetRevisionRequest( void )
    : CORE::CIDataNodeSerializable()
    , m_mode( ModePreview )
    , m_packId()
    , m_notes()
    , m_groupId()
    , m_assets()
    , m_previewDigest()
    , m_uploadId()
    , m_sourceVfsFolder()
    , m_caller()
    , m_machine( false )
    , m_authorDevice()
    , m_authorClient()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevisionRequest::~CAssetRevisionRequest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionRequest::Clear( void )
{GUCEF_TRACE;

    *this = CAssetRevisionRequest();
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionRequest::IsApply( void ) const
{GUCEF_TRACE;

    return ModeApply == m_mode;
}

/*-------------------------------------------------------------------------*/

const CAssetRevision*
CAssetRevisionRequest::FindAsset( const CORE::CString& assetId ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<m_assets.size(); ++a )
        if ( m_assets[ a ].assetId == assetId )
            return &m_assets[ a ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionRequest::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "mode", m_mode ) && success;
    success = domRootNode.SetAttribute( "packId", m_packId ) && success;
    success = domRootNode.SetAttribute( "notes", m_notes ) && success;
    success = domRootNode.SetAttribute( "groupId", m_groupId ) && success;
    success = domRootNode.SetAttribute( "previewDigest", m_previewDigest ) && success;
    success = domRootNode.SetAttribute( "uploadId", m_uploadId ) && success;
    success = domRootNode.SetAttribute( "sourceVfsFolder", m_sourceVfsFolder ) && success;
    success = domRootNode.SetAttribute( "caller", m_caller ) && success;
    success = domRootNode.SetAttribute( "machine", m_machine ) && success;
    success = domRootNode.SetAttribute( "authorDevice", m_authorDevice ) && success;
    success = domRootNode.SetAttribute( "authorClient", m_authorClient ) && success;
    CORE::CDataNode* assetsNode = domRootNode.AddChild( "assets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == assetsNode )
        return false;
    for ( size_t a=0; a<m_assets.size(); ++a )
    {
        CORE::CDataNode* assetNode = assetsNode->AddChild( "asset", GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != assetNode && m_assets[ a ].Serialize( *assetNode, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionRequest::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetRevisionRequest defaults;
    m_mode = domRootNode.GetAttributeValueOrChildValueByName( "mode" ).AsString( defaults.m_mode, true );
    m_packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( defaults.m_packId, true );
    m_notes = domRootNode.GetAttributeValueOrChildValueByName( "notes" ).AsString( defaults.m_notes, true );
    m_groupId = domRootNode.GetAttributeValueOrChildValueByName( "groupId" ).AsString( defaults.m_groupId, true );
    m_previewDigest = domRootNode.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( defaults.m_previewDigest, true );
    m_uploadId = domRootNode.GetAttributeValueOrChildValueByName( "uploadId" ).AsString( defaults.m_uploadId, true );
    m_sourceVfsFolder = domRootNode.GetAttributeValueOrChildValueByName( "sourceVfsFolder" ).AsString( defaults.m_sourceVfsFolder, true );
    m_caller = domRootNode.GetAttributeValueOrChildValueByName( "caller" ).AsString( defaults.m_caller, true );
    m_machine = domRootNode.GetAttributeValueOrChildValueByName( "machine" ).AsBool( defaults.m_machine, true );
    m_authorDevice = domRootNode.GetAttributeValueOrChildValueByName( "authorDevice" ).AsString( defaults.m_authorDevice, true );
    m_authorClient = domRootNode.GetAttributeValueOrChildValueByName( "authorClient" ).AsString( defaults.m_authorClient, true );
    m_assets.clear();
    const CORE::CDataNode* assetsNode = domRootNode.FindChild( "assets" );
    if ( GUCEF_NULL != assetsNode )
    {
        for ( CORE::CDataNode::const_iterator i = assetsNode->ConstBegin(); i != assetsNode->ConstEnd(); ++i )
        {
            // an item has no revision number of its own: what it reads is kept whatever the revision says
            CAssetRevision item;
            item.Deserialize( *(*i), settings );
            if ( !item.assetId.IsNULLOrEmpty() )
                m_assets.push_back( item );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetRevisionRequest::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetRevisionRequest( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRevisionRequest::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetRevisionRequest";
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
