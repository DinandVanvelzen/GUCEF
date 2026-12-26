/*
 *  AssetConverterLib: the plan of a build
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

#include "AssetConverterLib_CPackBuildPlan.h"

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

namespace {

template < class T >
bool
WriteList( CORE::CDataNode& node, const CORE::CString& name, const GUCEF::vector< T >& list )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    bool written = true;
    for ( size_t i=0; i<list.size(); ++i )
        written = list[ i ].Serialize( *array->AddChild( CORE::CString::Empty ) ) && written;
    return written;
}

/*-------------------------------------------------------------------------*/

template < class T >
bool
ReadList( const CORE::CDataNode& node, const CORE::CString& name, GUCEF::vector< T >& list )
{GUCEF_TRACE;

    list.clear();
    const CORE::CDataNode* array = node.FindChild( name );
    if ( GUCEF_NULL == array )
        return true;
    bool read = true;
    CORE::CDataNode::const_iterator i = array->ConstBegin();
    while ( i != array->ConstEnd() )
    {
        list.push_back( T() );
        read = list.back().Deserialize( *(*i) ) && read;
        ++i;
    }
    return read;
}

}

/*-------------------------------------------------------------------------*/

CPackBuildPlan::CPackBuildPlan( void )
    : m_projectRevision()
    , m_plannerVersion( 0 )
    , m_steps()
    , m_outputs()
    , m_problems()
    , m_itemStates()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CPackBuildStep*
CPackBuildPlan::FindStep( const CORE::CString& stepId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_steps.size(); ++i )
        if ( m_steps[ i ].GetId() == stepId )
            return &m_steps[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlan::CanRun( void ) const
{GUCEF_TRACE;

    return 0 == CPackProjectProblem::CountErrors( m_problems );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlan::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteText( node, "revision", m_projectRevision );
    node.SetAttribute( "plannerVersion", m_plannerVersion );
    bool written = WriteList( node, "steps", m_steps );
    written = WriteList( node, "outputs", m_outputs ) && written;
    written = WriteList( node, "problems", m_problems ) && written;
    node.SetAttribute( "problemCount", (UInt32) m_problems.size() );
    CPackProject::WriteObject( node, "itemStates", m_itemStates );

    UInt32 counts[ PACKBUILDSTEPSTATE_COUNT ];
    for ( UInt32 s=0; s<PACKBUILDSTEPSTATE_COUNT; ++s )
        counts[ s ] = 0;
    for ( size_t i=0; i<m_steps.size(); ++i )
        if ( m_steps[ i ].GetState() < PACKBUILDSTEPSTATE_COUNT )
            ++counts[ m_steps[ i ].GetState() ];
    CORE::CDataNode* stepCounts = node.AddChild( "stepCounts", GUCEF_DATATYPE_OBJECT );
    for ( UInt32 s=0; s<PACKBUILDSTEPSTATE_COUNT; ++s )
        if ( counts[ s ] > 0 )
            stepCounts->SetAttribute( PackBuildStepStateToString( (EPackBuildStepState) s ), counts[ s ] );
    UInt64 estimatedSize = 0;
    for ( size_t i=0; i<m_outputs.size(); ++i )
        estimatedSize += m_outputs[ i ].GetKnownSize();
    node.SetAttribute( "estimatedSize", estimatedSize );
    return written;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlan::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_projectRevision = CPackProject::ReadText( node, "revision" );
    m_plannerVersion = (UInt32) CPackProject::ReadNumber( node, "plannerVersion", 0 );
    bool read = ReadList( node, "steps", m_steps );
    read = ReadList( node, "outputs", m_outputs ) && read;
    read = ReadList( node, "problems", m_problems ) && read;
    CPackProject::ReadObject( node, "itemStates", m_itemStates );
    return read && m_plannerVersion > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
