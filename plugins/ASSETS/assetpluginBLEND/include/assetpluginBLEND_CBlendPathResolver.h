/*
 *  assetpluginBLEND: Finds the files a Blender file names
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H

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

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Turns a path as Blender writes it into the VFS path of a file of the pack. Blender writes paths relative to the
 *  .blend file with a leading "//" ("//tex/a.png", "//../shared/a.png"), with the separators of the machine that saved
 *  the file, or absolute for that machine. The file is looked for relative to the .blend file, next to it by its
 *  name, and by its name anywhere in the pack (the closest folder wins).
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendPathResolver
{
    public:

    CBlendPathResolver( const CORE::CString& blendPath, ASSETCONVERTER::CAssetPackContext& context );

    /** The VFS path of the file, empty when the pack does not have it */
    CORE::CString Resolve( const CORE::CString& blenderPath ) const;

    const CORE::CString& GetBlendPath( void ) const;

    private:

    CORE::CString m_blendPath;
    CORE::CString m_folder;
    ASSETCONVERTER::CAssetPackContext& m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H ? */
