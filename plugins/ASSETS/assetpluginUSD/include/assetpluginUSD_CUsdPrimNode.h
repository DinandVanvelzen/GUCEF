/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H
#include "assetpluginUSD_CUsdLayerStack.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#include "assetpluginUSD_CUsdPath.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One place a prim takes opinions from: a path in a layer stack, how it got there (the arc), the map of the time of its
 *  layers to the time of the stage and the maps of the paths authored there to the paths of the stage.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPrimNode
{
    public:

    enum EArc
    {
        ARC_ROOT = 0,       /**< the prim itself */
        ARC_INHERIT,
        ARC_VARIANT,
        ARC_RELOCATE,
        ARC_REFERENCE,
        ARC_PAYLOAD,
        ARC_SPECIALIZE
    };

    CUsdPrimNode( void );

    const CUsdLayerStack* GetLayerStack( void ) const;

    void SetLayerStack( const CUsdLayerStack* layerStack );

    const CUsdPath& GetPath( void ) const;

    void SetPath( const CUsdPath& path );

    EArc GetArc( void ) const;

    void SetArc( EArc arc );

    /** True for the opinions of the root layer stack at the path of the prim itself (with its variants): they are not part of an instance prototype */
    bool IsLocal( void ) const;

    void SetIsLocal( bool isLocal );

    /** The map of the time of the layer stack to the time of the stage: scale * time + offset */
    Float64 GetOffset( void ) const;

    Float64 GetScale( void ) const;

    void SetTimeMap( Float64 offset, Float64 scale );

    /** Adds a path map that is applied after the ones present: paths below 'from' go below 'to' */
    void AddPathMap( const CUsdPath& from, const CUsdPath& to );

    /** Maps a path authored at this node to the path in the stage: the maps are applied in the order they were added; a path outside all maps stays as it is */
    CUsdPath MapToStage( const CUsdPath& authored ) const;

    /** A node for the child prim 'name': same stack, times and maps, the path of the child */
    CUsdPrimNode MakeChild( const CORE::CString& name ) const;

    /** The key of the place: the identifier of the stack and the path */
    CORE::CString GetKey( void ) const;

    UInt32 GetPathMapCount( void ) const;

    const CUsdPath& GetPathMapFrom( UInt32 index ) const;

    const CUsdPath& GetPathMapTo( UInt32 index ) const;

    private:

    const CUsdLayerStack* m_layerStack;
    CUsdPath m_path;
    EArc m_arc;
    bool m_isLocal;
    Float64 m_offset;
    Float64 m_scale;
    GUCEF::vector< CUsdPath > m_mapFrom;
    GUCEF::vector< CUsdPath > m_mapTo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H ? */
