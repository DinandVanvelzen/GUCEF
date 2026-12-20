/*
 *  assetcookerOGRENEXT: The material graphs that the PBS of pluginglueOGRENEXT draws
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#include "assetcookerOGRECOMMON_CIMaterialGraphChecker.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The material graphs that the PBS of pluginglueOGRENEXT draws (COgreNextHlmsPbs). A graph is the whole surface of its datablock and is drawn as a
 *  whole or not at all, so CheckGraph() has the answer for both stages. A graph without a surface output is refused: the surface would be that
 *  of an empty graph.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialGraphChecker : public OGRECOMMON::CIMaterialGraphChecker
{
    public:

    CMaterialGraphChecker( void );

    virtual ~CMaterialGraphChecker();

    virtual bool CheckGraph( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: CheckGraph() has checked it */
    virtual bool CheckVertexStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** True: CheckGraph() has checked it */
    virtual bool CheckPixelStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckTerrainLayer( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** None: textures of the vertex outputs are refused */
    virtual void GetVertexTextures( const MATERIAL::CMaterialGraph& graph, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Every texture that some output reads has to be there: the PBS draws no graph with a texture missing */
    virtual bool CheckTextures( const MATERIAL::CMaterialGraph& graph, const CORE::CString::StringVector& available, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsTemplate( const ASSETCONVERTER::CAssetMaterial& material ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHCHECKER_H ? */
