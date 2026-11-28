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

#include "gucefPRODMAN_CStorePurchaseAction.h"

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

CStorePurchaseAction::CStorePurchaseAction( void )
    : CORE::CIDataNodeSerializable()
    , m_purchasable( false )
    , m_storeId()
    , m_priceText()
    , m_label()
    , m_detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorePurchaseAction::CStorePurchaseAction( const CStorePurchaseAction& src )
    : CORE::CIDataNodeSerializable( src )
    , m_purchasable( src.m_purchasable )
    , m_storeId( src.m_storeId )
    , m_priceText( src.m_priceText )
    , m_label( src.m_label )
    , m_detail( src.m_detail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorePurchaseAction::~CStorePurchaseAction()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorePurchaseAction&
CStorePurchaseAction::operator=( const CStorePurchaseAction& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_purchasable = src.m_purchasable;
        m_storeId = src.m_storeId;
        m_priceText = src.m_priceText;
        m_label = src.m_label;
        m_detail = src.m_detail;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CStorePurchaseAction::operator==( const CStorePurchaseAction& other ) const
{GUCEF_TRACE;

    return m_purchasable == other.m_purchasable &&
           m_storeId == other.m_storeId &&
           m_priceText == other.m_priceText &&
           m_label == other.m_label &&
           m_detail == other.m_detail;
}

/*-------------------------------------------------------------------------*/

bool
CStorePurchaseAction::operator!=( const CStorePurchaseAction& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::SetPurchasable( bool value )
{GUCEF_TRACE;

    m_purchasable = value;
}

/*-------------------------------------------------------------------------*/

bool
CStorePurchaseAction::GetPurchasable( void ) const
{GUCEF_TRACE;

    return m_purchasable;
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStorePurchaseAction::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::SetPriceText( const CORE::CString& value )
{GUCEF_TRACE;

    m_priceText = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStorePurchaseAction::GetPriceText( void ) const
{GUCEF_TRACE;

    return m_priceText;
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::SetLabel( const CORE::CString& value )
{GUCEF_TRACE;

    m_label = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStorePurchaseAction::GetLabel( void ) const
{GUCEF_TRACE;

    return m_label;
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::SetDetail( const CORE::CString& value )
{GUCEF_TRACE;

    m_detail = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStorePurchaseAction::GetDetail( void ) const
{GUCEF_TRACE;

    return m_detail;
}

/*-------------------------------------------------------------------------*/

void
CStorePurchaseAction::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !m_storeId.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_storeId ) )
        CProductDocumentRules::AddProblem( problems, where, "the store id \"" + m_storeId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_priceText, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the price text is not plain text" );
    if ( !CProductDocumentRules::IsText( m_label, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the label is not plain text" );
}

/*-------------------------------------------------------------------------*/

bool
CStorePurchaseAction::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "purchasable", m_purchasable );
    if ( !m_storeId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "storeId", m_storeId );
    if ( !m_priceText.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "priceText", m_priceText );
    if ( !m_label.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "label", m_label );
    if ( !m_detail.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "detail", m_detail );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePurchaseAction::Deserialize( const CORE::CDataNode& domRootNode                  ,
                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CStorePurchaseAction value;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "purchasable", false, value.m_purchasable ) )
        return false;
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeId" );
    value.m_priceText = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "priceText" );
    value.m_label = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "label" );
    value.m_detail = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "detail" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CStorePurchaseAction::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CStorePurchaseAction( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStorePurchaseAction::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CStorePurchaseAction";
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
