/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H
#define GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the tests of the store integration plugins (Steam and Epic) share */
namespace StorePluginTest {

/**
 *  Loads a plugin from the directory of the module (the debug build first in a debug build) into a group of its own, as the
 *  plugin control does for a bootstrap ini, with the parameters of the plugin ("key=value" entries, the "Param" lines of the ini)
 */
inline bool
LoadPlugin( const GUCEF::CORE::CString& pluginName, const GUCEF::CORE::CString& group, const GUCEF::CORE::CValueList& params = GUCEF::CORE::CValueList() )
{
    #ifdef GUCEF_DEBUG_MODE
    GUCEF::CORE::CString candidates[ 2 ] = { "$MODULEDIR$/" + pluginName + "_d", "$MODULEDIR$/" + pluginName };
    #else
    GUCEF::CORE::CString candidates[ 2 ] = { "$MODULEDIR$/" + pluginName, "$MODULEDIR$/" + pluginName + "_d" };
    #endif
    GUCEF::CORE::CPluginControl& pluginControl = GUCEF::CORE::CCoreGlobal::Instance()->GetPluginControl();
    for ( int i=0; i<2; ++i )
    {
        const GUCEF::CORE::CString pathToPlugin = GUCEF::CORE::RelativePath( candidates[ i ] );
        const GUCEF::CORE::CString filename = GUCEF::CORE::ExtractFilename( pathToPlugin );
        GUCEF::CORE::CPluginMetaData metaData;
        metaData.SetFullModulePath( pathToPlugin.CutChars( filename.Length(), false ) );
        metaData.SetModuleFilename( filename );
        metaData.SetParams( params );
        if ( pluginControl.AddPluginMetaData( metaData, group, true ) )
            return true;
    }
    return false;
}

/** Takes the group away: the plugins unload, and the group is forgotten so that nothing loads it again */
inline bool
UnloadPluginGroup( const GUCEF::CORE::CString& group )
{
    GUCEF::CORE::CPluginControl& pluginControl = GUCEF::CORE::CCoreGlobal::Instance()->GetPluginControl();
    const bool unloaded = pluginControl.UnloadPluginGroup( group );
    pluginControl.ClearMetaDataFromGroup( group );
    return unloaded;
}

/** Every file below a VFS directory with its digest, so a directory can be compared with itself later */
inline bool
Snapshot( const GUCEF::CORE::CString& vfsDirectory, GUCEF::map< GUCEF::CORE::CString, GUCEF::CORE::CString >& files )
{
    files.clear();
    GUCEF::VFS::CVFS& vfs = GUCEF::VFS::CVfsGlobal::Instance()->GetVfs();
    GUCEF::CORE::CString::StringVector listed;
    if ( !vfs.GetFileList( listed, vfsDirectory, true, true, GUCEF::CORE::CString::Empty ) )
        return true;        // a directory that is not there holds nothing
    GUCEF::CORE::CString::StringVector names;
    GUCEF::PATCHER::CReleaseRepository::MakeRelativeList( listed, vfsDirectory, names );
    for ( size_t i=0; i<names.size(); ++i )
    {
        GUCEF::CORE::CDynamicBuffer bytes;
        if ( !vfs.LoadFile( bytes, vfsDirectory + "/" + names[ i ], "rb" ) )
            return false;
        files[ names[ i ] ] = GUCEF::PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
    }
    return true;
}

/**
 *  A product that a store sells: the component "base" belongs to the store, "launcher-content" to the launcher, it starts with
 *  run.sh and the publisher offers it for purchase. 'pageUrl' is the page of the store entry
 */
inline GUCEF::PRODMAN::CProductDefinition
StoreProduct( const ProductTest::CProductRig& rig, const char* storeId, const char* applicationId, const char* pageUrl, bool purchasable = true )
{
    using namespace GUCEF;
    PRODMAN::CProductDefinition product = ProductTest::MakeProduct( rig, "mygame", "My Game" );
    PRODMAN::CProductStoreEntry store;
    store.SetStoreId( storeId );
    store.SetApplicationId( applicationId );
    store.SetPageUrl( pageUrl );
    product.AddStore( store );
    PRODMAN::CProductCatalogueComponent base;
    base.SetName( "base" );
    base.SetOwnership( "store" );
    product.AddComponent( base );
    PRODMAN::CProductCatalogueComponent content;
    content.SetName( "launcher-content" );
    content.SetOwnership( "launcher" );
    product.AddComponent( content );
    PRODMAN::CLaunchDescriptor launch;
    launch.executable = "run.sh";
    product.SetLaunch( launch );
    PRODMAN::CProductEntitlementHint entitlement;
    entitlement.SetRequired( purchasable );
    entitlement.SetPurchasable( purchasable );
    product.SetEntitlement( entitlement );
    return product;
}

/** The release of the product: the game files belong to the store, the art of the launcher to the launcher */
inline UpdateTest::TReleaseComponentVector
Release( GUCEF::UInt32 version, const GUCEF::CORE::CString& scriptBody = GUCEF::CORE::CString() )
{
    using namespace GUCEF;
    const CORE::CString v = CORE::ToString( version );
    UpdateTest::TReleaseFileVector base;
    base.push_back( UpdateTest::SReleaseFile( "run.sh", scriptBody.IsNULLOrEmpty() ? "#!/bin/sh\nexit 0\n# version " + v + "\n" : scriptBody + "# version " + v + "\n", true ) );
    base.push_back( UpdateTest::SReleaseFile( "store/game.bin", "the game binary of release " + v ) );
    UpdateTest::TReleaseFileVector content;
    content.push_back( UpdateTest::SReleaseFile( "art/pack.json", "the art pack of release " + v ) );
    content.push_back( UpdateTest::SReleaseFile( "launcher/news.txt", "the news of release " + v ) );
    UpdateTest::TReleaseComponentVector components;
    components.push_back( UpdateTest::SReleaseComponent( "base", PATCHER::CReleaseComponent::OwnershipStore, base ) );
    components.push_back( UpdateTest::SReleaseComponent( "launcher-content", PATCHER::CReleaseComponent::OwnershipLauncher, content ) );
    return components;
}

}; /* namespace StorePluginTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H ? */
