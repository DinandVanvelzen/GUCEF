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

#include <string.h>
#include <stdlib.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestUsdSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const TestPluginGroup = "assetpluginUSD_TestApp";
static const char* const Lz4PluginGroup = "assetpluginUSD_TestApp.lz4";
static CORE::CString g_workRoot;

/*-------------------------------------------------------------------------*/

static bool
LoadTestPlugin( const char* moduleName, const char* group = TestPluginGroup )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", group, true ) || pluginControl.AddPluginFromDir( path, group, true );
}

/*-------------------------------------------------------------------------*/

bool
SetUpUsdTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();

    // the zip archive plugin (usdz), the LZ4 codec (the crate), the plugin under test
    bool loaded = LoadTestPlugin( "vfspluginZIP" );
    loaded = LoadTestPlugin( "codecspluginLZ4", Lz4PluginGroup ) && loaded;
    loaded = LoadTestPlugin( "assetpluginUSD" ) && loaded;
    if ( !loaded )
        return false;

    // one folder per process so that several runs at the same time do not share it
    g_workRoot = CORE::CombinePath( CORE::CombinePath( CORE::TempDir(), "gucef_usd_test" ), "work_" + CORE::UInt32ToString( (UInt32) CORE::GetOwnProcessId() ) );
    if ( CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
    return CORE::CreateDirs( g_workRoot );
}

/*-------------------------------------------------------------------------*/

void
TearDownUsdTests( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( TestPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( Lz4PluginGroup );
    if ( !g_workRoot.IsNULLOrEmpty() && CORE::DirExists( g_workRoot ) )
        CORE::DeleteDir( g_workRoot, true );
}

/*-------------------------------------------------------------------------*/

CORE::CString
WorkDiskPath( const CORE::CString& relativePath )
{GUCEF_TRACE;

    return CORE::CombinePath( g_workRoot, relativePath );
}

/*-------------------------------------------------------------------------*/

bool
WriteWorkFile( const CORE::CString& relativePath, const GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    const CORE::CString path = WorkDiskPath( relativePath );
    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    return bytes.empty() || file.Write( &bytes[ 0 ], 1, (UInt32) bytes.size() ) == (UInt32) bytes.size();
}

/*-------------------------------------------------------------------------*/

bool
WriteWorkText( const CORE::CString& relativePath, const char* text )
{GUCEF_TRACE;

    const GUCEF::vector< UInt8 > bytes( reinterpret_cast< const UInt8* >( text ), reinterpret_cast< const UInt8* >( text ) + strlen( text ) );
    return WriteWorkFile( relativePath, bytes );
}

/*-------------------------------------------------------------------------*/

void
DeleteWorkFile( const CORE::CString& relativePath )
{GUCEF_TRACE;

    CORE::DeleteFile( WorkDiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
UnloadLz4Codec( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( Lz4PluginGroup );
    return !IsLz4CodecLoaded();
}

/*-------------------------------------------------------------------------*/

bool
LoadLz4Codec( void )
{GUCEF_TRACE;

    return LoadTestPlugin( "codecspluginLZ4", Lz4PluginGroup ) && IsLz4CodecLoaded();
}

/*-------------------------------------------------------------------------*/

bool
IsLz4CodecLoaded( void )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    return CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, "lz4-block", codecs ) && !codecs.empty();
}

/*-------------------------------------------------------------------------*/

void
FillBuffer( CORE::CDynamicBuffer& buffer, const GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    buffer.Clear( true );
    if ( !bytes.empty() )
        buffer.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
}

/*-------------------------------------------------------------------------*/

void
FillBufferWithText( CORE::CDynamicBuffer& buffer, const char* text )
{GUCEF_TRACE;

    buffer.Clear( true );
    buffer.CopyFrom( (UInt32) strlen( text ), text );
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdToken( const char* text )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetString( CUsdValue::KIND_TOKEN, text );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdString( const char* text )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetString( CUsdValue::KIND_STRING, text );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdAsset( const char* text )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetString( CUsdValue::KIND_ASSET_PATH, text );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdBool( bool value )
{GUCEF_TRACE;

    return UsdInt( CUsdValue::SCALAR_BOOL, value ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdInt( CUsdValue::EScalarType type, Int64 number )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_SCALAR, 1, false );
    value.AppendInt( number );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdReal( CUsdValue::EScalarType type, Float64 number )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_SCALAR, 1, false );
    value.AppendReal( number );
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdVector( CUsdValue::EScalarType type, UInt32 dimension, Float64 a, Float64 b, Float64 c, Float64 d )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_VECTOR, dimension, false );
    const Float64 numbers[ 4 ] = { a, b, c, d };
    for ( UInt32 i=0; i<dimension && i<4; ++i )
    {
        if ( value.HasIntegerStorage() )
            value.AppendInt( (Int64) numbers[ i ] );
        else
            value.AppendReal( numbers[ i ] );
    }
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdNumberArray( CUsdValue::EScalarType type, UInt32 count, Float64 start, Float64 step )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_SCALAR, 1, true );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float64 number = start + step * i;
        if ( value.HasIntegerStorage() )
            value.AppendInt( (Int64) number );
        else
            value.AppendReal( number );
    }
    return value;
}

/*-------------------------------------------------------------------------*/

CUsdValue
UsdTokenList( const char* a, const char* b, const char* c )
{GUCEF_TRACE;

    CUsdValue list;
    list.SetList( CUsdValue::KIND_TOKEN );
    if ( GUCEF_NULL != a ) list.AddListItem( UsdToken( a ) );
    if ( GUCEF_NULL != b ) list.AddListItem( UsdToken( b ) );
    if ( GUCEF_NULL != c ) list.AddListItem( UsdToken( c ) );
    return list;
}

/*-------------------------------------------------------------------------*/

static void
AppendToList( CUsdLayer& layer, const CUsdPath& owner, const char* field, const char* token )
{GUCEF_TRACE;

    CUsdSpec& spec = layer.GetOrAddSpec( owner, CUsdSpec::SPECTYPE_PRIM );
    const CUsdValue* existing = spec.FindField( field );
    CUsdValue list;
    if ( GUCEF_NULL == existing )
        list.SetList( CUsdValue::KIND_TOKEN );
    else
        list = *existing;
    list.AddListItem( UsdToken( token ) );
    spec.SetField( field, list );
}

/*-------------------------------------------------------------------------*/

void
UsdStartLayer( CUsdLayer& layer )
{GUCEF_TRACE;

    layer.Clear();
    layer.GetOrAddSpec( CUsdPath::AbsoluteRoot(), CUsdSpec::SPECTYPE_PSEUDO_ROOT );
}

/*-------------------------------------------------------------------------*/

void
UsdAddPrim( CUsdLayer& layer, const char* path, int specifier, const char* typeName )
{GUCEF_TRACE;

    const CUsdPath primPath( path );
    CUsdSpec& spec = layer.GetOrAddSpec( primPath, CUsdSpec::SPECTYPE_PRIM );
    CUsdValue specifierValue;
    specifierValue.SetEnumeration( CUsdValue::KIND_SPECIFIER, specifier );
    spec.SetField( "specifier", specifierValue );
    if ( GUCEF_NULL != typeName && 0 != typeName[ 0 ] )
        spec.SetField( "typeName", UsdToken( typeName ) );
    const CUsdPath parent = primPath.GetParentPath();
    AppendToList( layer, parent, "primChildren", primPath.GetName().C_String() );
}

/*-------------------------------------------------------------------------*/

void
UsdAddAttribute( CUsdLayer& layer, const char* primPath, const char* name, const char* typeName, const CUsdValue& defaultValue )
{GUCEF_TRACE;

    const CUsdPath owner( primPath );
    const CUsdPath attributePath = owner.AppendProperty( name );
    CUsdSpec& spec = layer.GetOrAddSpec( attributePath, CUsdSpec::SPECTYPE_ATTRIBUTE );
    spec.SetField( "typeName", UsdToken( typeName ) );
    spec.SetField( "default", defaultValue );
    AppendToList( layer, owner, "properties", name );
}

/*-------------------------------------------------------------------------*/
