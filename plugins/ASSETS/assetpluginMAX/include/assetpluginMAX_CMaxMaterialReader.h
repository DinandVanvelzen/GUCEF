/*
 *  assetpluginMAX: the materials and textures of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H
#include "assetpluginMAX_CMaxAssetMetaData.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXASSETMETADATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H
#include "assetpluginMAX_CMaxParamBlock.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the materials of the nodes of a 3ds Max file into the materials and textures of the scene.
 *
 *  Converted: Multi/Sub-Object materials (the sub materials with their ids) and Standard (Legacy) materials: diffuse colour,
 *  opacity, two sided, self illumination, a roughness taken from the specular level and glossiness, and the Bitmap in the
 *  diffuse and the self illumination slot with the offset, tiling, rotation and map channel of its Placement. The file of a
 *  Bitmap is found through its asset identifier in the FileAssetMetaData3 stream and then by file name next to the .max file
 *  and in the pack. Every other material class, and every other map slot, is reported.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxMaterialReader
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;

    CMaxMaterialReader( const CMaxScene& scene                              ,
                        const CMaxAssetMetaData& assets                     ,
                        const CORE::CString& maxPath                        ,
                        ASSETCONVERTER::CAssetPackContext& context          ,
                        ASSETCONVERTER::CAssetScene& output                 ,
                        ASSETCONVERTER::CConversionReport& report           );

    /**
     *  Reads the material of the object (the material of a node): for a Multi/Sub-Object material the ids and the scene
     *  materials of its sub materials, for another material the one scene material and no ids. False when there is no material.
     */
    bool ReadNodeMaterial( Int32 materialObject, TInt32Vector& materialIds, TInt32Vector& materials );

    private:

    CMaxMaterialReader( const CMaxMaterialReader& src );              /**< not implemented */
    CMaxMaterialReader& operator=( const CMaxMaterialReader& src );   /**< not implemented */

    typedef GUCEF::map< Int32, Int32 > TMaterialMap;
    typedef GUCEF::map< CORE::CString, Int32 > TTextureMap;

    Int32 ReadMaterial( Int32 object );

    void ReadStandardMaterial( Int32 object, ASSETCONVERTER::CAssetMaterial& material );

    void ReadMaps( Int32 texmaps, ASSETCONVERTER::CAssetMaterial& material );

    /** Adds the texture of a Bitmap object and describes how it is used in 'reference'; false when the file is not found */
    bool ReadBitmap( Int32 bitmap, const CORE::CString& owner, ASSETCONVERTER::TTextureUsage usage, ASSETCONVERTER::CAssetTextureReference& reference );

    void ReadPlacement( Int32 bitmap, ASSETCONVERTER::CAssetTextureReference& reference );

    CORE::CString ResolveFile( const CORE::CString& name, const CORE::CString& savedName ) const;

    CORE::CString GetMaterialName( Int32 object ) const;

    private:

    const CMaxScene& m_scene;
    const CMaxAssetMetaData& m_assets;
    CORE::CString m_maxPath;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_output;
    ASSETCONVERTER::CConversionReport& m_report;
    TMaterialMap m_materials;
    TTextureMap m_textures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXMATERIALREADER_H ? */
