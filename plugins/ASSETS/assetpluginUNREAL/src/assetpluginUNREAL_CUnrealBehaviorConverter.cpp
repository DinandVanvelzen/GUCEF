/*
 *  assetpluginUNREAL: behavior trees, blackboards and environment queries of Unreal as data objects of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H
#include "assetpluginUNREAL_CUnrealBlackboardReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLACKBOARDREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H
#include "assetpluginUNREAL_CUnrealBehaviorTreeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORTREEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H
#include "assetpluginUNREAL_CUnrealEnvQueryReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVQUERYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H
#include "gucefBEHAVETREE_CBehaveTypeCatalogue.h"
#define GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETYPECATALOGUE_H ? */

#include "assetpluginUNREAL_CUnrealBehaviorConverter.h"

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

namespace {

/*-------------------------------------------------------------------------*/

/** The classes of the nodes that were read, or left out, as one text: "BTTask_Wait 35, BTTask_MoveTo 21" */
void
ReportClassCounts( const GUCEF::map< CORE::CString, UInt32 >& counts, const CORE::CString& name, const CORE::CString& what, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = counts.begin(); i != counts.end(); ++i )
        report.AddWarning( "unreal", name, "Class " + (*i).first + ": " + CORE::UInt32ToString( (*i).second ) + " objects " + what );
}

/*-------------------------------------------------------------------------*/

void
ReportReader( const CUnrealAiAssetReader& reader, const CORE::CString& name, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( "unreal", name, reader.GetNotes()[ n ] );
}

/*-------------------------------------------------------------------------*/

/** The role of the Blueprints that descend from a class, empty when it is none of behavior trees */
CORE::CString
GetRoleOfParent( const CORE::CString& parentClassPath )
{GUCEF_TRACE;

    static const char* const roles[][ 2 ] = { { "BTTask_", "task" }, { "BTDecorator_", "decorator" }, { "BTService_", "service" }, { "BTT_", "task" }, { "BTD_", "decorator" }, { "BTS_", "service" } };
    for ( UInt32 i=0; i<6; ++i )
        if ( parentClassPath.HasSubstr( CORE::CString( "." ) + roles[ i ][ 0 ] ) >= 0 )
            return roles[ i ][ 1 ];
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The value type of a descriptor for a variable in the GUCEF data form */
CORE::CString
GetValueTypeOfVariable( const CORE::CDataNode& variable )
{GUCEF_TRACE;

    static const char* const types[][ 2 ] =
    {
        { "bool", "bool" }, { "int", "int" }, { "int64", "int" }, { "float", "float" }, { "double", "float" }, { "string", "text" },
        { "name", "text" }, { "text", "text" }, { "enum", "choice" }, { "vector3", "vector" }
    };
    const CORE::CString type = variable.GetAttributeValue( "type" ).AsString();
    if ( "BlackboardKeySelector" == variable.GetAttributeValue( "struct" ).AsString() )
        return "key";
    for ( UInt32 i=0; i<10; ++i )
        if ( type == types[ i ][ 0 ] )
            return types[ i ][ 1 ];
    const CORE::CString className = variable.GetAttributeValue( "baseClass" ).AsString();
    return "BehaviorTree" == className ? "tree" : ( "EnvQuery" == className ? "query" : "object" );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorConverter::IsPartOfAiAsset( const CUnrealPackage& package, UInt32 exportIndex )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
        return false;
    CUnrealPackageIndex outer = exports[ exportIndex ].outerIndex;
    for ( UInt32 depth=0; depth<64 && outer.IsExport() && outer.ToExportIndex() < exports.size(); ++depth )
    {
        const CUnrealObjectExport& parent = exports[ outer.ToExportIndex() ];
        const CORE::CString className = package.GetClassName( parent );
        if ( "BehaviorTree" == className || "BlackboardData" == className || "EnvQuery" == className )
            return true;
        outer = parent.outerIndex;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorConverter::AddToScene( CUnrealPackage& package                     ,
                                      UInt32 exportIndex                          ,
                                      const CORE::CString& className              ,
                                      const CUnrealObjectPathResolver& resolver   ,
                                      const CORE::CString& sourcePath             ,
                                      ASSETCONVERTER::CAssetScene& scene          ,
                                      ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    const CORE::CString name = package.GetExports()[ exportIndex ].objectName;
    CORE::CString problem;

    if ( "BlackboardData" == className )
    {
        CUnrealBlackboardReader reader( package, resolver );
        BEHAVETREE::CBlackboardDefinition definition;
        if ( !reader.Read( exportIndex, definition ) )
        {
            report.AddError( "unreal", name, reader.GetError() );
            return false;
        }
        if ( !definition.Validate( problem ) )
        {
            report.AddError( "unreal", name, "The blackboard is not valid: " + problem );
            return false;
        }
        ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindBlackboard );
        object.m_className = className;
        object.m_sourcePath = sourcePath;
        if ( !definition.SaveConfig( object.m_payload ) )
        {
            report.AddError( "unreal", name, "The blackboard cannot be written" );
            return false;
        }
        object.m_references = reader.GetReferences();
        ReportReader( reader, name, report );
        ReportClassCounts( reader.GetUnsupportedKeyTypes(), name, "are keys of a type that has no counterpart: the keys are kept as objects of that class", report );
        report.AddInfo( "unreal", name, "Blackboard with " + CORE::UInt32ToString( (UInt32) definition.GetKeys().size() ) + " keys" );
        scene.m_dataObjects.push_back( object );
        return true;
    }

    if ( "EnvQuery" == className )
    {
        CUnrealEnvQueryReader reader( package, resolver );
        BEHAVETREE::CEnvQueryDefinition query;
        if ( !reader.Read( exportIndex, query ) )
        {
            report.AddError( "unreal", name, reader.GetError() );
            return false;
        }
        ReportReader( reader, name, report );
        ReportClassCounts( reader.GetUnsupportedClassCounts(), name, "are not converted: left out", report );
        if ( !query.Validate( problem ) )
        {
            report.AddError( "unreal", name, "The environment query is not valid: " + problem );
            return false;
        }
        ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindEnvQuery );
        object.m_className = className;
        object.m_sourcePath = sourcePath;
        if ( !query.SaveConfig( object.m_payload ) )
        {
            report.AddError( "unreal", name, "The environment query cannot be written" );
            return false;
        }
        object.m_references = reader.GetReferences();
        report.AddInfo( "unreal", name, "Environment query with " + CORE::UInt32ToString( (UInt32) query.GetOptions().size() ) + " options" );
        scene.m_dataObjects.push_back( object );
        return true;
    }

    CUnrealBehaviorTreeReader reader( package, resolver );
    BEHAVETREE::CBehaviorTreeDefinition tree;
    if ( !reader.Read( exportIndex, tree ) )
    {
        report.AddError( "unreal", name, reader.GetError() );
        return false;
    }
    ReportReader( reader, name, report );
    ReportClassCounts( reader.GetExternalClassCounts(), name, "are kept as external nodes, decorators or services: the game provides their handlers", report );
    if ( !tree.Validate( problem ) )
    {
        report.AddError( "unreal", name, "The behavior tree is not valid: " + problem );
        return false;
    }
    ASSETCONVERTER::CAssetDataObject object( name, ASSETCONVERTER::CAssetDataObject::KindBehaviorTree );
    object.m_className = className;
    object.m_sourcePath = sourcePath;
    if ( !tree.SaveConfig( object.m_payload ) )
    {
        report.AddError( "unreal", name, "The behavior tree cannot be written" );
        return false;
    }
    object.m_references = reader.GetReferences();
    report.AddInfo( "unreal", name, "Behavior tree with " + CORE::UInt32ToString( reader.GetNodeCount() ) + " nodes, " + CORE::UInt32ToString( reader.GetDecoratorCount() ) + " decorators and " +
                    CORE::UInt32ToString( reader.GetServiceCount() ) + " services" );
    scene.m_dataObjects.push_back( object );

    if ( !reader.GetViewData().IsEmpty() )
    {
        ASSETCONVERTER::CAssetDataObject view( name, ASSETCONVERTER::CAssetDataObject::KindBehaviorTreeView );
        view.m_sourcePath = sourcePath;
        if ( reader.GetViewData().SaveConfig( view.m_payload ) )
            scene.m_dataObjects.push_back( view );
        else
            report.AddWarning( "unreal", name, "The places and comments of the editor graph cannot be written" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBehaviorConverter::AddBlueprintType( const CUnrealBlueprint& blueprint               ,
                                            const CORE::CDataNode& blueprintProperties      ,
                                            const CORE::CDataNode& variables                ,
                                            const CORE::CString& sourcePath                 ,
                                            ASSETCONVERTER::CAssetScene& scene              ,
                                            ASSETCONVERTER::CConversionReport& report       )
{GUCEF_TRACE;

    // the flag of a variable that is not shown for instances: CPF_DisableEditOnInstance
    const Int64 hiddenFlag = 0x800;

    const CORE::CString role = GetRoleOfParent( blueprint.parentClassPath );
    if ( role.IsNULLOrEmpty() )
        return false;

    BEHAVETREE::CBehaveTypeDescriptor type;
    type.SetRole( role );
    type.SetTypeName( "external" );
    type.SetClassName( blueprint.generatedClassName );
    type.SetTitle( blueprint.name );
    type.SetOrigin( sourcePath );
    const CUnrealObjectProperties props( blueprintProperties );
    type.SetHelp( props.GetString( "BlueprintDescription" ) );
    type.SetCategory( props.GetString( "BlueprintCategory" ) );

    const CUnrealObjectProperties defaults( blueprint.defaults );
    const CORE::CDataNode* descriptions = blueprintProperties.FindChild( "NewVariables" );
    const CORE::CDataNode* form = variables.GetFirstChild();
    for ( const CORE::CDataNode* description = GUCEF_NULL != descriptions ? descriptions->GetFirstChild() : GUCEF_NULL;
          GUCEF_NULL != description && GUCEF_NULL != form; description = description->GetNext(), form = form->GetNext() )
    {
        const CUnrealObjectProperties variable( *description );
        const CORE::CString name = variable.GetString( "VarName" );
        if ( name.IsNULLOrEmpty() || 0 != ( variable.GetInt64( "PropertyFlags", 0 ) & hiddenFlag ) )
            continue;
        BEHAVETREE::CBehavePropertyDescriptor property;
        property.SetName( name );
        property.SetValueType( GetValueTypeOfVariable( *form ) );
        CORE::CString sourceType = form->GetAttributeValue( "struct" ).AsString();
        if ( sourceType.IsNULLOrEmpty() )
            sourceType = form->GetAttributeValue( "enum" ).AsString();
        if ( sourceType.IsNULLOrEmpty() )
            sourceType = form->GetAttributeValue( "baseClass" ).AsString();
        property.SetSourceType( sourceType.IsNULLOrEmpty() ? form->GetAttributeValue( "type" ).AsString() : sourceType );
        if ( "key" == property.GetValueType() )
        {
            const CORE::CString keyName = defaults.GetString( name + "/SelectedKeyName" );
            property.SetDefaultValue( "None" == keyName ? CORE::CString::Empty : keyName );
        }
        else
        if ( "object" != property.GetValueType() )
            property.SetDefaultValue( defaults.GetString( name ) );
        const CORE::CDataNode* metaData = description->FindChild( "MetaDataArray" );
        if ( GUCEF_NULL != metaData )
            for ( const CORE::CDataNode* entry = metaData->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            {
                const CUnrealObjectProperties entryProps( *entry );
                if ( "tooltip" == entryProps.GetString( "DataKey" ).Lowercase() )
                    property.SetHelp( entryProps.GetString( "DataValue" ) );
            }
        type.SetProperty( property );
    }

    BEHAVETREE::CBehaveTypeCatalogue catalogue;
    catalogue.SetName( blueprint.name );
    catalogue.SetType( type );
    ASSETCONVERTER::CAssetDataObject object( blueprint.name, ASSETCONVERTER::CAssetDataObject::KindBehaviorTypes );
    object.m_className = blueprint.generatedClassName;
    object.m_sourcePath = sourcePath;
    if ( !catalogue.SaveConfig( object.m_payload ) )
    {
        report.AddWarning( "unreal", blueprint.name, "The description of the behavior tree " + role + " cannot be written" );
        return false;
    }
    report.AddInfo( "unreal", blueprint.name, "Description of a behavior tree " + role + " with " + CORE::UInt32ToString( (UInt32) type.GetProperties().size() ) + " properties" );
    scene.m_dataObjects.push_back( object );
    return true;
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
