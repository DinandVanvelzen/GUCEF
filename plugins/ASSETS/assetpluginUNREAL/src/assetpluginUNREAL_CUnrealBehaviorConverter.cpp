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
        object.className = className;
        object.sourcePath = sourcePath;
        if ( !definition.SaveConfig( object.payload ) )
        {
            report.AddError( "unreal", name, "The blackboard cannot be written" );
            return false;
        }
        object.references = reader.GetReferences();
        ReportReader( reader, name, report );
        ReportClassCounts( reader.GetUnsupportedKeyTypes(), name, "are keys of a type that is not converted: the keys are left out", report );
        report.AddInfo( "unreal", name, "Blackboard with " + CORE::UInt32ToString( (UInt32) definition.GetKeys().size() ) + " keys" );
        scene.dataObjects.push_back( object );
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
        object.className = className;
        object.sourcePath = sourcePath;
        if ( !query.SaveConfig( object.payload ) )
        {
            report.AddError( "unreal", name, "The environment query cannot be written" );
            return false;
        }
        object.references = reader.GetReferences();
        report.AddInfo( "unreal", name, "Environment query with " + CORE::UInt32ToString( (UInt32) query.GetOptions().size() ) + " options" );
        scene.dataObjects.push_back( object );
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
    object.className = className;
    object.sourcePath = sourcePath;
    if ( !tree.SaveConfig( object.payload ) )
    {
        report.AddError( "unreal", name, "The behavior tree cannot be written" );
        return false;
    }
    object.references = reader.GetReferences();
    report.AddInfo( "unreal", name, "Behavior tree with " + CORE::UInt32ToString( reader.GetNodeCount() ) + " nodes, " + CORE::UInt32ToString( reader.GetDecoratorCount() ) + " decorators and " +
                    CORE::UInt32ToString( reader.GetServiceCount() ) + " services" );
    scene.dataObjects.push_back( object );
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
