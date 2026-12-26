/*
 *  AssetConverterLib: a mount of a pack project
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

#include "AssetConverterLib_CPackProjectMount.h"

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

const CORE::CString CPackProjectMount::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectMount";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectMount::CPackProjectMount( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_kind( PACKMOUNTKIND_FOLDER )
    , m_storeId()
    , m_path()
    , m_licence()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectMount::~CPackProjectMount()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectMount::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "kind", CORE::CString( PackMountKindToString( m_kind ) ) );
    CPackProject::WriteText( domRootNode, "storeId", m_storeId );
    if ( PACKMOUNTKIND_FOLDER == m_kind || !m_path.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "path", m_path );
    m_licence.WriteTo( domRootNode );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectMount::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_name = CPackProject::ReadText( domRootNode, "name" );
    m_storeId = CPackProject::ReadText( domRootNode, "storeId" );
    m_path = CPackProject::ReadText( domRootNode, "path" );
    m_licence.ReadFrom( domRootNode );
    CPackProject::ReadUnknown( domRootNode, "name,kind,storeId,path,licence", m_unknownMembers );
    return PackMountKindFromString( CPackProject::ReadText( domRootNode, "kind" ), m_kind );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectMount::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectMount( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectMount::GetClassTypeName( void ) const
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
