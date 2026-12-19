/*
 *  AssetConverterLib_TestApp: Tests of the conversion of cloth and hair into the runtime definitions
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTASSETCLOTHHAIRCONVERSION_H
#define ASSETCONVERTERLIB_TESTAPP_TESTASSETCLOTHHAIRCONVERSION_H

/** CClothConverter (cloth to definition: bones from the skin, render mesh, mapping, colliders by node, refusals, file form) and CHairConverter (groom to definition: strands, binding, levels of strands, cards and meshes refused by name, file form) */
void PerformAssetClothHairConversionTests( void );

#endif /* ASSETCONVERTERLIB_TESTAPP_TESTASSETCLOTHHAIRCONVERSION_H ? */
