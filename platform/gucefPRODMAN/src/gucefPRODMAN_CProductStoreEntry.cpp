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

#include "gucefPRODMAN_CProductStoreEntry.h"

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

CProductStoreEntry::CProductStoreEntry( void )
    : CORE::CIDataNodeSerializable()
    , m_storeId()
    , m_applicationId()
    , m_pageUrl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStoreEntry::CProductStoreEntry( const CProductStoreEntry& src )
    : CORE::CIDataNodeSerializable( src )
    , m_storeId( src.m_storeId )
    , m_applicationId( src.m_applicationId )
    , m_pageUrl( src.m_pageUrl )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStoreEntry::~CProductStoreEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductStoreEntry&
CProductStoreEntry::operator=( const CProductStoreEntry& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_storeId = src.m_storeId;
        m_applicationId = src.m_applicationId;
        m_pageUrl = src.m_pageUrl;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductStoreEntry::operator==( const CProductStoreEntry& other ) const
{GUCEF_TRACE;

    return m_storeId == other.m_storeId &&
           m_applicationId == other.m_applicationId &&
           m_pageUrl == other.m_pageUrl;
}

/*-------------------------------------------------------------------------*/

bool
CProductStoreEntry::operator!=( const CProductStoreEntry& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductStoreEntry::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStoreEntry::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CProductStoreEntry::SetApplicationId( const CORE::CString& value )
{GUCEF_TRACE;

    m_applicationId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStoreEntry::GetApplicationId( void ) const
{GUCEF_TRACE;

    return m_applicationId;
}

/*-------------------------------------------------------------------------*/

void
CProductStoreEntry::SetPageUrl( const CORE::CString& value )
{GUCEF_TRACE;

    m_pageUrl = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStoreEntry::GetPageUrl( void ) const
{GUCEF_TRACE;

    return m_pageUrl;
}

/*-------------------------------------------------------------------------*/

void
CProductStoreEntry::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_storeId ) )
        CProductDocumentRules::AddProblem( problems, where, "the store id \"" + m_storeId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_applicationId, CProductDocumentRules::MaxApplicationIdBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the application id for the store \"" + m_storeId + "\" is not plain text of at most 128 bytes" );
    if ( !CProductDocumentRules::IsWebUrl( m_pageUrl, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the page URL for the store \"" + m_storeId + "\" is not an http or https link" );
}

/*-------------------------------------------------------------------------*/

bool
CProductStoreEntry::Serialize( CORE::CDataNode& domRootNode                        ,
                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_storeId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "store", m_storeId );
    if ( !m_applicationId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "applicationId", m_applicationId );
    if ( !m_pageUrl.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "pageUrl", m_pageUrl );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductStoreEntry::Deserialize( const CORE::CDataNode& domRootNode                  ,
                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductStoreEntry value;
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "store" );
    value.m_applicationId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "applicationId" );
    value.m_pageUrl = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "pageUrl" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductStoreEntry::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductStoreEntry( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductStoreEntry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductStoreEntry";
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
