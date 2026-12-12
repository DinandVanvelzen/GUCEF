/*
 *  assetpluginUNREAL: Reads a Blueprint export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealBlueprintReader::CUnrealBlueprintReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxComponentDepth = 64;

/*-------------------------------------------------------------------------*/

/** The last element of an object path: the part after the last '.' or ':' */
CORE::CString
LastPathElement( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 cut = -1;
    for ( UInt32 i=0; i<path.Length(); ++i )
        if ( '.' == path[ i ] || ':' == path[ i ] )
            cut = (Int32) i;
    return cut < 0 ? path : path.SubstrFromRange( (UInt32) cut + 1, path.Length() );
}

/*-------------------------------------------------------------------------*/

/** The export that an object reference property points to, -1 for null, an import or a missing property */
Int32
ExportOfReference( const CORE::CDataNode* node, const CUnrealPackage& package )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return -1;
    const Int32 value = node->GetValue().AsInt32( 0 );
    if ( value <= 0 )
        return -1;
    const CUnrealPackageIndex index( value );
    return index.ToExportIndex() < package.GetExports().size() ? (Int32) index.ToExportIndex() : -1;
}

/*-------------------------------------------------------------------------*/

void
CopyChildren( const CORE::CDataNode& from, CORE::CDataNode& to )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator i = from.ConstBegin(); i != from.ConstEnd(); ++i )
        to.AddChild( **i );
}

/*-------------------------------------------------------------------------*/

/** Whether the outer chain of the export leads to the target export; also tells whether a listed graph export is on the way */
bool
IsInside( const CUnrealPackage& package, UInt32 exportIndex, Int32 target, const GUCEF::set< Int32 >& functionGraphs, bool& insideFunction )
{GUCEF_TRACE;

    insideFunction = false;
    CUnrealPackageIndex current = package.GetExports()[ exportIndex ].outerIndex;
    for ( UInt32 depth=0; depth<MaxComponentDepth && current.IsExport() && current.ToExportIndex() < package.GetExports().size(); ++depth )
    {
        const Int32 at = (Int32) current.ToExportIndex();
        if ( at == target )
            return true;
        if ( functionGraphs.find( at ) != functionGraphs.end() )
            insideFunction = true;
        current = package.GetExports()[ (size_t) at ].outerIndex;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

struct SWalkContext
{
    CUnrealPackage* package;
    CUnrealExportPropertyCache* cache;
    CUnrealBlueprint* out;
    CORE::CString::StringVector* notes;
    GUCEF::set< Int32 > visited;
};

/*-------------------------------------------------------------------------*/

/** Adds the SCS node and, parent first, its children */
void
WalkNode( SWalkContext& context, Int32 nodeExport, Int32 parentIndex, UInt32 depth )
{GUCEF_TRACE;

    const CUnrealPackage& package = *context.package;
    if ( nodeExport < 0 )
        return;
    if ( depth >= MaxComponentDepth )
    {
        context.notes->push_back( "The component tree is deeper than " + CORE::UInt32ToString( MaxComponentDepth ) + " levels: the nodes below that are not read" );
        return;
    }
    if ( !context.visited.insert( nodeExport ).second )
    {
        context.notes->push_back( "The component node " + package.GetExports()[ (size_t) nodeExport ].objectName + " is reached twice: the second visit is skipped" );
        return;
    }

    const CORE::CDataNode* nodeProperties = context.cache->Get( *context.package, nodeExport );
    if ( GUCEF_NULL == nodeProperties )
    {
        context.notes->push_back( "The properties of the component node " + package.GetExports()[ (size_t) nodeExport ].objectName + " cannot be read" );
        return;
    }
    CUnrealObjectProperties node( *nodeProperties );

    CUnrealBlueprint::SComponent component;
    component.parentIndex = parentIndex;
    component.templateExport = ExportOfReference( node.Find( "ComponentTemplate" ), package );
    component.name = node.GetString( "InternalVariableName" );
    if ( component.name.IsNULLOrEmpty() )
        component.name = node.GetString( "VariableName" );
    if ( component.name.IsNULLOrEmpty() && component.templateExport >= 0 )
    {
        component.name = package.GetExports()[ (size_t) component.templateExport ].objectName;
        const CORE::CString suffix = "_GEN_VARIABLE";
        if ( component.name.Length() > suffix.Length() && component.name.EndsWith( suffix ) )
            component.name = component.name.SubstrFromRange( 0, component.name.Length() - suffix.Length() );
    }
    if ( component.name.IsNULLOrEmpty() )
        component.name = package.GetExports()[ (size_t) nodeExport ].objectName;

    component.className = LastPathElement( node.GetString( "ComponentClass" ) );
    if ( component.className.IsNULLOrEmpty() && component.templateExport >= 0 )
        component.className = package.GetClassName( package.GetExports()[ (size_t) component.templateExport ] );

    if ( parentIndex < 0 )
    {
        // a root that attaches to a component of the parent class
        component.parentNativeName = node.GetString( "ParentComponentOrVariableName" );
    }
    component.attachSocket = node.GetString( "AttachToName" );
    if ( "None" == component.attachSocket )
        component.attachSocket.Clear();
    if ( "None" == component.parentNativeName )
        component.parentNativeName.Clear();

    if ( component.templateExport >= 0 )
    {
        const CORE::CDataNode* templateProperties = context.cache->Get( *context.package, component.templateExport );
        if ( GUCEF_NULL != templateProperties )
            CopyChildren( *templateProperties, component.properties );
        else
            context.notes->push_back( "The properties of the template of the component " + component.name + " cannot be read" );
    }
    else
        context.notes->push_back( "The component " + component.name + " has no template" );

    const Int32 myIndex = (Int32) context.out->components.size();
    context.out->components.push_back( component );

    const CORE::CDataNode* children = node.Find( "ChildNodes" );
    if ( GUCEF_NULL != children )
        for ( CORE::CDataNode::const_iterator c = children->ConstBegin(); c != children->ConstEnd(); ++c )
            WalkNode( context, ExportOfReference( *c, package ), myIndex, depth + 1 );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnrealBlueprintReader::Read( CUnrealPackage& package, UInt32 blueprintExport, CUnrealBlueprint& out )
{GUCEF_TRACE;

    out = CUnrealBlueprint();
    m_notes.clear();
    m_error.Clear();

    if ( !package.IsOpen() || blueprintExport >= package.GetExports().size() )
    {
        m_error = "The index " + CORE::UInt32ToString( blueprintExport ) + " is not an export of an open package";
        return false;
    }

    const CUnrealObjectExport& blueprintObject = package.GetExports()[ blueprintExport ];
    out.name = blueprintObject.objectName;
    out.kind = CUnrealBlueprint::KindOfClass( package.GetClassName( blueprintObject ) );

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* blueprintProperties = cache.Get( package, (Int32) blueprintExport );
    if ( GUCEF_NULL == blueprintProperties )
    {
        m_error = "The properties of the Blueprint " + out.name + " cannot be read: " + cache.GetError();
        return false;
    }
    CUnrealObjectProperties blueprint( *blueprintProperties );

    out.parentClassPath = blueprint.GetString( "ParentClass" );
    Int32 generatedClass = ExportOfReference( blueprint.Find( "GeneratedClass" ), package );
    if ( generatedClass < 0 )
        generatedClass = package.FindExport( out.name + "_C" );
    if ( generatedClass >= 0 )
        out.generatedClassName = package.GetExports()[ (size_t) generatedClass ].objectName;
    else
    {
        out.generatedClassName = out.name + "_C";
        m_notes.push_back( "The Blueprint " + out.name + " has no generated class in the package" );
    }

    // the component tree
    SWalkContext context;
    context.package = &package;
    context.cache = &cache;
    context.out = &out;
    context.notes = &m_notes;
    const Int32 scsExport = ExportOfReference( blueprint.Find( "SimpleConstructionScript" ), package );
    if ( scsExport >= 0 )
    {
        const CORE::CDataNode* scsProperties = cache.Get( package, scsExport );
        if ( GUCEF_NULL != scsProperties )
        {
            CUnrealObjectProperties scs( *scsProperties );
            const CORE::CDataNode* roots = scs.Find( "RootNodes" );
            bool anyRoot = false;
            if ( GUCEF_NULL != roots )
                for ( CORE::CDataNode::const_iterator r = roots->ConstBegin(); r != roots->ConstEnd(); ++r )
                {
                    anyRoot = true;
                    WalkNode( context, ExportOfReference( *r, package ), -1, 0 );
                }
            if ( !anyRoot )
            {
                // no root list: the nodes of AllNodes that no other node lists as its child are the roots
                const CORE::CDataNode* all = scs.Find( "AllNodes" );
                if ( GUCEF_NULL != all && all->HasChildren() )
                {
                    GUCEF::set< Int32 > children;
                    for ( CORE::CDataNode::const_iterator a = all->ConstBegin(); a != all->ConstEnd(); ++a )
                    {
                        const CORE::CDataNode* nodeProperties = cache.Get( package, ExportOfReference( *a, package ) );
                        const CORE::CDataNode* list = GUCEF_NULL == nodeProperties ? GUCEF_NULL : nodeProperties->FindChild( "ChildNodes" );
                        if ( GUCEF_NULL != list )
                            for ( CORE::CDataNode::const_iterator c = list->ConstBegin(); c != list->ConstEnd(); ++c )
                                children.insert( ExportOfReference( *c, package ) );
                    }
                    for ( CORE::CDataNode::const_iterator a = all->ConstBegin(); a != all->ConstEnd(); ++a )
                    {
                        const Int32 at = ExportOfReference( *a, package );
                        if ( children.find( at ) == children.end() )
                            WalkNode( context, at, -1, 0 );
                    }
                }
            }
        }
        else
            m_notes.push_back( "The properties of the construction script cannot be read: " + cache.GetError() );
    }

    // the records of the InheritableComponentHandler: overrides of components that a parent Blueprint defines
    const Int32 handlerExport = ExportOfReference( blueprint.Find( "InheritableComponentHandler" ), package );
    if ( handlerExport >= 0 )
    {
        const CORE::CDataNode* handlerProperties = cache.Get( package, handlerExport );
        if ( GUCEF_NULL != handlerProperties )
        {
            CUnrealObjectProperties handler( *handlerProperties );
            const UInt32 recordCount = handler.GetCount( "Records" );
            for ( UInt32 r=0; r<recordCount; ++r )
            {
                const CORE::CDataNode* recordNode = handler.Find( "Records/" + CORE::UInt32ToString( r ) );
                if ( GUCEF_NULL == recordNode )
                    continue;
                CUnrealObjectProperties record( *recordNode );
                CUnrealBlueprint::SComponentOverride entry;
                entry.ownerClass = LastPathElement( record.GetString( "ComponentKey/OwnerClass" ) );
                entry.variableName = record.GetString( "ComponentKey/SCSVariableName" );
                entry.className = LastPathElement( record.GetString( "ComponentClass" ) );
                const Int32 templateExport = ExportOfReference( record.Find( "ComponentTemplate" ), package );
                if ( entry.variableName.IsNULLOrEmpty() )
                {
                    m_notes.push_back( "A record of the inheritable component handler names no component: it is skipped" );
                    continue;
                }
                if ( templateExport >= 0 )
                {
                    const CORE::CDataNode* templateProperties = cache.Get( package, templateExport );
                    if ( GUCEF_NULL != templateProperties )
                        CopyChildren( *templateProperties, entry.properties );
                    else
                        m_notes.push_back( "The properties of the override of the component " + entry.variableName + " cannot be read" );
                    if ( entry.className.IsNULLOrEmpty() )
                        entry.className = package.GetClassName( package.GetExports()[ (size_t) templateExport ] );
                }
                out.overrides.push_back( entry );
            }
        }
        else
            m_notes.push_back( "The properties of the inheritable component handler cannot be read: " + cache.GetError() );
    }

    // the graph nodes: exports whose outer chain leads to the Blueprint
    GUCEF::set< Int32 > functionGraphs;
    const char* graphLists[] = { "FunctionGraphs", "MacroGraphs" };
    for ( UInt32 l=0; l<2; ++l )
    {
        const CORE::CDataNode* list = blueprint.Find( graphLists[ l ] );
        if ( GUCEF_NULL != list )
            for ( CORE::CDataNode::const_iterator g = list->ConstBegin(); g != list->ConstEnd(); ++g )
            {
                const Int32 at = ExportOfReference( *g, package );
                if ( at >= 0 )
                    functionGraphs.insert( at );
            }
    }
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( UInt32 e=0; e<exports.size(); ++e )
    {
        if ( e == blueprintExport )
            continue;
        const CORE::CString className = package.GetClassName( exports[ e ] );
        const bool isNode = className.StartsWith( "K2Node_" );
        if ( !isNode && "TimelineTemplate" != className )
            continue;
        bool insideFunction = false;
        if ( !IsInside( package, e, (Int32) blueprintExport, functionGraphs, insideFunction ) )
            continue;
        if ( "TimelineTemplate" == className )
            ++out.timelines;
        else
        if ( "K2Node_FunctionEntry" == className )
            ++out.functions;
        else
        if ( "K2Node_MacroInstance" == className )
            ++out.macros;
        else
        if ( "K2Node_AddComponent" == className )
            ++out.addComponentNodes;
        else
        if ( !insideFunction && "K2Node_FunctionResult" != className )
            ++out.eventGraphNodes;
    }

    // the class default object
    const Int32 defaultObject = package.FindExport( "Default__" + out.generatedClassName );
    if ( defaultObject >= 0 )
    {
        const CORE::CDataNode* defaultProperties = cache.Get( package, defaultObject );
        if ( GUCEF_NULL != defaultProperties )
            CopyChildren( *defaultProperties, out.defaults );
        else
            m_notes.push_back( "The properties of the class default object cannot be read: " + cache.GetError() );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealBlueprintReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealBlueprintReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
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
