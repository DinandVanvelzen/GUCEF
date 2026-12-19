/*
 *  assetpluginASSIMP_TestApp: writers of the synthetic model files of the tests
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPWRITERS_H
#define GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPWRITERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of these writers are made for the tests: small, written from the specification of the format, with values
 *  that the tests know. Every writer returns the whole content of a file.
 */

/** ASCII STL: a tetrahedron of four facets with the vertices (0,0,0), (1,0,0), (0,1,0) and (0,0,1) and the normals of its faces */
GUCEF::CORE::CString MakeStlAscii( void );

/** ASCII PLY: a quad of four vertices with RGBA colours, 4 0 1 2 3 as its one face */
GUCEF::CORE::CString MakePlyAscii( void );

/** OFF: five vertices, a quad (0 1 2 3) and a triangle (1 4 2) */
GUCEF::CORE::CString MakeOffText( void );

/**
 *  Collada 1.4.1 with a skinned quad (two joints, Bone1 above Bone2, with weights), a Phong material with a texture
 *  "textures/Albedo.png", the animation of the transform of Bone2 with three keys (a move along X and a quarter turn about Z
 *  at the middle key), a camera and a point light with attenuation. 'upAxis' is "Z_UP" or "Y_UP", 'unitMetres' the size of the
 *  unit of the file.
 */
GUCEF::CORE::CString MakeColladaSkinned( const char* upAxis, GUCEF::Float32 unitMetres );

/** Binary 3DS: a quad of two faces with texture coordinates and the material "Mat" (diffuse 200 100 50, 25 percent transparent, texture "Tex.PNG") */
void Make3dsFile( GUCEF::vector< GUCEF::UInt8 >& bytes );

/** DirectX X text: the frames Root and Child (Child moved by 2 3 4), a quad of two faces below Child with normals, texture coordinates and the material "Mat0" (texture "Tex.png"), an animation set that moves Child along X */
GUCEF::CORE::CString MakeXFileText( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPWRITERS_H ? */
