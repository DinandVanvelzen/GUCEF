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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H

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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H
#include "assetpluginUSD_CUsdPackage.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPACKAGE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "gucefCORE_CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  Finds the files that layers name: an asset path is relative to the layer that names it (a layer in a usdz package
 *  first inside the package, then next to the package), an absolute path is taken as it is. It reads the layers, keeps
 *  them for the lifetime of the resolver and opens the usdz packages it meets: the files of a package are reachable
 *  as "<mount name>/<path in the package>".
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdAssetResolver
{
    public:

    CUsdAssetResolver( void );

    ~CUsdAssetResolver();

    /** Forgets the layers and closes the packages */
    void Clear( void );

    /**
     *  Finds the root layer of a file: the file itself, or the default layer of a usdz package, which is opened for it.
     *  'identifier' is what the other calls take as the name of the layer.
     */
    bool ResolveRoot( const CORE::CString& path, CORE::CString& identifier, CORE::CString& error );

    /** The identifier of the file that 'assetPath' names in the layer 'anchorIdentifier'; empty when no such file exists */
    CORE::CString Resolve( const CORE::CString& anchorIdentifier, const CORE::CString& assetPath );

    bool Exists( const CORE::CString& identifier ) const;

    /** The layer in the file: read once, then kept; NULL with the reason in 'error' when the file is not a layer */
    const CUsdLayer* GetLayer( const CORE::CString& identifier, CORE::CString& error );

    /** Loads the content of a file */
    bool ReadFile( const CORE::CString& identifier, CORE::CDynamicBuffer& content ) const;

    /** True when the file is a file of one of the packages that were opened */
    bool IsPackageFile( const CORE::CString& identifier ) const;

    UInt32 GetPackageCount( void ) const;

    /** The path the package was read from */
    const CORE::CString& GetPackageSource( UInt32 index ) const;

    const CORE::CString& GetPackageMountName( UInt32 index ) const;

    /** Hands the open packages to the caller, who closes them: files of the packages stay readable until then */
    void DetachPackages( GUCEF::vector< CUsdPackage* >& packages, CORE::CString::StringVector& sources );

    private:

    CUsdAssetResolver( const CUsdAssetResolver& src );              /**< not implemented */
    CUsdAssetResolver& operator=( const CUsdAssetResolver& src );   /**< not implemented */

    static CORE::CString Collapse( const CORE::CString& path );

    static CORE::CString FolderOf( const CORE::CString& path );

    static bool IsAbsolute( const CORE::CString& path );

    /** The index of the package that holds the identifier, -1 when none does */
    Int32 FindPackageOf( const CORE::CString& identifier ) const;

    typedef GUCEF::map< CORE::CString, UInt32 > TIndexMap;

    GUCEF::vector< CUsdLayer* > m_layers;
    TIndexMap m_layerIndex;
    TIndexMap m_failed;
    CORE::CString::StringVector m_failedReasons;
    GUCEF::vector< CUsdPackage* > m_packages;
    CORE::CString::StringVector m_packageSources;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDASSETRESOLVER_H ? */
