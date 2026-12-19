/*
 *  assetpluginASSIMP: CAssimpMaterialReader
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <assimp/scene.h>
#include <assimp/material.h>

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#include "AssetConverterLib_CTextureFileResolver.h"
#define ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREFILERESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#include "assetpluginASSIMP_macros.h"
#define GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ASSIMP_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ASSIMP {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the materials of an assimp scene into the materials of the model, in the order of the scene (the material index
 *  of a mesh is the index of its material in the model).
 *
 *  - A material with PBR properties (base colour, metallic or roughness factor, or textures of those kinds) is read as it is.
 *    Metalness and roughness textures become one derived texture (G roughness, B metallic) that the baker produces.
 *  - A legacy material (diffuse colour, shininess, specular) becomes a metallic-roughness material as the FBX
 *    importer does it: the diffuse colour is the base colour, there is no metal, and the roughness follows from the
 *    shininess as that of a Blinn-Phong lobe, sqrt( 2 / ( shininess + 2 ) ); a material without specular highlight is rough.
 *  - Textures are found next to the model, else anywhere in the pack by their file name. Textures inside the file
 *    (assimp names them "*<index>") are written below the intermediate folder of the pack as PNG, or as they are when the
 *    file holds a compressed picture.
 *  - Every property of the assimp material is kept in the source material of the model.
 */
class GUCEF_ASSETPLUGIN_ASSIMP_EXPORT_CPP CAssimpMaterialReader
{
    public:

    CAssimpMaterialReader( const aiScene& source                    ,
                           const CORE::CString& modelPath           ,
                           ASSETCONVERTER::CAssetPackContext& context ,
                           ASSETCONVERTER::CAssetScene& scene       ,
                           ASSETCONVERTER::CConversionReport& report );

    ~CAssimpMaterialReader();

    /** Adds a material to the scene for every material of the assimp scene */
    void ReadMaterials( void );

    private:

    CAssimpMaterialReader( const CAssimpMaterialReader& src );              /**< not implemented */
    CAssimpMaterialReader& operator=( const CAssimpMaterialReader& src );   /**< not implemented */

    typedef GUCEF::map< CORE::CString, Int32 > TTextureMap;
    typedef GUCEF::map< UInt32, CORE::CString > TEmbeddedMap;

    void ReadMaterial( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );
    void ReadPbr( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );
    void ReadLegacy( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );
    void ReadCommon( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );
    void ReadSourceMaterial( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );
    void ReportUnusedTextures( const aiMaterial& source, const ASSETCONVERTER::CAssetMaterial& material );

    /** The first texture of the type as a texture slot; false when the material has none or its file is not in the pack */
    bool SetReference( const aiMaterial& source, aiTextureType type, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference, const CORE::CString& owner );

    /** The VFS path of the first texture of the type: the file of the pack, or the file written for a texture inside the model; empty when there is none */
    CORE::CString ResolveTextureFile( const aiMaterial& source, aiTextureType type, const CORE::CString& owner );

    CORE::CString ExtractEmbedded( UInt32 index );

    Int32 AddFileTexture( const CORE::CString& path, ASSETCONVERTER::TTextureUsage usage, IMAGE::TWrapMode wrapU, IMAGE::TWrapMode wrapV );
    Int32 AddDerivedTexture( const CORE::CString::StringVector& sources, const GUCEF::vector< ASSETCONVERTER::CTextureOperation >& operations, const CORE::CString& name );
    void AddPackedMetalRoughness( const aiMaterial& source, ASSETCONVERTER::CAssetMaterial& material );

    private:

    const aiScene& m_source;
    CORE::CString m_modelPath;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    ASSETCONVERTER::CTextureFileResolver m_resolver;
    TTextureMap m_textures;
    TEmbeddedMap m_embedded;
    CORE::CString m_materialName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSIMP */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_CASSIMPMATERIALREADER_H ? */
