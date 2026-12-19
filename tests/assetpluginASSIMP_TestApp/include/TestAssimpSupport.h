/*
 *  assetpluginASSIMP_TestApp: support of the tests: plugins, work folder, pack context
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

#ifndef GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPSUPPORT_H
#define GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Loads the plugin of the assimp importer, mounts the work folder as "work" */
bool SetUpAssimpTests( void );

void TearDownAssimpTests( void );

/** A new, empty folder of the test case on the disk, below the work folder; its disk path. Its VFS path is "work/<name>" */
GUCEF::CORE::CString MakeWorkFolder( const GUCEF::CORE::CString& name );

/** The disk path of a path below the work folder */
GUCEF::CORE::CString WorkDiskPath( const GUCEF::CORE::CString& relativePath );

/** Writes a file below the work folder (folders made as needed) */
bool WriteWorkFile( const GUCEF::CORE::CString& relativePath, const void* bytes, GUCEF::UInt32 size );

/** Writes a text file below the work folder (folders made as needed) */
bool WriteWorkText( const GUCEF::CORE::CString& relativePath, const GUCEF::CORE::CString& text );

/** Imports the file at the VFS path with the importer "assimp", in a pack context on the folder (its intermediate folder is "<folder>_inter") */
bool ImportWithAssimp( const GUCEF::CORE::CString& vfsPath, const GUCEF::CORE::CString& folder, GUCEF::ASSETCONVERTER::CAssetScene& scene, GUCEF::ASSETCONVERTER::CConversionReport& report );

/** The index of the first node of the name, -1 when there is none */
GUCEF::Int32 FindNodeByName( const GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& name );

/** Opens a pack context on a folder of the VFS, with an intermediate folder */
bool OpenPackContext( GUCEF::ASSETCONVERTER::CAssetPackContext& context, const GUCEF::CORE::CString& sourceFolder, const GUCEF::CORE::CString& intermediateFolder );

bool Near( GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 tolerance = 1e-5f );

/** How many items of the kind in the report have the text in their message */
GUCEF::UInt32 CountReportItems( const GUCEF::ASSETCONVERTER::CConversionReport& report, GUCEF::ASSETCONVERTER::TReportItemKind kind, const GUCEF::CORE::CString& text );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ASSIMP_TESTAPP_TESTASSIMPSUPPORT_H ? */
