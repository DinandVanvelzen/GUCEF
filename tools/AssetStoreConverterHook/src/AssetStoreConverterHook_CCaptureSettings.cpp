/*
 *  AssetStoreConverterHook: the settings of the captures of the render hook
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H
#include "gucefASSETSTORE_CAssetStrictConfigReader.h"
#define GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H
#endif /* GUCEF_ASSETSTORE_CASSETSTRICTCONFIGREADER_H ? */

#include "AssetStoreConverterHook_CCaptureSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CCaptureSettings::DefaultCookTarget = "ogre";

/*-------------------------------------------------------------------------*/

bool
CCaptureSettings::IsCookTargetId( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text.Length() > 32 )
        return false;
    for ( UInt32 i=0; i+1<text.ByteSize(); ++i )
    {
        const char c = text.C_String()[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '_' == c || '-' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CCaptureSettings::CCaptureSettings( void )
    : enabled( true )
    , workbench()
    , directory()
    , bootstrap()
    , renderer()
    , previewTarget( DefaultCookTarget )
    , captureTimeoutMs( 120000 )
    , maxConcurrentCaptures( 1 )
    , maxQueuedCaptures( 4 )
    , maxCacheEntries( 1000 )
    , maxCacheBytes( (UInt64) 256 * 1024 * 1024 )
    , maxStagedFiles( 4096 )
    , maxStagedBytes( (UInt64) 1024 * 1024 * 1024 )
    , passEnvironment()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCaptureSettings::LoadStrict( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    CCaptureSettings loaded;
    ASSETSTORE::CAssetStrictConfigReader reader( node, "RenderHook" );
    reader.ReadBool( "enabled", loaded.enabled );
    reader.ReadString( "workbench", loaded.workbench, 4096 );
    reader.ReadString( "directory", loaded.directory, 4096 );
    reader.ReadString( "bootstrap", loaded.bootstrap, 4096 );
    reader.ReadString( "renderer", loaded.renderer, 16 );
    if ( !loaded.renderer.IsNULLOrEmpty() && "OpenGL" != loaded.renderer && "Vulkan" != loaded.renderer )
        reader.Fail( "RenderHook: \"renderer\" must be OpenGL or Vulkan" );
    reader.ReadString( "previewTarget", loaded.previewTarget, 32 );
    if ( !CCaptureSettings::IsCookTargetId( loaded.previewTarget ) )
        reader.Fail( "RenderHook: \"previewTarget\" must be the id of a cook target" );
    reader.ReadUInt32( "captureTimeoutMs", MinCaptureTimeoutMs, MaxCaptureTimeoutMs, loaded.captureTimeoutMs );
    reader.ReadUInt32( "maxConcurrentCaptures", 1, HardMaxConcurrentCaptures, loaded.maxConcurrentCaptures );
    reader.ReadUInt32( "maxQueuedCaptures", 0, HardMaxQueuedCaptures, loaded.maxQueuedCaptures );
    reader.ReadUInt32( "maxCacheEntries", 0, 100000, loaded.maxCacheEntries );
    reader.ReadUInt64( "maxCacheBytes", 0, (UInt64) 1024 * 1024 * 1024 * 64, loaded.maxCacheBytes );
    reader.ReadUInt32( "maxStagedFiles", 1, 100000, loaded.maxStagedFiles );
    reader.ReadUInt64( "maxStagedBytes", 1, (UInt64) 1024 * 1024 * 1024 * 16, loaded.maxStagedBytes );
    reader.ReadStringList( "passEnvironment", loaded.passEnvironment, 64 );
    if ( !reader.Finish( problem ) )
        return false;
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCaptureSettings::GetWorkbenchPath( void ) const
{GUCEF_TRACE;

    if ( !workbench.IsNULLOrEmpty() )
        return CORE::RelativePath( workbench );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    return CORE::RelativePath( "$MODULEDIR$/AssetWorkbench.exe" );
    #else
    return CORE::RelativePath( "$MODULEDIR$/AssetWorkbench" );
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
