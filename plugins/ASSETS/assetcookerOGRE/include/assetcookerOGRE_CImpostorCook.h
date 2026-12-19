/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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



#ifndef GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H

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

#ifndef GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H
#include "assetcookerOGRE_CImpostorBaker.h"
#define GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#include "assetcookerOGRE_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#include "assetcookerOGRE_CTextureCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H ? */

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
 *  Makes the impostor level of a cooked mesh: the files that the last manual LOD level of the mesh needs.
 *
 *  The settings are the child "impostor" of the "lod" rules of the pack manifest (CCookSettings::lodSettings):
 *      "lod": { "impostor": { "enabled": true, "minRadius": 2.0, "screenRelativeHeight": 0.1,
 *                             "framesPerSide": 8, "atlasSize": 1024, "mapping": "hemiOctahedral", "dilation": 4 } }
 *  'enabled' defaults to false (an impostor costs a CPU bake and two atlases per mesh); 'minRadius' is the radius of the bounding
 *  sphere of the mesh (half the diagonal of its box, in the units of the cooked mesh, metres in the intermediate) from which a mesh
 *  gets an impostor (default 2); 'screenRelativeHeight' is the screen relative height (diameter of the bounding sphere relative to
 *  the screen height) at which the impostor takes over (default 0.1); the others are those of CImpostorBaker::SSettings.
 *
 *  For a mesh above the threshold the base colour and normal pictures of the materials of its sub meshes are read (the files of the
 *  textures of the intermediate), CImpostorBaker bakes the atlases, and Cook() writes
 *      <asset folder>/<mesh>_impostor_albedo.dds and <mesh>_impostor_normal.dds (the normal atlas only for a lit impostor),
 *      <asset folder>/<mesh>_impostor.gupimpostor.<codec>   (CImpostorDefinition, the codec is the cook setting "dataObjectCodec"),
 *      <asset folder>/<mesh>_impostor.material             (CImpostorBaker::MakeMaterialScript),
 *      <asset folder>/<mesh>_impostor.mesh                 (one quad: u right, v = 0 at the top; the bounds are the box of the impostor sphere)
 *  and reports them. The caller adds the quad mesh to the mesh as its last manual LOD level (CLodCooker::AppendManualLevel).
 *
 *  The impostor is lit (per pixel lighting with the normal atlas) unless every surface of the mesh is unlit, then it is unlit. It
 *  carries base colour, coverage, normal and depth: the metallic, roughness and occlusion of the materials are not carried, which the
 *  report names. Refused by name (the mesh gets no impostor): skinned meshes (the caller), surfaces of material graphs, surfaces
 *  with emission, meshes that mix lit and unlit surfaces, meshes without triangles.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CImpostorCook
{
    public:

    typedef bool ( *TFileCallback )( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );
    typedef void ( *TReferenceCallback )( void* context, const CORE::CString& name, const CORE::CString::StringVector& references );

    enum EOutcome
    {
        OUTCOME_SKIPPED = 0,    /**< no impostor: disabled, below the threshold, or refused (reported by name) */
        OUTCOME_MADE,
        OUTCOME_FAILED          /**< a file could not be made or written (reported as error) */
    };

    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SSettings
    {
        bool enabled;
        Float32 minRadius;
        Float32 screenRelativeHeight;
        UInt32 framesPerSide;
        UInt32 atlasSize;
        PLUGINGLUE::OGRE::CImpostorMath::TMapping mapping;
        UInt32 dilation;

        SSettings( void );

        /** Reads the child "impostor" of the "lod" rules; false, with the reason in 'problem', for a value that cannot be used (the settings are then those read so far) */
        bool Read( const CORE::CDataNode& lodSettings, CORE::CString& problem );
    };

    /**
     *  @param profileDir the VFS folder of the output of the cook profile, 'resourcePath' the resource path of the pack (as CAssetCook has them)
     */
    CImpostorCook( const ASSETCONVERTER::CAssetScene& scene, COutputNames& names, CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report );

    ~CImpostorCook();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    /** The data node codec of the definition file (the last extension of its name) */
    void SetCodec( const CORE::CString& codec );

    /** Writes the bytes of a file and reports it (mandatory) */
    void SetFileSink( TFileCallback callback, void* context );

    /** Reports a file that is written already (the quad mesh) (mandatory) */
    void SetReferenceSink( TReferenceCallback callback, void* context );

    /** The radius of the bounding sphere of a mesh used for the threshold: half the diagonal of the box of its positions, 0 for a mesh without triangles */
    static Float32 GetBoundingRadius( const ASSETCONVERTER::CAssetMesh& mesh );

    /**
     *  Makes the impostor files of a scene mesh; 'meshName' is the resource name of its cooked mesh (for the messages). On OUTCOME_MADE
     *  'impostorMesh' is the resource name of the quad mesh, the manual level that the cooked mesh gets.
     */
    EOutcome Cook( UInt32 meshIndex, const CORE::CString& meshName, CORE::CString& impostorMesh );

    private:

    /** The picture of a texture slot with its lookup; false, with the reason, when the slot cannot be baked (a cube texture); true with an empty image for a slot without a texture or without its file */
    bool LoadImage( const ASSETCONVERTER::CAssetTextureReference& reference, CImpostorBaker::SImage& image, CImpostorBaker::SMap& map, const CORE::CString& materialName, CORE::CString& problem );

    bool MakeSurfaces( const ASSETCONVERTER::CAssetMesh& mesh, CImpostorBaker::TSurfaceVector& surfaces, bool& lit, CORE::CString& problem );

    bool WriteQuad( UInt32 meshIndex, const CORE::CString& quadName, const CORE::CString& materialName, const CImpostorBaker::SResult& result, const CORE::CString::StringVector& references );

    CImpostorCook( const CImpostorCook& src );              /**< not implemented */
    CImpostorCook& operator=( const CImpostorCook& src );   /**< not implemented */

    private:

    typedef GUCEF::map< Int32, CImpostorBaker::SImage > TImageMap;

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    CTextureCooker& m_textures;
    CORE::CString m_profileDir;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    SSettings m_settings;
    CORE::CString m_codec;
    TFileCallback m_addFile;
    void* m_addFileContext;
    TReferenceCallback m_addReference;
    void* m_addReferenceContext;
    TImageMap m_images;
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

#endif /* GUCEF_ASSETCOOKER_OGRE_CIMPOSTORCOOK_H ? */
