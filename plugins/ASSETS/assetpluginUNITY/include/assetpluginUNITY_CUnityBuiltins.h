/*
 *  assetpluginUNITY: the built-in resources of the Unity editor the importer knows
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the importer knows of the built-in resources of the Unity editor and of the well-known IDs of Unity files.
 *  The packages name built-in shaders only by number ({fileID: <id>, guid: 0000000000000000f000000000000000, type: 0});
 *  the table holds the ids whose meaning is known: 46 Standard, 45 Standard specular setup, 7 legacy diffuse and the
 *  table of SBuiltinShader (the legacy and mobile particle shaders, Particles/Standard, Unlit, sprite and UI shaders,
 *  skyboxes), with the blend state and the colour handling of each as the shader source of Unity defines them. The file
 *  ids and names follow the built-in extra resources as uTinyRipper lists them. Ids in the particle and sprite ranges
 *  that the table does not hold are generic particle or sprite shaders, other ids unknown built-ins.
 *
 *  The built-in primitive meshes (guid 0000000000000000e000000000000000) are made here as Unity has them, in Unity's
 *  coordinates: the cube, the sphere, the plane and the quad.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBuiltins
{
    public:

    /** What a material's m_Shader refers to */
    enum EShaderKind
    {
        SHADERKIND_STANDARD = 0         ,   /**< built-in 46 */
        SHADERKIND_STANDARDSPECULAR     ,   /**< built-in 45 */
        SHADERKIND_LEGACYDIFFUSE        ,   /**< built-in 7 */
        SHADERKIND_URPLIT               ,   /**< the URP Lit shader, by its GUID */
        SHADERKIND_HDRPLIT              ,   /**< inferred from the property set of an unresolved shader */
        SHADERKIND_SHADERGRAPH          ,   /**< a shader graph of the package */
        SHADERKIND_CUSTOM               ,   /**< a .shader of the package */
        SHADERKIND_BUILTINPARTICLE      ,   /**< a built-in particle or effect shader */
        SHADERKIND_BUILTINSPRITE        ,   /**< a built-in sprite or UI shader */
        SHADERKIND_BUILTINUNKNOWN       ,   /**< another built-in id */
        SHADERKIND_MISSING              ,   /**< a shader outside the package, or none */
        SHADERKIND_URPSIMPLELIT         ,   /**< URP Simple Lit (Blinn-Phong), by its GUID */
        SHADERKIND_URPUNLIT             ,   /**< URP Unlit and Baked Lit, by their GUIDs */
        SHADERKIND_URPPARTICLESUNLIT    ,   /**< URP Particles Unlit, by its GUID */
        SHADERKIND_URPPARTICLESLIT      ,   /**< URP Particles Lit and Particles Simple Lit, by their GUIDs */
        SHADERKIND_HDRPUNLIT            ,   /**< HDRP Unlit, by its GUID */
        SHADERKIND_RENDERPIPELINE       ,   /**< another shader of the URP or HDRP package, known by name only */
        SHADERKIND_BUILTINUNLIT         ,   /**< a built-in Unlit/ shader */
        SHADERKIND_BUILTINSKY           ,   /**< a built-in skybox shader */
        SHADERKIND_COUNT
    };
    typedef enum EShaderKind TShaderKind;

    /** A built-in shader of the extra resources (guid 0000000000000000f000000000000000) by its file ID */
    struct SBuiltinShader
    {
        Int64 fileId;
        const char* name;                               /**< Unity's name (2018 and later) */
        TShaderKind kind;
        bool mapped;                                    /**< false: known by name only, its properties are mapped by name */
        ASSETCONVERTER::TParticleBlendMode blend;       /**< how particles blend; unused when blendFromMode */
        bool blendFromMode;                             /**< Particles/Standard Surface and Unlit: the blend is the material's _Mode */
        ASSETCONVERTER::TAlphaMode alphaMode;           /**< of the material on a mesh */
        const char* mainTexture;                        /**< "" for none */
        const char* colourProperty;                     /**< "" for none: the colour is white whatever the material holds */
        Float32 colourScale;                            /**< 2 for the _TintColor of the legacy particle shaders */
        const char* emissionProperty;                   /**< "" for none */
        const char* cutoffProperty;                     /**< "" for none */
        bool lit;
        bool cullOff;                                   /**< drawn from both sides; 210/211 read _Cull */
        const char* approximation;                      /**< what the conversion does not reproduce, GUCEF_NULL for nothing */
    };

    /** The built-in shader with the file ID, GUCEF_NULL for an ID the table does not hold */
    static const SBuiltinShader* FindBuiltinShader( Int64 fileId );

    /** The particle blend and the material alpha mode of the _Mode of Particles/Standard Surface and Unlit; 'cutout' for mode 1 */
    static ASSETCONVERTER::TParticleBlendMode GetStandardParticleBlend( Int32 mode, ASSETCONVERTER::TAlphaMode& alphaMode, bool& cutout );

    static const CORE::CString UrpLitShaderGuid;            /**< "933532a4fcc9baf4fa0491de14d08ed7" */

    /**
     *  The kind and the name of a shader of the render pipeline packages (com.unity.render-pipelines.universal and
     *  .high-definition), which the asset packages refer to by the GUIDs of those packages without holding them.
     *  SHADERKIND_MISSING for other GUIDs.
     */
    static TShaderKind ClassifyPipelineShader( const CORE::CString& guid, CORE::CString& name );

    /**
     *  Whether the material is Unity's default particle material: the built-in Default-Particle (10301) or the
     *  ParticlesUnlit material of URP. Both draw the Default-Particle texture, a white soft round dot, unlit and
     *  alpha blended.
     */
    static bool IsDefaultParticleMaterial( const CORE::CString& guid, Int64 fileId );

    /** Whether the material is a default lit material of a render pipeline package (URP Lit, URP Simple Lit, HDRP's default) */
    static bool IsPipelineDefaultMaterial( const CORE::CString& guid, CORE::CString& name );

    /** A default terrain material of a render pipeline package, which the asset packages name by GUID without holding it */
    class SDefaultTerrainMaterial
    {
        public:
        const char* guid;
        const char* name;               /**< the material and its shader */
        bool heightBlend;               /**< _EnableHeightBlend of the material */
        Float32 heightTransition;       /**< _HeightTransition of the material */
    };

    /** The default terrain material with the GUID (URP TerrainLit, HDRP default terrain material), GUCEF_NULL for another GUID */
    static const SDefaultTerrainMaterial* FindDefaultTerrainMaterial( const CORE::CString& guid );

    /** The default particle material: white, unlit, alpha blended, without a texture (drawn as the soft round dot) */
    static void MakeDefaultParticleMaterial( ASSETCONVERTER::CAssetMaterial& material );

    static const Int64 MaterialMainObjectId = 2100000;
    static const Int64 TextureMainObjectId = 2800000;
    static const Int64 ShaderMainObjectId = 4800000;
    static const Int64 MonoScriptMainObjectId = 11500000;
    static const Int64 PrefabMainObjectId = 100100000;
    static const Int64 AvatarObjectId = 9000000;
    static const Int64 DefaultMaterialId = 10303;
    static const Int64 DefaultParticleMaterialId = 10301;
    static const Int64 DefaultParticleSystemMaterialId = 10308;   /**< Default-ParticleSystem of the built-in extra resources */
    static Int64 GetShaderGraphMainObjectId( void );    /**< -6465566751694194690 */

    /**
     *  Whether the ID is one of the objects of the root of a model in the later ID scheme, in which the IDs of the
     *  objects of a model file are computed from their names (ComputeModelObjectId()), so that the root of every model
     *  has the same IDs
     */
    static bool IsModelRootObjectId( Int64 fileId );

    /**
     *  The ID of an object of the root of a model in the later ID scheme: of the GameObject or of a component of type
     *  'typeName', computed by name ("//RootNode") or by path ("//RootNode/root", "//RootNode/root/<type>")
     */
    static Int64 GetModelRootObjectId( const CORE::CString& typeName, bool byPath );

    /**
     *  The ID of an object of a nested prefab instance in the file that holds the instance: the ID of the object in its
     *  source XOR the ID of the PrefabInstance, without the sign bit
     */
    static Int64 CombineNestedObjectId( Int64 sourceObjectId, Int64 prefabInstanceId );

    /**
     *  The ID Unity computes for an object of an imported model in the later scheme: XXH64 with seed 0 of
     *  "Type:<type>-><identifier><index>" (UTF-8), as a signed number. 'index' counts the objects before it with the
     *  same type and identifier. Unity has used two kinds of identifiers. By name: a GameObject and its components have
     *  the name of the node, the root object "//RootNode". By path: a GameObject has its path from "//RootNode/root"
     *  (the root object itself), a component the path of its GameObject followed by "/<type>". A mesh has its name.
     */
    static Int64 ComputeModelObjectId( const CORE::CString& typeName, const CORE::CString& identifier, UInt32 index = 0 );

    /** The names of the kinds: "standard", "standardSpecular", "legacyDiffuse", "urpLit", ... */
    static const char* GetShaderKindName( TShaderKind kind );

    /** The kind and a name of a built-in shader id (type 0, guid 0000000000000000f000000000000000) */
    static TShaderKind ClassifyBuiltinShader( Int64 fileId, CORE::CString& name );

    /** The name of a built-in primitive mesh id: Cube 10202, Cylinder 10206, Sphere 10207, Capsule 10208, Plane 10209, Quad 10210 */
    static bool GetBuiltinMeshName( Int64 fileId, CORE::CString& name );

    /** Makes the built-in mesh in Unity's coordinates; false for the ids it does not make (cylinder, capsule) */
    static bool MakeBuiltinMesh( Int64 fileId, ASSETCONVERTER::CAssetMesh& mesh );

    /** The default material of the editor (built-in 10303): the Standard shader in white, smoothness 0.5 */
    static void MakeDefaultMaterial( ASSETCONVERTER::CAssetMaterial& material );

    private:

    CUnityBuiltins( void );
    ~CUnityBuiltins();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBUILTINS_H ? */
