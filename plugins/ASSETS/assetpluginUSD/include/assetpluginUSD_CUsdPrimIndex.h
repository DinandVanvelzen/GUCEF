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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H
#include "assetpluginUSD_CUsdPrimNode.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMNODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H
#include "assetpluginUSD_CUsdSpec.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDSPEC_H ? */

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
 *  The places a prim takes opinions from, strongest first, and for each layer of those places that holds a spec, a site.
 *  Instances share their non-local nodes: the index tells whether the prim is one and what it is a copy of.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPrimIndex
{
    public:

    CUsdPrimIndex( void );

    const CUsdPath& GetPath( void ) const;

    void SetPath( const CUsdPath& path );

    UInt32 GetNodeCount( void ) const;

    const CUsdPrimNode& GetNode( UInt32 index ) const;

    void AddNode( const CUsdPrimNode& node );

    /** Makes the sites of the nodes: call once all nodes are added */
    void BuildSites( void );

    UInt32 GetSiteCount( void ) const;

    const CUsdLayer& GetSiteLayer( UInt32 site ) const;

    const CORE::CString& GetSiteLayerIdentifier( UInt32 site ) const;

    /** The path of the prim in the layer of the site */
    const CUsdPath& GetSitePath( UInt32 site ) const;

    const CUsdPrimNode& GetSiteNode( UInt32 site ) const;

    /** The spec of the prim in the layer of the site */
    const CUsdSpec& GetSiteSpec( UInt32 site ) const;

    /** The map of the time of the layer of the site to the time of the stage: scale * time + offset */
    Float64 GetSiteOffset( UInt32 site ) const;

    Float64 GetSiteScale( UInt32 site ) const;

    /** True when the prim has a spec in some layer */
    bool HasSpecs( void ) const;

    /** True when the prim is the root of an instance: instanceable with arcs that carry its content */
    bool IsInstance( void ) const;

    void SetIsInstance( bool isInstance );

    /** True when the prim is below an instance: it is a copy of a prim of the prototype */
    bool IsInstanceProxy( void ) const;

    void SetIsInstanceProxy( bool isProxy );

    /** The path of the prim this one is a copy of: the path in the prototype for instances and what is below, the path itself for other prims */
    const CUsdPath& GetSourcePath( void ) const;

    void SetSourcePath( const CUsdPath& path );

    /** What instances share: the places of the non-local nodes */
    const CORE::CString& GetInstanceKey( void ) const;

    void SetInstanceKey( const CORE::CString& key );

    const CORE::CString::StringVector& GetWarnings( void ) const;

    void AddWarning( const CORE::CString& warning );

    private:

    CUsdPath m_path;
    GUCEF::vector< CUsdPrimNode > m_nodes;
    GUCEF::vector< UInt32 > m_siteNodes;
    GUCEF::vector< UInt32 > m_siteLayers;
    bool m_isInstance;
    bool m_isInstanceProxy;
    CUsdPath m_sourcePath;
    CORE::CString m_instanceKey;
    CORE::CString::StringVector m_warnings;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPRIMINDEX_H ? */
