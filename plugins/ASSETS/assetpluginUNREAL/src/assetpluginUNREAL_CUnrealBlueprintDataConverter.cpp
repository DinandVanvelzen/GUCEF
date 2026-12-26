/*
 *  assetpluginUNREAL: The variables and the default values of a Blueprint class as a data object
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H
#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H
#include "assetpluginUNREAL_CUnrealBehaviorConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H ? */

#include "assetpluginUNREAL_CUnrealBlueprintDataConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#include "assetpluginUNREAL_CUnrealUserTypeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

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

bool
CUnrealBlueprintDataConverter::AddToScene( CUnrealPackage& package                     ,
                                           UInt32 blueprintExport                      ,
                                           const CUnrealBlueprint& blueprint           ,
                                           const CUnrealObjectPathResolver& resolver   ,
                                           const CORE::CString& sourcePath             ,
                                           ASSETCONVERTER::CAssetScene& scene          ,
                                           ASSETCONVERTER::CConversionReport& report   )
{GUCEF_TRACE;

    // the variables the Blueprint declares
    CORE::CDataNode blueprintProperties( "root" );
    {
        CUnrealArchiveReader reader;
        CUnrealPropertyReader properties( package );
        if ( !package.OpenExportRange( blueprintExport, reader ) || !properties.ReadExport( reader, blueprintProperties, package.GetClassName( package.GetExports()[ blueprintExport ] ) ) )
        {
            report.AddWarning( "unreal", blueprint.name, "The variables of the Blueprint cannot be read: " + reader.GetError() );
            blueprintProperties = CORE::CDataNode( "root" );
        }
    }

    CUnrealDataExporter exporter( package, resolver );
    CUnrealUserTypeReader types( package, exporter );
    ASSETCONVERTER::CAssetDataObject object( blueprint.name, ASSETCONVERTER::CAssetDataObject::KindObject );
    object.m_className = blueprint.generatedClassName;
    object.m_classPath = blueprint.parentClassPath;
    object.m_sourcePath = sourcePath;

    CORE::CDataNode* variables = object.m_payload.AddChild( "variables", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* newVariables = blueprintProperties.FindChild( "NewVariables" );
    if ( GUCEF_NULL != newVariables )
        types.ReadVariables( *newVariables, true, *variables );
    CUnrealBehaviorConverter::AddBlueprintType( blueprint, blueprintProperties, *variables, sourcePath, scene, report );
    CORE::CDataNode* defaults = object.m_payload.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
    exporter.ExportProperties( blueprint.defaults, *defaults );
    if ( GUCEF_NULL == variables->GetFirstChild() && GUCEF_NULL == defaults->GetFirstChild() )
        return false;

    object.m_payload.SetAttribute( "eventGraphNodes", blueprint.eventGraphNodes );
    object.m_payload.SetAttribute( "functions", blueprint.functions );
    object.m_payload.SetAttribute( "macros", blueprint.macros );
    object.m_payload.SetAttribute( "timelines", blueprint.timelines );
    object.m_references = exporter.GetReferences();
    for ( size_t n=0; n<types.GetNotes().size(); ++n )
        report.AddInfo( "unreal", blueprint.name, types.GetNotes()[ n ] );
    for ( size_t n=0; n<exporter.GetNotes().size(); ++n )
        report.AddInfo( "unreal", blueprint.name, exporter.GetNotes()[ n ] );
    report.AddInfo( "unreal", blueprint.name, "Blueprint data: " + CORE::UInt32ToString( variables->GetNrOfDirectChildNodes() ) + " variables, " + CORE::UInt32ToString( defaults->GetNrOfDirectChildNodes() ) + " default properties" );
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
