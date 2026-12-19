/*
 *  assetpluginBLEND_TestApp: Test application for the Blender file plugin of the asset converter (assetpluginBLEND)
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTHELPERS_H
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTHELPERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTSUPPORT_H
#include "TestBlendSupport.h"
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H
#include "TestBlendWriter.h"
#define GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTWRITER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::vector< GUCEF::UInt64 > TAddressVector;

/** The scene of a file: the objects in one collection that is the only layer collection of the view layer; the bytes of the file */
void FinishScene( CTestBlendBuilder& builder, const TAddressVector& objects, GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::Float32 scaleLength = 1.0f );

/** Writes the file into the folder (that exists) and imports it */
bool WriteAndImport( const GUCEF::CORE::CString& folder, const GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::ASSETCONVERTER::CAssetScene& scene, GUCEF::ASSETCONVERTER::CConversionReport& report, const GUCEF::CORE::CString& file = "scene.blend" );

/** The index of the material of the first sub mesh of the mesh of the node; -2 when the node has no mesh */
GUCEF::Int32 MaterialOfNode( const GUCEF::ASSETCONVERTER::CAssetScene& scene, GUCEF::Int32 node );

/** Whether the report has an item of the kind with the text in its subject or message */
bool ReportHasItem( const GUCEF::ASSETCONVERTER::CConversionReport& report, GUCEF::ASSETCONVERTER::TReportItemKind kind, const GUCEF::CORE::CString& text );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_TESTAPP_TESTHELPERS_H ? */
