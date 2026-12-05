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

#include "gucefPRODMAN_CProductEntitlementHint.h"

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

CProductEntitlementHint::CProductEntitlementHint( void )
    : CORE::CIDataNodeSerializable()
    , m_key()
    , m_required( false )
    , m_purchasable( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductEntitlementHint::CProductEntitlementHint( const CProductEntitlementHint& src )
    : CORE::CIDataNodeSerializable( src )
    , m_key( src.m_key )
    , m_required( src.m_required )
    , m_purchasable( src.m_purchasable )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductEntitlementHint::~CProductEntitlementHint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductEntitlementHint&
CProductEntitlementHint::operator=( const CProductEntitlementHint& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_key = src.m_key;
        m_required = src.m_required;
        m_purchasable = src.m_purchasable;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::operator==( const CProductEntitlementHint& other ) const
{GUCEF_TRACE;

    return m_key == other.m_key &&
           m_required == other.m_required &&
           m_purchasable == other.m_purchasable;
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::operator!=( const CProductEntitlementHint& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductEntitlementHint::SetKey( const CORE::CString& value )
{GUCEF_TRACE;

    m_key = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductEntitlementHint::GetKey( void ) const
{GUCEF_TRACE;

    return m_key;
}

/*-------------------------------------------------------------------------*/

void
CProductEntitlementHint::SetRequired( bool value )
{GUCEF_TRACE;

    m_required = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::GetRequired( void ) const
{GUCEF_TRACE;

    return m_required;
}

/*-------------------------------------------------------------------------*/

void
CProductEntitlementHint::SetPurchasable( bool value )
{GUCEF_TRACE;

    m_purchasable = value;
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::GetPurchasable( void ) const
{GUCEF_TRACE;

    return m_purchasable;
}

/*-------------------------------------------------------------------------*/

void
CProductEntitlementHint::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !m_key.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_key ) )
        CProductDocumentRules::AddProblem( problems, where, "the entitlement key \"" + m_key + "\" is not an identifier" );
    if ( m_purchasable && !m_required )
        CProductDocumentRules::AddProblem( problems, where, "a product that needs no entitlement cannot be purchasable" );
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_key.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "key", m_key );
    domRootNode.SetAttribute( "required", m_required );
    domRootNode.SetAttribute( "purchasable", m_purchasable );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductEntitlementHint::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductEntitlementHint value;
    value.m_key = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "key" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "required", false, value.m_required ) )
        return false;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "purchasable", false, value.m_purchasable ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductEntitlementHint::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductEntitlementHint( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductEntitlementHint::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductEntitlementHint";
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
