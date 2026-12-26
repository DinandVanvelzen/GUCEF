/*
 *  assetcookerOGRECOMMON: Makes the files of the impostor level of a mesh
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



#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H
#include "assetcookerOGRECOMMON_CImpostorBaker.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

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
 *  Makes the impostor level of a cooked mesh: the files that the last level of detail of the mesh needs. The cooker of each line derives from it for the
 *  mesh and the material, which only its Ogre has.
 *
 *  The settings are the child "impostor" of the "lod" rules of the pack manifest (CCookSettings::lodSettings):
 *      "lod": { "impostor": { "enabled": true, "minRadius": 2.0, "screenRelativeHeight": 0.1,
 *                             "framesPerSide": 8, "atlasSize": 1024, "mapping": "hemiOctahedral", "dilation": 4 } }
 *  Without 'enabled' the trees get an impostor (ASSETCONVERTER::CFoliageClusterBuilder::FindFoliage()), true gives every mesh one that is large enough and false none
 *  (an impostor costs a CPU bake and two atlases per mesh); 'minRadius' is the radius of the bounding
 *  sphere of the mesh (half the diagonal of its box, in the units of the cooked mesh, metres in the intermediate) from which a mesh
 *  gets an impostor (default 2); 'screenRelativeHeight' is the screen relative height (diameter of the bounding sphere relative to
 *  the screen height) at which the impostor takes over (default 0.1); the others are those of CImpostorBaker::SSettings.
 *
 *  For a mesh above the threshold the base colour and normal pictures of the materials of its sub meshes are read (the files of the
 *  textures of the intermediate), CImpostorBaker bakes the atlases, and Cook() writes
 *      <asset folder>/<mesh>_impostor_albedo.<ext> and <mesh>_impostor_normal.<ext> (the normal atlas only for a lit impostor; block
 *      compressed with the formats of the profile, .dds or .ktx, else RGBA8 as .dds; both with the levels of CImpostorBaker),
 *      <asset folder>/<mesh>_impostor.gupimpostor.<codec>   (SFX::CImpostorDefinition, the codec is the cook setting "dataObjectCodec"),
 *      <asset folder>/<mesh>_impostor.<extension>          (the material: MakeMaterial()),
 *      <asset folder>/<mesh>_impostor.mesh                 (one quad: u right, v = 0 at the top; the bounds are the box of the impostor sphere: SaveQuad())
 *  and reports them. The caller makes the quad mesh the last level of detail of the mesh.
 *
 *  The impostor is lit (per pixel lighting with the normal atlas) unless every surface of the mesh is unlit, then it is unlit. It
 *  carries base colour, coverage, normal and depth: the metallic, roughness and occlusion of the materials are not carried, which the
 *  report names. Refused by name (the mesh gets no impostor): skinned meshes (the caller), surfaces of material graphs, surfaces
 *  with emission, meshes that mix lit and unlit surfaces, meshes without triangles.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CImpostorCook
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

    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SSettings
    {
        public:

        bool enabled;
        bool isForTreesOnly;            /**< the settings do not say which meshes get one */
        Float32 minRadius;
        Float32 screenRelativeHeight;
        UInt32 framesPerSide;
        UInt32 atlasSize;
        SFX::CImpostorMath::TMapping mapping;
        UInt32 dilation;

        SSettings( void );

        /** Reads the child "impostor" of the "lod" rules; false, with the reason in 'problem', for a value that cannot be used (the settings are then those read so far) */
        bool Read( const CORE::CDataNode& lodSettings, CORE::CString& problem );
    };

    /**
     *  @param profileDir the VFS folder of the output of the cook profile
     *  @param resourcePath the resource path of the pack
     *  @param sourceName the name of the cooker in the report
     */
    CImpostorCook( const ASSETCONVERTER::CAssetScene& scene, COutputNames& names, ASSETCONVERTER::CTextureCooker& textures, const CORE::CString& profileDir, const CORE::CString& resourcePath, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourceName );

    virtual ~CImpostorCook();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    /** Whether the settings want an impostor of a mesh of the scene */
    bool IsWanted( UInt32 meshIndex );

    /** Whether a mesh of the scene is a tree of at least the radius of the settings */
    bool IsTree( UInt32 meshIndex );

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
     *  'impostorMesh' is the resource name of the quad mesh, the level that the cooked mesh gets.
     */
    EOutcome Cook( UInt32 meshIndex, const CORE::CString& meshName, CORE::CString& impostorMesh );

    protected:

    /** The extension of the material file */
    virtual CORE::CString GetMaterialExtension( void ) const = 0;

    /** The text of the material file: lit with the normal atlas or unlit, 'blended' with alpha blending and without depth write; both sides are drawn */
    virtual CORE::CString MakeMaterial( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended ) const = 0;

    /** Writes the only mesh of 'quadScene' to a file of the VFS; its bounds become the box of the sphere of the impostor. False when it cannot be */
    virtual bool SaveQuad( const ASSETCONVERTER::CAssetScene& quadScene, const CORE::CString& quadName, const CORE::CString& materialName, const CImpostorBaker::SResult& result, const CORE::CString& path ) = 0;

    ASSETCONVERTER::CConversionReport& GetReport( void );

    private:

    /** Sets the sampler up for the mesh; false, with the reason, for a mesh whose surfaces cannot be baked */
    bool MakeSurfaces( const ASSETCONVERTER::CAssetMesh& mesh, bool& lit, CORE::CString& problem );

    /** The file of the levels of an atlas in the block format, RGBA8 without one */
    bool WriteAtlas( const CImpostorBaker::TPixelMapPtrVector& levels, bool isNormal, const CORE::CString& format, const CORE::CString& label, CORE::CDynamicBuffer& file );

    bool WriteQuad( UInt32 meshIndex, const CORE::CString& quadName, const CORE::CString& materialName, const CImpostorBaker::SResult& result, const CORE::CString::StringVector& references );

    CImpostorCook( const CImpostorCook& src );              /**< not implemented */
    CImpostorCook& operator=( const CImpostorCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    ASSETCONVERTER::CTextureCooker& m_textures;
    CORE::CString m_profileDir;
    CORE::CString m_resourcePath;
    CORE::CString m_sourceName;
    ASSETCONVERTER::CConversionReport& m_report;
    SSettings m_settings;
    CORE::CString m_codec;
    TFileCallback m_addFile;
    void* m_addFileContext;
    TReferenceCallback m_addReference;
    void* m_addReferenceContext;
    ASSETCONVERTER::CMaterialSurfaceSampler m_surfaces;
    GUCEF::vector< UInt8 > m_trees;     /**< per mesh of the scene: 0 not looked at yet, 1 no tree, 2 a tree */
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORCOOK_H ? */
