/*
 *  assetpluginUNREAL: Niagara mesh renderers and mesh orientation modules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H
#include "assetpluginUNREAL_CUnrealParticleMeshCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#include "assetpluginUNREAL_CUnrealNiagaraValue.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#include "AssetConverterLib_CAssetParticleSystem.h"
#define ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a Niagara mesh renderer and the mesh modules of an emitter say about the meshes of the particles, as the mesh
 *  settings of a particle system (CAssetParticleSystem::meshParticles). The values are those of the source (centimetres,
 *  Z up, UE rotators); the normalisation of the scene converts them.
 *
 *  The modules write into a template entry: meshes[ 0 ] of the system with mesh -1, whose rotation is the orientation that
 *  every mesh of the renderer gets (the alignment of InitialMeshOrientation, a constant Particles.MeshOrientation).
 *  ReadRenderer() consumes the template.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraMeshRenderer
{
    public:

    /**
     *  Reads the NiagaraMeshRendererProperties into 'out': the meshes (Meshes[ i ]: Mesh, Scale, Rotation, PivotOffset in
     *  mesh space), the materials (OverrideMaterials[ i ].ExplicitMat when bOverrideMaterials), FacingMode, the locked axis,
     *  SortMode, the sub image blend and size, the camera distances. Meshes of the pack and of the engine content go into the
     *  scene through 'cache'. What has no counterpart is added to 'notes' by name. False when no mesh could be made.
     */
    static bool ReadRenderer( CUnrealPackage& package, const CORE::CDataNode& rendererProperties, const CORE::CString& subject,
                              CUnrealParticleMeshCache& cache, const CUnrealObjectPathResolver& resolver,
                              ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report,
                              ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /**
     *  The scale of the mesh at the spawn (Particles.Scale: one value or x, y, z; random within a range): meshParticles
     *  scaleMin and scaleMax, with 'uniform' for one random factor for the three axes. The size of the system is then 1.
     */
    static void ApplyScale( const CUnrealNiagaraValue& scale, bool uniform, ASSETCONVERTER::CAssetParticleSystem& out );

    /**
     *  InitialMeshOrientation: 'orientationVector' (the direction the mesh axis 'orientationAxis' points at; both may be
     *  empty: not set) is a fixed rotation of every mesh, 'rotation' (x, y, z in turns, random within a range) the start
     *  rotation about the mesh axes in degrees. A vector that depends on the particle is refused by name.
     */
    static void ApplyInitialOrientation( const CUnrealNiagaraValue* orientationVector, const CUnrealNiagaraValue* orientationAxis, const CUnrealNiagaraValue* rotation,
                                         const CORE::CString& moduleName, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** UpdateMeshOrientation: a turn about 'vector' (x, y, z) at 'rate' turns per second is an angular velocity per axis in degrees per second */
    static void ApplyUpdateOrientation( const CUnrealNiagaraValue& rate, const CUnrealNiagaraValue& vector, const CORE::CString& moduleName,
                                        ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** A Particles.MeshOrientation that is a constant quaternion (x, y, z, w) turns every mesh; anything else is reported */
    static void ApplyOrientationAssignment( const CUnrealNiagaraValue& quaternion, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** A Particles.MeshIndex that is constant, or random within a range of indices, chooses the mesh of the particles; anything else is reported */
    static void ApplyMeshIndex( const CUnrealNiagaraValue& index, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /**
     *  The sprites of an emitter whose module AlignSpriteToMeshOrientation turns them to Particles.MeshOrientation become mesh
     *  particles of the quad 'quadMesh' (CUnrealEngineMeshes::GetSpriteQuadPath(): 1 cm, facing +X, up +Z). 'out' holds the mesh modules
     *  of the emitter (the system with the orientation modules); the size comes from 'sprites' (the system of the sprite renderer):
     *  the sprite size in centimetres is the scale of the quad. The engine does not document which axes of the orientation the module
     *  takes for the facing and the alignment: the quad faces the +X axis of the orientation, a note says so. The sprite rotation, which
     *  the engine applies in the plane of the sprite, is left out with a note by name.
     */
    static void ApplySpriteQuad( const ASSETCONVERTER::CAssetParticleSystem& sprites, Int32 quadMesh, ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** The quaternion x, y, z, w of a rotator of the engine in degrees: the composition of FRotator::Quaternion() */
    static void RotatorToQuaternion( Float32 pitch, Float32 yaw, Float32 roll, Float32 quaternion[ 4 ] );

    private:
    CUnrealNiagaraMeshRenderer( void );     /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAMESHRENDERER_H ? */
