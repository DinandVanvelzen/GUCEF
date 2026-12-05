/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTRIGQUALITY_H
#define ASSETCONVERTERLIB_TESTAPP_TESTRIGQUALITY_H

/**
 *  The tests of the checks of rigs and skin weights (CRigQualityAnalyzer) on synthetic scenes. With
 *  GUCEF_TEST_RIGQUALITY_MODEL (a rigged glTF or GLB file of the disk) and GUCEF_TEST_RIGQUALITY_PLUGIN (the glTF importer
 *  plugin module) a case also checks that model and logs what it finds
 */
void PerformAssetConverterRigQualityTests( void );

#endif /* ASSETCONVERTERLIB_TESTAPP_TESTRIGQUALITY_H ? */
