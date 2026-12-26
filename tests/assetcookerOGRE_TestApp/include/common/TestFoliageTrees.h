/*
 *  assetcooker TestApps: the trees of cards of the tests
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

#ifndef GUCEF_ASSETCOOKER_TESTAPP_TESTFOLIAGETREES_H
#define GUCEF_ASSETCOOKER_TESTAPP_TESTFOLIAGETREES_H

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

/** Adds a card with the whole texture; 'x' and 'y' are the halves of its sides */
void AddTestQuad( GUCEF::ASSETCONVERTER::CAssetSubMesh& subMesh, const GUCEF::MATH::TFloat32Vector3D& centre, const GUCEF::MATH::TFloat32Vector3D& x, const GUCEF::MATH::TFloat32Vector3D& y, const GUCEF::MATH::TFloat32Vector3D& normal );

/** A texture of leaves: ellipses in greens on nothing. A plugin that writes PNG must be loaded */
bool SaveTestLeaves( const GUCEF::CORE::CString& path );

/**
 *  A tree of 7 units, the node "Tree" with the mesh 0: a trunk and cards with leaves
 *  @param isConifer cards that hang from whorls in a cone; otherwise cards that face mixed ways in a ball
 */
void MakeTestTree( GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& leaves, GUCEF::UInt32 cards, bool isConifer );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_TESTAPP_TESTFOLIAGETREES_H ? */
