/*
 *  assetpluginMAX: the chunk and class identifiers of the 3ds Max file format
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

#ifndef GUCEF_ASSETPLUGIN_MAX_IDS_H
#define GUCEF_ASSETPLUGIN_MAX_IDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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
//      CHUNK IDENTIFIERS                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

// stream "ClassDirectory3": one container per class, in the order of the class index
static const UInt16 ChunkClassContainer = 0x2040;
static const UInt16 ChunkClassIds = 0x2060;                 // int32 dll index (-1: built in), uint32 class id A, uint32 class id B, uint32 super class id
static const UInt16 ChunkClassName = 0x2042;                // UTF-16

// stream "Scene": one container whose children are the objects; the chunk id of an object is its class index.
// The identifier of that container differs per version of the program that saved the file; the layout of the objects
// inside is the same. These are the identifiers of files that were read and verified, any other identifier is refused.
static const UInt16 ChunkObjectList = 0x2029;
static const UInt16 ChunkObjectList2011 = 0x2011;
static const UInt16 ChunkObjectList2013 = 0x2013;
static const UInt16 ChunkObjectList2017 = 0x2017;
static const UInt16 ChunkObjectList2019 = 0x2019;
static const UInt16 ChunkObjectList2020 = 0x2020;
static const UInt16 ChunkObjectList2021 = 0x2021;
static const UInt16 ChunkObjectList2022 = 0x2022;
static const UInt16 ChunkObjectList2023 = 0x2023;
static const UInt16 ChunkDerivedObject = 0x2032;            // the identifier of a derived object (an object with modifiers): it has no entry in the class directory, its references are the modifiers and the base object
static const UInt16 ChunkReferenceList = 0x2034;            // int32 per reference, -1 for none
static const UInt16 ChunkReferenceSlots = 0x2035;           // uint32 slot count, then pairs of int32 slot and int32 reference

// objects of the class Node: the references by slot
static const UInt32 NodeSlotTransform = 0;
static const UInt32 NodeSlotObject = 1;
static const UInt32 NodeSlotMaterial = 3;

// objects of the class Node: the chunks
static const UInt16 ChunkNodeParent = 0x0960;               // uint32 object index of the parent node (first of two uint32)
static const UInt16 ChunkNodeName = 0x0962;                 // UTF-16
static const UInt16 ChunkNodeOffsetPosition = 0x096A;       // 3 float32
static const UInt16 ChunkNodeOffsetRotation = 0x096B;       // 4 float32 quaternion x, y, z, w
static const UInt16 ChunkNodeOffsetScale = 0x096C;          // 3 float32 scale, 4 float32 quaternion of the scale axes

// Editable Poly
static const UInt16 ChunkPolyMesh = 0x08FE;                 // container in the object
static const UInt16 ChunkPolyVertices = 0x0100;             // uint32 count, per vertex uint32 flags and 3 float32
static const UInt16 ChunkPolyEdges = 0x010A;                // uint32 count, 3 uint32 per edge
static const UInt16 ChunkPolyPolygons = 0x011A;             // uint32 count, then the polygon records
static const UInt16 ChunkPolyMapChannelIndex = 0x0124;      // int32: the map channel the next two chunks belong to
static const UInt16 ChunkPolyMapVertices = 0x0128;          // uint32 count, 3 float32 per map vertex
static const UInt16 ChunkPolyMapFaces = 0x012B;             // per polygon uint32 count and count uint32 map vertex indices

// polygon record flags: the fields that follow the flags
static const UInt16 PolyFlagSmoothingGroups = 0x0001;       // uint32 smoothing groups
static const UInt16 PolyFlagMaterialId = 0x0008;            // uint16 material id
static const UInt16 PolyFlagUnknownWord = 0x0010;           // uint32, meaning not known
static const UInt16 PolyFlagDiagonals = 0x0020;             // 2 * ( count - 3 ) uint32 local vertex indices of the triangulating diagonals

// Editable Mesh: the mesh is the container ChunkPolyMesh; the chunks in it
static const UInt16 ChunkMeshVertices = 0x0914;             // uint32 count, 3 float32 per vertex
static const UInt16 ChunkMeshFaces = 0x0912;                // uint32 count, 5 uint32 per face: 3 vertex indices, smoothing groups, flags
static const UInt16 ChunkMeshTextureVertices = 0x0924;      // 4 bytes in every file that was read; a larger chunk is not read
static const UInt16 ChunkMeshTextureFaces = 0x0928;         // 4 bytes in every file that was read; a larger chunk is not read
static const UInt16 ChunkMeshMapChannelCount = 0x0956;      // uint32 number of map channels (the highest channel plus one)
static const UInt16 ChunkMeshMapChannel = 0x0959;           // int32 map channel number: the next map chunks belong to it
static const UInt16 ChunkMeshMapChannelFlags = 0x2398;      // uint32, 1 in every file that was read
static const UInt16 ChunkMeshMapVertices = 0x2394;          // uint32 count, 3 float32 per map vertex
static const UInt16 ChunkMeshMapFaces = 0x2396;             // uint32 count, 3 uint32 map vertex indices per face
static const UInt16 ChunkMeshNormalSpec = 0x23A0;           // container: the specified normals
static const UInt16 ChunkNormalSpecVersion = 0x0130;        // uint32, 1
static const UInt16 ChunkNormalSpecFlags = 0x0100;          // uint32
static const UInt16 ChunkNormalSpecNormals = 0x0110;        // uint32 count, 3 float32 per normal
static const UInt16 ChunkNormalSpecExplicit = 0x0114;       // container: 0x2700 uint32 count and a bit per normal in bytes (the first normal in the lowest bit), set for an explicit normal
static const UInt16 ChunkNormalSpecBits = 0x2700;
static const UInt16 ChunkNormalSpecFaceCount = 0x0120;      // uint32
static const UInt16 ChunkNormalSpecFaceIndex = 0x0124;      // uint32 face the next container belongs to
static const UInt16 ChunkNormalSpecFace = 0x0128;           // container: 0x0200 the normal of each corner (uint32 each), 0x0210 uint32 flags
static const UInt16 ChunkNormalSpecCorners = 0x0200;
static const UInt16 ChunkNormalSpecFaceFlags = 0x0210;

// the flags of a face of an Editable Mesh: the low three bits tell if the edges v0-v1, v1-v2 and v2-v0 are visible, the material id is in the high 16 bits
static const UInt32 MeshFaceMaterialShift = 16;

// controllers
static const UInt16 ChunkControllerValue = 0x2501;          // float32 of a Bezier Float controller without keys
static const UInt16 ChunkControllerScaleValue = 0x2505;     // 3 float32 scale and 4 float32 quaternion of a Bezier Scale controller without keys

// parameter blocks
static const UInt16 ChunkParamBlock2Header = 0x0009;        // uint32 descriptor, uint16 block index, ...
static const UInt16 ChunkParamBlock2Param = 0x100E;
static const UInt16 ChunkParamBlock1Param = 0x0002;         // container: 0x0003 uint32 index, 0x0100 the value
static const UInt16 ChunkParamBlock1Index = 0x0003;
static const UInt16 ChunkParamBlock1ValueFloat = 0x0100;
static const UInt16 ChunkParamBlock1ValueInt = 0x0101;
static const UInt16 ChunkParamBlock1ValueReference = 0x0104;

// materials and texture maps
static const UInt16 ChunkMaterialInfo = 0x4000;             // container
static const UInt16 ChunkMaterialName = 0x4001;             // UTF-16, in the material info
static const UInt16 ChunkBitmapAssetContainer = 0x1260;     // container, holds a chunk 0x0002 with the 16 byte asset identifier
static const UInt16 ChunkBitmapAssetId = 0x0002;
static const UInt16 ChunkUvGenMapChannel = 0x900B;          // uint32 map channel of a texture placement

// the parameter block of a Standard material: the descriptor and the block index of the blocks that are read
static const UInt32 StdMaterialDescriptor = 8;
static const Int32 StdMaterialBlockBasic = 0;               // 2: two sided
static const Int32 StdMaterialBlockExtended = 1;            // 1: opacity (1 is opaque)
static const UInt32 StdMaterialTwoSided = 2;
static const UInt32 StdMaterialOpacity = 1;

// the parameter block of a shader (Blinn, Phong): colours are 3 float32, the others fractions
static const UInt32 ShaderDiffuse = 1;
static const UInt32 ShaderUseSelfIllumColour = 6;
static const UInt32 ShaderSelfIllumAmount = 7;
static const UInt32 ShaderSelfIllumColour = 8;
static const UInt32 ShaderSpecularLevel = 9;
static const UInt32 ShaderGlossiness = 10;

// the parameter block of a Multi/Sub-Object material: the material ids of the sub materials
static const UInt32 MultiMaterialIds = 3;

// the parameter block of a Placement: offset, tiling and the angle about the W axis
static const UInt32 PlacementOffsetU = 0;
static const UInt32 PlacementOffsetV = 1;
static const UInt32 PlacementTilingU = 2;
static const UInt32 PlacementTilingV = 3;
static const UInt32 PlacementAngleW = 6;

// the slots of the references of a Texmaps object: the amount of a map is in the slot 2n, the map in the slot 2n + 1
static const UInt32 TexmapDiffuse = 1;
static const UInt32 TexmapSelfIllumination = 5;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASS IDENTIFIERS                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

// super classes
static const UInt32 SuperClassNode = 0x00000001;
static const UInt32 SuperClassGeometry = 0x00000010;
static const UInt32 SuperClassCamera = 0x00000020;
static const UInt32 SuperClassLight = 0x00000030;
static const UInt32 SuperClassShape = 0x00000040;
static const UInt32 SuperClassHelper = 0x00000050;
static const UInt32 SuperClassParamBlock = 0x00000008;
static const UInt32 SuperClassModifier = 0x00000810;
static const UInt32 SuperClassParamBlock2 = 0x00000082;
static const UInt32 SuperClassMaterial = 0x00000C00;
static const UInt32 SuperClassTexmap = 0x00000C10;
static const UInt32 SuperClassUvGen = 0x00000C20;
static const UInt32 SuperClassShader = 0x000010B0;
static const UInt32 SuperClassTexmapSet = 0x00001080;
static const UInt32 SuperClassPrsController = 0x00009008;
static const UInt32 SuperClassFloatController = 0x00009003;
static const UInt32 SuperClassPositionController = 0x0000900B;
static const UInt32 SuperClassRotationController = 0x0000900C;
static const UInt32 SuperClassScaleController = 0x0000900D;

// classes: identifier A, identifier B (the class id pair), the super class is checked as well
static const UInt32 ClassNodeA = 0x00000001;
static const UInt32 ClassNodeB = 0x00000000;
static const UInt32 ClassEditablePolyA = 0x1BF8338D;
static const UInt32 ClassEditablePolyB = 0x192F6098;
static const UInt32 ClassEditableMeshA = 0xE44F10B3;
static const UInt32 ClassEditableMeshB = 0x00000000;
static const UInt32 ClassStandardMaterialA = 0x00000002;
static const UInt32 ClassStandardMaterialB = 0x00000000;
static const UInt32 ClassMultiMaterialA = 0x00000200;
static const UInt32 ClassMultiMaterialB = 0x00000000;
static const UInt32 ClassBitmapA = 0x00000240;
static const UInt32 ClassBitmapB = 0x00000000;
static const UInt32 ClassTexmapSetA = 0x00001200;
static const UInt32 ClassTexmapSetB = 0x00000000;
static const UInt32 ClassBlinnShaderA = 0x00000038;
static const UInt32 ClassPhongShaderA = 0x00000037;
static const UInt32 ClassPlacementA = 0x00000100;
static const UInt32 ClassPlacementB = 0x00000000;
static const UInt32 ClassPrsControllerA = 0x00002005;
static const UInt32 ClassPositionXyzA = 0x118F7E02;
static const UInt32 ClassPositionXyzB = 0xFFEE238A;
static const UInt32 ClassEulerXyzA = 0x00002012;
static const UInt32 ClassBezierFloatA = 0x00002007;
static const UInt32 ClassBezierScaleA = 0x00002010;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_IDS_H ? */
