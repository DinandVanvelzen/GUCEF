/*
 *  AssetConverterLib: where an item of a pack project goes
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

#include "AssetConverterLib_CPackProjectPlacement.h"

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

const CORE::CString CPackProjectPlacement::FormatAuto = "auto";
const CORE::CString CPackProjectPlacement::FormatCopy = "copy";
const CORE::CString CPackProjectPlacement::FormatEngine = "engine";
const CORE::CString CPackProjectPlacement::FormatIntermediate = "intermediate";
const CORE::CString CPackProjectPlacement::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectPlacement";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectPlacement::CPackProjectPlacement( void )
    : CORE::CIDataNodeSerializable()
    , m_packId()
    , m_path()
    , m_format( FormatAuto )
    , m_variants()
    , m_exclude( false )
    , m_primary( false )
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectPlacement::~CPackProjectPlacement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectPlacement::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "pack", m_packId );
    domRootNode.SetAttribute( "path", m_path );
    CPackProject::WriteText( domRootNode, "format", m_format );
    CPackProject::WriteTextList( domRootNode, "variants", m_variants.GetText().ParseElements( ' ', false ) );
    if ( m_exclude )
        domRootNode.SetAttribute( "exclude", true );
    if ( m_primary )
        domRootNode.SetAttribute( "primary", true );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectPlacement::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_packId = CPackProject::ReadText( domRootNode, "pack" );
    m_path = CPackProject::ReadText( domRootNode, "path" );
    // a placement that only excludes states no format
    m_format = CPackProject::ReadText( domRootNode, "format" );
    m_exclude = CPackProject::ReadFlag( domRootNode, "exclude", false );
    if ( m_format.IsNULLOrEmpty() && !m_exclude )
        m_format = FormatAuto;
    m_primary = CPackProject::ReadFlag( domRootNode, "primary", false );
    CORE::CString::StringVector selectors;
    CPackProject::ReadTextList( domRootNode, "variants", selectors );
    CORE::CString text;
    for ( size_t i=0; i<selectors.size(); ++i )
    {
        if ( i > 0 )
            text += " ";
        text += selectors[ i ];
    }
    m_variants.SetText( text );
    CPackProject::ReadUnknown( domRootNode, "pack,path,format,variants,exclude,primary", m_unknownMembers );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectPlacement::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectPlacement( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectPlacement::GetClassTypeName( void ) const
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
