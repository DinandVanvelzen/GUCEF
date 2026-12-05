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

#include "gucefPRODMAN_CResolvedNewsItem.h"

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

CResolvedNewsItem::CResolvedNewsItem( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_title()
    , m_body()
    , m_imagePath()
    , m_priority( 0 )
    , m_startUtc( 0 )
    , m_endUtc( 0 )
    , m_actionKind()
    , m_actionTarget()
    , m_actionStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CResolvedNewsItem::CResolvedNewsItem( const CResolvedNewsItem& src )
    : CORE::CIDataNodeSerializable( src )
    , m_id( src.m_id )
    , m_title( src.m_title )
    , m_body( src.m_body )
    , m_imagePath( src.m_imagePath )
    , m_priority( src.m_priority )
    , m_startUtc( src.m_startUtc )
    , m_endUtc( src.m_endUtc )
    , m_actionKind( src.m_actionKind )
    , m_actionTarget( src.m_actionTarget )
    , m_actionStore( src.m_actionStore )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CResolvedNewsItem::~CResolvedNewsItem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CResolvedNewsItem&
CResolvedNewsItem::operator=( const CResolvedNewsItem& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_id = src.m_id;
        m_title = src.m_title;
        m_body = src.m_body;
        m_imagePath = src.m_imagePath;
        m_priority = src.m_priority;
        m_startUtc = src.m_startUtc;
        m_endUtc = src.m_endUtc;
        m_actionKind = src.m_actionKind;
        m_actionTarget = src.m_actionTarget;
        m_actionStore = src.m_actionStore;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CResolvedNewsItem::operator==( const CResolvedNewsItem& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id &&
           m_title == other.m_title &&
           m_body == other.m_body &&
           m_imagePath == other.m_imagePath &&
           m_priority == other.m_priority &&
           m_startUtc == other.m_startUtc &&
           m_endUtc == other.m_endUtc &&
           m_actionKind == other.m_actionKind &&
           m_actionTarget == other.m_actionTarget &&
           m_actionStore == other.m_actionStore;
}

/*-------------------------------------------------------------------------*/

bool
CResolvedNewsItem::operator!=( const CResolvedNewsItem& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetId( const CORE::CString& value )
{GUCEF_TRACE;

    m_id = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetTitle( const CORE::CString& value )
{GUCEF_TRACE;

    m_title = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetTitle( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetBody( const CORE::CString& value )
{GUCEF_TRACE;

    m_body = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetBody( void ) const
{GUCEF_TRACE;

    return m_body;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetImagePath( const CORE::CString& value )
{GUCEF_TRACE;

    m_imagePath = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetImagePath( void ) const
{GUCEF_TRACE;

    return m_imagePath;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetPriority( UInt32 value )
{GUCEF_TRACE;

    m_priority = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CResolvedNewsItem::GetPriority( void ) const
{GUCEF_TRACE;

    return m_priority;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetStartUtc( UInt64 value )
{GUCEF_TRACE;

    m_startUtc = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CResolvedNewsItem::GetStartUtc( void ) const
{GUCEF_TRACE;

    return m_startUtc;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetEndUtc( UInt64 value )
{GUCEF_TRACE;

    m_endUtc = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CResolvedNewsItem::GetEndUtc( void ) const
{GUCEF_TRACE;

    return m_endUtc;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetActionKind( const CORE::CString& value )
{GUCEF_TRACE;

    m_actionKind = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetActionKind( void ) const
{GUCEF_TRACE;

    return m_actionKind;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetActionTarget( const CORE::CString& value )
{GUCEF_TRACE;

    m_actionTarget = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetActionTarget( void ) const
{GUCEF_TRACE;

    return m_actionTarget;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::SetActionStore( const CORE::CString& value )
{GUCEF_TRACE;

    m_actionStore = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetActionStore( void ) const
{GUCEF_TRACE;

    return m_actionStore;
}

/*-------------------------------------------------------------------------*/

void
CResolvedNewsItem::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_id ) )
        CProductDocumentRules::AddProblem( problems, where, "the news item id \"" + m_id + "\" is not an identifier" );
}

/*-------------------------------------------------------------------------*/

bool
CResolvedNewsItem::Serialize( CORE::CDataNode& domRootNode                        ,
                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_id.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "id", m_id );
    if ( !m_title.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "title", m_title );
    if ( !m_body.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "body", m_body );
    if ( !m_imagePath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "imagePath", m_imagePath );
    domRootNode.SetAttribute( "priority", m_priority );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "startUtc", m_startUtc );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "endUtc", m_endUtc );
    if ( !m_actionKind.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "actionKind", m_actionKind );
    if ( !m_actionTarget.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "actionTarget", m_actionTarget );
    if ( !m_actionStore.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "actionStore", m_actionStore );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CResolvedNewsItem::Deserialize( const CORE::CDataNode& domRootNode                  ,
                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CResolvedNewsItem value;
    value.m_id = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "id" );
    value.m_title = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "title" );
    value.m_body = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "body" );
    value.m_imagePath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "imagePath" );
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "priority", 0, 0xFFFFFFFFu, value.m_priority ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "startUtc", false, 0, value.m_startUtc ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "endUtc", false, 0, value.m_endUtc ) )
        return false;
    value.m_actionKind = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "actionKind" );
    value.m_actionTarget = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "actionTarget" );
    value.m_actionStore = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "actionStore" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CResolvedNewsItem::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CResolvedNewsItem( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CResolvedNewsItem::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CResolvedNewsItem";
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
