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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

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

/**
 *  The material functions of the engine (object paths under /Engine/) that the lowering of a material graph expands to
 *  nodes of the material graph IR: the engine content is not in the packs, so every function is a builder here. A
 *  function is only listed when its graph is known exactly; the lowering reports every other engine function by name.
 *
 *  The functions: ObjectPivotPoint (the pivot of the object, the instance when instanced), MakeFloat2, MakeFloat3,
 *  MakeFloat4 (inputs X, Y, Z, W appended), BreakOutFloat2Components, BreakOutFloat3Components,
 *  BreakOutFloat4Components (outputs R, G, B, A of the input), CheapContrast (saturate( lerp( -Contrast, 1 + Contrast,
 *  In ) )), FlattenNormal (lerp( Normal, ( 0, 0, 1 ), Flatness ): the Epic pages name the inputs Normal and Flatness and
 *  Flatness 0 as full strength, 1 as flat; a public description states the function as a lerp with ( 0, 0, 1 ) and none
 *  names a normalisation, so none is applied; both inputs must be connected).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealEngineFunctionLibrary
{
    public:

    /** The nodes of the inputs of a call by the input name in lower case; an input that is not connected is not there */
    typedef GUCEF::map< CORE::CString, Int32 > TInputMap;

    /** Whether the library builds the function (the object name of the function, without its path) */
    static bool IsKnown( const CORE::CString& functionName );

    /**
     *  Adds the nodes of the output 'outputName' (empty: the first output) of the function to the graph; 'result' is the
     *  node of the output. False when the function or the output is not known, or the inputs do not fit it.
     */
    static bool Build( const CORE::CString& functionName  ,
                       const TInputMap& inputs            ,
                       const CORE::CString& outputName    ,
                       MATERIAL::CMaterialGraph& graph    ,
                       Int32& result                      );

    private:

    CUnrealEngineFunctionLibrary( void );   /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEFUNCTIONLIBRARY_H ? */
