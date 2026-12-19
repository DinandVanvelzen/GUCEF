/*
 *  assetcookerOGRE: Cooks the look of a scene of an asset of the intermediate into a .guplook file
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CSCENELOOKCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CSCENELOOKCOOK_H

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#include "assetcookerOGRE_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#include "assetcookerOGRE_CTextureCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#include "assetcookerOGRE_CDotSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#include "assetcookerOGRE_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks the look of the scene of one asset of the intermediate into "<stem>.guplook.<codec>" (CSceneLookDefinition, format
 *  "guplook", version 1; the codec is the data store codec of the cook setting "dataCodec", "json" by default, and the runtime takes
 *  it from the last extension of the file name) and names the file in the scene userData "sceneLook". The look comes from the
 *  environment of the scene (SetEnvironment()) and from the look volumes of the scene or of the sidecar:
 *
 *    - lightingUnits, the sun node (by its written node name), the look settings, the fog, the sky with its clouds, the sky light
 *      settings and the ambient light of the environment, and per volume the node (by its written node name), the shape, the extents,
 *      the blend distance, the falloff, the priority, the weight and the look settings;
 *    - the textures (the sky, the sky light cube, the grading lookup tables of the look and of the volumes) are cooked with the texture
 *      cooker and named by their resource names; a cube texture is the name of its six face files (CTextureCooker::CookCube()).
 *
 *  Nothing is written for an environment and volumes that hold nothing the look holds. A volume whose node is not in the scene
 *  file or that CSceneLookDefinition::Validate() refuses is left out, reported. The position and orientation of a volume are
 *  those of its node at run time and are not written.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CSceneLookCook
{
    public:

    typedef CFoliageCook::TFileCallback TFileCallback;
    typedef void ( *TReferenceCallback )( void* context, const CORE::CString& name, const CORE::CString::StringVector& references );

    CSceneLookCook( const ASSETCONVERTER::CAssetScene& scene     ,
                    COutputNames& names                          ,
                    CTextureCooker& textures                     ,
                    ASSETCONVERTER::CConversionReport& report    );

    /** The look volumes of the sidecar (found by the name of their node) when the scene has none */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The codec of the file: the name of a registered data store codec ("json" by default) */
    void SetCodec( const CORE::CString& codec );

    /** The environment of the scene as the cooker uses it (the sidecar's, else the scene's); not set: no environment */
    void SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment );

    /** The names the DotScene writer gives the nodes of the scene (CDotSceneWriter::PreviewNodeNames()) */
    void SetNodeNames( const CDotSceneWriter::TNameMap& nodeNames );

    /** The caller has registered the files of the sky texture of the environment as output files: Cook() does not register them again */
    void SetSkyTextureRegistered( bool isRegistered );

    /**
     *  Writes the file through 'addFile', registers the texture files that no one registered through 'addReference' and sets the
     *  scene property "sceneLook" on 'dotScene' (before it writes). 'sceneStem' is the stem of the cooked scene. False when the
     *  file cannot be made; true with nothing written when there is no look.
     */
    bool Cook( const CORE::CString& sceneStem, CDotSceneWriter& dotScene, TFileCallback addFile, TReferenceCallback addReference, void* context );

    /** The resource name of the file the last Cook() wrote; empty for none */
    const CORE::CString& GetFile( void ) const;

    /** The resource names of the textures the file names */
    const CORE::CString::StringVector& GetTextureFiles( void ) const;

    /** The look settings of the intermediate as the runtime has them; 'gradingLutTexture' is the resource name of the lookup table texture, empty for none */
    static void MapLook( const ASSETCONVERTER::CAssetLookSettings& source, const CORE::CString& gradingLutTexture, PLUGINGLUE::OGRE::CLookSettings& out );

    /** The fog of the environment */
    static void MapFog( const ASSETCONVERTER::CAssetEnvironment& environment, PLUGINGLUE::OGRE::CSceneLookDefinition::SFog& out );

    /** The clouds of the sky */
    static void MapClouds( const ASSETCONVERTER::CAssetCloudLayer& source, PLUGINGLUE::OGRE::CSceneLookDefinition::SCloudLayer& out );

    /**
     *  The sky of the environment: its kind and intensity, the parameters of CAssetSky, the clouds and the sky light settings.
     *  'texture' and 'skyLightCubemap' are the resource names of the sky texture and of the sky light cube, empty for none.
     */
    static void MapSky( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& texture, const CORE::CString& skyLightCubemap,
                        PLUGINGLUE::OGRE::CSceneLookDefinition::SSky& out );

    /** The volume without its node name, its look settings and its position: the shape, extents, blend distance, falloff, priority and weight (clamped to 0..1) */
    static void MapVolume( const ASSETCONVERTER::CAssetLookVolume& source, PLUGINGLUE::OGRE::CSceneLookDefinition::SVolume& out );

    private:

    /** Cooks the texture of the scene with the index; its resource name in 'name', empty for an index that is no texture or a texture that cannot be cooked */
    void CookTexture( Int32 index, bool alreadyRegistered, CORE::CString& name, TReferenceCallback addReference, void* context );

    /** The volumes of the sidecar (CAssetLookVolume::node is the index of the scene that wrote it) with the node name of each */
    void ReadSidecarVolumes( ASSETCONVERTER::CAssetLookVolume::TLookVolumeVector& volumes, CORE::CString::StringVector& nodeNames ) const;

    CSceneLookCook( const CSceneLookCook& src );              /**< not implemented */
    CSceneLookCook& operator=( const CSceneLookCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    CTextureCooker& m_textures;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_codec;
    const CORE::CDataNode* m_sidecar;
    bool m_hasEnvironment;
    ASSETCONVERTER::CAssetEnvironment m_environment;
    CDotSceneWriter::TNameMap m_nodeNames;
    bool m_skyTextureRegistered;
    CORE::CString m_file;
    CORE::CString::StringVector m_textureFiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CSCENELOOKCOOK_H ? */
