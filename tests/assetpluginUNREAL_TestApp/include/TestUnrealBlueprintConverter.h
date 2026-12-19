/*
 *  assetpluginUNREAL_TestApp: Tests of the Blueprint converter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLUEPRINTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLUEPRINTCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

void PerformUnrealBlueprintConverterTests( void );

/** A UE 4.27 package with one StaticMesh 'meshName' at 'packageName': a quad of 100 units with the two material slots Slot_A and Slot_B (no default materials) */
void BuildSyntheticStaticMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< GUCEF::UInt8 >& bytes );

/**
 *  The same quad as a mesh for spline tests: the corners lie at (0,0,0), (100,0,0), (50,100,0) and (0,100,0) and ExtendedBounds hold the origin (50,50,0)
 *  and the box extent (50,50,0), so the corners sit at 0, 1, 0.5 and 0 along the spline of a SplineMeshComponent with the forward axis X
 */
void BuildSyntheticSplineMeshPackage( const char* packageName, const char* meshName, GUCEF::vector< GUCEF::UInt8 >& bytes );

/**
 *  The package /Game/Props/BP_Pipe of the Blueprint BP_Pipe (parent Actor): Root (SceneComponent) -> Pipe (SplineMeshComponent of /Game/Props/SM_Pipe.SM_Pipe,
 *  spline from (0,0,0) with tangent (100,0,0) to (100,100,0) with tangent (0,100,0))
 */
void BuildSyntheticPipeBlueprintPackage( GUCEF::vector< GUCEF::UInt8 >& bytes );

/**
 *  True when every vertex of the meshes in the subtree of the node is a corner of BuildSyntheticSplineMeshPackage baked along a spline that starts
 *  at (0,0,0) with the tangent (100,0,0) and ends at (100,100,0): the corner at 0 along the spline at (0,0,0), the corner at 1 at (100,100,0), the corner at
 *  0.5 and the cross section corner of the start at (0,100,0), and all four corners are present. 'cornerX' and 'cornerY' are where the spline puts the corner at 0.5.
 */
bool CheckBentQuadBake( const GUCEF::ASSETCONVERTER::CAssetScene& scene, GUCEF::UInt32 node, GUCEF::Float64 cornerX, GUCEF::Float64 cornerY, GUCEF::UInt32& vertexCount );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTBLUEPRINTCONVERTER_H ? */
