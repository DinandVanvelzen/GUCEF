/*
 *  assetpluginUNREAL: Reads a Niagara emitter: its module stacks and the values of their inputs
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

#include <cmath>
#include <cstdlib>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#include "assetpluginUNREAL_CUnrealNiagaraEmitterReader.h"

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

static const UInt32 MAX_EVALUATION_DEPTH = 32;
static const UInt32 CURVE_KEY_SAMPLES = 64;
static const Float32 PI = 3.14159265358979f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnrealNiagaraValue V;

const char* const A_NAMES[] = { "A", GUCEF_NULL };
const char* const B_NAMES[] = { "B", GUCEF_NULL };

CORE::CString
AfterLast( const CORE::CString& text, char separator )
{GUCEF_TRACE;

    const Int32 at = text.HasChar( separator, false );
    return at < 0 ? text : text.SubstrFromRange( (UInt32) at + 1, text.Length() );
}

/*-------------------------------------------------------------------------*/

Float32 Sine01( Float32 x ) { return std::sin( x * 2.0f * PI ); }
Float32 Cosine01( Float32 x ) { return std::cos( x * 2.0f * PI ); }
Float32 Absolute( Float32 x ) { return std::fabs( x ); }
Float32 Negate( Float32 x ) { return -x; }
Float32 BoolNot( Float32 x ) { return x > 0.5f ? 0.0f : 1.0f; }
Float32 Truncate( Float32 x ) { return (Float32) (Int32) x; }

/*-------------------------------------------------------------------------*/

/** Linear samples of the keys of a rich curve (the "Keys" array of a RichCurve property) over its time range */
bool
SampleKeys( const CORE::CDataNode* curve, GUCEF::vector< Float32 >& samples, Float32& minTime, Float32& maxTime )
{GUCEF_TRACE;

    samples.clear();
    const CORE::CDataNode* keys = GUCEF_NULL != curve ? curve->FindChild( "Keys" ) : GUCEF_NULL;
    GUCEF::vector< std::pair< Float32, Float32 > > points;
    if ( GUCEF_NULL != keys )
        for ( const CORE::CDataNode* key = keys->GetFirstChild(); GUCEF_NULL != key; key = key->GetNext() )
            points.push_back( std::pair< Float32, Float32 >( key->GetAttributeValue( "time" ).AsFloat32( 0.0f, true ), key->GetAttributeValue( "value" ).AsFloat32( 0.0f, true ) ) );
    if ( points.empty() )
    {
        const Float32 value = GUCEF_NULL != curve && GUCEF_NULL != curve->FindChild( "DefaultValue" ) ? curve->FindChild( "DefaultValue" )->GetValue().AsFloat32( 0.0f, true ) : 0.0f;
        samples.push_back( value );
        minTime = 0.0f;
        maxTime = 1.0f;
        return true;
    }
    minTime = points.front().first;
    maxTime = points.back().first;
    const UInt32 count = maxTime > minTime ? CURVE_KEY_SAMPLES : 1;
    for ( UInt32 s=0; s<count; ++s )
    {
        const Float32 t = count > 1 ? minTime + ( maxTime - minTime ) * (Float32) s / (Float32) ( count - 1 ) : minTime;
        size_t k = 0;
        while ( k + 1 < points.size() && points[ k + 1 ].first < t )
            ++k;
        if ( k + 1 >= points.size() )
            samples.push_back( points.back().second );
        else
        {
            const Float32 span = points[ k + 1 ].first - points[ k ].first;
            const Float32 f = span > 1e-8f ? ( t - points[ k ].first ) / span : 0.0f;
            samples.push_back( points[ k ].second + ( points[ k + 1 ].second - points[ k ].second ) * ( f < 0.0f ? 0.0f : ( f > 1.0f ? 1.0f : f ) ) );
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealNiagaraEmitterReader::CUnrealNiagaraEmitterReader( void )
    : m_package( GUCEF_NULL )
    , m_user( GUCEF_NULL )
    , m_name()
    , m_constantPrefix()
    , m_error()
    , m_properties( "properties" )
    , m_graph()
    , m_constants()
    , m_modules()
    , m_stages()
    , m_renderers()
    , m_usages()
    , m_exportProperties()
    , m_overrides()
    , m_loopDuration( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnrealNiagaraEmitterReader::GetExportProperties( UInt32 exportIndex ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, CORE::CDataNode >::iterator found = m_exportProperties.find( exportIndex );
    if ( found != m_exportProperties.end() )
        return &(*found).second;
    if ( GUCEF_NULL == m_package || exportIndex >= (UInt32) m_package->GetExports().size() )
        return GUCEF_NULL;
    CUnrealArchiveReader reader;
    CORE::CDataNode& node = m_exportProperties[ exportIndex ];
    node.SetName( "properties" );
    if ( m_package->OpenPropertyRange( exportIndex, reader ) )
    {
        CUnrealPropertyReader properties( *m_package );
        properties.ReadExport( reader, node, m_package->GetClassName( m_package->GetExports()[ exportIndex ] ) );
    }
    return &node;
}

/*-------------------------------------------------------------------------*/

CUnrealPackage*
CUnrealNiagaraEmitterReader::GetPackage( void ) const
{GUCEF_TRACE;

    return m_package;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraEmitterReader::ExportOf( const CORE::CDataNode* reference ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == reference )
        return -1;
    const CUnrealPackageIndex index( reference->GetValue().AsInt32( 0, true ) );
    return index.IsExport() ? (Int32) index.ToExportIndex() : -1;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::ReadGraphOfScript( Int32 scriptExport )
{GUCEF_TRACE;

    if ( scriptExport < 0 )
        return false;
    const CORE::CDataNode* script = GetExportProperties( (UInt32) scriptExport );
    if ( GUCEF_NULL == script )
        return false;
    const CORE::CDataNode* store = script->FindChild( "RapidIterationParameters" );
    if ( GUCEF_NULL != store )
        m_constants.Read( *store );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::ReadScripts( const CORE::CDataNode& data )
{GUCEF_TRACE;

    static const char* const scripts[] = { "SpawnScriptProps", "UpdateScriptProps", "EmitterSpawnScriptProps", "EmitterUpdateScriptProps", GUCEF_NULL };
    for ( UInt32 s=0; GUCEF_NULL != scripts[ s ]; ++s )
    {
        const CORE::CDataNode* props = data.FindChild( scripts[ s ] );
        if ( GUCEF_NULL != props )
            ReadGraphOfScript( ExportOf( props->FindChild( "Script" ) ) );
    }
    // the graph of the emitter: GraphSource is a NiagaraScriptSource with the NodeGraph
    const Int32 source = ExportOf( data.FindChild( "GraphSource" ) );
    if ( source < 0 )
    {
        m_error = "The emitter has no graph source (its editor data is not in the package)";
        return false;
    }
    const CORE::CDataNode* sourceProperties = GetExportProperties( (UInt32) source );
    const Int32 graph = GUCEF_NULL != sourceProperties ? ExportOf( sourceProperties->FindChild( "NodeGraph" ) ) : -1;
    if ( graph < 0 || !m_graph.Load( *m_package, (UInt32) graph ) )
    {
        m_error = "The graph of the emitter cannot be read";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::CollectModules( void )
{GUCEF_TRACE;

    m_modules.clear();
    for ( size_t u=0; u<m_usages.size(); ++u )
    {
        GUCEF::vector< UInt32 > nodes;
        m_graph.GetModules( m_usages[ u ], nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            const CUnrealNiagaraGraph::CNode& node = m_graph.GetNodes()[ nodes[ n ] ];
            SModule module;
            module.usage = m_usages[ u ];
            module.functionName = node.functionName;
            module.scriptName = "Assignment" == node.className ? CORE::CString( "SetVariables" ) : node.scriptName;
            module.scriptPath = node.functionScript;
            module.node = nodes[ n ];
            m_modules.push_back( module );
        }
    }
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraEmitterReader::SSimulationStage::SSimulationStage( void )
    : name()
    , className()
    , enabled( true )
    , iterations( 1 )
    , executeBehavior( "Always" )
    , iterationSource( "Particles" )
    , modulesFound( false )
    , matchedByOrder( false )
    , modules()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::CollectSimulationStages( const CORE::CDataNode& data )
{GUCEF_TRACE;

    m_stages.clear();
    const CORE::CDataNode* stages = data.FindChild( "SimulationStages" );
    if ( GUCEF_NULL == stages )
        return;
    static const char* const usage = "ParticleSimulationStageScript";
    UInt32 position = 0;
    for ( const CORE::CDataNode* reference = stages->GetFirstChild(); GUCEF_NULL != reference; reference = reference->GetNext(), ++position )
    {
        const Int32 stageExport = ExportOf( reference );
        const CORE::CDataNode* props = stageExport >= 0 ? GetExportProperties( (UInt32) stageExport ) : GUCEF_NULL;
        if ( GUCEF_NULL == props )
            continue;
        SSimulationStage stage;
        stage.className = m_package->GetClassName( m_package->GetExports()[ (size_t) stageExport ] );
        const CORE::CDataNode* value = props->FindChild( "SimulationStageName" );
        stage.name = GUCEF_NULL != value ? value->GetValue().AsString( CORE::CString::Empty, true ) : m_package->GetExports()[ (size_t) stageExport ].objectName;
        value = props->FindChild( "bEnabled" );
        stage.enabled = GUCEF_NULL == value || value->GetValue().AsBool( true, true );
        value = props->FindChild( "Iterations" );
        if ( GUCEF_NULL != value )
            stage.iterations = (UInt32) value->GetValue().AsInt32( 1, true );
        value = props->FindChild( "ExecuteBehavior" );
        if ( GUCEF_NULL != value )
        {
            const CORE::CString text = value->GetValue().AsString( CORE::CString::Empty, true );
            const Int32 colon = text.HasChar( ':', false );
            stage.executeBehavior = colon < 0 ? text : text.SubstrFromRange( (UInt32) colon + 1, text.Length() );
        }
        value = props->FindChild( "IterationSource" );
        if ( GUCEF_NULL != value )
        {
            const CORE::CString text = value->GetValue().AsString( CORE::CString::Empty, true );
            const Int32 colon = text.HasChar( ':', false );
            stage.iterationSource = colon < 0 ? text : text.SubstrFromRange( (UInt32) colon + 1, text.Length() );
        }

        // the script of the stage ends in the output node with the usage id of the script; a script without a usage id
        // has the output node at the position of the stage among the stage outputs
        const Int32 scriptExport = ExportOf( props->FindChild( "Script" ) );
        const CORE::CDataNode* scriptProps = scriptExport >= 0 ? GetExportProperties( (UInt32) scriptExport ) : GUCEF_NULL;
        const CORE::CString usageId = GUCEF_NULL != scriptProps ? CUnrealNiagaraGraph::GuidText( scriptProps->FindChild( "UsageId" ) ) : CORE::CString::Empty;
        Int32 output = -1;
        if ( !usageId.IsNULLOrEmpty() )
            output = m_graph.FindOutput( usage, usageId );
        else
        {
            UInt32 seen = 0;
            for ( size_t n=0; n<m_graph.GetNodes().size() && output < 0; ++n )
                if ( "Output" == m_graph.GetNodes()[ n ].className && m_graph.GetNodes()[ n ].usage == usage && seen++ == position )
                    output = (Int32) n;
            stage.matchedByOrder = output >= 0;
        }
        stage.modulesFound = output >= 0;
        GUCEF::vector< UInt32 > nodes;
        m_graph.GetModulesOfOutput( output, nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            const CUnrealNiagaraGraph::CNode& node = m_graph.GetNodes()[ nodes[ n ] ];
            SModule module;
            module.usage = usage;
            module.functionName = node.functionName;
            module.scriptName = "Assignment" == node.className ? CORE::CString( "SetVariables" ) : node.scriptName;
            module.scriptPath = node.functionScript;
            module.node = nodes[ n ];
            stage.modules.push_back( module );
        }
        m_stages.push_back( stage );
    }
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraEmitterReader::TSimulationStageVector&
CUnrealNiagaraEmitterReader::GetSimulationStages( void ) const
{GUCEF_TRACE;

    return m_stages;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::ReadEmitter( CUnrealPackage& package, UInt32 emitterExport, const CUnrealNiagaraParameterStore& userParameters )
{GUCEF_TRACE;

    m_package = &package;
    m_user = &userParameters;
    m_error.Clear();
    const CORE::CDataNode* emitter = GetExportProperties( emitterExport );
    if ( GUCEF_NULL == emitter )
    {
        m_error = "The emitter cannot be read";
        return false;
    }
    m_name = emitter->FindChild( "UniqueEmitterName" ) != GUCEF_NULL ? emitter->FindChild( "UniqueEmitterName" )->GetValue().AsString( CORE::CString::Empty, true ) : package.GetExports()[ emitterExport ].objectName;

    // a versioned emitter (UE 5) keeps its data per version: the exposed version, else the last
    const CORE::CDataNode* data = emitter;
    const CORE::CDataNode* versions = emitter->FindChild( "VersionData" );
    if ( GUCEF_NULL != versions && GUCEF_NULL != versions->GetFirstChild() )
    {
        const CORE::CString exposed = emitter->FindChild( "ExposedVersion" ) != GUCEF_NULL ? emitter->FindChild( "ExposedVersion" )->GetValue().AsString( CORE::CString::Empty, true ) : CORE::CString::Empty;
        for ( const CORE::CDataNode* version = versions->GetFirstChild(); GUCEF_NULL != version; version = version->GetNext() )
        {
            data = version;
            const CORE::CDataNode* id = version->FindChild( "Version" ) != GUCEF_NULL ? version->FindChild( "Version" )->FindChild( "VersionGuid" ) : GUCEF_NULL;
            if ( GUCEF_NULL != id && id->GetValue().AsString( CORE::CString::Empty, true ) == exposed )
                break;
        }
    }
    m_properties = *data;
    m_properties.SetName( "properties" );
    m_constantPrefix = "Constants." + m_name + ".";

    m_renderers.clear();
    const CORE::CDataNode* renderers = data->FindChild( "RendererProperties" );
    if ( GUCEF_NULL != renderers )
        for ( const CORE::CDataNode* renderer = renderers->GetFirstChild(); GUCEF_NULL != renderer; renderer = renderer->GetNext() )
        {
            const Int32 index = ExportOf( renderer );
            if ( index >= 0 )
                m_renderers.push_back( (UInt32) index );
        }

    m_usages.clear();
    m_usages.push_back( "EmitterSpawnScript" );
    m_usages.push_back( "EmitterUpdateScript" );
    m_usages.push_back( "ParticleSpawnScript" );
    m_usages.push_back( "ParticleSpawnScriptInterpolated" );
    m_usages.push_back( "ParticleUpdateScript" );
    if ( !ReadScripts( *data ) )
        return false;
    CollectModules();
    CollectSimulationStages( *data );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::ReadSystem( CUnrealPackage& package, UInt32 systemExport, const CUnrealNiagaraParameterStore& userParameters )
{GUCEF_TRACE;

    m_package = &package;
    m_user = &userParameters;
    m_error.Clear();
    m_name = "System";
    m_constantPrefix = "Constants.";
    const CORE::CDataNode* system = GetExportProperties( systemExport );
    if ( GUCEF_NULL == system )
    {
        m_error = "The system cannot be read";
        return false;
    }
    m_properties = *system;
    const Int32 spawn = ExportOf( system->FindChild( "SystemSpawnScript" ) );
    const Int32 update = ExportOf( system->FindChild( "SystemUpdateScript" ) );
    ReadGraphOfScript( spawn );
    ReadGraphOfScript( update );

    // the graph of the system scripts: the Source of the version data of the spawn script
    Int32 source = -1;
    const CORE::CDataNode* script = spawn >= 0 ? GetExportProperties( (UInt32) spawn ) : GUCEF_NULL;
    if ( GUCEF_NULL != script )
    {
        source = ExportOf( script->FindChild( "Source" ) );
        const CORE::CDataNode* versions = script->FindChild( "VersionData" );
        for ( const CORE::CDataNode* version = GUCEF_NULL != versions ? versions->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != version && source < 0; version = version->GetNext() )
            source = ExportOf( version->FindChild( "Source" ) );
    }
    const CORE::CDataNode* sourceProperties = source >= 0 ? GetExportProperties( (UInt32) source ) : GUCEF_NULL;
    const Int32 graph = GUCEF_NULL != sourceProperties ? ExportOf( sourceProperties->FindChild( "NodeGraph" ) ) : -1;
    if ( graph < 0 || !m_graph.Load( package, (UInt32) graph ) )
    {
        m_error = "The graph of the system scripts cannot be read";
        return false;
    }
    m_usages.clear();
    m_usages.push_back( "SystemSpawnScript" );
    m_usages.push_back( "SystemUpdateScript" );
    CollectModules();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealNiagaraEmitterReader::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealNiagaraEmitterReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CUnrealNiagaraEmitterReader::GetProperties( void ) const
{GUCEF_TRACE;

    return m_properties;
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraEmitterReader::TModuleVector&
CUnrealNiagaraEmitterReader::GetModules( void ) const
{GUCEF_TRACE;

    return m_modules;
}

/*-------------------------------------------------------------------------*/

const CUnrealNiagaraEmitterReader::SModule*
CUnrealNiagaraEmitterReader::FindModule( const CORE::CString& scriptName, const CORE::CString& usage ) const
{GUCEF_TRACE;

    for ( size_t m=0; m<m_modules.size(); ++m )
        if ( m_modules[ m ].scriptName == scriptName && ( usage.IsNULLOrEmpty() || m_modules[ m ].usage == usage ) )
            return &m_modules[ m ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt32 >&
CUnrealNiagaraEmitterReader::GetRenderers( void ) const
{GUCEF_TRACE;

    return m_renderers;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealNiagaraEmitterReader::GetSwitch( const CORE::CString& functionName, const CORE::CString& input ) const
{GUCEF_TRACE;

    const Int32 node = m_graph.FindFunction( functionName );
    if ( node < 0 )
        return CORE::CString::Empty;
    const CUnrealEdGraphPin* pin = m_graph.GetNodes()[ (size_t) node ].FindPin( input, CUnrealEdGraphPin::DIRECTION_INPUT );
    if ( GUCEF_NULL == pin )
        return CORE::CString::Empty;
    return pin->defaultValue.IsNULLOrEmpty() ? pin->autogeneratedDefaultValue : pin->defaultValue;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraEmitterReader::GetEnumSwitch( const CORE::CString& functionName, const CORE::CString& input ) const
{GUCEF_TRACE;

    const CORE::CString value = GetSwitch( functionName, input );
    if ( 0 != value.HasSubstr( "NewEnumerator" ) )
        return -1;
    return CORE::StringToInt32( value.SubstrFromRange( 13, value.Length() ), -1 );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::GetInputNames( const CORE::CString& functionName, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    const CORE::CString prefix = m_constantPrefix + functionName + ".";
    const CORE::CString overridePrefix = functionName + ".";
    for ( size_t p=0; p<m_constants.GetParameters().size(); ++p )
    {
        const CORE::CString& name = m_constants.GetParameters()[ p ].name;
        if ( 0 == name.HasSubstr( prefix ) )
            names.push_back( name.SubstrFromRange( prefix.Length(), name.Length() ) );
    }
    const CUnrealNiagaraGraph::TNodeVector& nodes = m_graph.GetNodes();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        if ( "ParameterMapSet" != nodes[ n ].className )
            continue;
        for ( size_t p=0; p<nodes[ n ].pins.size(); ++p )
        {
            const CUnrealEdGraphPin& pin = nodes[ n ].pins[ p ];
            if ( CUnrealEdGraphPin::DIRECTION_INPUT == pin.direction && !pin.linkedTo.empty() && 0 == pin.name.HasSubstr( overridePrefix ) )
                names.push_back( "*" + pin.name.SubstrFromRange( overridePrefix.Length(), pin.name.Length() ) );
        }
    }
    const Int32 node = m_graph.FindFunction( functionName );
    if ( node >= 0 )
        for ( size_t p=0; p<nodes[ (size_t) node ].pins.size(); ++p )
        {
            const CUnrealEdGraphPin& pin = nodes[ (size_t) node ].pins[ p ];
            if ( CUnrealEdGraphPin::DIRECTION_INPUT == pin.direction && "Type" != pin.category && pin.subCategoryObject.HasSubstr( "ParameterMap" ) < 0 && !pin.defaultValue.IsNULLOrEmpty() )
                names.push_back( "?" + pin.name + "=" + pin.defaultValue );
            else
            if ( CUnrealEdGraphPin::DIRECTION_INPUT == pin.direction && "Type" == pin.category && pin.subCategoryObject.HasSubstr( "ParameterMap" ) < 0 )
                names.push_back( "?" + pin.name + "=" + pin.defaultValue );
        }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::HasInput( const CORE::CString& functionName, const CORE::CString& input ) const
{GUCEF_TRACE;

    CUnrealNiagaraGraph::SPinLocation source;
    if ( m_graph.FindOverride( functionName + "." + input, source ) )
        return true;
    if ( GUCEF_NULL != m_constants.Find( m_constantPrefix + functionName + "." + input ) )
        return true;
    return !GetSwitch( functionName, input ).IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealNiagaraEmitterReader::FindDataInterface( const CORE::CString& functionName, const CORE::CString& input ) const
{GUCEF_TRACE;

    CUnrealNiagaraGraph::SPinLocation source;
    if ( m_graph.FindOverride( functionName + "." + input, source ) )
    {
        const CUnrealNiagaraGraph::CNode& node = m_graph.GetNodes()[ source.node ];
        if ( "Input" == node.className && node.dataInterface >= 0 )
            return node.dataInterface;
    }
    const CORE::CString tail = "." + functionName + "." + input;
    const CUnrealNiagaraParameterStore::TParameterVector& parameters = m_constants.GetParameters();
    for ( size_t p=0; p<parameters.size(); ++p )
        if ( parameters[ p ].dataInterface >= 0 && parameters[ p ].name.EndsWith( tail ) )
            return parameters[ p ].dataInterface;
    return -1;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetInput( const CORE::CString& functionName, const CORE::CString& input ) const
{GUCEF_TRACE;

    return GetInputAt( functionName, input, 0 );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetFirstInput( const CORE::CString& functionName, const char* const* names, UInt32 depth, const CUnrealNiagaraValue& fallback ) const
{GUCEF_TRACE;

    for ( UInt32 n=0; GUCEF_NULL != names[ n ]; ++n )
        if ( HasInput( functionName, names[ n ] ) )
            return GetInputAt( functionName, names[ n ], depth );
    return fallback;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetInputAt( const CORE::CString& functionName, const CORE::CString& input, UInt32 depth ) const
{GUCEF_TRACE;

    if ( depth > MAX_EVALUATION_DEPTH )
        return V::Unknown( "the dynamic inputs nest too deep" );

    // linked by the stack
    CUnrealNiagaraGraph::SPinLocation source;
    if ( m_graph.FindOverride( functionName + "." + input, source ) )
        return EvaluatePin( source, depth + 1 );

    // a constant of the compiled script
    // the index of a curve has a linked default in the module (the normalised age): only a link of the stack changes it
    if ( input.EndsWith( "Curve Index" ) || input.EndsWith( "CurveIndex" ) )
        return V::Ramp( V::DOMAIN_PARTICLE_AGE );

    const CORE::CString constant = m_constantPrefix + functionName + "." + input;
    const CUnrealNiagaraParameterStore::SParameter* parameter = m_constants.Find( constant );
    if ( GUCEF_NULL != parameter )
    {
        if ( parameter->dataInterface >= 0 )
            return ReadCurve( (UInt32) parameter->dataInterface );
        const UInt32 components = CUnrealNiagaraParameterStore::GetComponentCount( parameter->typeName );
        Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( components > 0 && m_constants.GetFloats( constant, components, values ) )
            return V::Constant( components, values );
        return V::Unknown( "the constant " + constant + " of type " + parameter->typeName + " cannot be read" );
    }

    // a static switch
    const CORE::CString value = GetSwitch( functionName, input );
    if ( !value.IsNULLOrEmpty() )
    {
        if ( value.Equals( "true", false ) )
            return V::Scalar( 1.0f );
        if ( value.Equals( "false", false ) )
            return V::Scalar( 0.0f );
        if ( 0 == value.HasSubstr( "NewEnumerator" ) )
            return V::Scalar( (Float32) CORE::StringToInt32( value.SubstrFromRange( 13, value.Length() ), 0 ) );
        // a number or a vector "x,y,z"
        const CORE::CString::StringVector parts = value.ParseElements( ',', false );
        Float32 numbers[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 count = 0;
        for ( size_t p=0; p<parts.size() && count<4; ++p )
            numbers[ count++ ] = (Float32) std::atof( parts[ p ].C_String() );
        if ( count > 0 )
            return V::Constant( count, numbers );
    }
    return V::Unknown( "the input " + functionName + "." + input + " is not set" );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::EvaluatePin( const CUnrealNiagaraGraph::SPinLocation& source, UInt32 depth ) const
{GUCEF_TRACE;

    const CUnrealNiagaraGraph::CNode& node = m_graph.GetNodes()[ source.node ];
    const CUnrealEdGraphPin& pin = node.pins[ source.pin ];
    if ( "FunctionCall" == node.className )
        return EvaluateDynamicInput( source.node, pin.name, depth );
    if ( "ParameterMapGet" == node.className )
        return GetParameterAt( pin.name, depth + 1 );
    if ( "Input" == node.className )
    {
        if ( node.dataInterface >= 0 )
            return ReadCurve( (UInt32) node.dataInterface );
        return V::Unknown( "the input " + node.inputName );
    }
    return V::Unknown( "a value of a " + node.className + " node" );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetParameter( const CORE::CString& name ) const
{GUCEF_TRACE;

    return GetParameterAt( name, 0 );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetAssignedValue( const CORE::CString& name, UInt32 depth ) const
{GUCEF_TRACE;

    // the value a Set Variables module of the stack gives the attribute: the spawn script's first, it holds for the life of the particle
    static const char* const usages[] = { "ParticleSpawnScript", "ParticleSpawnScriptInterpolated", "EmitterSpawnScript", "SystemSpawnScript", "ParticleUpdateScript", "EmitterUpdateScript", "SystemUpdateScript", GUCEF_NULL };
    for ( UInt32 u=0; GUCEF_NULL != usages[ u ]; ++u )
        for ( size_t m=0; m<m_modules.size(); ++m )
        {
            const SModule& module = m_modules[ m ];
            if ( "SetVariables" != module.scriptName || module.usage != usages[ u ] )
                continue;
            const CORE::CDataNode* targets = m_graph.GetNodes()[ module.node ].properties.FindChild( "AssignmentTargets" );
            const CORE::CDataNode* defaults = m_graph.GetNodes()[ module.node ].properties.FindChild( "AssignmentDefaultValues" );
            UInt32 index = 0;
            for ( const CORE::CDataNode* target = GUCEF_NULL != targets ? targets->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != target; target = target->GetNext(), ++index )
            {
                if ( !target->GetAttributeValue( "name" ).AsString( CORE::CString::Empty, true ).Equals( name, false ) )
                    continue;
                if ( HasInput( module.functionName, name ) )
                    return GetInputAt( module.functionName, name, depth + 1 );
                // the default of the assignment: a parameter name, or the value of the target variable itself
                CORE::CString text;
                const CORE::CDataNode* value = GUCEF_NULL;
                if ( GUCEF_NULL != defaults )
                {
                    value = defaults->GetFirstChild();
                    for ( UInt32 i=0; i<index && GUCEF_NULL != value; ++i )
                        value = value->GetNext();
                }
                if ( GUCEF_NULL != value )
                    text = value->GetValue().AsString( CORE::CString::Empty, true );
                if ( !text.IsNULLOrEmpty() && !text.Equals( name, false ) )
                    return GetParameterAt( text, depth + 1 );
                return V::Unknown( "the default of the assignment of " + name );
            }
        }
    return V::Unknown( "the parameter " + name );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::GetParameterAt( const CORE::CString& name, UInt32 depth ) const
{GUCEF_TRACE;

    if ( depth > MAX_EVALUATION_DEPTH )
        return V::Unknown( "the parameters refer to each other too deep" );
    if ( !m_overrides.empty() )
    {
        GUCEF::map< CORE::CString, CUnrealNiagaraValue >::const_iterator overridden = m_overrides.find( name );
        if ( overridden != m_overrides.end() )
            return (*overridden).second;
    }
    if ( 0 == name.HasSubstr( "User." ) && GUCEF_NULL != m_user )
    {
        const CUnrealNiagaraParameterStore::SParameter* parameter = m_user->Find( name );
        if ( GUCEF_NULL != parameter )
        {
            if ( parameter->dataInterface >= 0 )
                return ReadCurve( (UInt32) parameter->dataInterface );
            const UInt32 components = CUnrealNiagaraParameterStore::GetComponentCount( parameter->typeName );
            Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            if ( components > 0 && m_user->GetFloats( name, components, values ) )
                return V::Constant( components, values );
        }
        return V::Unknown( "the user parameter " + name );
    }
    if ( "Particles.NormalizedAge" == name )
        return V::Ramp( V::DOMAIN_PARTICLE_AGE );
    if ( "Emitter.NormalizedLoopAge" == name || "Emitter.NormalizedAge" == name || "System.NormalizedLoopAge" == name )
        return V::Ramp( V::DOMAIN_EMITTER_AGE );
    if ( m_loopDuration > 0.0f && ( "Emitter.Age" == name || "Emitter.LoopedAge" == name || "System.Age" == name || "System.LoopedAge" == name ) )
        return V::Combine( V::Ramp( V::DOMAIN_EMITTER_AGE ), V::Scalar( m_loopDuration ), V::OPERATION_MULTIPLY );
    if ( "Engine.DeltaTime" == name || "Engine.InverseDeltaTime" == name )
        return V::Scalar( "Engine.DeltaTime" == name ? 1.0f / 60.0f : 60.0f );
    if ( "Engine.Owner.Scale" == name )
    {
        const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
        return V::Constant( 3, one );
    }
    if ( "Engine.Owner.Position" == name || "Engine.Owner.Velocity" == name || "Engine.Emitter.SimulationPosition" == name || "Engine.Owner.SystemLocalToWorld" == name )
    {
        const Float32 zero[ 3 ] = { 0.0f, 0.0f, 0.0f };
        return V::Constant( 3, zero );
    }
    if ( "Particles.Age" == name )
    {
        // the age over the normalised age: times the mean lifetime
        const SModule* initialize = FindModule( "InitializeParticle" );
        if ( GUCEF_NULL != initialize )
        {
            V lifetime = 0 == GetEnumSwitch( initialize->functionName, "Lifetime Mode" ) ? GetInputAt( initialize->functionName, "Lifetime", depth + 1 ) :
                         V::Combine( GetInputAt( initialize->functionName, "Lifetime Min", depth + 1 ), GetInputAt( initialize->functionName, "Lifetime Max", depth + 1 ), V::OPERATION_ADD );
            if ( 0 != GetEnumSwitch( initialize->functionName, "Lifetime Mode" ) )
                lifetime = V::Combine( lifetime, V::Scalar( 0.5f ), V::OPERATION_MULTIPLY );
            if ( lifetime.known )
                return V::Combine( V::Ramp( V::DOMAIN_PARTICLE_AGE ), V::Scalar( lifetime.GetAverage( 0 ) ), V::OPERATION_MULTIPLY );
        }
    }
    if ( 0 == name.HasSubstr( "Particles." ) || 0 == name.HasSubstr( "Emitter." ) || 0 == name.HasSubstr( "System." ) || 0 == name.HasSubstr( "Local." ) )
        return GetAssignedValue( name, depth );
    return V::Unknown( "the parameter " + name );
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::SetLoopDuration( Float32 seconds ) const
{GUCEF_TRACE;

    m_loopDuration = seconds;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::SetParameterOverride( const CORE::CString& name, const CUnrealNiagaraValue& value )
{GUCEF_TRACE;

    m_overrides[ name ] = value;
}

/*-------------------------------------------------------------------------*/

void
CUnrealNiagaraEmitterReader::ClearParameterOverrides( void )
{GUCEF_TRACE;

    m_overrides.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealNiagaraEmitterReader::GetModuleScriptParameters( const SModule& module, const CUnrealObjectPathResolver* resolver,
                                                         CORE::CString::StringVector& reads, CORE::CString::StringVector& writes ) const
{GUCEF_TRACE;

    reads.clear();
    writes.clear();
    if ( GUCEF_NULL == m_package || module.scriptPath.IsNULLOrEmpty() )
        return false;

    // the graph of the script: <script path>:<source>:<graph>
    const CORE::CString prefix = module.scriptPath + ":";
    CUnrealPackage* package = m_package;
    CUnrealPackage opened;
    Int32 graphExport = -1;
    for ( int attempt=0; attempt<2 && graphExport < 0; ++attempt )
    {
        if ( 1 == attempt )
        {
            CORE::CString vfsPath;
            if ( GUCEF_NULL == resolver || !resolver->Resolve( module.scriptPath, vfsPath ) || !opened.Open( vfsPath ) )
                return false;
            package = &opened;
        }
        const CUnrealPackage::TExportVector& exports = package->GetExports();
        for ( UInt32 e=0; e<(UInt32) exports.size(); ++e )
        {
            if ( "NiagaraGraph" != package->GetClassName( exports[ e ] ) )
                continue;
            if ( 0 == package->GetExportPath( e ).HasSubstr( prefix ) )
            {
                graphExport = (Int32) e;
                break;
            }
        }
    }
    if ( graphExport < 0 )
        return false;

    CUnrealNiagaraGraph graph;
    if ( !graph.Load( *package, (UInt32) graphExport ) )
        return false;

    const CUnrealNiagaraGraph::TNodeVector& nodes = graph.GetNodes();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const bool isGet = "ParameterMapGet" == nodes[ n ].className;
        if ( !isGet && "ParameterMapSet" != nodes[ n ].className )
            continue;
        for ( size_t p=0; p<nodes[ n ].pins.size(); ++p )
        {
            const CUnrealEdGraphPin& pin = nodes[ n ].pins[ p ];
            if ( pin.name.IsNULLOrEmpty() || "Source" == pin.name || "Add" == pin.name || "Dest" == pin.name || "None" == pin.name )
                continue;
            if ( pin.subCategoryObject.HasSubstr( "NiagaraParameterMap" ) >= 0 )
                continue;
            if ( isGet != ( CUnrealEdGraphPin::DIRECTION_OUTPUT == pin.direction ) )
                continue;
            const Int32 dot = pin.subCategoryObject.HasChar( '.', false );
            const CORE::CString type = dot < 0 ? pin.subCategoryObject : pin.subCategoryObject.SubstrFromRange( (UInt32) dot + 1, pin.subCategoryObject.Length() );
            const CORE::CString entry = pin.name + "|" + type;
            CORE::CString::StringVector& list = isGet ? reads : writes;
            bool known = false;
            for ( size_t k=0; k<list.size() && !known; ++k )
                known = list[ k ] == entry;
            if ( !known )
                list.push_back( entry );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::ReadCurve( UInt32 dataInterfaceExport ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_package || dataInterfaceExport >= (UInt32) m_package->GetExports().size() )
        return V::Unknown( "a data interface that is not in the package" );
    const CORE::CString className = m_package->GetClassName( m_package->GetExports()[ dataInterfaceExport ] );
    UInt32 components = 0;
    if ( "NiagaraDataInterfaceCurve" == className )
        components = 1;
    else
    if ( "NiagaraDataInterfaceVector2DCurve" == className )
        components = 2;
    else
    if ( "NiagaraDataInterfaceVectorCurve" == className )
        components = 3;
    else
    if ( "NiagaraDataInterfaceVector4Curve" == className || "NiagaraDataInterfaceColorCurve" == className )
        components = 4;
    else
        return V::Unknown( "the data interface " + className );

    const CORE::CDataNode* properties = GetExportProperties( dataInterfaceExport );
    if ( GUCEF_NULL == properties )
        return V::Unknown( "the curve cannot be read" );

    // the table the shaders sample (ShaderLUT), else the keys
    GUCEF::vector< Float32 > table;
    CUnrealNiagaraParameterStore::GetFloatArray( properties->FindChild( "ShaderLUT" ), table );
    if ( table.size() >= components )
    {
        const Float32 minTime = GUCEF_NULL != properties->FindChild( "LUTMinTime" ) ? properties->FindChild( "LUTMinTime" )->GetValue().AsFloat32( 0.0f, true ) : 0.0f;
        const Float32 maxTime = GUCEF_NULL != properties->FindChild( "LUTMaxTime" ) ? properties->FindChild( "LUTMaxTime" )->GetValue().AsFloat32( 1.0f, true ) : 1.0f;
        return V::Curve( components, table, minTime, maxTime );
    }
    static const char* const single[] = { "Curve", GUCEF_NULL };
    static const char* const vector2[] = { "XCurve", "YCurve", GUCEF_NULL };
    static const char* const vector3[] = { "XCurve", "YCurve", "ZCurve", GUCEF_NULL };
    static const char* const vector4[] = { "XCurve", "YCurve", "ZCurve", "WCurve", GUCEF_NULL };
    static const char* const colour[] = { "RedCurve", "GreenCurve", "BlueCurve", "AlphaCurve", GUCEF_NULL };
    const char* const* names = 1 == components ? single : ( 2 == components ? vector2 : ( 3 == components ? vector3 : ( "NiagaraDataInterfaceColorCurve" == className ? colour : vector4 ) ) );
    GUCEF::vector< GUCEF::vector< Float32 > > channels( components );
    Float32 minTime = 0.0f, maxTime = 0.0f;
    bool first = true;
    for ( UInt32 c=0; c<components; ++c )
    {
        Float32 lo = 0.0f, hi = 1.0f;
        SampleKeys( properties->FindChild( names[ c ] ), channels[ c ], lo, hi );
        if ( channels[ c ].size() > 1 )
        {
            minTime = first ? lo : ( lo < minTime ? lo : minTime );
            maxTime = first ? hi : ( hi > maxTime ? hi : maxTime );
            first = false;
        }
    }
    if ( first )
        maxTime = 1.0f;
    // one common time axis: resample every channel over it
    const UInt32 count = first ? 1 : CURVE_KEY_SAMPLES;
    for ( UInt32 s=0; s<count; ++s )
    {
        const Float32 t = count > 1 ? minTime + ( maxTime - minTime ) * (Float32) s / (Float32) ( count - 1 ) : minTime;
        for ( UInt32 c=0; c<components; ++c )
        {
            Float32 lo = 0.0f, hi = 1.0f;
            GUCEF::vector< Float32 > samples;
            SampleKeys( properties->FindChild( names[ c ] ), samples, lo, hi );
            if ( samples.size() <= 1 )
                table.push_back( samples.empty() ? 0.0f : samples[ 0 ] );
            else
            {
                Float32 x = hi > lo ? ( t - lo ) / ( hi - lo ) : 0.0f;
                x = x < 0.0f ? 0.0f : ( x > 1.0f ? 1.0f : x );
                const Float32 position = x * (Float32) ( samples.size() - 1 );
                UInt32 i0 = (UInt32) position;
                if ( i0 >= samples.size() - 1 )
                    i0 = (UInt32) samples.size() - 2;
                const Float32 f = position - (Float32) i0;
                table.push_back( samples[ i0 ] + ( samples[ i0 + 1 ] - samples[ i0 ] ) * f );
            }
        }
    }
    return V::Curve( components, table, minTime, maxTime );
}

/*-------------------------------------------------------------------------*/

CUnrealNiagaraValue
CUnrealNiagaraEmitterReader::EvaluateDynamicInput( UInt32 nodeIndex, const CORE::CString& output, UInt32 depth ) const
{GUCEF_TRACE;

    const CUnrealNiagaraGraph::CNode& node = m_graph.GetNodes()[ nodeIndex ];
    const CORE::CString& fn = node.functionName;
    const CORE::CString& script = node.scriptName;
    const UInt32 d = depth + 1;

    #define IN( name ) GetInputAt( fn, name, d )

    // arithmetic
    if ( "Multiply_Float" == script || "Multiply_Vector" == script || "Multiply_Int" == script || "MultiplyLinearColor" == script || "Multiply_Vector2D" == script || "Multiply_Vector4" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_MULTIPLY );
    if ( "Add_Float" == script || "Add_Vector" == script || "Add_Vector2" == script || "Add_Int" == script || "Add_LinearColor" == script || "Add_Vector4" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_ADD );
    if ( "Subtract_Float" == script || "Subtract_Vector" == script || "Subtract_Vector2" == script || "Subtract_Int" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_SUBTRACT );
    if ( "Divide_Float" == script || "Divide_Vector" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_DIVIDE );
    if ( "Max_Float" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_MAXIMUM );
    if ( "Min_Float" == script )
        return V::Combine( IN( "A" ), IN( "B" ), V::OPERATION_MINIMUM );
    if ( "Multiply_VectorByFloat" == script || "Multiply_Vector2D_ByFloat" == script || "Multiply_LinearColorByFloat" == script )
    {
        static const char* const vectors[] = { "Vector", "Vector2D", "Vector 2D", "LinearColor", "Linear Color", "A", GUCEF_NULL };
        static const char* const floats[] = { "Float", "Scale", "B", GUCEF_NULL };
        return V::Combine( GetFirstInput( fn, vectors, d, V::Unknown( "the vector of " + fn ) ), GetFirstInput( fn, floats, d, V::Unknown( "the float of " + fn ) ), V::OPERATION_MULTIPLY );
    }
    if ( "Lerp_Float" == script || "Lerp_Vector" == script || "Lerp_LinearColor" == script )
        return V::Lerp( IN( "A" ), IN( "B" ), IN( "Alpha" ) );
    if ( "ClampFloat" == script )
    {
        static const char* const values[] = { "Float", "Value", "Input", GUCEF_NULL };
        static const char* const lows[] = { "Min", "Minimum", GUCEF_NULL };
        static const char* const highs[] = { "Max", "Maximum", GUCEF_NULL };
        const V value = GetFirstInput( fn, values, d, V::Unknown( "the value of " + fn ) );
        return V::Combine( V::Combine( value, GetFirstInput( fn, lows, d, V::Scalar( 0.0f ) ), V::OPERATION_MAXIMUM ), GetFirstInput( fn, highs, d, V::Scalar( 1.0f ) ), V::OPERATION_MINIMUM );
    }
    if ( "Abs_Float" == script )
    {
        static const char* const values[] = { "Float", "Value", "A", "Input", GUCEF_NULL };
        return GetFirstInput( fn, values, d, V::Unknown( "the value of " + fn ) ).Apply( Absolute );
    }
    if ( "Sine" == script || "Cosine" == script )
    {
        static const char* const values[] = { "Normalized Angle", "NormalizedAngle", "Angle", "Value", GUCEF_NULL };
        const V angle = GetFirstInput( fn, values, d, V::Unknown( "the angle of " + fn ) );
        return angle.Apply( "Sine" == script ? Sine01 : Cosine01 );
    }
    if ( "Boolean_NotOperation" == script )
        return IN( "Bool" ).Apply( BoolNot );
    if ( "MakeIntFromFloat" == script )
        return IN( "Float" ).Apply( Truncate );

    // random ranges: the range is the value
    if ( "RandomRangeFloat" == script || "UniformRangedFloat" == script || "RandomRangeVector" == script || "UniformRangedVector" == script || "RandomRangeVector2D" == script ||
         "UniformRangedVector2D" == script || "UniformRangedLinearColor" == script || "RandomRangeLinearColor" == script || "RandomRangeInt" == script || "UniformRangedInt" == script ||
         "UniformAOrBFloat" == script || "RandomRangeVector4" == script )
    {
        static const char* const lows[] = { "Minimum", "Min", "A", GUCEF_NULL };
        static const char* const highs[] = { "Maximum", "Max", "B", GUCEF_NULL };
        const V lo = GetFirstInput( fn, lows, d, V::Unknown( "the minimum of " + fn ) );
        const V hi = GetFirstInput( fn, highs, d, V::Unknown( "the maximum of " + fn ) );
        if ( !lo.known )
            return lo;
        if ( !hi.known )
            return hi;
        // the range of each component: from the lower to the upper of both ends
        V range = V::Combine( lo, hi, V::OPERATION_MINIMUM );
        const V upper = V::Combine( lo, hi, V::OPERATION_MAXIMUM );
        for ( size_t i=0; i<range.high.size() && i<upper.high.size(); ++i )
            range.high[ i ] = upper.high[ i ];
        return range;
    }

    // curves
    if ( "FloatFromCurve" == script || "VectorFromCurve" == script || "ColorFromCurve" == script || "Vector2DFromCurve" == script || "Vector4FromCurve" == script )
    {
        static const char* const curves[] = { "FloatCurve", "VectorCurve", "ColorCurve", "Vector2DCurve", "Vector4Curve", "Curve", GUCEF_NULL };
        static const char* const indices[] = { "CurveIndex", "Curve Index", GUCEF_NULL };
        static const char* const scales[] = { "Scale Curve", "ScaleCurve", "Scale", "Scale Color", "ColorScale", "Scale Vector", GUCEF_NULL };
        const V curve = GetFirstInput( fn, curves, d, V::Unknown( "the curve of " + fn ) );
        const V index = GetFirstInput( fn, indices, d, V::Ramp( V::DOMAIN_PARTICLE_AGE ) );
        V value = curve.SampleCurve( index );
        const V scale = GetFirstInput( fn, scales, d, V::Scalar( 1.0f ) );
        if ( scale.known )
            value = V::Combine( value, scale, V::OPERATION_MULTIPLY );
        return value;
    }

    // conversions
    if ( "VectorFromFloat" == script )
        return IN( "Value" ).Resize( 3 );
    if ( "Vector2DFromFloat" == script )
        return IN( "Value" ).Resize( 2 );
    if ( "MakeVector4_FromFloat" == script )
        return IN( "Value" ).Resize( 4 );
    if ( "MakeVector" == script || "MakeVector2D" == script || "MakeVector4" == script || "MakeLinearColorFromFloat4" == script )
    {
        static const char* const xyzw[] = { "X", "Y", "Z", "W" };
        static const char* const rgba[] = { "R", "G", "B", "A" };
        const UInt32 count = "MakeVector2D" == script ? 2 : ( "MakeVector" == script ? 3 : 4 );
        GUCEF::vector< V > parts;
        for ( UInt32 c=0; c<count; ++c )
        {
            const char* names[] = { xyzw[ c ], rgba[ c ], GUCEF_NULL };
            parts.push_back( GetFirstInput( fn, names, d, V::Scalar( 0.0f ) ) );
        }
        return V::Join( parts );
    }
    if ( "MakeLinearColorFromVectorAndFloat" == script )
    {
        static const char* const rgb[] = { "Vector", "RGB", "Color", GUCEF_NULL };
        static const char* const alpha[] = { "Float", "Alpha", "A", GUCEF_NULL };
        GUCEF::vector< V > parts;
        parts.push_back( GetFirstInput( fn, rgb, d, V::Unknown( "the colour of " + fn ) ).Resize( 3 ) );
        parts.push_back( GetFirstInput( fn, alpha, d, V::Scalar( 1.0f ) ) );
        return V::Join( parts );
    }
    if ( "MakeVectorFromLinearColorRGB" == script )
        return IN( "LinearColor" ).Resize( 3 );
    if ( "MakeVector4_FromLinearColor" == script )
        return IN( "LinearColor" ).Resize( 4 );
    if ( "MakeFloatFromLinearColor" == script || "MakeFloatFromVector" == script )
    {
        static const char* const values[] = { "LinearColor", "Linear Color", "Vector", GUCEF_NULL };
        const V vector = GetFirstInput( fn, values, d, V::Unknown( "the vector of " + fn ) );
        const Int32 channel = GetEnumSwitch( fn, "Channel" ) >= 0 ? GetEnumSwitch( fn, "Channel" ) : GetEnumSwitch( fn, "Component" );
        return vector.GetComponent( channel >= 0 ? (UInt32) channel : 0 );
    }
    if ( "MakeCustomFloatFromBool" == script )
    {
        const V condition = IN( "Bool" );
        if ( !condition.known )
            return condition;
        return condition.GetAverage( 0 ) > 0.5f ? IN( "True Float" ) : IN( "False Float" );
    }
    if ( "ConvertVectorToPosition" == script || "ConvertPositionToVector" == script )
    {
        static const char* const values[] = { "Input Position", "Input Vector", "Position", "Vector", GUCEF_NULL };
        return GetFirstInput( fn, values, d, V::Unknown( "the value of " + fn ) );
    }
    if ( "HueShiftLinearColor" == script )
    {
        static const char* const colours[] = { "LinearColor", "Linear Color", "Color", GUCEF_NULL };
        V colour = GetFirstInput( fn, colours, d, V::Unknown( "the colour of " + fn ) );
        colour.note = "the hue shift is not applied";
        return colour;
    }
    if ( "AngleConversion" == script || "NormalizedAngleToDegrees" == script )
    {
        static const char* const values[] = { "Angle", "Normalized Angle", "Input", GUCEF_NULL };
        const V angle = GetFirstInput( fn, values, d, V::Unknown( "the angle of " + fn ) );
        if ( "NormalizedAngleToDegrees" == script )
            return V::Combine( angle, V::Scalar( 360.0f ), V::OPERATION_MULTIPLY );
        // the input and output units: 0 degrees, 1 radians, 2 normalised angle
        const Int32 from = GetEnumSwitch( fn, "Angle Input" );
        const Int32 to = GetEnumSwitch( fn, "Angle Output" );
        const Float32 toDegrees[ 3 ] = { 1.0f, 180.0f / PI, 360.0f };
        if ( from < 0 || from > 2 || to < 0 || to > 2 )
            return angle;
        return V::Combine( angle, V::Scalar( toDegrees[ from ] / toDegrees[ to ] ), V::OPERATION_MULTIPLY );
    }
    #undef IN

    return V::Unknown( "the dynamic input " + script + " (" + fn + "." + output + ")" );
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
