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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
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
 *  Reads a USD file in any of its forms into a layer: the content decides, not the extension (a .usd file is either
 *  binary or text). Binary crate files start with "PXR-USDC", text files with "#usda ", a .usdz package is a zip
 *  archive: its first file, the default layer, is read.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdLayerFile
{
    public:

    enum EFormat
    {
        FORMAT_UNKNOWN = 0,
        FORMAT_CRATE,
        FORMAT_TEXT,
        FORMAT_PACKAGE
    };

    static EFormat Detect( const UInt8* bytes, UInt64 size );

    /** Reads the layer in 'bytes'; for a package its default layer */
    static bool Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error );

    /** The format of the file in the virtual file system by its first bytes; FORMAT_UNKNOWN when it cannot be read */
    static EFormat DetectFile( const CORE::CString& path );

    /** Reads the layer in a file, from the virtual file system or else from disk */
    static bool ReadFile( const CORE::CString& path, CUsdLayer& out, CORE::CString& error );

    private:

    CUsdLayerFile( void );              /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYERFILE_H ? */
