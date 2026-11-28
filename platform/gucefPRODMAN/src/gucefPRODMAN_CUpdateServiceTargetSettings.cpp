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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefPRODMAN_CUpdateServiceTargetSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CUpdateServiceTargetSettings::DefaultInstallMountRoot = "installs";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateServiceTargetSettings::CUpdateServiceTargetSettings( void )
    : CORE::CIDataNodeSerializable()
    , target()
    , installPath()
    , repositories()
    , updateOnStart( false )
    , installLock( true )
{GUCEF_TRACE;

    // a service updates services: side by side is the target's default already
}

/*-------------------------------------------------------------------------*/

CUpdateServiceTargetSettings::CUpdateServiceTargetSettings( const CUpdateServiceTargetSettings& src )
    : CORE::CIDataNodeSerializable( src )
    , target( src.target )
    , installPath( src.installPath )
    , repositories( src.repositories )
    , updateOnStart( src.updateOnStart )
    , installLock( src.installLock )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceTargetSettings::~CUpdateServiceTargetSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateServiceTargetSettings&
CUpdateServiceTargetSettings::operator=( const CUpdateServiceTargetSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        target = src.target;
        installPath = src.installPath;
        repositories = src.repositories;
        updateOnStart = src.updateOnStart;
        installLock = src.installLock;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateServiceTargetSettings::GetEffectiveInstallRoot( void ) const
{GUCEF_TRACE;

    if ( !target.installRoot.IsNULLOrEmpty() )
        return target.installRoot;
    return DefaultInstallMountRoot + '/' + target.id;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateServiceTargetSettings::GetInstallArchiveName( void ) const
{GUCEF_TRACE;

    return "gup-install-" + target.id;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceTargetSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    return Serialize( config, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceTargetSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    return Deserialize( config, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceTargetSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !target.Serialize( domRootNode, settings ) )
        return false;
    domRootNode.SetAttribute( "installPath", installPath );
    domRootNode.SetAttribute( "updateOnStart", updateOnStart );
    domRootNode.SetAttribute( "installLock", installLock );
    return domRootNode.SetValuesOfChildByName( "repositories", repositories );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateServiceTargetSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const bool targetRead = target.Deserialize( domRootNode, settings );
    installPath = domRootNode.GetAttributeValueOrChildValueByName( "installPath" ).AsString( installPath, true );
    updateOnStart = domRootNode.GetAttributeValueOrChildValueByName( "updateOnStart" ).AsBool( updateOnStart, true );
    installLock = domRootNode.GetAttributeValueOrChildValueByName( "installLock" ).AsBool( installLock, true );
    if ( GUCEF_NULL != domRootNode.FindChild( "repositories" ) || !domRootNode.GetAttributeValueOrChildValueByName( "repositories" ).IsNULLOrEmpty() )
        domRootNode.GetStringListByName( "repositories", repositories );
    return targetRead;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateServiceTargetSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateServiceTargetSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateServiceTargetSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateServiceTargetSettings";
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
