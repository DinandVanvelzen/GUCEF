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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#include "assetpluginUNREAL_CUnrealEdGraphPins.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEDGRAPHPINS_H ? */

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
 *  The nodes of one Niagara editor graph (UNiagaraGraph: the graph of an emitter holds its emitter and particle scripts,
 *  the graph of a system its system scripts) with their properties and pins.
 *
 *  A script of the graph is a chain of parameter map pins from an input node to the output node of its usage. The
 *  modules of the stack are the function calls and assignments on that chain, in the order they run. The inputs of a
 *  module or dynamic input that the stack sets are input pins named "<function>.<input>" of the parameter map set nodes;
 *  the pin links to what gives the value: a dynamic input (a function call), a parameter read (a parameter map get node)
 *  or a data interface (an input node). Function names are unique within an emitter, so these names are unique too.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraGraph
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CNode
    {
        public:

        UInt32 exportIndex;
        CORE::CString className;            /**< without the prefix "NiagaraNode": FunctionCall, Assignment, ParameterMapSet, ... */
        CORE::CDataNode properties;
        CUnrealEdGraphPins::TPinVector pins;
        CORE::CString functionName;         /**< the unique name of a function call (FunctionDisplayName) */
        CORE::CString functionScript;       /**< the object path of the script a function call runs */
        CORE::CString scriptName;           /**< the object name of that script: SpawnRate, Multiply_Float, ... */
        CORE::CString usage;                /**< of an output node: the usage without the enum prefix, as ParticleSpawnScript */
        CORE::CString usageId;              /**< of an output node: ScriptTypeId as text, tells the output nodes of the same usage apart (simulation stages) */
        CORE::CString inputName;            /**< of an input node: the name of its variable */
        Int32 dataInterface;                /**< of an input node: the export index of its data interface, -1 for none */
        bool enabled;

        CNode( void );

        /** The pin with the name and direction, GUCEF_NULL when there is none */
        const CUnrealEdGraphPin* FindPin( const CORE::CString& name, UInt8 direction ) const;
    };
    typedef GUCEF::vector< CNode > TNodeVector;

    /** A pin of a node of the graph: the index of the node and of the pin */
    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SPinLocation
    {
        UInt32 node;
        UInt32 pin;
    };

    CUnrealNiagaraGraph( void );

    /** Reads the nodes whose outer is the export of the graph; false when the graph has no nodes that can be read */
    bool Load( CUnrealPackage& package, UInt32 graphExportIndex );

    const TNodeVector& GetNodes( void ) const;

    /** The index of the output node of the usage (ParticleSpawnScript, EmitterUpdateScript, ...), -1 when there is none */
    Int32 FindOutput( const CORE::CString& usage ) const;

    /** As above for the output node of the usage with this usage id (empty: any), -1 when there is none */
    Int32 FindOutput( const CORE::CString& usage, const CORE::CString& usageId ) const;

    /** The text of a guid property as the property reader gives it: its value, or its parts in order */
    static CORE::CString GuidText( const CORE::CDataNode* guid );

    /** The enabled modules (function calls and assignments) of the script of the usage, in the order they run */
    void GetModules( const CORE::CString& usage, GUCEF::vector< UInt32 >& nodes ) const;

    /** The enabled modules of the script that ends in the output node (an index into the nodes), in the order they run */
    void GetModulesOfOutput( Int32 output, GUCEF::vector< UInt32 >& nodes ) const;

    /** The enabled modules of the script of the usage with this usage id (empty: any) */
    void GetModules( const CORE::CString& usage, const CORE::CString& usageId, GUCEF::vector< UInt32 >& nodes ) const;

    /** The pin that gives the value of the input "<function>.<input>" that the stack sets; false when it is not set */
    bool FindOverride( const CORE::CString& name, SPinLocation& source ) const;

    /** The node and pin of a pin reference; false when it is not a pin of this graph */
    bool Resolve( const CUnrealEdGraphPinRef& ref, SPinLocation& location ) const;

    /** The node of the function call with the unique name, -1 when there is none */
    Int32 FindFunction( const CORE::CString& functionName ) const;

    const CORE::CString::StringVector& GetProblems( void ) const;

    private:

    typedef GUCEF::map< CORE::CString, SPinLocation > TPinMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TNameMap;

    static CORE::CString PinKey( Int32 owningNode, const CUnrealGuid& pinId );

    TNodeVector m_nodes;
    TPinMap m_pinsById;
    TPinMap m_overrides;
    TNameMap m_functions;
    CORE::CString::StringVector m_problems;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H ? */
