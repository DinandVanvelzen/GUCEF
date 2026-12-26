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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H
#include "assetpluginUNREAL_CUnrealNiagaraGraph.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#include "assetpluginUNREAL_CUnrealNiagaraParameterStore.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#include "assetpluginUNREAL_CUnrealNiagaraValue.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H ? */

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
 *  One emitter of a Niagara system (or the system scripts themselves): the modules of its scripts in the order they run,
 *  its renderers and the values of the module inputs.
 *
 *  The value of an input "<function>.<input>" is, in this order: what the stack links to it (a dynamic input, a
 *  parameter or a curve), the constant the compiled script keeps for it (its rapid iteration parameter
 *  "Constants.<emitter>.<function>.<input>"), or the value of the static switch pin of the function call. Dynamic inputs
 *  of the engine's library (arithmetic, random ranges, curves, conversions) are evaluated; parameters of the system
 *  user store and the normalised ages are known, other particle attributes are not.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraEmitterReader
{
    public:

    struct GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SModule
    {
        CORE::CString usage;            /**< EmitterSpawnScript, EmitterUpdateScript, ParticleSpawnScript, ParticleUpdateScript, SystemSpawnScript, SystemUpdateScript */
        CORE::CString functionName;     /**< unique within the emitter */
        CORE::CString scriptName;       /**< the module asset: SpawnRate, InitializeParticle, ... (SetVariables for an assignment) */
        CORE::CString scriptPath;       /**< the object path of the module asset */
        UInt32 node;                    /**< in the graph */
    };
    typedef GUCEF::vector< SModule > TModuleVector;

    /** A simulation stage of the emitter: a pass of a script over the particles or over the cells of a data interface */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SSimulationStage
    {
        public:

        CORE::CString name;             /**< SimulationStageName */
        CORE::CString className;        /**< NiagaraSimulationStageGeneric, ... */
        bool enabled;                   /**< bEnabled */
        UInt32 iterations;              /**< Iterations */
        CORE::CString executeBehavior;  /**< Always, OnSimulationReset, NotOnSimulationReset (the enumerator without its prefix) */
        CORE::CString iterationSource;  /**< Particles, DataInterface, ... */
        bool modulesFound;              /**< the output node of the stage script is in the graph */
        bool matchedByOrder;            /**< the stage script has no usage id: its output node is the one at the position of the stage */
        TModuleVector modules;          /**< of the stage script, in the order they run */
        SSimulationStage( void );
    };
    typedef GUCEF::vector< SSimulationStage > TSimulationStageVector;

    CUnrealNiagaraEmitterReader( void );

    /**
     *  Reads the emitter export: its version data, scripts, graph and renderers. 'userParameters' are the user
     *  parameters of the system (kept by reference: it must live as long as this reader)
     */
    bool ReadEmitter( CUnrealPackage& package, UInt32 emitterExport, const CUnrealNiagaraParameterStore& userParameters );

    /** Reads the system scripts of the system export (SystemSpawnScript, SystemUpdateScript) */
    bool ReadSystem( CUnrealPackage& package, UInt32 systemExport, const CUnrealNiagaraParameterStore& userParameters );

    const CORE::CString& GetName( void ) const;
    const CORE::CString& GetError( void ) const;

    /** The properties of the emitter (of its version data for a versioned emitter) */
    const CORE::CDataNode& GetProperties( void ) const;

    const TModuleVector& GetModules( void ) const;

    /** The simulation stages in the order the emitter lists them (SimulationStages) */
    const TSimulationStageVector& GetSimulationStages( void ) const;

    /** The module of the script asset (by its name) of a usage, GUCEF_NULL when the stack has none */
    const SModule* FindModule( const CORE::CString& scriptName, const CORE::CString& usage = CORE::CString::Empty ) const;

    /** The export indices of the renderer property objects */
    const GUCEF::vector< UInt32 >& GetRenderers( void ) const;

    /** The value of the input of the function (module or dynamic input) */
    CUnrealNiagaraValue GetInput( const CORE::CString& functionName, const CORE::CString& input ) const;

    /** Whether the stack or the compiled script has a value for the input */
    bool HasInput( const CORE::CString& functionName, const CORE::CString& input ) const;

    /**
     *  The export index of the data interface object that the input holds (the stack links it, or the parameter store of
     *  the emitter keeps it under "<scope>.<function>.<input>"), -1 when the input holds none
     */
    Int32 FindDataInterface( const CORE::CString& functionName, const CORE::CString& input ) const;

    /** The default text of the static switch pin of the function call (true, false, NewEnumerator1, ...), empty when none */
    CORE::CString GetSwitch( const CORE::CString& functionName, const CORE::CString& input ) const;

    /** The index of an enumerator switch (NewEnumerator<n>), -1 when it is not set */
    Int32 GetEnumSwitch( const CORE::CString& functionName, const CORE::CString& input ) const;

    /** The names of the inputs the stack sets or the script keeps for the function, and its switches */
    void GetInputNames( const CORE::CString& functionName, CORE::CString::StringVector& names ) const;

    /** The value of a parameter of the parameter map: User.*, Particles.NormalizedAge, Emitter.NormalizedLoopAge, ... */
    CUnrealNiagaraValue GetParameter( const CORE::CString& name ) const;

    /** Reads the table of a curve data interface export */
    CUnrealNiagaraValue ReadCurve( UInt32 dataInterfaceExport ) const;

    /** The properties of an export of the package, read once and kept */
    const CORE::CDataNode* GetExportProperties( UInt32 exportIndex ) const;

    CUnrealPackage* GetPackage( void ) const;

    /**
     *  Gives the parameter (an engine, system or module output parameter) this value in every evaluation until cleared.
     *  The overrides come before every other source of a parameter
     */
    void SetParameterOverride( const CORE::CString& name, const CUnrealNiagaraValue& value );
    void ClearParameterOverrides( void );

    /**
     *  The duration in seconds of the loop of the emitter. With it the age parameters in seconds (Emitter.Age,
     *  Emitter.LoopedAge, System.Age, System.LoopedAge) are the normalised loop age times this duration; without it
     *  (0, the initial value) those parameters are not known
     */
    void SetLoopDuration( Float32 seconds ) const;

    /**
     *  The names and types of the parameters the graph of the script of the module reads (output pins of the parameter
     *  map get nodes) and writes (input pins of the parameter map set nodes), as "<name>|<type>", the type being the last
     *  segment of the path of the pin's type object (NiagaraFloat, NiagaraBool, ENiagaraExecutionState, ...). The script
     *  is searched in this package, then in the package the resolver gives for its object path. False when the script
     *  graph cannot be read
     */
    bool GetModuleScriptParameters( const SModule& module, const CUnrealObjectPathResolver* resolver,
                                    CORE::CString::StringVector& reads, CORE::CString::StringVector& writes ) const;

    private:

    CUnrealNiagaraValue GetParameterAt( const CORE::CString& name, UInt32 depth ) const;
    CUnrealNiagaraValue GetAssignedValue( const CORE::CString& name, UInt32 depth ) const;
    CUnrealNiagaraValue EvaluatePin( const CUnrealNiagaraGraph::SPinLocation& source, UInt32 depth ) const;
    CUnrealNiagaraValue EvaluateDynamicInput( UInt32 node, const CORE::CString& output, UInt32 depth ) const;
    CUnrealNiagaraValue GetInputAt( const CORE::CString& functionName, const CORE::CString& input, UInt32 depth ) const;
    /** The first input of the names that has a value, the fallback when none has */
    CUnrealNiagaraValue GetFirstInput( const CORE::CString& functionName, const char* const* names, UInt32 depth, const CUnrealNiagaraValue& fallback ) const;
    bool ReadScripts( const CORE::CDataNode& data );
    bool ReadGraphOfScript( Int32 scriptExport );
    Int32 ExportOf( const CORE::CDataNode* reference ) const;
    void CollectModules( void );
    void CollectSimulationStages( const CORE::CDataNode& data );

    CUnrealPackage* m_package;
    const CUnrealNiagaraParameterStore* m_user;
    CORE::CString m_name;
    CORE::CString m_constantPrefix;
    CORE::CString m_error;
    CORE::CDataNode m_properties;
    CUnrealNiagaraGraph m_graph;
    CUnrealNiagaraParameterStore m_constants;
    TModuleVector m_modules;
    TSimulationStageVector m_stages;
    GUCEF::vector< UInt32 > m_renderers;
    CORE::CString::StringVector m_usages;
    mutable GUCEF::map< UInt32, CORE::CDataNode > m_exportProperties;
    GUCEF::map< CORE::CString, CUnrealNiagaraValue > m_overrides;
    mutable Float32 m_loopDuration;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H ? */
