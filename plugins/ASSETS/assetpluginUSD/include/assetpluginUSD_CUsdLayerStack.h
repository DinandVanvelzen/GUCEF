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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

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
 *  A root layer with its sublayers, strongest first, and the offset of every layer in the stack: the layers that compose
 *  into one set of opinions. The layers belong to the asset resolver.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdLayerStack
{
    public:

    CUsdLayerStack( void );

    void Clear( void );

    /** The identifier of the root layer */
    const CORE::CString& GetIdentifier( void ) const;

    void SetIdentifier( const CORE::CString& identifier );

    UInt32 GetLayerCount( void ) const;

    const CUsdLayer& GetLayer( UInt32 index ) const;

    const CORE::CString& GetLayerIdentifier( UInt32 index ) const;

    /** The map of the time of the layer to the time of the stack: scale * time + offset */
    Float64 GetLayerOffset( UInt32 index ) const;

    Float64 GetLayerScale( UInt32 index ) const;

    void AddLayer( const CUsdLayer* layer, const CORE::CString& identifier, Float64 offset, Float64 scale );

    bool HasLayer( const CORE::CString& identifier ) const;

    /** The relocations of the layers of the stack: prims at the source path appear at the target path */
    UInt32 GetRelocateCount( void ) const;

    const CUsdPath& GetRelocateSource( UInt32 index ) const;

    const CUsdPath& GetRelocateTarget( UInt32 index ) const;

    void AddRelocate( const CUsdPath& source, const CUsdPath& target );

    private:

    CORE::CString m_identifier;
    GUCEF::vector< const CUsdLayer* > m_layers;
    CORE::CString::StringVector m_layerIdentifiers;
    GUCEF::vector< Float64 > m_offsets;
    GUCEF::vector< Float64 > m_scales;
    GUCEF::vector< CUsdPath > m_relocateSources;
    GUCEF::vector< CUsdPath > m_relocateTargets;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H ? */
