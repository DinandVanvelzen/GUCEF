/*
 *  AssetConverterLib: a pack of a pack project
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

#include "AssetConverterLib_CPackProjectPack.h"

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

const CORE::CString CPackProjectPack::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectPack";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectPack::CPackProjectPack( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_variants()
    , m_outputName()
    , m_configuration()
    , m_outputs()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectPack::~CPackProjectPack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectPack::IsBuiltFor( const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    if ( m_variants.empty() )
        return true;
    for ( size_t i=0; i<m_variants.size(); ++i )
        if ( !m_variants[ i ].IsNULLOrEmpty() && CPackProjectVariantSelector( m_variants[ i ] ).Matches( target, variant ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectPack::MakeOutputName( const CORE::CString& project, const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    CORE::CString result = m_outputName.IsNULLOrEmpty() ? CORE::CString( "{project}-{pack}-{target}-{variant}.guppack" ) : m_outputName;
    result = result.ReplaceSubstr( "{project}", project );
    result = result.ReplaceSubstr( "{pack}", m_id );
    result = result.ReplaceSubstr( "{target}", target );
    return result.ReplaceSubstr( "{variant}", variant );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectPack::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    CPackProject::WriteTextList( domRootNode, "variants", m_variants );
    CPackProject::WriteText( domRootNode, "outputName", m_outputName );
    CPackProject::WriteObject( domRootNode, "configuration", m_configuration );
    bool success = true;
    if ( !m_outputs.empty() )
    {
        CORE::CDataNode* object = domRootNode.AddChild( "outputs", GUCEF_DATATYPE_OBJECT );
        for ( size_t i=0; i<m_outputs.size(); ++i )
            success = m_outputs[ i ].Serialize( *object->AddChild( m_outputs[ i ].GetVariant() ), settings ) && success;
    }
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectPack::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    CPackProject::ReadTextList( domRootNode, "variants", m_variants );
    m_outputName = CPackProject::ReadText( domRootNode, "outputName" );
    CPackProject::ReadObject( domRootNode, "configuration", m_configuration );
    m_outputs.clear();
    bool success = true;
    const CORE::CDataNode* object = domRootNode.FindChild( "outputs" );
    if ( GUCEF_NULL != object )
    {
        CORE::CDataNode::const_iterator i = object->ConstBegin();
        while ( i != object->ConstEnd() )
        {
            m_outputs.push_back( CPackProjectOutput() );
            success = m_outputs.back().Deserialize( *(*i), settings ) && success;
            ++i;
        }
    }
    CPackProject::ReadUnknown( domRootNode, "id,variants,outputName,configuration,outputs", m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectPack::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectPack( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectPack::GetClassTypeName( void ) const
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
