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

#include "gucefPRODMAN_CStoreDetection.h"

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

CStoreDetection::CStoreDetection( void )
    : CORE::CIDataNodeSerializable()
    , m_managed( false )
    , m_storeId()
    , m_applicationId()
    , m_ownedComponents()
    , m_startedByStore( false )
    , m_detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreDetection::CStoreDetection( const CStoreDetection& src )
    : CORE::CIDataNodeSerializable( src )
    , m_managed( src.m_managed )
    , m_storeId( src.m_storeId )
    , m_applicationId( src.m_applicationId )
    , m_ownedComponents( src.m_ownedComponents )
    , m_startedByStore( src.m_startedByStore )
    , m_detail( src.m_detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreDetection::~CStoreDetection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStoreDetection&
CStoreDetection::operator=( const CStoreDetection& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_managed = src.m_managed;
        m_storeId = src.m_storeId;
        m_applicationId = src.m_applicationId;
        m_ownedComponents = src.m_ownedComponents;
        m_startedByStore = src.m_startedByStore;
        m_detail = src.m_detail;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::operator==( const CStoreDetection& other ) const
{GUCEF_TRACE;

    return m_managed == other.m_managed &&
           m_storeId == other.m_storeId &&
           m_applicationId == other.m_applicationId &&
           m_ownedComponents == other.m_ownedComponents &&
           m_startedByStore == other.m_startedByStore &&
           m_detail == other.m_detail;
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::operator!=( const CStoreDetection& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetManaged( bool value )
{GUCEF_TRACE;

    m_managed = value;
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::GetManaged( void ) const
{GUCEF_TRACE;

    return m_managed;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreDetection::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetApplicationId( const CORE::CString& value )
{GUCEF_TRACE;

    m_applicationId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreDetection::GetApplicationId( void ) const
{GUCEF_TRACE;

    return m_applicationId;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetOwnedComponents( const CORE::CString::StringVector& value )
{GUCEF_TRACE;

    m_ownedComponents = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CStoreDetection::GetOwnedComponents( void ) const
{GUCEF_TRACE;

    return m_ownedComponents;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetStartedByStore( bool value )
{GUCEF_TRACE;

    m_startedByStore = value;
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::GetStartedByStore( void ) const
{GUCEF_TRACE;

    return m_startedByStore;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::SetDetail( const CORE::CString& value )
{GUCEF_TRACE;

    m_detail = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreDetection::GetDetail( void ) const
{GUCEF_TRACE;

    return m_detail;
}

/*-------------------------------------------------------------------------*/

void
CStoreDetection::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !m_storeId.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_storeId ) )
        CProductDocumentRules::AddProblem( problems, where, "the store id \"" + m_storeId + "\" is not an identifier" );
    if ( m_managed && m_storeId.IsNULLOrEmpty() )
        CProductDocumentRules::AddProblem( problems, where, "a managed install names no store" );
    if ( !CProductDocumentRules::IsText( m_applicationId, CProductDocumentRules::MaxApplicationIdBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the application id is not plain text" );
    for ( size_t i=0; i<m_ownedComponents.size(); ++i )
        if ( !CProductDocumentRules::IsIdentifier( m_ownedComponents[ i ] ) )
            CProductDocumentRules::AddProblem( problems, where, "the component \"" + m_ownedComponents[ i ] + "\" is not an identifier" );
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::Serialize( CORE::CDataNode& domRootNode                        ,
                   const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "managed", m_managed );
    if ( !m_storeId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "storeId", m_storeId );
    if ( !m_applicationId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "applicationId", m_applicationId );
    if ( !CProductDocumentRules::WriteList( domRootNode, "ownedComponents", m_ownedComponents ) )
        return false;
    domRootNode.SetAttribute( "startedByStore", m_startedByStore );
    if ( !m_detail.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "detail", m_detail );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStoreDetection::Deserialize( const CORE::CDataNode& domRootNode                  ,
                   const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CStoreDetection value;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "managed", false, value.m_managed ) )
        return false;
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeId" );
    value.m_applicationId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "applicationId" );
    if ( !CProductDocumentRules::ReadList( domRootNode, "ownedComponents", 256, value.m_ownedComponents ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "startedByStore", false, value.m_startedByStore ) )
        return false;
    value.m_detail = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "detail" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CStoreDetection::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CStoreDetection( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStoreDetection::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CStoreDetection";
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
