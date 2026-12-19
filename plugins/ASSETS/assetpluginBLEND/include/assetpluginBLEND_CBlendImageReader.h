/*
 *  assetpluginBLEND: The images of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#include "assetpluginBLEND_CBlendPathResolver.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H ? */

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
 *  Turns an Image struct into a file of the pack: the pixels that are packed inside the .blend file are written
 *  below the intermediate folder ("embedded/<asset>/<name>", the file format taken from the content), an external
 *  image is looked for through the CBlendPathResolver. Images that are generated, a movie or a sequence have no file
 *  and are reported. Every image is resolved once.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendImageReader
{
    public:

    CBlendImageReader( CBlendPathResolver& resolver, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The VFS path of the file of the image, empty when it has none */
    CORE::CString Resolve( const CBlendStructView& image );

    /** Whether the file at the path was written from the content of the .blend file */
    bool IsEmbedded( const CORE::CString& path ) const;

    private:

    CBlendImageReader( const CBlendImageReader& src );                /**< not implemented */
    CBlendImageReader& operator=( const CBlendImageReader& src );     /**< not implemented */

    CORE::CString ExtractPacked( const CBlendStructView& image, const CBlendStructView& packed, const CORE::CString& filePath );

    private:

    typedef GUCEF::map< UInt64, CORE::CString > TResolvedMap;

    CBlendPathResolver& m_resolver;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TResolvedMap m_resolved;
    CORE::CString::StringSet m_embedded;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H ? */
