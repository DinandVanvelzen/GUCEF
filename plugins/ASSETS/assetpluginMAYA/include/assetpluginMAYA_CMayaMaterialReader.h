/*
 *  assetpluginMAYA: CMayaMaterialReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#include "assetpluginMAYA_CMayaConnectionIndex.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACONNECTIONINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#include "AssetConverterLib_CTextureFileResolver.h"
#define ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#include "AssetConverterLib_CPolygonMeshBuilder.h"
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The materials of the shapes of a Maya scene. A shape is assigned to a shading group by connecting its "instObjGroups" to the
 *  "dagSetMembers" of the group: the whole shape, or the faces that "instObjGroups[n].objectGroups[m].groupComponents" lists.
 *  The group has the surface node ("surfaceShader") that gives the material. The surface nodes lambert, blinn, phong, phongE,
 *  anisotropic, surfaceShader, standardSurface and aiStandardSurface are converted to metallic-roughness materials; colour,
 *  incandescence and tangent space bump (normal map) textures of file nodes are converted with the placement of the texture.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaMaterialReader
{
    public:

    CMayaMaterialReader( const CMayaScene& scene, const CMayaConnectionIndex& connections, const ASSETCONVERTER::CTextureFileResolver& resolver, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath );

    ~CMayaMaterialReader();

    /** The scene material of every face of a shape (-1 for a face without one); false when the shape is in no shading group */
    bool ReadFaceMaterials( UInt32 shape, UInt32 faceCount, ASSETCONVERTER::CPolygonMeshBuilder::TInt32Vector& faceMaterials );

    private:

    CMayaMaterialReader( const CMayaMaterialReader& src );
    CMayaMaterialReader& operator=( const CMayaMaterialReader& src );

    Int32 GetMaterial( UInt32 shadingGroup );

    Int32 ReadSurface( UInt32 surface );

    /** The file node that feeds a plug, -1 for none; a node of another type is reported */
    Int32 FindFileNode( UInt32 node, const char* key, const char* sourceKey, const CORE::CString& subject );

    bool ReadTexture( UInt32 fileNode, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& subject );

    const CMayaScene& m_scene;
    const CMayaConnectionIndex& m_connections;
    const ASSETCONVERTER::CTextureFileResolver& m_resolver;
    ASSETCONVERTER::CAssetScene& m_out;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourcePath;
    GUCEF::map< UInt32, Int32 > m_groupMaterials;
    GUCEF::map< UInt32, Int32 > m_surfaceMaterials;
    GUCEF::map< CORE::CString, Int32 > m_textures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAMATERIALREADER_H ? */
