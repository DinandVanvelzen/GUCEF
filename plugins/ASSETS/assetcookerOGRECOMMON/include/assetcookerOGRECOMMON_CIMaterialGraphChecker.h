/*
 *  assetcookerOGRECOMMON: What the material graphs of a line can draw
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the material graphs of a line can draw: CMaterialGraphCook asks it before it writes a graph, and reports what it answers
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIMaterialGraphChecker
{
    public:

    virtual ~CIMaterialGraphChecker() {}

    /** Whether anything of the graph is drawn; false with the reason. The stages are asked one by one then */
    virtual bool CheckGraph( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const = 0;

    /** Whether the vertex outputs are drawn. When they are not, the pixel outputs still can be */
    virtual bool CheckVertexStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const = 0;

    virtual bool CheckPixelStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const = 0;

    /** Whether the graph can be the surface of a terrain layer */
    virtual bool CheckTerrainLayer( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const = 0;

    /** Adds the names of the textures that the vertex outputs sample */
    virtual void GetVertexTextures( const MATERIAL::CMaterialGraph& graph, CORE::CString::StringVector& names ) const = 0;

    /** Whether the graph is drawn when only these of its textures are there; false with the reason */
    virtual bool CheckTextures( const MATERIAL::CMaterialGraph& graph, const CORE::CString::StringVector& available, CORE::CString& problem ) const = 0;

    /**
     *  Whether the plain values of the material describe something that the material of the line has no place for and a graph has: the
     *  material without a graph of its own is then drawn by the graph that CMaterialGraphTemplateBuilder makes of its values
     */
    virtual bool NeedsTemplate( const ASSETCONVERTER::CAssetMaterial& material ) const = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H ? */
