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

#include "gucefPRODMAN_CStoreInfo.h"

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

CStoreInfo::CStoreInfo( void )
    : CORE::CIDataNodeSerializable()
    , m_storeId()
    , m_displayName()
    , m_userName()
    , m_available( true )
    , m_running( false )
    , m_detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInfo::CStoreInfo( const CStoreInfo& src )
    : CORE::CIDataNodeSerializable( src )
    , m_storeId( src.m_storeId )
    , m_displayName( src.m_displayName )
    , m_userName( src.m_userName )
    , m_available( src.m_available )
    , m_running( src.m_running )
    , m_detail( src.m_detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInfo::~CStoreInfo()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreInfo&
CStoreInfo::operator=( const CStoreInfo& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_storeId = src.m_storeId;
        m_displayName = src.m_displayName;
        m_userName = src.m_userName;
        m_available = src.m_available;
        m_running = src.m_running;
        m_detail = src.m_detail;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::operator==( const CStoreInfo& other ) const
{GUCEF_TRACE;

    return m_storeId == other.m_storeId &&
           m_displayName == other.m_displayName &&
           m_userName == other.m_userName &&
           m_available == other.m_available &&
           m_running == other.m_running &&
           m_detail == other.m_detail;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::operator!=( const CStoreInfo& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInfo::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetDisplayName( const CORE::CString& value )
{GUCEF_TRACE;

    m_displayName = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInfo::GetDisplayName( void ) const
{GUCEF_TRACE;

    return m_displayName;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetUserName( const CORE::CString& value )
{GUCEF_TRACE;

    m_userName = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInfo::GetUserName( void ) const
{GUCEF_TRACE;

    return m_userName;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetAvailable( bool value )
{GUCEF_TRACE;

    m_available = value;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::GetAvailable( void ) const
{GUCEF_TRACE;

    return m_available;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetRunning( bool value )
{GUCEF_TRACE;

    m_running = value;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::GetRunning( void ) const
{GUCEF_TRACE;

    return m_running;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::SetDetail( const CORE::CString& value )
{GUCEF_TRACE;

    m_detail = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInfo::GetDetail( void ) const
{GUCEF_TRACE;

    return m_detail;
}

/*-------------------------------------------------------------------------*/

void
CStoreInfo::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_storeId ) )
        CProductDocumentRules::AddProblem( problems, where, "the store id \"" + m_storeId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_displayName, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the display name is not plain text" );
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::Serialize( CORE::CDataNode& domRootNode                        ,
              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_storeId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "storeId", m_storeId );
    if ( !m_displayName.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "displayName", m_displayName );
    if ( !m_userName.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "userName", m_userName );
    domRootNode.SetAttribute( "available", m_available );
    domRootNode.SetAttribute( "running", m_running );
    if ( !m_detail.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "detail", m_detail );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStoreInfo::Deserialize( const CORE::CDataNode& domRootNode                  ,
              const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CStoreInfo value;
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeId" );
    value.m_displayName = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "displayName" );
    value.m_userName = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "userName" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "available", true, value.m_available ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "running", false, value.m_running ) )
        return false;
    value.m_detail = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "detail" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CStoreInfo::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CStoreInfo( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreInfo::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CStoreInfo";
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
