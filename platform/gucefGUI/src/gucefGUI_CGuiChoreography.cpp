/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefGUI_CGuiChoreography.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CGuiChoreography::ValueListsEqual( const CORE::CValueList& lhs, const CORE::CValueList& rhs )
{GUCEF_TRACE;

    if ( lhs.GetKeyCount() != rhs.GetKeyCount() )
        return false;

    CORE::CValueList::TValueMap::const_iterator itL = lhs.GetDataBeginIterator();
    CORE::CValueList::TValueMap::const_iterator endL = lhs.GetDataEndIterator();
    while ( itL != endL )
    {
        if ( !rhs.HasKey( itL->first ) )
            return false;

        const CORE::CValueList::TVariantVector& valsL = itL->second;
        const CORE::CValueList::TVariantVector valsR = rhs.GetValueVectorAlways( itL->first.AsString() );
        if ( valsL.size() != valsR.size() )
            return false;

        for ( UInt32 i=0; i<(UInt32)valsL.size(); ++i )
        {
            if ( valsL[ i ].AsString() != valsR[ i ].AsString() )
                return false;
        }
        ++itL;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CGuiChoreography::CGuiChoreography( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_seed( 0 )
    , m_metadata()
    , m_steps()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreography::CGuiChoreography( const CGuiChoreography& src )
    : CORE::CIDataNodeSerializable( src )
    , m_name( src.m_name )
    , m_seed( src.m_seed )
    , m_metadata( src.m_metadata )
    , m_steps( src.m_steps )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreography::~CGuiChoreography()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGuiChoreography&
CGuiChoreography::operator=( const CGuiChoreography& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_name = src.m_name;
        m_seed = src.m_seed;
        m_metadata = src.m_metadata;
        m_steps = src.m_steps;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreography::operator==( const CGuiChoreography& other ) const
{GUCEF_TRACE;

    if ( m_name != other.m_name ||
         m_seed != other.m_seed ||
         m_steps.size() != other.m_steps.size() )
        return false;

    if ( !ValueListsEqual( m_metadata, other.m_metadata ) )
        return false;

    for ( UInt32 i=0; i<(UInt32)m_steps.size(); ++i )
    {
        if ( m_steps[ i ] != other.m_steps[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreography::operator!=( const CGuiChoreography& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CGuiChoreography::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_seed = seed;
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiChoreography::GetSeed( void ) const
{GUCEF_TRACE;

    return m_seed;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::SetMetadata( const CORE::CValueList& metadata )
{GUCEF_TRACE;

    m_metadata = metadata;
}

/*-------------------------------------------------------------------------*/

CORE::CValueList&
CGuiChoreography::GetMetadata( void )
{GUCEF_TRACE;

    return m_metadata;
}

/*-------------------------------------------------------------------------*/

const CORE::CValueList&
CGuiChoreography::GetMetadata( void ) const
{GUCEF_TRACE;

    return m_metadata;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::AddStep( const CGuiChoreographyStep& step )
{GUCEF_TRACE;

    m_steps.push_back( step );
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::ClearSteps( void )
{GUCEF_TRACE;

    m_steps.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CGuiChoreography::GetStepCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_steps.size();
}

/*-------------------------------------------------------------------------*/

const CGuiChoreographyStep&
CGuiChoreography::GetStep( UInt32 index ) const
{GUCEF_TRACE;

    return m_steps[ index ];
}

/*-------------------------------------------------------------------------*/

const CGuiChoreography::TStepVector&
CGuiChoreography::GetSteps( void ) const
{GUCEF_TRACE;

    return m_steps;
}

/*-------------------------------------------------------------------------*/

void
CGuiChoreography::Clear( void )
{GUCEF_TRACE;

    m_name.Clear();
    m_seed = 0;
    m_metadata.Clear();
    m_steps.clear();
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreography::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetName( "GuiChoreography" );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "seed", m_seed );

    if ( m_metadata.GetKeyCount() > 0 )
    {
        CORE::CDataNode* metaNode = domRootNode.AddChild( "Metadata" );
        if ( GUCEF_NULL == metaNode )
            return false;
        CORE::CValueList::TValueMap::const_iterator it = m_metadata.GetDataBeginIterator();
        CORE::CValueList::TValueMap::const_iterator end = m_metadata.GetDataEndIterator();
        while ( it != end )
        {
            const CORE::CString key = it->first.AsString();
            const CORE::CValueList::TVariantVector& vals = it->second;
            for ( UInt32 i=0; i<(UInt32)vals.size(); ++i )
            {
                CORE::CDataNode* entry = metaNode->AddChild( "Entry" );
                if ( GUCEF_NULL == entry )
                    return false;
                entry->SetAttribute( "key", key );
                entry->SetAttribute( "value", vals[ i ].AsString() );
            }
            ++it;
        }
    }

    CORE::CDataNode* stepsNode = domRootNode.AddChild( "Steps" );
    if ( GUCEF_NULL == stepsNode )
        return false;

    for ( UInt32 i=0; i<(UInt32)m_steps.size(); ++i )
    {
        CORE::CDataNode* stepNode = stepsNode->AddChild( "Step" );
        if ( GUCEF_NULL == stepNode || !m_steps[ i ].Serialize( *stepNode, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGuiChoreography::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    Clear();
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CString::Empty, true );
    m_seed = domRootNode.GetAttributeValueOrChildValueByName( "seed" ).AsUInt32( 0, true );

    const CORE::CDataNode* metaNode = domRootNode.FindChild( "Metadata" );
    if ( GUCEF_NULL != metaNode )
    {
        for ( CORE::CDataNode::const_iterator i = metaNode->ConstBegin(); i != metaNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode* entry = ( *i );
            if ( GUCEF_NULL != entry && entry->GetName() == "Entry" )
            {
                CString key = entry->GetAttributeValueOrChildValueByName( "key" ).AsString( CString::Empty, true );
                CString value = entry->GetAttributeValueOrChildValueByName( "value" ).AsString( CString::Empty, true );
                m_metadata.Set( key, value );
            }
        }
    }

    const CORE::CDataNode* stepsNode = domRootNode.FindChild( "Steps" );
    if ( GUCEF_NULL != stepsNode )
    {
        for ( CORE::CDataNode::const_iterator i = stepsNode->ConstBegin(); i != stepsNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode* stepNode = ( *i );
            if ( GUCEF_NULL != stepNode && stepNode->GetName() == "Step" )
            {
                CGuiChoreographyStep step;
                if ( !step.Deserialize( *stepNode, settings ) )
                    return false;
                m_steps.push_back( step );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGuiChoreography::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGuiChoreography( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGuiChoreography::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUI::CGuiChoreography";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
