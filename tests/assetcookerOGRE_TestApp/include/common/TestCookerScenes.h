/*
 *  The synthetic scenes that the test applications of the asset cookers share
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

#ifndef GUCEF_ASSETCOOKER_TESTAPP_TESTCOOKERSCENES_H
#define GUCEF_ASSETCOOKER_TESTAPP_TESTCOOKERSCENES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A character: joints Hip, Spine, Head, ArmL, ArmR, Tail (a skin with inverse bind matrices at the rest pose); the
 *  skinned mesh BodyMesh with two submeshes of material Skin (one vertex with six influences) and one of material
 *  Armour (a normal map, no tangents); PropMesh with the morph targets Smile and Blink; the clips Walk (Hip, Spine,
 *  Head), Wave (ArmL), Blink (the weights of Prop) and Spin (the rotation of the node Prop). Textures in 'textureFolder'
 */
void BuildCharacterScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& textureFolder );

/**
 *  A rig with more bones than 8 bit bone indices can address: a chain of 'boneCount' joints (J0 to J<n-1>, a skin with inverse
 *  bind matrices at the rest pose) and the skinned mesh RibbonMesh, one submesh of 'boneCount' quads; the quad j has its
 *  corners at x = 0.1 * j +- 0.04, y = +- 0.04, and the influences J(j) 0.4, J(j+1) 0.3, J(j+2) 0.2 and J(j+3) 0.1, the
 *  joints taken modulo the number of joints. The node Body uses the mesh and the skin.
 */
void BuildManyBonesScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, GUCEF::UInt32 boneCount );

/** A board of ten quads, one per material of the mapping table (see the test of the materials) */
void BuildMaterialScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& textureFolder );

/** The LOD group Crate (Crate_LOD0 a 10x10 grid, Crate_LOD1 a 3x3 grid, Crate_LOD2 a quad) and a 12x12 grid Grid */
void BuildLodScene( GUCEF::ASSETCONVERTER::CAssetScene& scene );

/**
 *  Particle systems with a sprite sheet of 2 rows of 4 cells and a life of 2 seconds, each on a node of its name: "RandomCell" (every particle
 *  keeps a cell of its own), "FixedCell" (all show the cell 5), "RandomRow" (every particle plays a row), "Backwards" (from the last cell to the
 *  first) and "Passes" (four times over the cells)
 */
void BuildSheetParticleScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& texture );

/**
 *  A node "Ball" with the mesh Ball: a half ball of n x n quads with the normal map 'normalTexture' that is mirrored at its middle. No vertex is
 *  shared between quads. The texture coordinates run from 'uvLeast' to 'uvMost'
 */
void BuildBumpyScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& normalTexture, GUCEF::UInt32 n, GUCEF::Float32 uvLeast, GUCEF::Float32 uvMost );

/**
 *  A house: House (mesh HouseMesh, a box collider) with the children Door (DoorMesh, a convex trigger), Lamp (a point
 *  light), Sign (HouseMesh again, with extras) and Fan (DoorMesh, the clip Spin); the prefab Doorway at Door with a
 *  material override to Wood. Wood's texture is a source of the pack, Paint's one of the intermediate.
 */
void BuildHouseScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& sourceTexture, const GUCEF::CORE::CString& intermediateTexture );

/**
 *  The character with its bones, morph targets and clips, and before a wall of 12 metres at z = -3, for a camera at ( 0, 0, 6 ) that looks along -Z:
 *  "Shaped", a square with a material graph, on the left; "Plain", one without light, on the right; "Shine", one that adds green to it; "Baked", a
 *  lightmapped one, above; the decal "Mark" below on the left and the particles of "Vent" below on the right. Three instances of the prefab "Statue",
 *  a sun that shines forward and down below an atmosphere, a lamp, fog and the sequence "Intro". 'textureFolder' has skin.png, normal.png, sign.png
 *  and light.png. The graphs are for CMaterialGraphExporter
 */
void BuildWholeScene( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& textureFolder );

/**
 *  Writes the intermediate of a scene as the pipeline does: the glTF files and the sidecar of the asset, with the prefabs of
 *  the scene among what it holds. 'intermediateDir' is a VFS folder, 'sourceDir' the VFS folder of the sources of the pack,
 *  which must be there. assetpluginGLTF must be loaded.
 */
bool WriteSceneIntermediate( const GUCEF::ASSETCONVERTER::CAssetScene& source            ,
                             const GUCEF::CORE::CString& intermediateDir                 ,
                             const GUCEF::CORE::CString& sourceDir                       ,
                             const GUCEF::CORE::CString& assetPath                       ,
                             GUCEF::ASSETCONVERTER::CCookSettings::SAsset& asset         );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_TESTAPP_TESTCOOKERSCENES_H ? */
