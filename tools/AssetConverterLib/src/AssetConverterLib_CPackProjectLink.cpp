/*
 *  AssetConverterLib: the source of an item of a pack project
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

#include "AssetConverterLib_CPackProjectLink.h"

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

const CORE::CString CPackProjectLink::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectLink";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectLink::CPackProjectLink( void )
    : CORE::CIDataNodeSerializable()
    , m_mount()
    , m_sourcePack()
    , m_assetPath()
    , m_sha256()
    , m_revision( 0 )
    , m_pickedStage( PACKASSETSTAGE_ORIGINAL )
    , m_pickedTarget()
    , m_pickedPath()
    , m_exactFile( false )
    , m_pickedMount()
    , m_pickedSha256()
    , m_folder( false )
    , m_without()
    , m_unresolvedPath()
    , m_licence()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectLink::~CPackProjectLink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectLink::IsLinked( void ) const
{GUCEF_TRACE;

    return !m_assetPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectLink::GetPickedLink( CPackProjectLink& link ) const
{GUCEF_TRACE;

    link = CPackProjectLink();
    if ( m_pickedMount.IsNULLOrEmpty() )
        return false;
    link.m_mount = m_pickedMount;
    link.m_assetPath = m_pickedPath;
    link.m_pickedPath = m_pickedPath;
    link.m_sha256 = m_pickedSha256;
    link.m_folder = m_folder;
    link.m_without = m_without;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectLink::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( IsLinked() )
    {
        CORE::CDataNode* original = domRootNode.AddChild( "original" );
        original->SetAttribute( "mount", m_mount );
        CPackProject::WriteText( *original, "sourcePack", m_sourcePack );
        original->SetAttribute( "assetPath", m_assetPath );
        original->SetAttribute( "sha256", m_sha256 );
        if ( 0 != m_revision )
            original->SetAttribute( "revision", m_revision );
        CPackProject::WriteText( *original, "licence", m_licence );
        const CORE::CDataNode* extra = m_unknownMembers.FindChild( "original" );
        if ( GUCEF_NULL != extra )
            CPackProject::WriteUnknown( *original, *extra );
    }
    if ( IsLinked() || !m_pickedPath.IsNULLOrEmpty() )
    {
        CORE::CDataNode* picked = domRootNode.AddChild( "picked" );
        picked->SetAttribute( "stage", CORE::CString( PackAssetStageToString( m_pickedStage ) ) );
        CPackProject::WriteText( *picked, "target", m_pickedTarget );
        CPackProject::WriteText( *picked, "path", m_pickedPath );
        if ( m_exactFile )
            picked->SetAttribute( "exactFile", true );
        CPackProject::WriteText( *picked, "mount", m_pickedMount );
        CPackProject::WriteText( *picked, "sha256", m_pickedSha256 );
        if ( m_folder )
            picked->SetAttribute( "folder", true );
        if ( !m_without.empty() )
            CPackProject::WriteTextList( *picked, "without", m_without );
        const CORE::CDataNode* extra = m_unknownMembers.FindChild( "picked" );
        if ( GUCEF_NULL != extra )
            CPackProject::WriteUnknown( *picked, *extra );
    }
    CPackProject::WriteText( domRootNode, "unresolvedPath", m_unresolvedPath );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers, "original,picked" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectLink::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    *this = CPackProjectLink();
    CPackProject::ReadUnknown( domRootNode, "original,picked,unresolvedPath", m_unknownMembers );
    m_unresolvedPath = CPackProject::ReadText( domRootNode, "unresolvedPath" );
    const CORE::CDataNode* original = domRootNode.FindChild( "original" );
    if ( GUCEF_NULL != original )
    {
        m_mount = CPackProject::ReadText( *original, "mount" );
        m_sourcePack = CPackProject::ReadText( *original, "sourcePack" );
        m_assetPath = CPackProject::ReadText( *original, "assetPath" );
        m_sha256 = CPackProject::ReadText( *original, "sha256" );
        m_revision = CPackProject::ReadNumber( *original, "revision", 0 );
        m_licence = CPackProject::ReadText( *original, "licence" );
        CORE::CDataNode extra;
        CPackProject::ReadUnknown( *original, "mount,sourcePack,assetPath,sha256,revision,licence", extra );
        if ( CPackProject::HasMembers( extra ) )
        {
            extra.SetName( "original" );
            m_unknownMembers.AddChild( extra );
        }
    }
    bool success = true;
    const CORE::CDataNode* picked = domRootNode.FindChild( "picked" );
    if ( GUCEF_NULL != picked )
    {
        success = PackAssetStageFromString( CPackProject::ReadText( *picked, "stage" ), m_pickedStage );
        m_pickedTarget = CPackProject::ReadText( *picked, "target" );
        m_pickedPath = CPackProject::ReadText( *picked, "path" );
        m_exactFile = CPackProject::ReadFlag( *picked, "exactFile", false );
        m_pickedMount = CPackProject::ReadText( *picked, "mount" );
        m_pickedSha256 = CPackProject::ReadText( *picked, "sha256" );
        m_folder = CPackProject::ReadFlag( *picked, "folder", false );
        CPackProject::ReadTextList( *picked, "without", m_without );
        CORE::CDataNode extra;
        CPackProject::ReadUnknown( *picked, "stage,target,path,exactFile,mount,sha256,folder,without", extra );
        if ( CPackProject::HasMembers( extra ) )
        {
            extra.SetName( "picked" );
            m_unknownMembers.AddChild( extra );
        }
    }
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectLink::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectLink( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectLink::GetClassTypeName( void ) const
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
