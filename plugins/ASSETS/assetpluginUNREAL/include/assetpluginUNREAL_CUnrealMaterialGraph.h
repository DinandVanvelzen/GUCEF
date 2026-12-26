/*
 *  assetpluginUNREAL: The expression graph of an Unreal material or material function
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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

class CUnrealPackage;
class CUnrealObjectPathResolver;

/**
 *  The expressions of a master material or a material function as the editor saved them: every MaterialExpression export
 *  with its properties and the links of its inputs, and the links of the outputs of the material (EmissiveColor,
 *  BaseColor, Opacity, OpacityMask, ...). A link names the export of the expression it comes from, the output of that
 *  expression, and the components it takes (the mask), or the constant of a material output that uses one.
 *
 *  The material functions the graph calls that are in the pack are read too (once, by object path); engine functions
 *  stay unread and are named by their path. A call of a material function instance (MaterialFunctionInstance, ..Layer
 *  Instance, ..LayerBlendInstance) gets the expressions of the function at the end of its Parent chain and the parameter
 *  values of the chain in 'overrides'. A value type.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMaterialGraph
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SLink
    {
        public:

        Int32 node;                 /**< export index of the expression, -1 when the input is not connected */
        Int32 outputIndex;
        CORE::CString inputName;    /**< the name of the input of a function call the link feeds */
        bool masked;
        bool components[ 4 ];       /**< the components taken when masked: R, G, B, A */
        bool useConstant;           /**< a material output that uses its constant instead of a link */
        Float32 constant[ 4 ];
        UInt32 constantCount;

        SLink( void );
        bool IsConnected( void ) const;
    };

    typedef GUCEF::map< CORE::CString, SLink > TLinkMap;

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SNode
    {
        public:

        CORE::CString className;    /**< without the MaterialExpression prefix: Multiply, TextureSample, ...; FunctionOutput for MaterialLayerOutput (a subclass of it) */
        CORE::CString name;         /**< the object name of the export */
        CORE::CDataNode properties;
        TLinkMap inputs;            /**< the inputs by property name; arrays as "Name[i]" (FunctionInputs[0], ...) */

        SNode( void );
    };

    typedef GUCEF::map< Int32, SNode > TNodeMap;
    typedef GUCEF::map< CORE::CString, CUnrealMaterialGraph > TFunctionMap;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::map< CORE::CString, TFloatVector > TOverrideMap;

    CUnrealMaterialGraph( void );

    CORE::CString path;             /**< object path of the material or the function */
    TNodeMap nodes;                 /**< by export index */
    TLinkMap outputs;               /**< the outputs of the material by property name; empty for a function */
    TFunctionMap functions;         /**< the functions of the pack that the graph calls, by object path */
    CORE::CString basePath;         /**< for a function instance: the object path of the function whose expressions it has, else empty */
    TOverrideMap overrides;         /**< for a function instance: the scalar (1 value) and vector (4 values) parameters it sets, by parameter name; the instance overrides its parent instance */
    CORE::CString::StringMap textureOverrides;  /**< for a function instance: the texture parameters it sets, name to object path */
    CORE::CString::StringVector problems;

    bool IsEmpty( void ) const;

    const SNode* FindNode( Int32 exportIndex ) const;

    /** The export index of the NamedRerouteDeclaration a NamedRerouteUsage of this graph refers to; -1 when the graph does not have it */
    Int32 FindNamedReroute( const SNode& usage ) const;

    /**
     *  Reads the expressions of the package of a material ('materialRoot' are the properties of its material export, for
     *  the outputs) or of a function (materialRoot NULL). Functions the expressions call are read with the resolver when
     *  it is given and they are in the pack.
     */
    bool Read( CUnrealPackage& package, UInt32 objectExport, const CORE::CDataNode* materialRoot, const CUnrealObjectPathResolver* resolver );

    /**
     *  Reads the function (or function instance chain) of the pack at 'functionPath' into 'functions' when it is not there
     *  and is not an engine function; the functions it calls are read too. True also when the function is not in the pack
     *  (named in 'problems' when a package of it cannot be read).
     */
    bool AddFunction( const CORE::CString& functionPath, const CUnrealObjectPathResolver& resolver, UInt32 depth = 0 );

    /** The link a decoded expression input (or material input) struct holds; false when the node is no such struct */
    static bool LinkOf( const CORE::CDataNode& input, SLink& link );

    private:

    bool ReadFunctions( const CUnrealObjectPathResolver& resolver, UInt32 depth );
    bool ReadAt( CUnrealPackage& package, UInt32 objectExport, const CORE::CDataNode* materialRoot, const CUnrealObjectPathResolver* resolver, UInt32 depth );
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPH_H ? */
