/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTCOOKSUPPORT_H
#define GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTCOOKSUPPORT_H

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
 *  Loads the plugins that read and write the files of the cooker (JSON, PNG, pictures, glTF) and mounts an empty work folder
 *  on disk as "work" in the VFS
 */
bool SetUpOgreNextCookTests( void );

void TearDownOgreNextCookTests( void );

/** The folder on disk that is mounted as "work" */
const GUCEF::CORE::CString& GetCookTestFolder( void );

/** Loads a plugin of the tests, from the folder of the executable */
bool LoadCookTestPlugin( const GUCEF::CORE::CString& moduleName, const GUCEF::CORE::CString& groupName );

/** Unloads the plugins of LoadCookTestPlugin() */
void UnloadCookTestPlugins( const GUCEF::CORE::CString& groupName );

/**
 *  Loads OgreNext as an application does: the plugins, a Root with the NULL render system, a window, the HLMS and the particle
 *  plugin of GUCEF. StopTestOgreNext() takes it all down, also after a failure
 *  @param draws with OpenGL without a display instead of the NULL render system; false when it cannot be used on this system
 */
bool StartTestOgreNext( const GUCEF::CORE::CString& groupName, bool draws = false );

void StopTestOgreNext( const GUCEF::CORE::CString& groupName );

/**
 *  Writes the intermediate of the scene, an asset of the pack "pack" whose sources are in work/<folder>/src, to work/<folder>/inter
 *  and adds the asset to the settings
 */
bool WriteCookTestAsset( const GUCEF::ASSETCONVERTER::CAssetScene& scene      ,
                         const GUCEF::CORE::CString& folder                   ,
                         const GUCEF::CORE::CString& assetPath                ,
                         GUCEF::ASSETCONVERTER::CCookSettings& settings       );

/** Cooks the assets of the settings into work/<folder>/<outFolder>/pack with the cooker of the target, whose plugin is loaded */
bool CookTestAssets( const GUCEF::CORE::CString& target                      ,
                     const GUCEF::CORE::CString& folder                      ,
                     const GUCEF::CORE::CString& outFolder                   ,
                     GUCEF::ASSETCONVERTER::CCookSettings settings           ,
                     GUCEF::ASSETCONVERTER::CConversionReport& report        );

/** The path below the VFS folder of the first file of the report in it whose name ends with the suffix; empty when there is none */
GUCEF::CORE::CString FindCookedFile( const GUCEF::ASSETCONVERTER::CConversionReport& report, const GUCEF::CORE::CString& vfsFolder, const GUCEF::CORE::CString& suffix );

GUCEF::CORE::CString ReadTestText( const GUCEF::CORE::CString& vfsPath );

/** Whether both files are there, are not empty and have the same bytes */
bool IsSameTestFile( const GUCEF::CORE::CString& first, const GUCEF::CORE::CString& second );

/** A PNG of 8 x 8 texels of one value */
bool WriteTestPicture( const GUCEF::CORE::CString& vfsPath, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::UInt8 a, GUCEF::UInt8 step = 0 );

/** The first texel of a picture; the channels that it does not have are 255. False when it cannot be read */
bool ReadTestTexel( const GUCEF::CORE::CString& vfsPath, GUCEF::UInt8 texel[ 4 ], GUCEF::UInt32& channels );

/** Whether the report has an item of the kind with the text in its message */
bool ReportHasItem( const GUCEF::ASSETCONVERTER::CConversionReport& report, GUCEF::ASSETCONVERTER::TReportItemKind kind, const GUCEF::CORE::CString& text );

/** The number of errors in the report */
GUCEF::UInt32 CountReportedErrors( const GUCEF::ASSETCONVERTER::CConversionReport& report );

bool IsNearValue( GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 tolerance = 1.0e-4f );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_TESTAPP_TESTOGRENEXTCOOKSUPPORT_H ? */
