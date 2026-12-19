/*
 *  assetpluginUNREAL: The editor graph of a Niagara emitter or system: its nodes, their pins and the module stacks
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#include "assetpluginUNREAL_CUnrealNiagaraGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 MAX_CHAIN_LENGTH = 4096;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The part after the last '.' (or ':'), the whole text when there is none */
CORE::CString
AfterLast( const CORE::CString& text, char separator )
{GUCEF_TRACE;

    const Int32 at = text.HasChar( separator, false );
    return at < 0 ? text : text.SubstrFromRange( (UInt32) at + 1, text.Length() );
}

/** Whether the pin carries a parameter map (the chain of a script) */
bool
IsParameterMapPin( const CUnrealEdGraphPin& pin )
{GUCEF_TRACE;

    return pin.subCategoryObject.HasSubstr( "NiagaraParameterMap" ) >= 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealNiagaraGraph::CNode::CNode( void )
    : exportIndex( 0 )
    , className()
    , properties( "properties" )
    , pins()
    , functionName()
    , functionScript()
    , scriptName()
    , usage()
    , inputName()
    , dataInterface( -1 )
    , enabled( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CUnrealEdGraphPin*
CUnrealNiagaraGraph::CNode::FindPin( const CORE::CString& name, UInt8 direction ) const
{GUCEF_TRACE;

    for ( size_t p=0; p<pins.size(); ++p )
        if ( pins[ p ].direction == direction && pins[ p ].name == name )
            return &pins[ p ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraGraph::CUnrealNiagaraGraph( void )
    : m_nodes()
    , m_pinsById()
    , m_overrides()
    , m_functions()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealNiagaraGraph::PinKey( Int32 owningNode, const CUnrealGuid& pinId )
{GUCEF_TRACE;

    return CORE::Int32ToString( owningNode ) + "/" + pinId.ToString();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGraph::Load( CUnrealPackage& package, UInt32 graphExportIndex )
{GUCEF_TRACE;

    m_nodes.clear();
    m_pinsById.clear();
    m_overrides.clear();
    m_functions.clear();
    m_problems.clear();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( UInt32 i=0; i<(UInt32) exports.size(); ++i )
    {
        if ( !exports[ i ].outerIndex.IsExport() || exports[ i ].outerIndex.ToExportIndex() != graphExportIndex )
            continue;
        const CORE::CString className = package.GetClassName( exports[ i ] );
        if ( 0 != className.HasSubstr( "NiagaraNode" ) )
            continue;

        CNode node;
        node.exportIndex = i;
        node.className = className.SubstrFromRange( 11, className.Length() );
        CUnrealEdGraphPins reader;
        if ( !reader.Read( package, i, node.pins, &node.properties ) )
        {
            m_problems.push_back( "Node " + exports[ i ].objectName + ": " + reader.GetError() );
            continue;
        }
        const CORE::CDataNode* value = node.properties.FindChild( "FunctionScript" );
        if ( GUCEF_NULL != value )
        {
            node.functionScript = value->GetAttributeValue( "path" ).AsString( CORE::CString::Empty, true );
            node.scriptName = AfterLast( AfterLast( node.functionScript, '.' ), ':' );
        }
        value = node.properties.FindChild( "FunctionDisplayName" );
        if ( GUCEF_NULL != value )
            node.functionName = value->GetValue().AsString( CORE::CString::Empty, true );
        value = node.properties.FindChild( "ScriptType" );
        if ( GUCEF_NULL != value )
            node.usage = AfterLast( value->GetValue().AsString( CORE::CString::Empty, true ), ':' );
        node.usageId = GuidText( node.properties.FindChild( "ScriptTypeId" ) );
        value = node.properties.FindChild( "Input" );
        if ( GUCEF_NULL != value )
            node.inputName = value->GetAttributeValue( "name" ).AsString( CORE::CString::Empty, true );
        value = node.properties.FindChild( "DataInterface" );
        if ( GUCEF_NULL != value )
        {
            const CUnrealPackageIndex index( value->GetValue().AsInt32( 0, true ) );
            if ( index.IsExport() )
                node.dataInterface = (Int32) index.ToExportIndex();
        }
        value = node.properties.FindChild( "EnabledState" );
        if ( GUCEF_NULL != value )
            node.enabled = value->GetValue().AsString( CORE::CString::Empty, true ).HasSubstr( "Disabled" ) < 0;

        const UInt32 nodeIndex = (UInt32) m_nodes.size();
        for ( size_t p=0; p<node.pins.size(); ++p )
        {
            SPinLocation location;
            location.node = nodeIndex;
            location.pin = (UInt32) p;
            m_pinsById[ PinKey( (Int32) i + 1, node.pins[ p ].id ) ] = location;
        }
        if ( !node.functionName.IsNULLOrEmpty() )
            m_functions[ node.functionName ] = nodeIndex;
        m_nodes.push_back( node );
    }

    // the inputs the stack sets: the linked input pins of the parameter map set nodes
    for ( UInt32 n=0; n<(UInt32) m_nodes.size(); ++n )
    {
        const CNode& node = m_nodes[ n ];
        if ( "ParameterMapSet" != node.className )
            continue;
        for ( size_t p=0; p<node.pins.size(); ++p )
        {
            const CUnrealEdGraphPin& pin = node.pins[ p ];
            if ( CUnrealEdGraphPin::DIRECTION_INPUT != pin.direction || IsParameterMapPin( pin ) || pin.linkedTo.empty() )
                continue;
            SPinLocation source;
            if ( Resolve( pin.linkedTo[ 0 ], source ) )
                m_overrides[ pin.name ] = source;
        }
    }
    return !m_nodes.empty();
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraGraph::TNodeVector&
CUnrealNiagaraGraph::GetNodes( void ) const
{GUCEF_TRACE;

    return m_nodes;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraGraph::FindOutput( const CORE::CString& usage ) const
{GUCEF_TRACE;

    return FindOutput( usage, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraGraph::FindOutput( const CORE::CString& usage, const CORE::CString& usageId ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
        if ( "Output" == m_nodes[ n ].className && m_nodes[ n ].usage == usage && ( usageId.IsNULLOrEmpty() || m_nodes[ n ].usageId == usageId ) )
            return (Int32) n;
    return -1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealNiagaraGraph::GuidText( const CORE::CDataNode* guid )
{GUCEF_TRACE;

    if ( GUCEF_NULL == guid )
        return CORE::CString::Empty;
    CORE::CString text = guid->GetValue().AsString( CORE::CString::Empty, true );
    for ( const CORE::CDataNode* part = guid->GetFirstChild(); GUCEF_NULL != part; part = part->GetNext() )
        text += "-" + part->GetValue().AsString( CORE::CString::Empty, true );
    return text;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraGraph::GetModules( const CORE::CString& usage, GUCEF::vector< UInt32 >& nodes ) const
{GUCEF_TRACE;

    GetModules( usage, CORE::CString::Empty, nodes );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraGraph::GetModules( const CORE::CString& usage, const CORE::CString& usageId, GUCEF::vector< UInt32 >& nodes ) const
{GUCEF_TRACE;

    GetModulesOfOutput( FindOutput( usage, usageId ), nodes );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraGraph::GetModulesOfOutput( Int32 output, GUCEF::vector< UInt32 >& nodes ) const
{GUCEF_TRACE;

    nodes.clear();
    if ( output < 0 || (size_t) output >= m_nodes.size() )
        return;

    // from the output back to the input over the parameter map pins
    GUCEF::vector< UInt32 > chain;
    UInt32 current = (UInt32) output;
    for ( UInt32 step=0; step<MAX_CHAIN_LENGTH; ++step )
    {
        const CNode& node = m_nodes[ current ];
        if ( ( "FunctionCall" == node.className || "Assignment" == node.className ) && node.enabled )
            chain.push_back( current );
        bool moved = false;
        for ( size_t p=0; p<node.pins.size() && !moved; ++p )
        {
            const CUnrealEdGraphPin& pin = node.pins[ p ];
            if ( CUnrealEdGraphPin::DIRECTION_INPUT != pin.direction || !IsParameterMapPin( pin ) || pin.linkedTo.empty() )
                continue;
            SPinLocation previous;
            if ( Resolve( pin.linkedTo[ 0 ], previous ) )
            {
                current = previous.node;
                moved = true;
            }
        }
        if ( !moved )
            break;
    }
    for ( size_t c=chain.size(); c-- > 0; )
        nodes.push_back( chain[ c ] );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGraph::FindOverride( const CORE::CString& name, SPinLocation& source ) const
{GUCEF_TRACE;

    TPinMap::const_iterator found = m_overrides.find( name );
    if ( found == m_overrides.end() )
        return false;
    source = (*found).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraGraph::Resolve( const CUnrealEdGraphPinRef& ref, SPinLocation& location ) const
{GUCEF_TRACE;

    TPinMap::const_iterator found = m_pinsById.find( PinKey( ref.owningNode, ref.pinId ) );
    if ( found == m_pinsById.end() )
        return false;
    location = (*found).second;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraGraph::FindFunction( const CORE::CString& functionName ) const
{GUCEF_TRACE;

    TNameMap::const_iterator found = m_functions.find( functionName );
    return found == m_functions.end() ? -1 : (Int32) (*found).second;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealNiagaraGraph::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
