/*
 *  assetpluginUNREAL: what the graphs of a Blueprint do, as a report data object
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#include "assetpluginUNREAL_CUnrealAiAssetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the graphs of a Blueprint (Blueprint, AnimBlueprint, WidgetBlueprint) hold, as facts: the events that the graphs react to
 *  (engine events such as BeginPlay and Tick, custom events, the input actions, keys and axes, events of components and actors),
 *  the functions and macros with the classes of the nodes in them, the functions that the nodes call and the variables that they
 *  read and write. The graphs themselves are not converted: the report is what a game needs to bind the behaviour by hand, and the
 *  names of the input actions are those of the data objects that CUnrealInputConverter makes.
 *
 *  The nodes are the K2Node exports whose outer chain leads to the Blueprint; a node belongs to the function or macro graph that
 *  the Blueprint lists (FunctionGraphs, MacroGraphs) when one is on its outer chain, else to the event graph.
 *
 *  The property names of the node classes (EventReference, CustomFunctionName, InputAction, FunctionReference, VariableReference,
 *  ...) are those of the engine classes.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealGraphReporter : public CUnrealAiAssetReader
{
    public:

    /** An event that a graph reacts to */
    class SEvent
    {
        public:

        CORE::CString kind;         /**< event, customEvent, componentBoundEvent, actorBoundEvent, enhancedInputAction, inputAction, inputAxis, inputKey, inputAxisKey */
        CORE::CString name;         /**< the event (BeginPlay), the custom event, the delegate, the action, the axis or the key */
        CORE::CString owner;        /**< the component or actor that the delegate belongs to */
        CORE::CDataNode action;     /**< enhancedInputAction: the reference to the input action in the GUCEF data form, else empty */
        SEvent( void );
    };
    typedef GUCEF::vector< SEvent > TEventVector;

    /** A function or macro graph of the Blueprint */
    class SFunction
    {
        public:

        CORE::CString name;
        bool isMacro;
        UInt32 nodeCount;
        GUCEF::map< CORE::CString, UInt32 > nodeClasses;    /**< the K2Node class by the number of nodes of it in the graph */
        SFunction( void );
    };
    typedef GUCEF::vector< SFunction > TFunctionVector;

    /** The package holds the Blueprint, the resolver finds the packages of the input actions */
    CUnrealGraphReporter( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    virtual ~CUnrealGraphReporter();

    /** Reads the graphs of the Blueprint export; false when its properties cannot be read (the error is set) */
    bool Read( UInt32 blueprintExport );

    /** The number of K2 nodes of all graphs */
    UInt32 GetNodeCount( void ) const;

    /** The number of nodes that could not be read to the depth that their class needs: they are counted by class only */
    UInt32 GetUnreadNodeCount( void ) const;

    const TEventVector& GetEvents( void ) const;

    const TFunctionVector& GetFunctions( void ) const;

    /** The K2Node classes of the event graph by their number of nodes */
    const GUCEF::map< CORE::CString, UInt32 >& GetEventGraphClasses( void ) const;

    /** The functions that nodes call: "Class::Function" or "Function" for a call on self, by the number of calls */
    const GUCEF::map< CORE::CString, UInt32 >& GetCalledFunctions( void ) const;

    const GUCEF::map< CORE::CString, UInt32 >& GetVariablesRead( void ) const;

    const GUCEF::map< CORE::CString, UInt32 >& GetVariablesWritten( void ) const;

    /**
     *  Reads the graphs of the Blueprint and puts the report in the scene as a data object of the kind graphReport, named
     *  "<Blueprint>_graphReport" (the Blueprint data object keeps the name of the Blueprint). Nothing is put for a Blueprint without
     *  nodes. The report names the Blueprint with its logic once.
     *  @return true when a data object was put
     */
    static bool AddToScene( CUnrealPackage& package                     ,
                            UInt32 blueprintExport                      ,
                            const CUnrealObjectPathResolver& resolver   ,
                            const CORE::CString& sourcePath             ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   );

    private:

    CUnrealGraphReporter( const CUnrealGraphReporter& src );              /**< not implemented */
    CUnrealGraphReporter& operator=( const CUnrealGraphReporter& src );   /**< not implemented */

    void ReadNode( UInt32 exportIndex, const CORE::CString& className );

    private:

    CUnrealDataExporter m_exporter;
    UInt32 m_nodeCount;
    UInt32 m_unreadNodes;
    TEventVector m_events;
    TFunctionVector m_functions;
    GUCEF::map< CORE::CString, UInt32 > m_eventGraphClasses;
    GUCEF::map< CORE::CString, UInt32 > m_calledFunctions;
    GUCEF::map< CORE::CString, UInt32 > m_variablesRead;
    GUCEF::map< CORE::CString, UInt32 > m_variablesWritten;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGRAPHREPORTER_H ? */
