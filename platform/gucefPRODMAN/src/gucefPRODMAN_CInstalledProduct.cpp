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

#include "gucefPRODMAN_CInstalledProduct.h"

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

CInstalledProduct::CInstalledProduct( void )
    : CORE::CIDataNodeSerializable()
    , m_productId()
    , m_installRoot()
    , m_nativePath()
    , m_channel()
    , m_installedSequence( 0 )
    , m_installedVersion()
    , m_storeId()
    , m_storeApplicationId()
    , m_storeManaged( false )
    , m_contentRoot()
    , m_lastCheckUtc( 0 )
    , m_state()
    , m_lastError()
    , m_updatePolicy( "manual" )
    , m_paused( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstalledProduct::CInstalledProduct( const CInstalledProduct& src )
    : CORE::CIDataNodeSerializable( src )
    , m_productId( src.m_productId )
    , m_installRoot( src.m_installRoot )
    , m_nativePath( src.m_nativePath )
    , m_channel( src.m_channel )
    , m_installedSequence( src.m_installedSequence )
    , m_installedVersion( src.m_installedVersion )
    , m_storeId( src.m_storeId )
    , m_storeApplicationId( src.m_storeApplicationId )
    , m_storeManaged( src.m_storeManaged )
    , m_contentRoot( src.m_contentRoot )
    , m_lastCheckUtc( src.m_lastCheckUtc )
    , m_state( src.m_state )
    , m_lastError( src.m_lastError )
    , m_updatePolicy( src.m_updatePolicy )
    , m_paused( src.m_paused )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstalledProduct::~CInstalledProduct()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstalledProduct&
CInstalledProduct::operator=( const CInstalledProduct& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_productId = src.m_productId;
        m_installRoot = src.m_installRoot;
        m_nativePath = src.m_nativePath;
        m_channel = src.m_channel;
        m_installedSequence = src.m_installedSequence;
        m_installedVersion = src.m_installedVersion;
        m_storeId = src.m_storeId;
        m_storeApplicationId = src.m_storeApplicationId;
        m_storeManaged = src.m_storeManaged;
        m_contentRoot = src.m_contentRoot;
        m_lastCheckUtc = src.m_lastCheckUtc;
        m_state = src.m_state;
        m_lastError = src.m_lastError;
        m_updatePolicy = src.m_updatePolicy;
        m_paused = src.m_paused;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::operator==( const CInstalledProduct& other ) const
{GUCEF_TRACE;

    return m_productId == other.m_productId &&
           m_installRoot == other.m_installRoot &&
           m_nativePath == other.m_nativePath &&
           m_channel == other.m_channel &&
           m_installedSequence == other.m_installedSequence &&
           m_installedVersion == other.m_installedVersion &&
           m_storeId == other.m_storeId &&
           m_storeApplicationId == other.m_storeApplicationId &&
           m_storeManaged == other.m_storeManaged &&
           m_contentRoot == other.m_contentRoot &&
           m_lastCheckUtc == other.m_lastCheckUtc &&
           m_state == other.m_state &&
           m_lastError == other.m_lastError &&
           m_updatePolicy == other.m_updatePolicy &&
           m_paused == other.m_paused;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::operator!=( const CInstalledProduct& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetProductId( const CORE::CString& value )
{GUCEF_TRACE;

    m_productId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetProductId( void ) const
{GUCEF_TRACE;

    return m_productId;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetInstallRoot( const CORE::CString& value )
{GUCEF_TRACE;

    m_installRoot = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetInstallRoot( void ) const
{GUCEF_TRACE;

    return m_installRoot;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetNativePath( const CORE::CString& value )
{GUCEF_TRACE;

    m_nativePath = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetNativePath( void ) const
{GUCEF_TRACE;

    return m_nativePath;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetChannel( const CORE::CString& value )
{GUCEF_TRACE;

    m_channel = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetInstalledSequence( UInt64 value )
{GUCEF_TRACE;

    m_installedSequence = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CInstalledProduct::GetInstalledSequence( void ) const
{GUCEF_TRACE;

    return m_installedSequence;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetInstalledVersion( const CORE::CString& value )
{GUCEF_TRACE;

    m_installedVersion = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetInstalledVersion( void ) const
{GUCEF_TRACE;

    return m_installedVersion;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetStoreId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetStoreId( void ) const
{GUCEF_TRACE;

    return m_storeId;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetStoreApplicationId( const CORE::CString& value )
{GUCEF_TRACE;

    m_storeApplicationId = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetStoreApplicationId( void ) const
{GUCEF_TRACE;

    return m_storeApplicationId;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetStoreManaged( bool value )
{GUCEF_TRACE;

    m_storeManaged = value;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::GetStoreManaged( void ) const
{GUCEF_TRACE;

    return m_storeManaged;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetContentRoot( const CORE::CString& value )
{GUCEF_TRACE;

    m_contentRoot = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetContentRoot( void ) const
{GUCEF_TRACE;

    return m_contentRoot;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetLastCheckUtc( UInt64 value )
{GUCEF_TRACE;

    m_lastCheckUtc = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CInstalledProduct::GetLastCheckUtc( void ) const
{GUCEF_TRACE;

    return m_lastCheckUtc;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetState( const CORE::CString& value )
{GUCEF_TRACE;

    m_state = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetLastError( const CORE::CString& value )
{GUCEF_TRACE;

    m_lastError = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetLastError( void ) const
{GUCEF_TRACE;

    return m_lastError;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetUpdatePolicy( const CORE::CString& value )
{GUCEF_TRACE;

    m_updatePolicy = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetUpdatePolicy( void ) const
{GUCEF_TRACE;

    return m_updatePolicy;
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::SetPaused( bool value )
{GUCEF_TRACE;

    m_paused = value;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::GetPaused( void ) const
{GUCEF_TRACE;

    return m_paused;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::IsInstalled( void ) const
{GUCEF_TRACE;

    return m_installedSequence > 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetEffectiveRoot( void ) const
{GUCEF_TRACE;

    return m_storeManaged && !m_contentRoot.IsNULLOrEmpty() ? m_contentRoot : m_installRoot;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::IsValidUpdatePolicy( const CORE::CString& policy )
{GUCEF_TRACE;

    return policy == "automatic" || policy == "download-only" || policy == "manual";
}

/*-------------------------------------------------------------------------*/

void
CInstalledProduct::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::IsIdentifier( m_productId ) )
        CProductDocumentRules::AddProblem( problems, where, "the product id \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsRelativePath( m_installRoot, false ) )
        CProductDocumentRules::AddProblem( problems, where, "the install root of \"" + m_productId + "\" is not a relative VFS path" );
    if ( !CProductDocumentRules::IsText( m_nativePath, 4096, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the native path of \"" + m_productId + "\" is not plain text" );
    if ( !m_channel.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_channel ) )
        CProductDocumentRules::AddProblem( problems, where, "the channel of \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_installedVersion, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the installed version of \"" + m_productId + "\" is not plain text" );
    if ( !m_storeId.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_storeId ) )
        CProductDocumentRules::AddProblem( problems, where, "the store id of \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_storeApplicationId, CProductDocumentRules::MaxApplicationIdBytes, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the store application id of \"" + m_productId + "\" is not plain text" );
    if ( !CProductDocumentRules::IsRelativePath( m_contentRoot, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the content root of \"" + m_productId + "\" is not a relative VFS path" );
    if ( m_storeManaged && m_contentRoot.IsNULLOrEmpty() )
        CProductDocumentRules::AddProblem( problems, where, "the store-managed install of \"" + m_productId + "\" has no content root" );
    if ( !m_state.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_state ) )
        CProductDocumentRules::AddProblem( problems, where, "the state of \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsMultilineText( m_lastError, 4096, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the last error of \"" + m_productId + "\" is not valid text of at most 4096 bytes" );
    if ( !IsValidUpdatePolicy( m_updatePolicy ) )
        CProductDocumentRules::AddProblem( problems, where, "the update policy \"" + m_updatePolicy + "\" of \"" + m_productId + "\" is not known" );
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::Serialize( CORE::CDataNode& domRootNode                        ,
                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_productId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "productId", m_productId );
    if ( !m_installRoot.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "installRoot", m_installRoot );
    if ( !m_nativePath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "nativePath", m_nativePath );
    if ( !m_channel.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "channel", m_channel );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "installedSequence", m_installedSequence );
    if ( !m_installedVersion.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "installedVersion", m_installedVersion );
    if ( !m_storeId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "storeId", m_storeId );
    if ( !m_storeApplicationId.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "storeApplicationId", m_storeApplicationId );
    domRootNode.SetAttribute( "storeManaged", m_storeManaged );
    if ( !m_contentRoot.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "contentRoot", m_contentRoot );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "lastCheckUtc", m_lastCheckUtc );
    if ( !m_state.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "state", m_state );
    if ( !m_lastError.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "lastError", m_lastError );
    if ( !m_updatePolicy.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "updatePolicy", m_updatePolicy );
    domRootNode.SetAttribute( "paused", m_paused );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstalledProduct::Deserialize( const CORE::CDataNode& domRootNode                  ,
                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CInstalledProduct value;
    value.m_productId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "productId" );
    value.m_installRoot = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "installRoot" );
    value.m_nativePath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "nativePath" );
    value.m_channel = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "installedSequence", false, 0, value.m_installedSequence ) )
        return false;
    value.m_installedVersion = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "installedVersion" );
    value.m_storeId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeId" );
    value.m_storeApplicationId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "storeApplicationId" );
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "storeManaged", false, value.m_storeManaged ) )
        return false;
    value.m_contentRoot = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "contentRoot" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "lastCheckUtc", false, 0, value.m_lastCheckUtc ) )
        return false;
    value.m_state = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "state" );
    value.m_lastError = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "lastError" );
    const CORE::CString updatePolicy = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "updatePolicy" );
    if ( !updatePolicy.IsNULLOrEmpty() )
        value.m_updatePolicy = updatePolicy;
    if ( !PATCHER::CReleaseDocumentRules::ReadBool( domRootNode, "paused", false, value.m_paused ) )
        return false;
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CInstalledProduct::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CInstalledProduct( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstalledProduct::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CInstalledProduct";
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
