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
    , mode( ModePreview )
    , packId()
    , notes()
    , groupId()
    , assets()
    , previewDigest()
    , uploadId()
    , sourceVfsFolder()
    , caller()
    , machine( false )
    , authorDevice()
    , authorClient()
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

    return ModeApply == mode;
}

/*-------------------------------------------------------------------------*/

const CAssetRevision*
CAssetRevisionRequest::FindAsset( const CORE::CString& assetId ) const
{GUCEF_TRACE;

    for ( size_t a=0; a<assets.size(); ++a )
        if ( assets[ a ].assetId == assetId )
            return &assets[ a ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionRequest::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "mode", mode ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "notes", notes ) && success;
    success = domRootNode.SetAttribute( "groupId", groupId ) && success;
    success = domRootNode.SetAttribute( "previewDigest", previewDigest ) && success;
    success = domRootNode.SetAttribute( "uploadId", uploadId ) && success;
    success = domRootNode.SetAttribute( "sourceVfsFolder", sourceVfsFolder ) && success;
    success = domRootNode.SetAttribute( "caller", caller ) && success;
    success = domRootNode.SetAttribute( "machine", machine ) && success;
    success = domRootNode.SetAttribute( "authorDevice", authorDevice ) && success;
    success = domRootNode.SetAttribute( "authorClient", authorClient ) && success;
    CORE::CDataNode* assetsNode = domRootNode.AddChild( "assets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == assetsNode )
        return false;
    for ( size_t a=0; a<assets.size(); ++a )
    {
        CORE::CDataNode* assetNode = assetsNode->AddChild( "asset", GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != assetNode && assets[ a ].Serialize( *assetNode, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionRequest::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetRevisionRequest defaults;
    mode = domRootNode.GetAttributeValueOrChildValueByName( "mode" ).AsString( defaults.mode, true );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( defaults.packId, true );
    notes = domRootNode.GetAttributeValueOrChildValueByName( "notes" ).AsString( defaults.notes, true );
    groupId = domRootNode.GetAttributeValueOrChildValueByName( "groupId" ).AsString( defaults.groupId, true );
    previewDigest = domRootNode.GetAttributeValueOrChildValueByName( "previewDigest" ).AsString( defaults.previewDigest, true );
    uploadId = domRootNode.GetAttributeValueOrChildValueByName( "uploadId" ).AsString( defaults.uploadId, true );
    sourceVfsFolder = domRootNode.GetAttributeValueOrChildValueByName( "sourceVfsFolder" ).AsString( defaults.sourceVfsFolder, true );
    caller = domRootNode.GetAttributeValueOrChildValueByName( "caller" ).AsString( defaults.caller, true );
    machine = domRootNode.GetAttributeValueOrChildValueByName( "machine" ).AsBool( defaults.machine, true );
    authorDevice = domRootNode.GetAttributeValueOrChildValueByName( "authorDevice" ).AsString( defaults.authorDevice, true );
    authorClient = domRootNode.GetAttributeValueOrChildValueByName( "authorClient" ).AsString( defaults.authorClient, true );
    assets.clear();
    const CORE::CDataNode* assetsNode = domRootNode.FindChild( "assets" );
    if ( GUCEF_NULL != assetsNode )
    {
        for ( CORE::CDataNode::const_iterator i = assetsNode->ConstBegin(); i != assetsNode->ConstEnd(); ++i )
        {
            // an item has no revision number of its own: what it reads is kept whatever the revision says
            CAssetRevision item;
            item.Deserialize( *(*i), settings );
            if ( !item.assetId.IsNULLOrEmpty() )
                assets.push_back( item );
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
