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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "OgreRoot.h"

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SupportPluginGroup = "assetcookerOGRENEXT_TestApp_Support";
static const char* const SupportArchiveName = "assetcookerOGRENEXT_TestApp_CookWork";
static CORE::CString g_cookWorkRoot;

/*-------------------------------------------------------------------------*/

bool
LoadCookTestPlugin( const CORE::CString& moduleName, const CORE::CString& groupName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const CORE::CString path = "$MODULEDIR$/" + moduleName;
    return pluginControl.AddPluginFromDir( path + "_d", groupName, true ) || pluginControl.AddPluginFromDir( path, groupName, true );
}

/*-------------------------------------------------------------------------*/

bool
SetUpOgreNextCookTests( void )
{GUCEF_TRACE;

    IMAGE::CImageGlobal::Instance();
    static const char* const plugins[] = { "dstorepluginJSONPARSER", "codecspluginZLIB", "imgpluginFreeImage", "assetpluginGLTF" };
    bool loaded = true;
    for ( UInt32 p=0; p<4; ++p )
        loaded = LoadCookTestPlugin( plugins[ p ], SupportPluginGroup ) && loaded;

    g_cookWorkRoot = CORE::CombinePath( CORE::TempDir(), "assetcookerOGRENEXT_TestApp_Cook_" + CORE::ToString( CORE::GetOwnProcessId() ) );
    if ( CORE::DirExists( g_cookWorkRoot ) )
        CORE::DeleteDir( g_cookWorkRoot, true );
    CORE::CreateDirs( g_cookWorkRoot );
    return VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( SupportArchiveName, g_cookWorkRoot, VFS::CVFS::FileSystemArchiveTypeName, "work", true, false, g_cookWorkRoot ) && loaded;
}

/*-------------------------------------------------------------------------*/

void
TearDownOgreNextCookTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( SupportArchiveName );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( SupportPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( SupportPluginGroup );
    CORE::DeleteDir( g_cookWorkRoot, true );
}

/*-------------------------------------------------------------------------*/

static void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", name );
    entry->SetAttribute( "Path", CORE::CString( "$MODULEDIR$" ) );
    entry->SetAttribute( "Filename", name );
    entry->SetAttribute( "AltFilename", name + "_d" );
    entry->SetAttribute( "Type", CORE::CString( "OgreNextPlugin" ) );
    entry->SetAttribute( "LoadFailAllowed", false );
}

/*-------------------------------------------------------------------------*/

void
UnloadCookTestPlugins( const CORE::CString& groupName )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( groupName );
    pluginControl.ClearMetaDataFromGroup( groupName );
}

/*-------------------------------------------------------------------------*/

bool
StartTestOgreNext( const CORE::CString& groupName, bool draws )
{GUCEF_TRACE;

    if ( GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", groupName );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, draws ? "OgreNextRenderSystem_GL3Plus" : "OgreNextRenderSystem_NULL" );
    AddPluginEntry( *group, "OgreNextPlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreNextPlugin_ParticleFX" );
    AddPluginEntry( *group, "OgreNextCodec_GucefIMAGE" );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( draws )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
        offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
        offscreen.name = "Interface";
        offscreen.value = "Headless EGL / PBuffer";
        rootSetup.AddRenderSystemOption( offscreen );
    }
    return rootSetup.InitialiseRoot( draws ? "OpenGL" : "Null" ) && GUCEF_NULL != Ogre::Root::getSingletonPtr() &&
           GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( groupName.STL_String(), 64, 64, false ) &&
           rootSetup.RegisterHlms() && LoadCookTestPlugin( "OgreNextPlugin_GucefParticleFX", groupName );
}

/*-------------------------------------------------------------------------*/

void
StopTestOgreNext( const CORE::CString& groupName )
{GUCEF_TRACE;

    UnloadCookTestPlugins( groupName );
    PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
}

/*-------------------------------------------------------------------------*/

bool
WriteCookTestAsset( const CAssetScene& scene          ,
                    const CORE::CString& folder       ,
                    const CORE::CString& assetPath    ,
                    CCookSettings& settings           )
{GUCEF_TRACE;

    const CORE::CString root = "work/" + folder;
    settings.packId = "pack";
    settings.resourcePath = "pack";
    settings.sourceRoot = root + "/src";
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( settings.sourceRoot );
    CCookSettings::SAsset asset;
    if ( !WriteSceneIntermediate( scene, root + "/inter", settings.sourceRoot, assetPath, asset ) )
        return false;
    settings.assets.push_back( asset );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CookTestAssets( const CORE::CString& target          ,
                const CORE::CString& folder          ,
                const CORE::CString& outFolder       ,
                CCookSettings settings               ,
                CConversionReport& report            )
{GUCEF_TRACE;

    TAssetCookerPtr cooker;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetCooker( target, cooker ) || cooker.IsNULL() )
        return false;
    settings.target = target;
    return cooker->Cook( "work/" + folder + "/inter", "work/" + folder + "/" + outFolder + "/pack", settings, report );
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindCookedFile( const CConversionReport& report, const CORE::CString& vfsFolder, const CORE::CString& suffix )
{GUCEF_TRACE;

    const CORE::CString root = vfsFolder + "/";
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t f=0; f<entries[ e ].files.size(); ++f )
        {
            const CORE::CString& path = entries[ e ].files[ f ].path;
            if ( path.EndsWith( suffix ) && path.HasSubstr( root ) >= 0 )
                return path.CutChars( (UInt32) path.HasSubstr( root ) + root.Length(), true, 0 );
        }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadTestText( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return CORE::CString::Empty;
    bytes.SetDataSize( bytes.GetDataSize() + 1 );
    static_cast< char* >( bytes.GetBufferPtr() )[ bytes.GetDataSize() - 1 ] = '\0';
    return CORE::CString( static_cast< const char* >( bytes.GetConstBufferPtr() ) );
}

/*-------------------------------------------------------------------------*/

bool
IsSameTestFile( const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    CORE::CDynamicBuffer a;
    CORE::CDynamicBuffer b;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return vfs.LoadFile( a, first, "rb" ) && vfs.LoadFile( b, second, "rb" ) && a.GetDataSize() > 0 && a == b;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
GetCookTestFolder( void )
{GUCEF_TRACE;

    return g_cookWorkRoot;
}

/*-------------------------------------------------------------------------*/

bool
WriteTestPicture( const CORE::CString& vfsPath, UInt8 r, UInt8 g, UInt8 b, UInt8 a, UInt8 step )
{GUCEF_TRACE;

    static const UInt32 size = 8;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texels = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 i=0; i<size*size*4; i+=4 )
    {
        const UInt8 less = i >= size*size*2 ? step : 0;     // the lower half is darker
        texels[ i ] = r > less ? (UInt8) ( r - less ) : 0;
        texels[ i+1 ] = g > less ? (UInt8) ( g - less ) : 0;
        texels[ i+2 ] = b > less ? (UInt8) ( b - less ) : 0;
        texels[ i+3 ] = a;
    }
    return CTextureBaker::SavePng( vfsPath, *picture );
}

/*-------------------------------------------------------------------------*/

bool
ReadTestTexel( const CORE::CString& vfsPath, UInt8 texel[ 4 ], UInt32& channels )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture;
    if ( !CTextureBaker::LoadPicture( vfsPath, picture ) || picture.IsNULL() )
        return false;
    channels = picture->GetNumberOfChannelsPerPixel();
    const UInt8* texels = static_cast< const UInt8* >( picture->GetDataPtr() );
    for ( UInt32 c=0; c<4; ++c )
        texel[ c ] = c < channels ? texels[ c ] : 255;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReportHasItem( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CountReportedErrors( const CConversionReport& report )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( REPORTITEM_ERROR == entries[ e ].items[ i ].kind )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The report has the error: " << entries[ e ].items[ i ].message );
                ++count;
            }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
IsNearValue( Float32 a, Float32 b, Float32 tolerance )
{GUCEF_TRACE;

    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/
