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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#include "assetpluginUSD_CUsdImportContext.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDIMPORTCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHT_H
#include "AssetConverterLib_CAssetLight.h"
#define ASSETCONVERTERLIB_CASSETLIGHT_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHT_H ? */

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
 *  Converts the lights of UsdLux: sphere, disk, rect, cylinder and distant lights into the lights of the model (with the
 *  cone of a shaping API as a spot light) and the dome light into the environment of the scene. The inputs are read with
 *  the "inputs:" prefix of current USD and without it for older files.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdLuxReader
{
    public:

    explicit CUsdLuxReader( CUsdImportContext& context );

    /** True for the type names of UsdLux lights (also the ones that are not converted) */
    static bool IsLight( const CORE::CString& typeName );

    /** Converts a light prim; false for a dome light (see ReadDome()) and for a type that is not converted (it is reported) */
    bool ReadLight( const CUsdPrim& prim, ASSETCONVERTER::CAssetLight& light );

    /** Sets the environment of the scene from a dome light: its texture as the sky and its intensity */
    bool ReadDome( const CUsdPrim& prim );

    private:

    CUsdLuxReader( const CUsdLuxReader& src );              /**< not implemented */
    CUsdLuxReader& operator=( const CUsdLuxReader& src );   /**< not implemented */

    bool GetNumber( const CUsdPrim& prim, const char* name, Float64& out ) const;

    bool GetFlag( const CUsdPrim& prim, const char* name, bool& out ) const;

    /** The colour of the light with its colour temperature applied; linear */
    void GetColour( const CUsdPrim& prim, Float32* colour ) const;

    /** intensity x 2^exposure */
    Float32 GetIntensity( const CUsdPrim& prim ) const;

    CUsdImportContext* m_context;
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLUXREADER_H ? */
