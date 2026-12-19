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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H
#define GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H
#include "assetpluginUSD_CUsdAssetResolver.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H
#include "assetpluginUSD_CUsdLayerStack.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERSTACK_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#include "assetpluginUSD_CUsdPrimIndex.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

class CUsdPrim;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The composed view of a USD file: the root layer with its sublayers, and the prims with the opinions of the arcs
 *  (references, payloads, inherits, variants, specializes, relocates) put in strength order. The stage opens the root
 *  layer through the virtual file system, loads what the layers refer to and keeps all of it until it is closed.
 *  The prims are composed on demand; a stage is for one thread at a time.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdStage
{
    public:

    CUsdStage( void );

    ~CUsdStage();

    /** Opens the file at the VFS path (or on disk): a layer in any of the formats, or a usdz package */
    bool Open( const CORE::CString& rootLayerPath, CORE::CString& error );

    void Close( void );

    bool IsOpen( void ) const;

    /** The identifier the root layer got from the asset resolver */
    const CORE::CString& GetRootIdentifier( void ) const;

    /** The resolver that finds and reads the files of the layers */
    CUsdAssetResolver& GetResolver( void ) const;

    /** The prim at the path, composed; false when no layer has a spec for it */
    bool GetPrim( const CUsdPath& path, CUsdPrim& out ) const;

    /** The names of the prims below the prim at 'path' ("/" gives the root prims), in the order of the composition */
    void GetChildNames( const CUsdPath& path, CORE::CString::StringVector& names ) const;

    /** A metadata field of the stage: the pseudo root of the strongest layer of the root layer stack that has it */
    bool GetMetadata( const CORE::CString& field, CUsdValue& out ) const;

    /** The name of the default prim of the root layer, empty when it has none */
    CORE::CString GetDefaultPrimName( void ) const;

    /** Metres per unit of length: 0.01 when the stage does not say */
    Float64 GetMetersPerUnit( void ) const;

    /** 'Y' or 'Z': 'Y' when the stage does not say */
    char GetUpAxis( void ) const;

    /** The time codes per second: 24 when the stage does not say */
    Float64 GetTimeCodesPerSecond( void ) const;

    /** The time code range the stage names: false when it names none */
    bool GetTimeCodeRange( Float64& start, Float64& end ) const;

    /** Findings of the composition: files that were not found, cycles, arcs that could not be followed */
    const CORE::CString::StringVector& GetWarnings( void ) const;

    // Services of the composition

    const CUsdLayerStack* GetRootLayerStack( void ) const;

    /** The layer stack of a layer file: the layer and its sublayers; kept by the stage. NULL with the reason in 'error' when the layer cannot be read */
    const CUsdLayerStack* AcquireLayerStack( const CORE::CString& identifier, CORE::CString& error ) const;

    /** The index of a prim: made once; NULL when the prim has no parent index or its composition is in progress (an arc that leads back to itself) */
    const CUsdPrimIndex* AcquireIndex( const CUsdPath& path ) const;

    /** The path of the prototype of the instances that share the key, made when there is none yet */
    CUsdPath AcquirePrototypePath( const CORE::CString& key ) const;

    void AddWarning( const CORE::CString& warning ) const;

    private:

    CUsdStage( const CUsdStage& src );              /**< not implemented */
    CUsdStage& operator=( const CUsdStage& src );   /**< not implemented */

    bool BuildStack( const CORE::CString& identifier, Float64 offset, Float64 scale, CUsdLayerStack& stack, CORE::CString::StringVector& visiting, CORE::CString& error ) const;

    typedef GUCEF::map< CORE::CString, CUsdLayerStack* > TStackMap;
    typedef GUCEF::map< CORE::CString, CUsdPrimIndex* > TIndexMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TKeyMap;

    mutable CUsdAssetResolver m_resolver;
    CORE::CString m_rootIdentifier;
    const CUsdLayerStack* m_rootStack;
    mutable TStackMap m_stacks;
    mutable TIndexMap m_indexes;
    mutable CORE::CString::StringVector m_building;
    mutable TKeyMap m_prototypes;
    mutable CORE::CString::StringVector m_warnings;
    bool m_isOpen;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSTAGE_H ? */
