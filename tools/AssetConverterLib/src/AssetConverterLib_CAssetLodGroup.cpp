/*
 *  AssetConverterLib: a level of detail group of the intermediate model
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

#include "AssetConverterLib_CAssetLodGroup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetLodGroup::SGeneratedLevel::SGeneratedLevel( void )
    : lodIndex( 0 )
    , screenRelativeHeight( -1.0f )
    , percentTriangles( 1.0f )
    , percentVertices( 1.0f )
    , maxDeviation( 0.0f )
    , pixelError( 8.0f )
    , baseLevel( 0 )
    , criterion( "triangles" )
    , weights()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetLodGroup::CAssetLodGroup( void )
    : m_name()
    , m_levels()
    , m_generated()
    , m_autoScreenSize( false )
    , m_sourceGroup()
    , m_nanite( false )
    , m_extras( "extras" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetLodGroup::AddLevel( UInt32 node, Float32 screenRelativeHeight )
{GUCEF_TRACE;

    SLevel level;
    level.node = node;
    level.screenRelativeHeight = screenRelativeHeight;
    m_levels.push_back( level );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLodGroup::GetSourceLevelCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_levels.size() + m_generated.size() );
}

/*-------------------------------------------------------------------------*/

bool
CAssetLodGroup::HasGeneration( void ) const
{GUCEF_TRACE;

    return !m_generated.empty() || m_autoScreenSize || m_nanite || !m_sourceGroup.IsNULLOrEmpty() || ( m_extras.HasChildren() || 0 != m_extras.GetAttCount() );
}

/*-------------------------------------------------------------------------*/

void
CAssetLodGroup::SerializeSettings( CORE::CDataNode& group ) const
{GUCEF_TRACE;

    if ( !m_generated.empty() )
    {
        CORE::CDataNode* list = group.AddChild( "generated", GUCEF_DATATYPE_ARRAY );
        for ( size_t g=0; g<m_generated.size(); ++g )
        {
            const SGeneratedLevel& level = m_generated[ g ];
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "lodIndex", level.lodIndex );
            entry->SetAttribute( "screenRelativeHeight", level.screenRelativeHeight );
            entry->SetAttribute( "percentTriangles", level.percentTriangles );
            entry->SetAttribute( "percentVertices", level.percentVertices );
            entry->SetAttribute( "maxDeviation", level.maxDeviation );
            entry->SetAttribute( "pixelError", level.pixelError );
            entry->SetAttribute( "baseLevel", level.baseLevel );
            entry->SetAttribute( "criterion", level.criterion );
            if ( !level.weights.IsEmpty() )
                level.weights.Serialize( *entry->AddChild( "weights", GUCEF_DATATYPE_OBJECT ) );
        }
    }
    if ( m_autoScreenSize )
        group.SetAttribute( "autoScreenSize", true );
    if ( !m_sourceGroup.IsNULLOrEmpty() )
        group.SetAttribute( "sourceGroup", m_sourceGroup );
    if ( m_nanite )
        group.SetAttribute( "nanite", true );
    if ( m_extras.HasChildren() || 0 != m_extras.GetAttCount() )
    {
        CORE::CDataNode copy( m_extras );
        copy.SetName( "extras" );
        group.AddChild( copy );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetLodGroup::DeserializeSettings( const CORE::CDataNode& group )
{GUCEF_TRACE;

    m_generated.clear();
    const CORE::CDataNode* list = group.FindChild( "generated" );
    if ( GUCEF_NULL != list )
    {
        CORE::CDataNode::const_iterator i = list->ConstBegin();
        while ( i != list->ConstEnd() )
        {
            SGeneratedLevel level;
            level.lodIndex = (*i)->GetAttributeValueOrChildValueByName( "lodIndex" ).AsUInt32( 0 );
            level.screenRelativeHeight = (*i)->GetAttributeValueOrChildValueByName( "screenRelativeHeight" ).AsFloat32( -1.0f );
            level.percentTriangles = (*i)->GetAttributeValueOrChildValueByName( "percentTriangles" ).AsFloat32( 1.0f );
            level.percentVertices = (*i)->GetAttributeValueOrChildValueByName( "percentVertices" ).AsFloat32( 1.0f );
            level.maxDeviation = (*i)->GetAttributeValueOrChildValueByName( "maxDeviation" ).AsFloat32( 0.0f );
            level.pixelError = (*i)->GetAttributeValueOrChildValueByName( "pixelError" ).AsFloat32( 8.0f );
            level.baseLevel = (*i)->GetAttributeValueOrChildValueByName( "baseLevel" ).AsUInt32( 0 );
            level.criterion = (*i)->GetAttributeValueOrChildValueByName( "criterion" ).AsString( "triangles" );
            const CORE::CDataNode* weights = (*i)->FindChild( "weights" );
            CORE::CString problem;
            if ( GUCEF_NULL != weights && !level.weights.Deserialize( *weights, problem ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetLodGroup: The weights of LOD " << level.lodIndex << ": " << problem );
            m_generated.push_back( level );
            ++i;
        }
    }
    m_autoScreenSize = group.GetAttributeValueOrChildValueByName( "autoScreenSize" ).AsBool( false );
    m_sourceGroup = group.GetAttributeValueOrChildValueByName( "sourceGroup" ).AsString( CORE::CString::Empty );
    m_nanite = group.GetAttributeValueOrChildValueByName( "nanite" ).AsBool( false );
    const CORE::CDataNode* copy = group.FindChild( "extras" );
    if ( GUCEF_NULL != copy )
        m_extras = *copy;
    else
        m_extras = CORE::CDataNode( "extras" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
