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

#ifndef GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDSUPPORT_H
#define GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDSUPPORT_H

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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#include "assetpluginUSD_CUsdLayer.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Loads the plugins (zip archives, LZ4 codec, USD plugin) and mounts the work folder as "work" */
bool SetUpUsdTests( void );
void TearDownUsdTests( void );

/** The disk path of a path below the work folder (a folder in the scratch area outside the repositories) */
GUCEF::CORE::CString WorkDiskPath( const GUCEF::CORE::CString& relativePath );

/** Writes a file below the work folder (folders made as needed) */
bool WriteWorkFile( const GUCEF::CORE::CString& relativePath, const GUCEF::vector< GUCEF::UInt8 >& bytes );

/** Writes the text as a file in the work folder, below the folders of the relative path */
bool WriteWorkText( const GUCEF::CORE::CString& relativePath, const char* text );
void DeleteWorkFile( const GUCEF::CORE::CString& relativePath );

/** True when the lz4-block codec of the codec registry is loaded */
bool IsLz4CodecLoaded( void );

/** Unloads and loads again the plugin of the lz4-block codec; true when the codec is gone, respectively available */
bool UnloadLz4Codec( void );
bool LoadLz4Codec( void );

/** Copies bytes into a dynamic buffer */
void FillBuffer( GUCEF::CORE::CDynamicBuffer& buffer, const GUCEF::vector< GUCEF::UInt8 >& bytes );

/** The text as bytes in a dynamic buffer */
void FillBufferWithText( GUCEF::CORE::CDynamicBuffer& buffer, const char* text );

/*-------------------------------------------------------------------------//
//                                                                         //
//      BUILDERS OF LAYERS AND VALUES                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF::ASSETPLUGIN::USD::CUsdValue UsdToken( const char* text );
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdString( const char* text );
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdAsset( const char* text );
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdBool( bool value );
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdInt( GUCEF::ASSETPLUGIN::USD::CUsdValue::EScalarType type, GUCEF::Int64 value );
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdReal( GUCEF::ASSETPLUGIN::USD::CUsdValue::EScalarType type, GUCEF::Float64 value );

/** A vector of 'dimension' reals (a tuple of a scalar type); values beyond the given ones are 0 */
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdVector( GUCEF::ASSETPLUGIN::USD::CUsdValue::EScalarType type, GUCEF::UInt32 dimension, GUCEF::Float64 a, GUCEF::Float64 b = 0, GUCEF::Float64 c = 0, GUCEF::Float64 d = 0 );

/** An array of 'count' numbers; the n-th is start + n * step */
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdNumberArray( GUCEF::ASSETPLUGIN::USD::CUsdValue::EScalarType type, GUCEF::UInt32 count, GUCEF::Float64 start, GUCEF::Float64 step );

/** A token list (the form of the child lists, the property lists and the order lists) */
GUCEF::ASSETPLUGIN::USD::CUsdValue UsdTokenList( const char* a = GUCEF_NULL, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL );

/** A prim spec with a specifier (0 def, 1 over, 2 class) and a type name; the parent gets the child in its primChildren */
void UsdAddPrim( GUCEF::ASSETPLUGIN::USD::CUsdLayer& layer, const char* path, int specifier, const char* typeName );

/** An attribute spec with the field default; the prim gets the property in its properties list */
void UsdAddAttribute( GUCEF::ASSETPLUGIN::USD::CUsdLayer& layer, const char* primPath, const char* name, const char* typeName, const GUCEF::ASSETPLUGIN::USD::CUsdValue& defaultValue );

/** The layer with the pseudo root only */
void UsdStartLayer( GUCEF::ASSETPLUGIN::USD::CUsdLayer& layer );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_TESTAPP_TESTUSDSUPPORT_H ? */
