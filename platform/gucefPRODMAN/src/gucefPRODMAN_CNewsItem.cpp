/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CNewsItem.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CNewsItem::CNewsItem( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_title()
    , m_body()
    , m_imagePath()
    , m_thumbnailPath()
    , m_priority( 0 )
    , m_startUtc( 0 )
    , m_endUtc( 0 )
    , m_productFilter()
    , m_storeFilter()
    , m_action()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsItem::CNewsItem( const CNewsItem& src )
    : CORE::CIDataNodeSerializable( src )
    , m_id( src.m_id )
    , m_title( src.m_title )
    , m_body( src.m_body )
    , m_imagePath( src.m_imagePath )
    , m_thumbnailPath( src.m_thumbnailPath )
    , m_priority( src.m_priority )
    , m_startUtc( src.m_startUtc )
    , m_endUtc( src.m_endUtc )
    , m_productFilter( src.m_productFilter )
    , m_storeFilter( src.m_storeFilter )
    , m_action( src.m_action )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsItem::~CNewsItem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNewsItem&
CNewsItem::operator=( const CNewsItem& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_id = src.m_id;
        m_title = src.m_title;
        m_body = src.m_body;
        m_imagePath = src.m_imagePath;
        m_thumbnailPath = src.m_thumbnailPath;
        m_priority = src.m_priority;
        m_startUtc = src.m_startUtc;
        m_endUtc = src.m_endUtc;
        m_productFilter = src.m_productFilter;
        m_storeFilter = src.m_storeFilter;
        m_action = src.m_action;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::operator==( const CNewsItem& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id && m_title == other.m_title && m_body == other.m_body && m_imagePath == other.m_imagePath &&
           m_thumbnailPath == other.m_thumbnailPath && m_priority == other.m_priority && m_startUtc == other.m_startUtc &&
           m_endUtc == other.m_endUtc && m_productFilter == other.m_productFilter && m_storeFilter == other.m_storeFilter && m_action == other.m_action;
}

/*-------------------------------------------------------------------------*/

void CNewsItem::SetId( const CORE::CString& id ) {GUCEF_TRACE; m_id = id; }
const CORE::CString& CNewsItem::GetId( void ) const {GUCEF_TRACE; return m_id; }
void CNewsItem::SetTitle( const CLocalizedText& title ) {GUCEF_TRACE; m_title = title; }
const CLocalizedText& CNewsItem::GetTitle( void ) const {GUCEF_TRACE; return m_title; }
void CNewsItem::SetBody( const CLocalizedText& body ) {GUCEF_TRACE; m_body = body; }
const CLocalizedText& CNewsItem::GetBody( void ) const {GUCEF_TRACE; return m_body; }
void CNewsItem::SetImagePath( const CORE::CString& imagePath ) {GUCEF_TRACE; m_imagePath = imagePath; }
const CORE::CString& CNewsItem::GetImagePath( void ) const {GUCEF_TRACE; return m_imagePath; }
void CNewsItem::SetThumbnailPath( const CORE::CString& thumbnailPath ) {GUCEF_TRACE; m_thumbnailPath = thumbnailPath; }
const CORE::CString& CNewsItem::GetThumbnailPath( void ) const {GUCEF_TRACE; return m_thumbnailPath; }
void CNewsItem::SetPriority( UInt32 priority ) {GUCEF_TRACE; m_priority = priority; }
UInt32 CNewsItem::GetPriority( void ) const {GUCEF_TRACE; return m_priority; }
void CNewsItem::SetStartUtc( UInt64 startUtc ) {GUCEF_TRACE; m_startUtc = startUtc; }
UInt64 CNewsItem::GetStartUtc( void ) const {GUCEF_TRACE; return m_startUtc; }
void CNewsItem::SetEndUtc( UInt64 endUtc ) {GUCEF_TRACE; m_endUtc = endUtc; }
UInt64 CNewsItem::GetEndUtc( void ) const {GUCEF_TRACE; return m_endUtc; }
void CNewsItem::SetProductFilter( const CORE::CString::StringVector& products ) {GUCEF_TRACE; m_productFilter = products; }
const CORE::CString::StringVector& CNewsItem::GetProductFilter( void ) const {GUCEF_TRACE; return m_productFilter; }
void CNewsItem::SetStoreFilter( const CORE::CString::StringVector& stores ) {GUCEF_TRACE; m_storeFilter = stores; }
const CORE::CString::StringVector& CNewsItem::GetStoreFilter( void ) const {GUCEF_TRACE; return m_storeFilter; }
void CNewsItem::SetAction( const CNewsAction& action ) {GUCEF_TRACE; m_action = action; }
const CNewsAction& CNewsItem::GetAction( void ) const {GUCEF_TRACE; return m_action; }

/*-------------------------------------------------------------------------*/

bool
CNewsItem::IsActiveAt( UInt64 utcMs ) const
{GUCEF_TRACE;

    return utcMs >= m_startUtc && ( 0 == m_endUtc || utcMs < m_endUtc );
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::IsForProduct( const CORE::CString& productId ) const
{GUCEF_TRACE;

    return m_productFilter.empty() || productId.IsNULLOrEmpty() || CProductDocumentRules::Contains( m_productFilter, productId );
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::IsForStore( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    return m_storeFilter.empty() || CProductDocumentRules::Contains( m_storeFilter, storeId );
}

/*-------------------------------------------------------------------------*/

void
CNewsItem::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    const CORE::CString at = where + ( m_id.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + m_id + ")" );
    if ( !CProductDocumentRules::IsIdentifier( m_id ) )
        CProductDocumentRules::AddProblem( problems, at, "the news item id \"" + m_id + "\" is not an identifier" );
    if ( m_title.IsEmpty() )
        CProductDocumentRules::AddProblem( problems, at, "the news item has no title" );
    m_title.Validate( at + " title", CProductDocumentRules::MaxTextBytes, false, problems );
    m_body.Validate( at + " body", CProductDocumentRules::MaxDescriptionBytes, true, problems );
    if ( !CProductDocumentRules::IsRelativePath( m_imagePath, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the image path is not a relative path" );
    if ( !CProductDocumentRules::IsRelativePath( m_thumbnailPath, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the thumbnail path is not a relative path" );
    if ( 0 != m_endUtc && m_endUtc <= m_startUtc )
        CProductDocumentRules::AddProblem( problems, at, "the window of time ends before it starts" );
    if ( m_productFilter.size() > CProductDocumentRules::MaxFiltersPerItem || !CProductDocumentRules::IsIdentifierList( m_productFilter, CProductDocumentRules::MaxFiltersPerItem ) )
        CProductDocumentRules::AddProblem( problems, at, "the product filter is not a list of product ids without repeats" );
    if ( m_storeFilter.size() > CProductDocumentRules::MaxFiltersPerItem || !CProductDocumentRules::IsIdentifierList( m_storeFilter, CProductDocumentRules::MaxFiltersPerItem ) )
        CProductDocumentRules::AddProblem( problems, at, "the store filter is not a list of store ids without repeats" );
    m_action.Validate( at, problems );
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::ReadText( const CORE::CDataNode& node, const CORE::CString& name, const CORE::CDataNodeSerializableSettings& settings, CLocalizedText& text )
{GUCEF_TRACE;

    const CORE::CDataNode* textNode = node.FindChild( name );
    if ( GUCEF_NULL != textNode )
        return text.Deserialize( *textNode, settings );
    // a plain text is the attribute of the item
    text = CLocalizedText( PATCHER::CReleaseDocumentRules::ReadString( node, name ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::Serialize( CORE::CDataNode& domRootNode                        ,
                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    CORE::CDataNode* titleNode = domRootNode.AddChild( "title", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == titleNode || !m_title.Serialize( *titleNode, settings ) )
        return false;
    CORE::CDataNode* bodyNode = domRootNode.AddChild( "body", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == bodyNode || !m_body.Serialize( *bodyNode, settings ) )
        return false;
    if ( !m_imagePath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "image", m_imagePath );
    if ( !m_thumbnailPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "thumbnail", m_thumbnailPath );
    domRootNode.SetAttribute( "priority", m_priority );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "startUtc", m_startUtc );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "endUtc", m_endUtc );
    if ( !CProductDocumentRules::WriteList( domRootNode, "products", m_productFilter ) || !CProductDocumentRules::WriteList( domRootNode, "stores", m_storeFilter ) )
        return false;
    CORE::CDataNode* actionNode = domRootNode.AddChild( "action", GUCEF_DATATYPE_OBJECT );
    return GUCEF_NULL != actionNode && m_action.Serialize( *actionNode, settings );
}

/*-------------------------------------------------------------------------*/

bool
CNewsItem::Deserialize( const CORE::CDataNode& domRootNode                  ,
                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CNewsItem item;
    item.m_id = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "id" );
    if ( !ReadText( domRootNode, "title", settings, item.m_title ) || !ReadText( domRootNode, "body", settings, item.m_body ) )
        return false;
    item.m_imagePath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "image" );
    item.m_thumbnailPath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "thumbnail" );
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "priority", 0, 0xFFFFFFFFu, item.m_priority )                    ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "startUtc", false, 0, item.m_startUtc )                          ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "endUtc", false, 0, item.m_endUtc )                              ||
         !CProductDocumentRules::ReadList( domRootNode, "products", CProductDocumentRules::MaxFiltersPerItem, item.m_productFilter ) ||
         !CProductDocumentRules::ReadList( domRootNode, "stores", CProductDocumentRules::MaxFiltersPerItem, item.m_storeFilter )     )
        return false;
    const CORE::CDataNode* actionNode = domRootNode.FindChild( "action" );
    if ( GUCEF_NULL != actionNode && !item.m_action.Deserialize( *actionNode, settings ) )
        return false;
    *this = item;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CNewsItem::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CNewsItem( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNewsItem::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CNewsItem";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
