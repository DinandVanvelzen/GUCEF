/*
 *  AssetConverterLib: finds the file of a texture that a source asset names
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

#ifndef ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#define ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Finds the file of a texture that a source asset names. The names in a source asset are those of the computer of its artist,
 *  so they are tried in the order of how likely they point at the file of the pack: the path relative to the folder of the source
 *  asset, the path relative to the folder above it (the root of a project that keeps its scenes in a folder of their own), the file
 *  name next to the source asset, and last the same file name anywhere in the pack, the nearest to the source asset first.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CTextureFileResolver
{
    public:

    CTextureFileResolver( const CORE::CString& sourcePath, const CAssetPackContext& context );

    ~CTextureFileResolver();

    /** The VFS path of the file; empty when the pack has no such file */
    CORE::CString Resolve( const CORE::CString& name ) const;

    private:

    CTextureFileResolver( const CTextureFileResolver& src );
    CTextureFileResolver& operator=( const CTextureFileResolver& src );

    CORE::CString m_folder;
    const CAssetPackContext& m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H ? */
