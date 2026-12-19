/*
 *  assetpluginUNREAL_TestApp: Tests of the texture sources, the PNG writer and the mesh descriptions of static meshes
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALTEXTURE_H
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALTEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void PerformUnrealTextureTests( void );

/** A mesh description of the UE 5 layout: a quad of two triangles facing +Z, six vertex instances, one polygon group of the name */
void BuildQuadDescription( const char* group, GUCEF::vector< GUCEF::UInt8 >& bytes );

/** A package with one Texture2D (package name /Game/Textures/T_Test) of the size, raw source TSCF_None TSF_BGRA8 */
void BuildSyntheticTexturePackage( GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::vector< GUCEF::UInt8 >& bytes );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALTEXTURE_H ? */
