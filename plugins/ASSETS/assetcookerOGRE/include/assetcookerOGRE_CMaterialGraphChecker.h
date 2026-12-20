/*
 *  assetcookerOGRE: What the material graphs of the 1.x line can draw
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H
#define GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#include "assetcookerOGRECOMMON_CIMaterialGraphChecker.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMATERIALGRAPHCHECKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The material graphs that the shader generator states of pluginglueOGRE draw: what CMaterialGraphCompiler compiles, a stage at a time */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CMaterialGraphChecker : public OGRECOMMON::CIMaterialGraphChecker
{
    public:

    CMaterialGraphChecker( void );

    virtual ~CMaterialGraphChecker();

    /** The stages are independent of each other: true for every graph */
    virtual bool CheckGraph( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckVertexStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckPixelStage( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckTerrainLayer( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetVertexTextures( const MATERIAL::CMaterialGraph& graph, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    /** A texture that is not there stays unbound: true for every graph */
    virtual bool CheckTextures( const MATERIAL::CMaterialGraph& graph, const CORE::CString::StringVector& available, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsTemplate( const ASSETCONVERTER::CAssetMaterial& material ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CMATERIALGRAPHCHECKER_H ? */
