/*
 *  assetpluginUNREAL: The material functions of the engine as nodes of the material graph IR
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H
#include "assetpluginUNREAL_CUnrealEngineFunctionLibrary.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A node of 'op' with the operands; -1 when the operands do not fit the op */
static Int32
AddOp( MATERIAL::CMaterialGraph& graph, const char* op, const GUCEF::vector< Int32 >& operands, const CORE::CDataNode* attributes = GUCEF_NULL )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<operands.size(); ++i )
    {
        if ( operands[ i ] < 0 || (size_t) operands[ i ] >= graph.nodes.size() )
            return -1;
        widths.push_back( graph.nodes[ operands[ i ] ].width );
    }
    const CORE::CDataNode empty;
    const UInt32 width = MATERIAL::CMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : empty );
    if ( 0 == width )
        return -1;
    return graph.AddNode( op, operands, width, attributes );
}

/*-------------------------------------------------------------------------*/

static Int32
InputOf( const CUnrealEngineFunctionLibrary::TInputMap& inputs, const char* name )
{GUCEF_TRACE;

    CUnrealEngineFunctionLibrary::TInputMap::const_iterator i = inputs.find( name );
    return i == inputs.end() ? -1 : (*i).second;
}

/*-------------------------------------------------------------------------*/

/** The input, or a constant scalar when it is not connected */
static Int32
InputOrConstant( MATERIAL::CMaterialGraph& graph, const CUnrealEngineFunctionLibrary::TInputMap& inputs, const char* name, Float32 value )
{GUCEF_TRACE;

    const Int32 node = InputOf( inputs, name );
    return node >= 0 ? node : graph.AddConstant( &value, 1 );
}

/*-------------------------------------------------------------------------*/

/** The ObjectPivotPoint function: the position of the pivot of the object, of the instance when instanced */
static bool
BuildObjectPivotPoint( MATERIAL::CMaterialGraph& graph, Int32& result )
{GUCEF_TRACE;

    CORE::CDataNode attributes;
    attributes.SetAttribute( "kind", "pivot" );
    result = graph.AddNode( "objectPosition", GUCEF::vector< Int32 >(), 3, &attributes );
    return result >= 0;
}

/*-------------------------------------------------------------------------*/

/** MakeFloat2 .. MakeFloat4: the inputs X, Y, Z and W (0 when not connected) appended */
static bool
BuildMakeFloat( MATERIAL::CMaterialGraph& graph, const CUnrealEngineFunctionLibrary::TInputMap& inputs, UInt32 count, Int32& result )
{GUCEF_TRACE;

    static const char* const names[] = { "x", "y", "z", "w" };
    GUCEF::vector< Int32 > operands;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Int32 input = InputOrConstant( graph, inputs, names[ i ], 0.0f );
        if ( 1 != graph.nodes[ input ].width )
            return false;
        operands.push_back( input );
    }
    result = AddOp( graph, "append", operands );
    return result >= 0;
}

/*-------------------------------------------------------------------------*/

/** BreakOutFloat2Components .. BreakOutFloat4Components: the component R, G, B or A of the input */
static bool
BuildBreakOut( MATERIAL::CMaterialGraph& graph, const CUnrealEngineFunctionLibrary::TInputMap& inputs, UInt32 count,
               const CORE::CString& outputName, Int32& result )
{GUCEF_TRACE;

    const Int32 input = inputs.empty() ? -1 : (*inputs.begin()).second;
    if ( input < 0 || 1 != inputs.size() || graph.nodes[ input ].width < count )
        return false;
    const CORE::CString output = outputName.Uppercase();
    static const char* const outputs[] = { "R", "G", "B", "A" };
    static const char* const masks[] = { "x", "y", "z", "w" };
    for ( UInt32 c=0; c<count; ++c )
    {
        if ( output != outputs[ c ] && !( outputName.IsNULLOrEmpty() && 0 == c ) )
            continue;
        CORE::CDataNode attributes;
        attributes.SetAttribute( "mask", masks[ c ] );
        GUCEF::vector< Int32 > operands( 1, input );
        result = AddOp( graph, "swizzle", operands, &attributes );
        return result >= 0;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** CheapContrast( In, Contrast ): saturate( lerp( -Contrast, 1 + Contrast, In ) ) */
static bool
BuildCheapContrast( MATERIAL::CMaterialGraph& graph, const CUnrealEngineFunctionLibrary::TInputMap& inputs, Int32& result )
{GUCEF_TRACE;

    const Int32 in = InputOrConstant( graph, inputs, "in", 0.0f );
    const Int32 contrast = InputOrConstant( graph, inputs, "contrast", 0.0f );
    GUCEF::vector< Int32 > operands( 1, contrast );
    const Int32 low = AddOp( graph, "negate", operands );
    const Float32 oneValue = 1.0f;
    operands.clear(); operands.push_back( graph.AddConstant( &oneValue, 1 ) ); operands.push_back( contrast );
    const Int32 high = AddOp( graph, "add", operands );
    operands.clear(); operands.push_back( low ); operands.push_back( high ); operands.push_back( in );
    const Int32 mixed = AddOp( graph, "lerp", operands );
    operands.assign( 1, mixed );
    result = mixed >= 0 ? AddOp( graph, "saturate", operands ) : -1;
    return result >= 0;
}

/** FlattenNormal( Normal, Flatness ): lerp( Normal, ( 0, 0, 1 ), Flatness ), without normalisation */
static bool
BuildFlattenNormal( MATERIAL::CMaterialGraph& graph, const CUnrealEngineFunctionLibrary::TInputMap& inputs, Int32& result )
{GUCEF_TRACE;

    const Int32 normal = InputOf( inputs, "normal" );
    const Int32 flatness = InputOf( inputs, "flatness" );
    if ( normal < 0 || flatness < 0 || 3 != graph.nodes[ normal ].width || 1 != graph.nodes[ flatness ].width )
        return false;
    const Float32 flat[ 3 ] = { 0.0f, 0.0f, 1.0f };
    GUCEF::vector< Int32 > operands;
    operands.push_back( normal ); operands.push_back( graph.AddConstant( flat, 3 ) ); operands.push_back( flatness );
    result = AddOp( graph, "lerp", operands );
    return result >= 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealEngineFunctionLibrary::IsKnown( const CORE::CString& functionName )
{GUCEF_TRACE;

    static const char* const known[] = { "ObjectPivotPoint", "MakeFloat2", "MakeFloat3", "MakeFloat4", "BreakOutFloat2Components",
                                         "BreakOutFloat3Components", "BreakOutFloat4Components", "CheapContrast", "FlattenNormal", GUCEF_NULL };
    for ( const char* const* name = known; GUCEF_NULL != *name; ++name )
        if ( functionName == *name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEngineFunctionLibrary::Build( const CORE::CString& functionName  ,
                                     const TInputMap& inputs            ,
                                     const CORE::CString& outputName    ,
                                     MATERIAL::CMaterialGraph& graph    ,
                                     Int32& result                      )
{GUCEF_TRACE;

    result = -1;
    if ( "ObjectPivotPoint" == functionName )
        return BuildObjectPivotPoint( graph, result );
    if ( "MakeFloat2" == functionName )
        return BuildMakeFloat( graph, inputs, 2, result );
    if ( "MakeFloat3" == functionName )
        return BuildMakeFloat( graph, inputs, 3, result );
    if ( "MakeFloat4" == functionName )
        return BuildMakeFloat( graph, inputs, 4, result );
    if ( "BreakOutFloat2Components" == functionName )
        return BuildBreakOut( graph, inputs, 2, outputName, result );
    if ( "BreakOutFloat3Components" == functionName )
        return BuildBreakOut( graph, inputs, 3, outputName, result );
    if ( "BreakOutFloat4Components" == functionName )
        return BuildBreakOut( graph, inputs, 4, outputName, result );
    if ( "CheapContrast" == functionName )
        return BuildCheapContrast( graph, inputs, result );
    if ( "FlattenNormal" == functionName )
        return BuildFlattenNormal( graph, inputs, result );
    return false;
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
