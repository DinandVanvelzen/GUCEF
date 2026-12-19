/*
 *  assetcookerOGRECOMMON: Cooks the baked lighting of the scene of an asset of the intermediate into a .gupbake file, its
 *  .gupprobes companion, the lightmap textures and the cubes of the reflection probes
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H
#include "assetcookerOGRECOMMON_CIBakedLightingPageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIBAKEDLIGHTINGPAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#include "assetcookerOGRECOMMON_CSceneLookCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSCENELOOKCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks the baked lighting of the scene of one asset (CAssetScene::bakedLighting) into "<stem>.gupbake.<codec>"
 *  (MATERIAL::CBakedLightingDefinition: the codec is the last extension) and, when the scene has probe fields or
 *  instance batches with lightmap biases, "<stem>.gupprobes" (MATERIAL::CBakedLightingData), and names the .gupbake file in the scene
 *  userData "sceneBakedLighting". The facts come from the "bakedLighting" block of the sidecar, the arrays of the bindings and
 *  probe fields from the scene that was read back from the glTF file (by position).
 *
 *  - Pages: a lightmap, direction map or shadow mask in an EXR or HDR file is written as DDS of half floats
 *    (CTextureCooker::CookFloatPicture, values beyond 1 kept), the others as the textures of the profile. The size of a page is
 *    that of the cooked file. A page file is a VFS path or a path in the intermediate. A page whose lightmap is missing is left
 *    out and so are the bindings that sample only it (reported); a missing direction map makes the page a plain linear page
 *    (reported as an approximation).
 *  - Bindings: nodes and instance batches by the names the scene file gives them (the batch name is that of the instance
 *    batch file); the lights of the shadow map channels by the name of their node; instance biases as blocks of the probes file.
 *  - Lights: the bake mode and shadow mask channel of the lights that are baked or mixed, by the name of their node.
 *  - Probe fields: tetrahedra, samples and grids with the encoding of their axes ("unity": the irradiance polynomial of
 *    Unity, "unreal": the harmonics of Unreal, "scene": radiance) and the basis from those axes to the scene. Fields of
 *    bricks (volumetric lightmaps) are refused by name: no reader of their layer file exists.
 *  - Reflection probes: the cube of a probe is made by CReflectionCubeCook from the picture in 'cubeFile' (the strips of
 *    Unity), in the axes of the source of the baked lighting; a cube that is prefiltered already, or in another layout, is
 *    refused by name and the probe is left out.
 *
 *  The axes of the source are 'unity' for the source "unity", 'unreal' for "unreal" and 'scene' for "gucef"; another source
 *  is refused by name and nothing is written.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CBakedLightingCook
{
    public:

    typedef CFoliageCook::TFileCallback TFileCallback;
    typedef CSceneLookCook::TReferenceCallback TReferenceCallback;

    static const char* const ScenePropertyName;     /**< "sceneBakedLighting": the scene userData that names the .gupbake file */

    CBakedLightingCook( const ASSETCONVERTER::CAssetScene& scene     ,
                        COutputNames& names                          ,
                        ASSETCONVERTER::CTextureCooker& textures                     ,
                        ASSETCONVERTER::CConversionReport& report ,
                        const CORE::CString& sourceName        );

    /** The "bakedLighting", "lights" and "instanceBatches" of the sidecar: the facts of the bindings, pages and probes, the bake modes of the lights, the names of the batches */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The codec of the .gupbake file: the name of a registered data store codec ("json" by default) */
    void SetCodec( const CORE::CString& codec );

    /** The names that the scene writer gives the nodes of the scene */
    void SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames );

    /** Who makes the textures of the pages, NULL for this class; it must outlive the cook. Before Cook() */
    void SetPageCook( CIBakedLightingPageCook* pageCook );

    /** The VFS paths of the files of the intermediate of the asset: a path of a page or cube that is no VFS path is found among them */
    void SetIntermediateFiles( const CORE::CString::StringVector& files );

    /**
     *  Writes the files through 'addFile', registers the texture files through 'addReference' and sets the scene property on
     *  'sceneSink' (before it writes). 'sceneStem' is the stem of the cooked scene. False when a file cannot be made; true
     *  with nothing written when the scene has no baked lighting or nothing of it can be used.
     */
    bool Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, TReferenceCallback addReference, void* context );

    /** The resource name of the .gupbake file the last Cook() wrote; empty for none */
    const CORE::CString& GetFile( void ) const;

    /** Whether the written definition gives light to instances of an instance batch */
    bool HasBatchBindings( void ) const;

    /** The resource names of all files the last Cook() wrote or registered: the .gupbake, the .gupprobes, the textures and the cubes */
    const CORE::CString::StringVector& GetFiles( void ) const;

    /** The row major 3x3 matrix that maps a direction of the axes "unity", "unreal" or "scene" to the scene (a signed permutation); false for other axes */
    static bool GetAxesBasis( const CORE::CString& axes, Float32 basis[ 9 ] );

    /** The encoding of the coefficients of the probes in the axes "unity", "unreal" or "scene"; false for other axes */
    static bool GetShEncoding( const CORE::CString& axes, MATERIAL::CBakedLightingData::EShEncoding& encoding );

    /** The axes of a source: "unity", "unreal" or "gucef" give "unity", "unreal" and "scene"; empty for another source */
    static CORE::CString GetAxesOfSource( const CORE::CString& source );

    /** The runtime lightmap encoding of an encoding of the intermediate */
    static MATERIAL::CBakedLightingDefinition::ELightmapEncoding MapEncoding( ASSETCONVERTER::CAssetLightmapPage::EEncoding encoding );

    /**
     *  A light probe field of the intermediate as the runtime has it; the coefficients keep the axes of the field ('axes':
     *  the axes of the field, or those of the source when the field has none). False with the reason in 'problem' for a
     *  field the runtime cannot use: bricks, other axes or inconsistent arrays.
     */
    static bool MapProbeField( const ASSETCONVERTER::CAssetLightProbeField& source, const CORE::CString& axes,
                               MATERIAL::CBakedLightingData::CProbeField& out, CORE::CString& problem );

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;

    CBakedLightingCook( const CBakedLightingCook& src );              /**< not implemented */
    CBakedLightingCook& operator=( const CBakedLightingCook& src );   /**< not implemented */

    /** The VFS path of a file of the baked lighting: the path as it is when the VFS has it, else the file of the intermediate with that path */
    CORE::CString ResolveFile( const CORE::CString& path ) const;

    /** Cooks the texture at the path (a float picture as DDS of half floats); its resource name and size in 'name', 'width' and 'height' */
    bool CookPageFile( const CORE::CString& path, const CORE::CString& label, CORE::CString& name, UInt32& width, UInt32& height, TReferenceCallback addReference, void* context, bool isLight = false );

    /** Writes the cube of a probe once per source file; its resource name in 'name' */
    bool CookProbeCube( const ASSETCONVERTER::CAssetReflectionProbe& probe, UInt32 index, const Float32 basis[ 9 ], const CORE::CString& stem,
                        TFileCallback addFile, void* context, CORE::CString& name );

    void AddFileName( const CORE::CString& name );

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    ASSETCONVERTER::CTextureCooker& m_textures;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    CORE::CString m_codec;
    const CORE::CDataNode* m_sidecar;
    CIScenePropertySink::TNameMap m_nodeNames;
    CORE::CString::StringVector m_intermediateFiles;
    CIBakedLightingPageCook* m_pageCook;
    CORE::CString m_file;
    bool m_hasBatchBindings;
    CORE::CString::StringVector m_files;
    TStringMap m_cubes;                                 /**< source VFS path to the resource name of the cube written for it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CBAKEDLIGHTINGCOOK_H ? */
