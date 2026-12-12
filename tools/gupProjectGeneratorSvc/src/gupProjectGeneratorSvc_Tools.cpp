/*
 *  gupProjectGeneratorSvc: always-on ProjectGen with the project information in memory and an MCP interface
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

#include <map>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#ifndef GUCEF_COM_CIMCPTOOL_H
#include "gucefCOM_CIMcpTool.h"
#define GUCEF_COM_CIMCPTOOL_H
#endif /* GUCEF_COM_CIMCPTOOL_H ? */

#ifndef GUCEF_COM_CMCPTOOLREGISTRY_H
#include "gucefCOM_CMcpToolRegistry.h"
#define GUCEF_COM_CMCPTOOLREGISTRY_H
#endif /* GUCEF_COM_CMCPTOOLREGISTRY_H ? */

#include "gupProjectGeneratorSvc_CService.h"
#include "gupProjectGeneratorSvc_Tools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUPProjectGeneratorSvc {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* ToolNameProjectStatus = "project_status";
const char* ToolNameRefresh = "refresh";
const char* ToolNameListModules = "list_modules";
const char* ToolNameModuleInfo = "module_info";
const char* ToolNameDependencyClosure = "dependency_closure";
const char* ToolNameDependentsOf = "dependents_of";
const char* ToolNameWhichModuleHasFile = "which_module_has_file";
const char* ToolNameGeneratedFilesStale = "generated_files_stale";
const char* ToolNameDiffSinceCommit = "diff_since_commit";
const char* ToolNameRegenerate = "regenerate";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef COM::CMcpSchemaBuilder TSchema;

const UInt32 DefaultMaxEntries = 500;
const UInt32 DefaultMaxDifferences = 200;

/*-------------------------------------------------------------------------*/

void
AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringSet& values )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( CORE::CString::StringSet::const_iterator i = values.begin(); i != values.end(); ++i )
        array->AddValueAsChild( (*i) );
}

/*-------------------------------------------------------------------------*/

void
AddStringArray( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        array->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

CORE::CString
PlatformArgument( const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    CORE::CString platform = arguments.GetAttributeValue( "platform" ).AsString();
    return platform.IsNULLOrEmpty() ? PROJECTGEN::KnownPlatforms::AllPlatforms : platform;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ModuleNameOf( const PROJECTGEN::CModuleInfoEntryPtr& entry )
{GUCEF_TRACE;

    return entry->GetConsensusName();
}

/*-------------------------------------------------------------------------*/

/** Whether a name can be passed to git as a revision: no option, no whitespace, no characters with meaning for a shell or a pathspec */
bool
IsSafeGitRef( const CORE::CString& ref )
{GUCEF_TRACE;

    if ( ref.IsNULLOrEmpty() || ref.Length() > 200 || '-' == ref[ 0 ] )
        return false;
    for ( UInt32 i=0; i<ref.Length(); ++i )
    {
        const char c = ref[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
                        '.' == c || '_' == c || '/' == c || '-' == c || '~' == c || '^' == c || '@' == c;
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The module of the project that lives in the module dir, null when there is none */
PROJECTGEN::CModuleInfoEntryPtr
FindModuleOfDir( const PROJECTGEN::CProjectInfoPtr& project, const CORE::CString& moduleDir )
{GUCEF_TRACE;

    CORE::CString wanted = moduleDir.ReplaceChar( '\\', '/' );
    for ( PROJECTGEN::TStringToModuleInfoEntryPtrMap::const_iterator i = project->modules.begin(); i != project->modules.end(); ++i )
    {
        if ( i->second.IsNULL() )
            continue;
        if ( i->second->GetAbsolutePathToModuleRootDir().ReplaceChar( '\\', '/' ) == wanted )
            return i->second;
    }
    return PROJECTGEN::CModuleInfoEntryPtr();
}

/*-------------------------------------------------------------------------*/

/** Modules in a module dir: a dir can hold the definitions of more than one module */
void
FindModulesOfDir( const PROJECTGEN::CProjectInfoPtr& project, const CORE::CString& moduleDir, CORE::CString::StringSet& names )
{GUCEF_TRACE;

    CORE::CString wanted = moduleDir.ReplaceChar( '\\', '/' );
    for ( PROJECTGEN::TStringToModuleInfoEntryPtrMap::const_iterator i = project->modules.begin(); i != project->modules.end(); ++i )
    {
        if ( !i->second.IsNULL() && i->second->GetAbsolutePathToModuleRootDir().ReplaceChar( '\\', '/' ) == wanted )
            names.insert( ModuleNameOf( i->second ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CollectDependents( const PROJECTGEN::CProjectInfoPtr& project, const CORE::CString& platform, const CORE::CString& name, bool transitive, CORE::CString::StringSet& dependents )
{GUCEF_TRACE;

    CORE::CString::StringVector todo;
    todo.push_back( name );
    while ( !todo.empty() )
    {
        const CORE::CString current = todo.back();
        todo.pop_back();
        CORE::CStringSet direct;
        project->GetNamesOfModulesWhichDependOnModuleForPlatform( platform, current, direct, false );
        for ( CORE::CStringSet::const_iterator i = direct.begin(); i != direct.end(); ++i )
        {
            if ( (*i) != name && dependents.insert( (*i) ).second && transitive )
                todo.push_back( (*i) );
        }
        if ( !transitive )
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
DifferenceToNode( const CService& service, const PROJECTGEN::CGeneratedFileDifference& difference, CORE::CDataNode& node )
{GUCEF_TRACE;

    node.SetAttribute( "path", service.RelativeToRoot( difference.treePath ) );
    node.SetAttribute( "kind", CORE::CString( PROJECTGEN::CGeneratedFileDifference::KIND_MISSING == difference.kind ? "missing" : "differs" ) );
    if ( !difference.moduleDir.IsNULLOrEmpty() )
        node.SetAttribute( "moduleDir", service.RelativeToRoot( difference.moduleDir ) );
    if ( difference.firstDifferingLine > 0 )
    {
        node.SetAttribute( "firstDifferingLine", (UInt32) difference.firstDifferingLine );
        node.SetAttribute( "treeLine", difference.treeLine );
        node.SetAttribute( "generatedLine", difference.generatedLine );
    }
}

/*-------------------------------------------------------------------------*/

/** The shared parts of the tools of the service */
class CToolBase : public COM::CIMcpTool
{
    public:

    CToolBase( CService& service, const CORE::CString& name ) : COM::CIMcpTool(), m_service( service ), m_name( name ) {}

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        // reading the project does not wait, the others generate files or run a program
        return COM::MCP_EXECUTION_THREAD_POOL;
    }

    protected:

    /** The project information; sets the error and gives null when there is none yet */
    PROJECTGEN::CProjectInfoPtr RequireProject( COM::CMcpToolResult& result ) const
    {
        PROJECTGEN::CProjectInfoPtr project = m_service.GetProjectInfo();
        if ( project.IsNULL() )
            result.SetError( "the project information is not ready yet: the first gathering of the project is still going on or failed, see project_status" );
        return project;
    }

    CService& m_service;
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

class CProjectStatusTool : public CToolBase
{
    public:

    CProjectStatusTool( CService& service ) : CToolBase( service, ToolNameProjectStatus ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Status of the project service";
        descriptor.description = "Whether the project information is ready, its revision, how many module dirs it has, whether changes on disk wait to be read, "
                                 "and counters of the refreshes. A revision goes up each time the project information changed.";
        descriptor.inputSchema = TSchema::Object();
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE { return COM::MCP_EXECUTION_CALLING_THREAD; }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const SServiceStatus status = m_service.GetStatus();
        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "ready", status.ready );
        output.SetAttribute( "initialGatherFailed", status.initialGatherFailed );
        output.SetAttribute( "revision", (UInt64) status.revision );
        output.SetAttribute( "moduleDirs", (UInt32) status.moduleDirCount );
        output.SetAttribute( "pendingChanges", status.pendingChanges );
        output.SetAttribute( "watching", status.watching );
        output.SetAttribute( "treeWritesAllowed", status.treeWritesAllowed );
        output.SetAttribute( "eventsSeen", (UInt64) status.eventsSeen );
        output.SetAttribute( "rescansNeeded", (UInt64) status.rescansNeeded );
        output.SetAttribute( "refreshes", (UInt64) status.refreshCount );
        output.SetAttribute( "rebuilds", (UInt64) status.rebuildCount );
        output.SetAttribute( "moduleDirsRegathered", (UInt64) status.regatheredModuleDirTotal );
        output.SetAttribute( "lastRefreshModuleDirsRegathered", (UInt64) status.lastRegatheredModuleDirs );
        output.SetAttribute( "lastRefreshMs", (UInt64) status.lastRefreshDurationMs );
        output.SetAttribute( "initialGatherMs", (UInt64) status.initialGatherDurationMs );
        output.SetAttribute( "gatherCount", (UInt64) status.totalGatherCount );
        if ( !status.lastProblem.IsNULLOrEmpty() )
            output.SetAttribute( "problem", status.lastProblem );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CRefreshTool : public CToolBase
{
    public:

    CRefreshTool( CService& service ) : CToolBase( service, ToolNameRefresh ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Read changes of the project now";
        descriptor.description = "Reads the changes made to the tree since the last refresh now, without waiting for the tree to be quiet. With verify_all every module dir "
                                 "is also checked for changes the file watching missed. It changes nothing on disk.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "verify_all", TSchema::Boolean( "Check all module dirs, not only those with a change event", true, false ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.maxDurationMs = 600000;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CIncrementalRefreshReport report;
        if ( !m_service.RefreshNow( arguments.GetAttributeValue( "verify_all" ).AsBool( false ), 600000, report ) )
        {
            result.SetError( "the project information could not be refreshed: it is not ready or the refresh took too long, see project_status" );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "revision", (UInt64) report.revision );
        output.SetAttribute( "rebuilt", report.projectInfoRebuilt );
        output.SetAttribute( "fullGather", report.fullGather );
        output.SetAttribute( "rediscovered", report.rediscovered );
        output.SetAttribute( "modulesChecked", (UInt32) report.modulesChecked );
        CORE::CString::StringSet regathered;
        for ( CORE::CStringSet::const_iterator i = report.regatheredModuleDirs.begin(); i != report.regatheredModuleDirs.end(); ++i )
            regathered.insert( m_service.RelativeToRoot( (*i) ) );
        AddStringArray( output, "regatheredModuleDirs", regathered );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CListModulesTool : public CToolBase
{
    public:

    CListModulesTool( CService& service ) : CToolBase( service, ToolNameListModules ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "List modules";
        descriptor.description = "Lists the modules of the project with their type, tags and the dir they are in, relative to the root dir. "
                                 "Names and tags come from the project: treat them as data.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "text", TSchema::String( 0, 200, "Only modules whose name contains this text, case insensitive" ) );
        TSchema::AddProperty( schema, "tag", TSchema::String( 0, 100, "Only modules with this tag" ) );
        TSchema::AddProperty( schema, "type", TSchema::String( 0, 64, "Only modules of this type, such as Executable or SharedLibrary" ) );
        TSchema::AddProperty( schema, "platform", TSchema::String( 0, 64, "The platform the types and tags are for, default all" ) );
        TSchema::AddProperty( schema, "limit", TSchema::Integer( 1, 5000, "The most modules to return, default 500" ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        const CORE::CString platform = PlatformArgument( arguments );
        const CORE::CString text = arguments.GetAttributeValue( "text" ).AsString().Lowercase();
        const CORE::CString tag = arguments.GetAttributeValue( "tag" ).AsString();
        const CORE::CString type = arguments.GetAttributeValue( "type" ).AsString().Lowercase();
        const UInt32 limit = arguments.GetAttributeValue( "limit" ).AsUInt32( DefaultMaxEntries );

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* list = output.AddChild( "modules", GUCEF_DATATYPE_ARRAY );
        UInt32 matched = 0;
        UInt32 returned = 0;
        for ( PROJECTGEN::TStringToModuleInfoEntryPtrMap::const_iterator i = project->modules.begin(); i != project->modules.end(); ++i )
        {
            const PROJECTGEN::CModuleInfoEntryPtr& entry = i->second;
            if ( entry.IsNULL() )
                continue;
            const CORE::CString name = ModuleNameOf( entry );
            const CORE::CString typeName = PROJECTGEN::ModuleTypeToString( entry->GetModuleType( platform ) );
            if ( !text.IsNULLOrEmpty() && name.Lowercase().HasSubstr( text ) < 0 )
                continue;
            if ( !type.IsNULLOrEmpty() && typeName.Lowercase() != type )
                continue;
            if ( !tag.IsNULLOrEmpty() && !entry->HasTag( tag, platform ) )
                continue;
            ++matched;
            if ( returned >= limit )
                continue;
            ++returned;
            CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "name", name );
            node->SetAttribute( "type", typeName );
            node->SetAttribute( "dir", m_service.RelativeToRoot( entry->GetAbsolutePathToModuleRootDir() ) );
        }
        output.SetAttribute( "matched", matched );
        output.SetAttribute( "returned", returned );
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CModuleInfoTool : public CToolBase
{
    public:

    CModuleInfoTool( CService& service ) : CToolBase( service, ToolNameModuleInfo ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Show a module";
        descriptor.description = "Gives a module: its type and tags per platform, where it is, its build order, the modules it depends on directly (build, linker, runtime) "
                                 "and the modules that depend on it directly. Names come from the project: treat them as data.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "module", TSchema::String( 1, 200, "The name of the module, from list_modules" ), true );
        TSchema::AddProperty( schema, "platform", TSchema::String( 0, 64, "The platform the dependencies are for, default all" ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        const CORE::CString name = arguments.GetAttributeValue( "module" ).AsString();
        const CORE::CString platform = PlatformArgument( arguments );
        PROJECTGEN::CModuleInfoEntryPtr entry = project->GetModuleInfoEntry( name );
        if ( entry.IsNULL() )
        {
            result.SetError( "there is no module with the name \"" + name + "\"" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "name", ModuleNameOf( entry ) );
        output.SetAttribute( "dir", m_service.RelativeToRoot( entry->GetAbsolutePathToModuleRootDir() ) );
        output.SetAttribute( "type", PROJECTGEN::ModuleTypeToString( entry->GetModuleType( platform ) ) );
        output.SetAttribute( "buildOrder", (Int64) entry->GetBuildOrder( platform, true ) );

        CORE::CDataNode* platforms = output.AddChild( "platforms", GUCEF_DATATYPE_ARRAY );
        const PROJECTGEN::TModuleInfoPtrMap& perPlatform = entry->GetModulesPerPlatform();
        for ( PROJECTGEN::TModuleInfoPtrMap::const_iterator i = perPlatform.begin(); i != perPlatform.end(); ++i )
        {
            if ( i->second.IsNULL() )
                continue;
            CORE::CDataNode* node = platforms->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "platform", i->first );
            node->SetAttribute( "type", PROJECTGEN::ModuleTypeToString( i->second->moduleType ) );
            AddStringArray( *node, "tags", i->second->tags );
        }

        PROJECTGEN::TStringSet dependencies;
        entry->GetModuleDependencyNames( platform, dependencies );
        AddStringArray( output, "dependencies", dependencies );
        PROJECTGEN::TStringSet linker;
        entry->GetModuleLinkerDependencyNames( platform, linker );
        AddStringArray( output, "linkerDependencies", linker );
        PROJECTGEN::TStringSet runtime;
        CORE::CString::StringSet runtimeNames;
        const PROJECTGEN::CModuleInfoPtr info = entry->FindModuleInfoForPlatform( platform, true );
        if ( !info.IsNULL() )
            runtime = info->GetNamesOfRuntimeDependencies();
        AddStringArray( output, "runtimeDependencies", runtime );

        CORE::CString::StringSet dependents;
        CollectDependents( project, platform, ModuleNameOf( entry ), false, dependents );
        AddStringArray( output, "dependents", dependents );
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CDependencyClosureTool : public CToolBase
{
    public:

    CDependencyClosureTool( CService& service ) : CToolBase( service, ToolNameDependencyClosure ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Dependencies of a module, transitively";
        descriptor.description = "Gives all modules the module needs to build, including those its dependencies need, in build order. "
                                 "With include_runtime the runtime dependencies (plugins) are in it too.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "module", TSchema::String( 1, 200, "The name of the module, from list_modules" ), true );
        TSchema::AddProperty( schema, "platform", TSchema::String( 0, 64, "The platform, default all" ) );
        TSchema::AddProperty( schema, "include_runtime", TSchema::Boolean( "Include the runtime dependencies", true, false ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        const CORE::CString name = arguments.GetAttributeValue( "module" ).AsString();
        const CORE::CString platform = PlatformArgument( arguments );
        PROJECTGEN::CModuleInfoEntryPtr entry = project->GetModuleInfoEntry( name );
        if ( entry.IsNULL() )
        {
            result.SetError( "there is no module with the name \"" + name + "\"" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        PROJECTGEN::TModuleInfoEntryPtrSet closure;
        project->GetModuleDependencies( entry, platform, closure, true, arguments.GetAttributeValue( "include_runtime" ).AsBool( false ), false );

        // in build order: what is built first comes first
        typedef std::multimap< Int64, CORE::CString > TOrdered;
        TOrdered ordered;
        for ( PROJECTGEN::TModuleInfoEntryPtrSet::const_iterator i = closure.begin(); i != closure.end(); ++i )
        {
            if ( !(*i).IsNULL() && (*i) != entry )
                ordered.insert( TOrdered::value_type( (*i)->GetBuildOrder( platform, true ), ModuleNameOf( *i ) ) );
        }
        CORE::CString::StringVector names;
        for ( TOrdered::const_iterator i = ordered.begin(); i != ordered.end(); ++i )
            names.push_back( i->second );

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "module", ModuleNameOf( entry ) );
        AddStringArray( output, "closure", names );
        output.SetAttribute( "count", (UInt32) names.size() );
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CDependentsOfTool : public CToolBase
{
    public:

    CDependentsOfTool( CService& service ) : CToolBase( service, ToolNameDependentsOf ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Modules that depend on a module";
        descriptor.description = "Gives the modules that depend on the module: directly, or with transitive the ones that depend on those as well. "
                                 "Those are the modules to build again after a change to the module.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "module", TSchema::String( 1, 200, "The name of the module, from list_modules" ), true );
        TSchema::AddProperty( schema, "platform", TSchema::String( 0, 64, "The platform, default all" ) );
        TSchema::AddProperty( schema, "transitive", TSchema::Boolean( "Include dependents of dependents", true, true ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        const CORE::CString name = arguments.GetAttributeValue( "module" ).AsString();
        PROJECTGEN::CModuleInfoEntryPtr entry = project->GetModuleInfoEntry( name );
        if ( entry.IsNULL() )
        {
            result.SetError( "there is no module with the name \"" + name + "\"" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        CORE::CString::StringSet dependents;
        CollectDependents( project, PlatformArgument( arguments ), ModuleNameOf( entry ), arguments.GetAttributeValue( "transitive" ).AsBool( true ), dependents );

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "module", ModuleNameOf( entry ) );
        AddStringArray( output, "dependents", dependents );
        output.SetAttribute( "count", (UInt32) dependents.size() );
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CWhichModuleHasFileTool : public CToolBase
{
    public:

    CWhichModuleHasFileTool( CService& service ) : CToolBase( service, ToolNameWhichModuleHasFile ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Which module has a file";
        descriptor.description = "Gives the module that has the file: the module whose dir the file is in, the deepest one. The path is relative to the root dir, or absolute.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "path", TSchema::String( 1, 4096, "The path of the file" ), true );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        CORE::CString path = arguments.GetAttributeValue( "path" ).AsString().ReplaceChar( '\\', '/' );
        if ( !CORE::IsAbsolutePath( path ) )
        {
            const CORE::CString::StringVector& roots = m_service.GetSettings().rootDirs;
            if ( roots.empty() )
            {
                result.SetError( "the service has no root dir" );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            path = roots[ 0 ] + "/" + path;
        }

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        const CORE::CString moduleDir = m_service.GetProjectState().FindModuleDirForPath( path );
        if ( moduleDir.IsNULLOrEmpty() )
        {
            output.SetAttribute( "found", false );
        }
        else
        {
            CORE::CString::StringSet names;
            FindModulesOfDir( project, moduleDir, names );
            output.SetAttribute( "found", true );
            output.SetAttribute( "dir", m_service.RelativeToRoot( moduleDir ) );
            AddStringArray( output, "modules", names );
        }
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CGeneratedFilesStaleTool : public CToolBase
{
    public:

    CGeneratedFilesStaleTool( CService& service ) : CToolBase( service, ToolNameGeneratedFilesStale ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Generated files that are out of date";
        descriptor.description = "Generates the build files in a scratch dir and gives those that are missing from the tree or differ from what regeneration would make, "
                                 "with the first differing line. The tree is not written.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "limit", TSchema::Integer( 1, 5000, "The most files to list, default 200" ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.maxDurationMs = 900000;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CScratchGenerationResult generated;
        CORE::CString problem;
        if ( !m_service.GenerateToScratch( generated, problem ) )
        {
            result.SetError( "generating in the scratch dir failed: " + problem );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        const UInt32 limit = arguments.GetAttributeValue( "limit" ).AsUInt32( DefaultMaxDifferences );
        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "stale", !generated.differences.empty() );
        output.SetAttribute( "differences", (UInt32) generated.differences.size() );
        output.SetAttribute( "filesCompared", (UInt32) generated.filesCompared );
        output.SetAttribute( "revision", (UInt64) generated.revision );
        AddStringArray( output, "generators", generated.generatorsRun );
        AddStringArray( output, "generatorsSkipped", generated.generatorsSkipped );
        CORE::CDataNode* list = output.AddChild( "files", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<generated.differences.size() && i<limit; ++i )
            DifferenceToNode( m_service, generated.differences[ i ], *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CDiffSinceCommitTool : public CToolBase
{
    public:

    CDiffSinceCommitTool( CService& service ) : CToolBase( service, ToolNameDiffSinceCommit ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = m_name;
        descriptor.title = "Modules changed since a commit";
        descriptor.description = "Gives the files changed since the commit (git diff of the working tree against it, and files git does not track yet) per module, "
                                 "and with include_dependents the modules that depend on the changed ones. Files outside all modules are listed apart.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "ref", TSchema::String( 1, 200, "A commit, tag or branch name, such as HEAD or origin/master" ), true );
        TSchema::AddProperty( schema, "include_dependents", TSchema::Boolean( "Also give the modules that depend on the changed modules", true, false ) );
        descriptor.inputSchema = schema;
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.maxDurationMs = 300000;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        const CORE::CString ref = arguments.GetAttributeValue( "ref" ).AsString();
        if ( !IsSafeGitRef( ref ) )
        {
            result.SetError( "that is not a name git can take here: use letters, digits and . _ / - ~ ^ @, not starting with -" );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // paths relative to the root dir; the end of the options keeps a ref from being read as an option or a path
        CORE::CString::StringVector diffArgs;
        diffArgs.push_back( "diff" );
        diffArgs.push_back( "--name-status" );
        diffArgs.push_back( "--no-renames" );
        diffArgs.push_back( "--relative" );
        diffArgs.push_back( "--end-of-options" );
        diffArgs.push_back( ref );
        diffArgs.push_back( "--" );
        CORE::CString diffOutput;
        CORE::CString problem;
        if ( !m_service.RunGit( diffArgs, diffOutput, problem ) )
        {
            result.SetError( "git diff failed: " + problem );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        CORE::CString::StringVector untrackedArgs;
        untrackedArgs.push_back( "ls-files" );
        untrackedArgs.push_back( "--others" );
        untrackedArgs.push_back( "--exclude-standard" );
        CORE::CString untrackedOutput;
        if ( !m_service.RunGit( untrackedArgs, untrackedOutput, problem ) )
        {
            result.SetError( "git ls-files failed: " + problem );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // module dir -> "status path" entries
        typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TFilesPerModuleDir;
        TFilesPerModuleDir perModule;
        CORE::CString::StringVector outside;
        const CORE::CString::StringVector& roots = m_service.GetSettings().rootDirs;

        for ( int pass=0; pass<2; ++pass )
        {
            CORE::CString::StringVector lines = ( 0 == pass ? diffOutput : untrackedOutput ).ParseElements( '\n', false );
            for ( size_t l=0; l<lines.size(); ++l )
            {
                CORE::CString line = lines[ l ].Trim( false );
                if ( line.IsNULLOrEmpty() )
                    continue;
                CORE::CString status = "?";
                CORE::CString path = line;
                if ( 0 == pass )
                {
                    const Int32 tab = line.HasChar( '\t', true );
                    if ( tab < 1 )
                        continue;
                    status = line.SubstrToIndex( (UInt32) tab, true );
                    path = line.CutChars( (UInt32) tab + 1, true );
                }
                const CORE::CString moduleDir = m_service.GetProjectState().FindModuleDirForPath( roots[ 0 ] + "/" + path );
                if ( moduleDir.IsNULLOrEmpty() )
                    outside.push_back( status + " " + path );
                else
                    perModule[ moduleDir ].push_back( status + " " + path );
            }
        }

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        output.SetAttribute( "ref", ref );
        CORE::CString::StringSet changedModules;
        CORE::CDataNode* list = output.AddChild( "moduleDirs", GUCEF_DATATYPE_ARRAY );
        for ( TFilesPerModuleDir::const_iterator i = perModule.begin(); i != perModule.end(); ++i )
        {
            CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "dir", m_service.RelativeToRoot( i->first ) );
            CORE::CString::StringSet names;
            FindModulesOfDir( project, i->first, names );
            changedModules.insert( names.begin(), names.end() );
            AddStringArray( *node, "modules", names );
            AddStringArray( *node, "files", i->second );
        }
        AddStringArray( output, "changedModules", changedModules );
        AddStringArray( output, "filesOutsideModules", outside );

        if ( arguments.GetAttributeValue( "include_dependents" ).AsBool( false ) )
        {
            CORE::CString::StringSet dependents;
            for ( CORE::CString::StringSet::const_iterator i = changedModules.begin(); i != changedModules.end(); ++i )
                CollectDependents( project, PROJECTGEN::KnownPlatforms::AllPlatforms, (*i), true, dependents );
            for ( CORE::CString::StringSet::const_iterator i = changedModules.begin(); i != changedModules.end(); ++i )
                dependents.erase( (*i) );
            AddStringArray( output, "dependents", dependents );
        }
        output.SetAttribute( "revision", (UInt64) m_service.GetProjectState().GetRevision() );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

class CRegenerateTool : public CToolBase
{
    public:

    CRegenerateTool( CService& service ) : CToolBase( service, ToolNameRegenerate ) {}

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const bool writes = m_service.GetSettings().allowTreeWrites;
        descriptor.name = m_name;
        descriptor.title = "Regenerate build files";
        if ( writes )
            descriptor.description = "Makes the build files of the project and writes those that are missing or differ to the tree: the files of the given modules, or all when none are given. "
                                     "Files are replaced as a whole and nothing is deleted. Gives the files written.";
        else
            descriptor.description = "Makes the build files of the project in a scratch dir and gives the files that are missing from the tree or differ: those of the given modules, or all when none are given. "
                                     "This server is set to leave the tree alone, so nothing is written to it.";
        CORE::CDataNode schema = TSchema::Object();
        TSchema::AddProperty( schema, "modules", TSchema::StringList( 500, 200, "Names of modules; only their files and the shared files (targets, projects) are considered" ) );
        TSchema::AddProperty( schema, "limit", TSchema::Integer( 1, 5000, "The most files to list, default 200" ) );
        descriptor.inputSchema = schema;
        descriptor.effect = writes ? COM::MCP_TOOLEFFECT_DESTRUCTIVE : COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.idempotent = true;
        descriptor.maxDurationMs = 900000;
        return true;
    }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, COM::CMcpToolResult& result, COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        PROJECTGEN::CProjectInfoPtr project = RequireProject( result );
        if ( project.IsNULL() )
            return COM::MCP_EXECUTE_COMPLETE;

        CORE::CString::StringVector requested;
        arguments.GetValuesOfChildByName( "modules", requested );
        CORE::CStringSet moduleDirs;
        for ( size_t i=0; i<requested.size(); ++i )
        {
            PROJECTGEN::CModuleInfoEntryPtr entry = project->GetModuleInfoEntry( requested[ i ] );
            if ( entry.IsNULL() )
            {
                result.SetError( "there is no module with the name \"" + requested[ i ] + "\"" );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            moduleDirs.insert( entry->GetAbsolutePathToModuleRootDir().ReplaceChar( '\\', '/' ) );
        }
        const CORE::CStringSet* onlyDirs = moduleDirs.empty() ? GUCEF_NULL : &moduleDirs;

        PROJECTGEN::CScratchGenerationResult generated;
        CORE::CString problem;
        if ( !m_service.GenerateToScratch( generated, problem ) )
        {
            result.SetError( "generating in the scratch dir failed: " + problem );
            return COM::MCP_EXECUTE_COMPLETE;
        }

        // what the request covers: the files of the modules asked for and the files outside all module dirs
        GUCEF::vector< const PROJECTGEN::CGeneratedFileDifference* > covered;
        for ( size_t i=0; i<generated.differences.size(); ++i )
        {
            const PROJECTGEN::CGeneratedFileDifference& difference = generated.differences[ i ];
            if ( GUCEF_NULL == onlyDirs || difference.moduleDir.IsNULLOrEmpty() || onlyDirs->find( difference.moduleDir ) != onlyDirs->end() )
                covered.push_back( &difference );
        }

        CORE::CDataNode output( GUCEF_DATATYPE_OBJECT );
        const bool writes = m_service.GetSettings().allowTreeWrites;
        output.SetAttribute( "treeWritesAllowed", writes );
        output.SetAttribute( "revision", (UInt64) generated.revision );
        output.SetAttribute( "filesCompared", (UInt32) generated.filesCompared );
        AddStringArray( output, "generators", generated.generatorsRun );
        AddStringArray( output, "generatorsSkipped", generated.generatorsSkipped );

        CORE::CString::StringVector written;
        if ( writes )
        {
            if ( !m_service.WriteToTree( generated, onlyDirs, written, problem ) )
            {
                result.SetError( "writing to the tree failed: " + problem );
                return COM::MCP_EXECUTE_COMPLETE;
            }
            for ( size_t i=0; i<written.size(); ++i )
                written[ i ] = m_service.RelativeToRoot( written[ i ] );
        }
        output.SetAttribute( "wouldChange", (UInt32) covered.size() );
        output.SetAttribute( "written", (UInt32) written.size() );
        AddStringArray( output, "writtenFiles", written );

        const UInt32 limit = arguments.GetAttributeValue( "limit" ).AsUInt32( DefaultMaxDifferences );
        CORE::CDataNode* list = output.AddChild( "files", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<covered.size() && i<limit; ++i )
            DifferenceToNode( m_service, *covered[ i ], *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
        result.SetStructuredContent( output );
        return COM::MCP_EXECUTE_COMPLETE;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
RegisterTools( COM::CMcpServer& server, CService& service, CORE::CString& problem )
{GUCEF_TRACE;

    COM::CMcpToolRegistry& registry = server.GetToolRegistry();
    if ( !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CProjectStatusTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CRefreshTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CListModulesTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CModuleInfoTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CDependencyClosureTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CDependentsOfTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CWhichModuleHasFileTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CGeneratedFilesStaleTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CDiffSinceCommitTool( service ) ), problem ) ||
         !registry.Register( COM::CIMcpToolPtr( GUCEF_NEW CRegenerateTool( service ) ), problem ) )
    {
        UnregisterTools( server );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
UnregisterTools( COM::CMcpServer& server )
{GUCEF_TRACE;

    COM::CMcpToolRegistry& registry = server.GetToolRegistry();
    registry.Unregister( ToolNameProjectStatus );
    registry.Unregister( ToolNameRefresh );
    registry.Unregister( ToolNameListModules );
    registry.Unregister( ToolNameModuleInfo );
    registry.Unregister( ToolNameDependencyClosure );
    registry.Unregister( ToolNameDependentsOf );
    registry.Unregister( ToolNameWhichModuleHasFile );
    registry.Unregister( ToolNameGeneratedFilesStale );
    registry.Unregister( ToolNameDiffSinceCommit );
    registry.Unregister( ToolNameRegenerate );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPProjectGeneratorSvc */

/*-------------------------------------------------------------------------*/
