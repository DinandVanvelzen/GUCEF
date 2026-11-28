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

#include "gucefPRODMAN_CContentSelectionRequest.h"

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

CContentSelectionRequest::CContentSelectionRequest( void )
    : CORE::CIDataNodeSerializable()
    , m_nowUtc( 0 )
    , m_store( "direct" )
    , m_language( "en" )
    , m_fallbackLanguage( "en" )
    , m_productId()
    , m_reducedData( false )
    , m_maxItems( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentSelectionRequest::CContentSelectionRequest( const CContentSelectionRequest& src )
    : CORE::CIDataNodeSerializable( src )
    , m_nowUtc( src.m_nowUtc )
    , m_store( src.m_store )
    , m_language( src.m_language )
    , m_fallbackLanguage( src.m_fallbackLanguage )
    , m_productId( src.m_productId )
    , m_reducedData( src.m_reducedData )
    , m_maxItems( src.m_maxItems )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentSelectionRequest::~CContentSelectionRequest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentSelectionRequest&
CContentSelectionRequest::operator=( const CContentSelectionRequest& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_nowUtc = src.m_nowUtc;
        m_store = src.m_store;
        m_language = src.m_language;
        m_fallbackLanguage = src.m_fallbackLanguage;
        m_productId = src.m_productId;
        m_reducedData = src.m_reducedData;
        m_maxItems = src.m_maxItems;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CContentSelectionRequest::operator==( const CContentSelectionRequest& other ) const
{GUCEF_TRACE;

    return m_nowUtc == other.m_nowUtc &&
           m_store == other.m_store &&
           m_language == other.m_language &&
           m_fallbackLanguage == other.m_fallbackLanguage &&
           m_productId == other.m_productId &&
           m_reducedData == other.m_reducedData &&
           m_maxItems == other.m_maxItems;
}

/*-------------------------------------------------------------------------*/

bool
CContentSelectionRequest::operator!=( const CContentSelectionRequest& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetNowUtc( UInt64 value )
{GUCEF_TRACE;

    m_nowUtc = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CContentSelectionRequest::GetNowUtc( void ) const
{GUCEF_TRACE;

    return m_nowUtc;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetStore( const CORE::CString& value )
{GUCEF_TRACE;

    m_store = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentSelectionRequest::GetStore( void ) const
{GUCEF_TRACE;

    return m_store;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetLanguage( const CORE::CString& value )
{GUCEF_TRACE;

    m_language = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentSelectionRequest::GetLanguage( void ) const
{GUCEF_TRACE;

    return m_language;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetFallbackLanguage( const CORE::CString& value )
{GUCEF_TRACE;

    m_fallbackLanguage = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentSelectionRequest::GetFallbackLanguage( void ) const
{GUCEF_TRACE;

    return m_fallbackLanguage;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetProductId( const CORE::CString& value )
{GUCEF_TRACE;

    m_productId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentSelectionRequest::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetReducedData( bool value )
{GUCEF_TRACE;

    m_reducedData = value;
}

/*-------------------------------------------------------------------------*/

bool
CContentSelectionRequest::GetReducedData( void ) const
{GUCEF_TRACE;

    return m_reducedData;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::SetMaxItems( UInt32 value )
{GUCEF_TRACE;

    m_maxItems = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CContentSelectionRequest::GetMaxItems( void ) const
{GUCEF_TRACE;

    return m_maxItems;
}

/*-------------------------------------------------------------------------*/

void
CContentSelectionRequest::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_store ) )
        CProductDocumentRules::AddProblem( problems, where, "the store \"" + m_store + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsLanguageTag( m_language ) )
        CProductDocumentRules::AddProblem( problems, where, "the language \"" + m_language + "\" is not a language tag" );
    if ( !CProductDocumentRules::IsLanguageTag( m_fallbackLanguage ) )
        CProductDocumentRules::AddProblem( problems, where, "the fallback language \"" + m_fallbackLanguage + "\" is not a language tag" );
    if ( !m_productId.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_productId ) )
        CProductDocumentRules::AddProblem( problems, where, "the product \"" + m_productId + "\" is not an identifier" );
}

/*-------------------------------------------------------------------------*/

bool
CContentSelectionRequest::Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "nowUtc", m_nowUtc );
    if ( !m_store.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "store", m_store );
    if ( !m_language.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "language", m_language );
    if ( !m_fallbackLanguage.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "fallbackLanguage", m_fallbackLanguage );
    if ( !m_productId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "productId", m_productId );
    domRootNode.SetAttribute( "reducedData", m_reducedData );
    domRootNode.SetAttribute( "maxItems", m_maxItems );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentSelectionRequest::Deserialize( const CORE::CDataNode& domRootNode                  ,
                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CContentSelectionRequest value;
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "nowUtc", false, 0, value.m_nowUtc ) )
        return false;
    value.m_store = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "store" );
    value.m_language = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "language" );
    value.m_fallbackLanguage = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "fallbackLanguage" );
    value.m_productId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "productId" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "reducedData", false, value.m_reducedData ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "maxItems", 0, 0xFFFFFFFFu, value.m_maxItems ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CContentSelectionRequest::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CContentSelectionRequest( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentSelectionRequest::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CContentSelectionRequest";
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
