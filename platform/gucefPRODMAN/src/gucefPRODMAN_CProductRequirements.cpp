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

#include "gucefPRODMAN_CProductRequirements.h"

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

CProductRequirements::CProductRequirements( void )
    : CORE::CIDataNodeSerializable()
    , m_platforms()
    , m_minimumLauncherVersion()
    , m_minimumServiceVersion()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRequirements::CProductRequirements( const CProductRequirements& src )
    : CORE::CIDataNodeSerializable( src )
    , m_platforms( src.m_platforms )
    , m_minimumLauncherVersion( src.m_minimumLauncherVersion )
    , m_minimumServiceVersion( src.m_minimumServiceVersion )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRequirements::~CProductRequirements()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductRequirements&
CProductRequirements::operator=( const CProductRequirements& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_platforms = src.m_platforms;
        m_minimumLauncherVersion = src.m_minimumLauncherVersion;
        m_minimumServiceVersion = src.m_minimumServiceVersion;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::operator==( const CProductRequirements& other ) const
{GUCEF_TRACE;

    return m_platforms == other.m_platforms &&
           m_minimumLauncherVersion == other.m_minimumLauncherVersion &&
           m_minimumServiceVersion == other.m_minimumServiceVersion;
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::operator!=( const CProductRequirements& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CProductRequirements::SetPlatforms( const CORE::CString::StringVector& value )
{GUCEF_TRACE;

    m_platforms = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CProductRequirements::GetPlatforms( void ) const
{GUCEF_TRACE;

    return m_platforms;
}

/*-------------------------------------------------------------------------*/

void
CProductRequirements::SetMinimumLauncherVersion( const CORE::CString& value )
{GUCEF_TRACE;

    m_minimumLauncherVersion = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRequirements::GetMinimumLauncherVersion( void ) const
{GUCEF_TRACE;

    return m_minimumLauncherVersion;
}

/*-------------------------------------------------------------------------*/

void
CProductRequirements::SetMinimumServiceVersion( const CORE::CString& value )
{GUCEF_TRACE;

    m_minimumServiceVersion = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRequirements::GetMinimumServiceVersion( void ) const
{GUCEF_TRACE;

    return m_minimumServiceVersion;
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::IsPlatformSupported( const CORE::CString& platform, const CORE::CString& architecture ) const
{GUCEF_TRACE;

    if ( m_platforms.empty() )
        return true;
    const CORE::CString key = platform.Lowercase();
    const CORE::CString fullKey = architecture.IsNULLOrEmpty() ? key : key + '-' + architecture.Lowercase();
    for ( size_t i=0; i<m_platforms.size(); ++i )
    {
        const CORE::CString entry = m_platforms[ i ].Lowercase();
        if ( entry == key || entry == fullKey )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::IsMetBy( const CORE::CString& platform, const CORE::CString& architecture, const CORE::CString& launcherVersion, const CORE::CString& serviceVersion, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !IsPlatformSupported( platform, architecture ) )
    {
        reason = "the product is not available for " + platform + ( architecture.IsNULLOrEmpty() ? CORE::CString::Empty : "-" + architecture );
        return false;
    }
    if ( !m_minimumLauncherVersion.IsNULLOrEmpty() && !launcherVersion.IsNULLOrEmpty() &&
         CProductDocumentRules::CompareVersions( launcherVersion, m_minimumLauncherVersion ) < 0 )
    {
        reason = "the product needs a launcher of version " + m_minimumLauncherVersion + " or newer, this is " + launcherVersion;
        return false;
    }
    if ( !m_minimumServiceVersion.IsNULLOrEmpty() && !serviceVersion.IsNULLOrEmpty() &&
         CProductDocumentRules::CompareVersions( serviceVersion, m_minimumServiceVersion ) < 0 )
    {
        reason = "the product needs an update service of version " + m_minimumServiceVersion + " or newer, this is " + serviceVersion;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CProductRequirements::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( m_platforms.size() > CProductDocumentRules::MaxPlatformsPerProduct )
        CProductDocumentRules::AddProblem( problems, where, "the product names too many platforms" );
    for ( size_t i=0; i<m_platforms.size(); ++i )
    {
        if ( !CProductDocumentRules::IsPlatformKey( m_platforms[ i ] ) )
            CProductDocumentRules::AddProblem( problems, where, "the platform \"" + m_platforms[ i ] + "\" is not a platform key" );
        for ( size_t j=0; j<i; ++j )
            if ( m_platforms[ j ] == m_platforms[ i ] )
                CProductDocumentRules::AddProblem( problems, where, "the platform \"" + m_platforms[ i ] + "\" is listed twice" );
    }
    if ( !CProductDocumentRules::IsVersion( m_minimumLauncherVersion, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the minimum launcher version \"" + m_minimumLauncherVersion + "\" is not a version" );
    if ( !CProductDocumentRules::IsVersion( m_minimumServiceVersion, true ) )
        CProductDocumentRules::AddProblem( problems, where, "the minimum service version \"" + m_minimumServiceVersion + "\" is not a version" );
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !CProductDocumentRules::WriteList( domRootNode, "platforms", m_platforms ) )
        return false;
    if ( !m_minimumLauncherVersion.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "minimumLauncherVersion", m_minimumLauncherVersion );
    if ( !m_minimumServiceVersion.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "minimumServiceVersion", m_minimumServiceVersion );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductRequirements::Deserialize( const CORE::CDataNode& domRootNode                  ,
                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductRequirements value;
    if ( !CProductDocumentRules::ReadList( domRootNode, "platforms", 256, value.m_platforms ) )
        return false;
    value.m_minimumLauncherVersion = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "minimumLauncherVersion" );
    value.m_minimumServiceVersion = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "minimumServiceVersion" );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductRequirements::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductRequirements( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductRequirements::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductRequirements";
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
