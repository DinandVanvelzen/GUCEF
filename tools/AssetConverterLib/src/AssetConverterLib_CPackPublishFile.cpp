/*
 *  AssetConverterLib: a file of a pack project that is published to an asset store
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackPublishFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackPublishFile::KindProject = "project";
const CORE::CString CPackPublishFile::KindPack = "pack";
const CORE::CString CPackPublishFile::KindMount = "mount";
const CORE::CString CPackPublishFile::KindRecord = "record";
const CORE::CString CPackPublishFile::KindSource = "source";
const CORE::CString CPackPublishFile::KindProfile = "profile";
const CORE::CString CPackPublishFile::StateNew = "new";
const CORE::CString CPackPublishFile::StateSame = "same";
const CORE::CString CPackPublishFile::StateDiffers = "differs";
const CORE::CString CPackPublishFile::StateSurplus = "surplus";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackPublishFile::CPackPublishFile( void )
    : m_path()
    , m_kind()
    , m_sourceVfsPath()
    , m_text()
    , m_packId()
    , m_variant()
    , m_sha256()
    , m_recordDigest()
    , m_size( 0 )
    , m_partOffset( 0 )
    , m_isPart( false )
    , m_state()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackPublishFile::~CPackPublishFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackPublishFile::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "path", m_path );
    node.SetAttribute( "kind", m_kind );
    CPackProject::WriteText( node, "pack", m_packId );
    CPackProject::WriteText( node, "variant", m_variant );
    node.SetAttribute( "size", m_size );
    CPackProject::WriteText( node, "sha256", m_sha256 );
    CPackProject::WriteText( node, "state", m_state );
}

/*-------------------------------------------------------------------------*/

bool
CPackPublishFile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackPublishFile();
    m_path = CPackProject::ReadText( node, "path" );
    m_kind = CPackProject::ReadText( node, "kind" );
    m_packId = CPackProject::ReadText( node, "pack" );
    m_variant = CPackProject::ReadText( node, "variant" );
    m_size = CPackProject::ReadNumber( node, "size", 0 );
    m_sha256 = CPackProject::ReadText( node, "sha256" );
    m_state = CPackProject::ReadText( node, "state" );
    return !m_path.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
