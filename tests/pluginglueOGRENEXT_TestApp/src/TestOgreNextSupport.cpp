/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestOgreNextSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
GetTestWorkDir( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( dir, "pluginglueOGRENEXT_TestApp_Work" );
    return dir;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeCleanTestDir( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString dir = GetTestWorkDir();
    CORE::AppendToPath( dir, name );
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
    CORE::CreatePathDirectories( dir + "/" );
    return dir;
}

/*-------------------------------------------------------------------------*/

bool
WriteTestFile( const CORE::CString& path, const CORE::CString& content )
{GUCEF_TRACE;

    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    if ( content.IsNULLOrEmpty() )
        return true;
    return 1 == file.Write( content.C_String(), content.ByteSize() - 1, 1 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadTestFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
        return CORE::CString();

    CORE::CString content;
    char buffer[ 1025 ];
    UInt32 got = 0;
    while ( ( got = file.Read( buffer, 1, sizeof( buffer ) - 1 ) ) > 0 )
    {
        buffer[ got ] = '\0';
        content += buffer;
    }
    return content;
}

/*-------------------------------------------------------------------------*/

void
RemoveTestWorkDir( void )
{GUCEF_TRACE;

    const CORE::CString dir = GetTestWorkDir();
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
}

/*-------------------------------------------------------------------------*/

void
AddBootstrapEntry( CORE::CDataNode& group             ,
                   const CORE::CString& pluginName    ,
                   const CORE::CString& pluginType    ,
                   bool loadFailAllowed               )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", pluginType );
    entry->SetAttribute( "LoadFailAllowed", loadFailAllowed );
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

void*
LoadTestModule( const CORE::CString& moduleName )
{GUCEF_TRACE;

    const CORE::CString modulePath = CORE::RelativePath( "$MODULEDIR$" );
    void* module = CORE::LoadModuleDynamicly( CORE::CombinePath( modulePath, moduleName ) );
    if ( GUCEF_NULL == module )
        module = CORE::LoadModuleDynamicly( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( modulePath, ".." ), "lib" ), moduleName ) );
    // the debug postfix is not used on Apple platforms and on Android: the module is there without it
    if ( GUCEF_NULL == module && moduleName.EndsWith( "_d" ) )
        module = LoadTestModule( moduleName.CutChars( 2, false ) );
    return module;
}

/*-------------------------------------------------------------------------*/
