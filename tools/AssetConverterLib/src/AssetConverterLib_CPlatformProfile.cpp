/*
 *  AssetConverterLib: the description of a class of devices for pack builds
 *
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPlatformProfile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPlatformProfile::FormatName = "gucef-platform-profile";
const UInt32 CPlatformProfile::FormatVersion;
const CORE::CString CPlatformProfile::FileExtension = "platformprofile.json";
const CORE::CString CPlatformProfile::EngineNone = "none";
const CORE::CString CPlatformProfile::ClassTypeName = "GUCEF::ASSETCONVERTER::CPlatformProfile";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPlatformProfile::CPlatformProfile( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_extends()
    , m_displayName()
    , m_deviceClass()
    , m_tier()
    , m_year( 0 )
    , m_platforms()
    , m_architectures()
    , m_authoringOnly( false )
    , m_isBase( false )
    , m_facts()
    , m_defaults()
    , m_ratios()
    , m_sources()
    , m_file()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPlatformProfile::~CPlatformProfile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfile::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    domRootNode.SetAttribute( "format", FormatName );
    domRootNode.SetAttribute( "formatVersion", (UInt32) FormatVersion );
    domRootNode.SetAttribute( "id", m_id );
    CPackProject::WriteText( domRootNode, "extends", m_extends );
    CPackProject::WriteText( domRootNode, "displayName", m_displayName );
    CPackProject::WriteText( domRootNode, "class", m_deviceClass );
    CPackProject::WriteText( domRootNode, "tier", m_tier );
    if ( 0 != m_year )
        domRootNode.SetAttribute( "year", m_year );
    CPackProject::WriteTextList( domRootNode, "platforms", m_platforms );
    CPackProject::WriteTextList( domRootNode, "architectures", m_architectures );
    if ( m_authoringOnly )
        domRootNode.SetAttribute( "authoringOnly", true );
    if ( m_isBase )
        domRootNode.SetAttribute( "base", true );
    CPackProject::WriteObject( domRootNode, "facts", m_facts );
    CPackProject::WriteObject( domRootNode, "defaults", m_defaults );
    CPackProject::WriteObject( domRootNode, "ratios", m_ratios );
    CPackProject::WriteObject( domRootNode, "sources", m_sources );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlatformProfile::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    m_extends = CPackProject::ReadText( domRootNode, "extends" );
    m_displayName = CPackProject::ReadText( domRootNode, "displayName" );
    m_deviceClass = CPackProject::ReadText( domRootNode, "class" );
    m_tier = CPackProject::ReadText( domRootNode, "tier" );
    m_year = (UInt32) CPackProject::ReadNumber( domRootNode, "year", 0 );
    m_platforms.clear();
    CPackProject::ReadTextList( domRootNode, "platforms", m_platforms );
    m_architectures.clear();
    CPackProject::ReadTextList( domRootNode, "architectures", m_architectures );
    m_authoringOnly = CPackProject::ReadFlag( domRootNode, "authoringOnly", false );
    m_isBase = CPackProject::ReadFlag( domRootNode, "base", false );
    CPackProject::ReadObject( domRootNode, "facts", m_facts );
    CPackProject::ReadObject( domRootNode, "defaults", m_defaults );
    CPackProject::ReadObject( domRootNode, "ratios", m_ratios );
    CPackProject::ReadObject( domRootNode, "sources", m_sources );
    CPackProject::ReadUnknown( domRootNode, "format,formatVersion,id,extends,displayName,class,tier,year,platforms,architectures,authoringOnly,base,facts,defaults,ratios,sources", m_unknownMembers );
    return !m_id.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPlatformProfile::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPlatformProfile( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPlatformProfile::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
