/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#ifndef GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDZIPWRITER_H
#define GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDZIPWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestUsdEncoders.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The CRC-32 of the zip format */
GUCEF::UInt32 ZipCrc32( const GUCEF::UInt8* data, size_t size );

/**
 *  Builds a zip archive with stored (not compressed) files, the form of a usdz package: when 'align' is set the data of
 *  every file starts at an offset that is a multiple of 64, made so with an extra field in the local header.
 *  Written from the zip format description.
 */
void BuildStoredZip( const GUCEF::vector< GUCEF::CORE::CString >& names, const GUCEF::vector< TByteVector >& contents, bool align, TByteVector& out );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDZIPWRITER_H ? */
