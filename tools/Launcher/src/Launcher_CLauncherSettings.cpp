/*
 *  Launcher: product launcher and updater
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "Launcher_CLauncherSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CLauncherSettings::SectionLauncher = "Launcher";
const char* const CLauncherSettings::SectionCatalogue = "Catalogue";
const char* const CLauncherSettings::SectionContent = "Content";
const char* const CLauncherSettings::SectionRepositories = "Repositories";
const char* const CLauncherSettings::SectionProducts = "Products";
const char* const CLauncherSettings::SectionTrustedKeys = "TrustedKeys";
const char* const CLauncherSettings::SectionStores = "Stores";
const char* const CLauncherSettings::SectionDownloads = "Downloads";
const char* const CLauncherSettings::SectionSelfUpdate = "SelfUpdate";
const char* const CLauncherSettings::SectionContentUpdate = "ContentUpdate";
const char* const CLauncherSettings::SectionHub = "Hub";
const char* const CLauncherSettings::SectionPlugins = "Plugins";

static const char* const SectionKeys[] = { "Launcher", "Catalogue", "Content", "Repositories", "Products", "TrustedKeys", "Stores", "Downloads", "ContentUpdate", "SelfUpdate", "Hub", "Plugins" };
static const char* const LauncherKeys[] = { "guiDriver", "windowWidth", "windowHeight", "fullscreen", "frameCap", "language", "fallbackLanguage", "closeAfterLaunch",
                                            "reducedMotion", "reducedData", "textScalePercent", "newsAdvanceMs", "defaultUpdatePolicy", "guiUpdate", "dataDirectory",
                                            "installBase", "langFolder", "checkIntervalMinutes" };
static const char* const CatalogueKeys[] = { "provider", "location", "refreshIntervalMinutes" };
static const char* const ContentKeys[] = { "artMount", "artDirectory", "packFile", "bundledPackPath", "refreshIntervalMinutes" };
static const char* const ProductKeys[] = { "installRoot", "channel", "updatePolicy" };
static const char* const TrustedKeysKeys[] = { "keysFile", "keys" };
static const char* const TrustedKeyKeys[] = { "publicKey", "validFromUtc", "validToUtc" };
static const char* const StoresKeys[] = { "active", "arguments" };
static const char* const DownloadsKeys[] = { "downloadLimitKiB", "uploadLimitKiB", "parallelDownloads", "allowSeeding", "sourceOrder" };
static const char* const ContentUpdateKeys[] = { "trustedPackKeys", "channel", "requiredProfile", "useWorkers" };
static const char* const SelfUpdateKeys[] = { "enabled", "installPath", "repository", "product", "channel", "launchExecutable", "healthMinimumRunningMs",
                                              "keepCopies", "launchCommand", "launchOptions" };

#define LAUNCHER_ARRAY_COUNT( a ) ( (UInt32) ( sizeof( a ) / sizeof( a[ 0 ] ) ) )

/** The separator of a list that is given as one text: no argument or option holds it */
static const char ListSeparator = '\x1f';

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsKey( const CORE::CString& name, const char* const* keys, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        if ( name == keys[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether every attribute and child of the node is one of the keys */
static bool
CheckKeys( const CORE::CDataNode& node, const CORE::CString& section, const char* const* keys, UInt32 count, CORE::CString& error )
{GUCEF_TRACE;

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin(); a != node.AttributeEnd(); ++a )
    {
        if ( !IsKey( (*a).first, keys, count ) )
        {
            error = "the settings have the unknown value \"" + (*a).first + "\"" + ( section.IsNULLOrEmpty() ? CORE::CString::Empty : " in the section " + section );
            return false;
        }
    }
    for ( CORE::CDataNode::const_iterator c = node.ConstBegin(); c != node.ConstEnd(); ++c )
    {
        if ( !IsKey( (*c)->GetName(), keys, count ) )
        {
            error = "the settings have the unknown section or value \"" + (*c)->GetName() + "\"" + ( section.IsNULLOrEmpty() ? CORE::CString::Empty : " in the section " + section );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ReadString( const CORE::CDataNode& node, const char* name, const CORE::CString& current )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString( current, false );
}

/*-------------------------------------------------------------------------*/

static UInt32
ReadUInt32( const CORE::CDataNode& node, const char* name, UInt32 current )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsUInt32( current, false );
}

/*-------------------------------------------------------------------------*/

static bool
ReadBool( const CORE::CDataNode& node, const char* name, bool current )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsBool( current, false );
}

/*-------------------------------------------------------------------------*/

/** A list of strings the document gives as an array (or one text); what it does not mention stays */
static void
ReadList( const CORE::CDataNode& node, const char* name, CORE::CString::StringVector& list )
{GUCEF_TRACE;

    CORE::CString::StringVector values;
    if ( node.GetStringListByName( name, values, ListSeparator ) )
        list = values;
}

/*-------------------------------------------------------------------------*/

static bool
IsPolicy( const CORE::CString& text )
{GUCEF_TRACE;

    return text == "manual" || text == "download-only" || text == "automatic";
}

/*-------------------------------------------------------------------------*/

/** The name of an element of an array: empty when the node is no object or has no usable name */
static CORE::CString
ElementName( const CORE::CDataNode& element )
{GUCEF_TRACE;

    if ( GUCEF_DATATYPE_OBJECT != element.GetNodeType() )
        return CORE::CString::Empty;
    const char* const keys[] = { "name", "id" };
    for ( UInt32 i=0; i<2; ++i )
    {
        const CORE::CDataNode::TKeyValuePair* name = element.GetAttribute( keys[ i ] );
        if ( GUCEF_NULL != name && name->second.IsString() )
            return name->second.AsString( CORE::CString::Empty, false );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether every element of the array is an object with a name and no name is there twice */
static bool
IsArrayOfNamedElements( const CORE::CDataNode& array )
{GUCEF_TRACE;

    CORE::CString::StringSet names;
    for ( CORE::CDataNode::const_iterator i = array.ConstBegin(); i != array.ConstEnd(); ++i )
    {
        const CORE::CString name = ElementName( *(*i) );
        if ( name.IsNULLOrEmpty() || !names.insert( name ).second )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
FindElement( CORE::CDataNode& array, const CORE::CString& name )
{GUCEF_TRACE;

    for ( CORE::CDataNode::iterator i = array.Begin(); i != array.End(); ++i )
        if ( ElementName( *(*i) ) == name )
            return (*i);
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
LoadJsonFile( const CORE::CString& path, CORE::CDataNode& document, CORE::CString& reason )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() || !CORE::FileExists( path ) )
    {
        reason = "the settings file \"" + path + "\" is not there";
        return false;
    }
    CORE::CDynamicBuffer buffer;
    if ( !buffer.LoadContentFromFile( path ) || 0 == buffer.GetDataSize() )
    {
        reason = "the settings file \"" + path + "\" is empty or cannot be read";
        return false;
    }
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) || codec.IsNULL() )
    {
        reason = "there is no JSON codec to read the settings (dstorepluginJSONPARSER)";
        return false;
    }
    CORE::CDynamicBufferAccess access( &buffer, false );
    if ( !codec->BuildDataTree( &document, &access ) )
    {
        reason = "the settings file \"" + path + "\" is not a JSON document";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsPlainId( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text.ByteSize() < 2 || text.ByteSize() > 129 )
        return false;
    const char* p = text.C_String();
    for ( UInt32 i=0; i<text.ByteSize()-1; ++i )
    {
        const char c = p[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '.' == c || '_' == c || '-' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLauncherSettings::CLauncherSettings( void )
    : CORE::CIDataNodeSerializable()
    , m_guiDriver( "RmlUi" )
    , m_windowWidth( 1280 )
    , m_windowHeight( 720 )
    , m_fullscreen( false )
    , m_frameCap( 60 )
    , m_language( "en" )
    , m_fallbackLanguage( "en" )
    , m_closeAfterLaunch( true )
    , m_reducedMotion( false )
    , m_reducedData( false )
    , m_textScalePercent( 100 )
    , m_newsAdvanceMs( 8000 )
    , m_defaultUpdatePolicy( "manual" )
    , m_guiUpdate( true )
    , m_dataDirectory( "$APPCONFIGDIR$/Launcher" )
    , m_installBase( "$APPCONFIGDIR$/Launcher/installs" )
    , m_langFolder( "Launcher/lang" )
    , m_checkIntervalMinutes( 15 )
    , m_catalogueProvider( "signed" )
    , m_catalogueLocation()
    , m_catalogueRefreshIntervalMinutes( 60 )
    , m_artMount( "art/launcher" )
    , m_artDirectory( "$MODULEDIR$/../data/Launcher/art" )
    , m_packFile( "launcher-content.json" )
    , m_bundledPackPath()
    , m_contentRefreshIntervalMinutes( 60 )
    , m_repositories()
    , m_productInstallRoots()
    , m_productChannels()
    , m_productPolicies()
    , m_keyHex()
    , m_keyValidFrom()
    , m_keyValidTo()
    , m_keysFile()
    , m_activeStore( "direct" )
    , m_storeArguments()
    , m_downloadLimitKiB( 0 )
    , m_uploadLimitKiB( 0 )
    , m_parallelDownloads( 4 )
    , m_allowSeeding( false )
    , m_sourceOrder()
    , m_contentUpdate()
    , m_selfUpdateEnabled( true )
    , m_selfUpdateInstallPath()
    , m_selfUpdateRepository()
    , m_selfUpdateProduct()
    , m_selfUpdateChannel()
    , m_selfUpdateLaunchExecutable()
    , m_selfUpdateHealthMinimumRunningMs( 10000 )
    , m_selfUpdateKeepCopies( 1 )
    , m_selfUpdateLaunchCommand()
    , m_selfUpdateLaunchOptions()
    , m_hub()
    , m_plugins()
{GUCEF_TRACE;

    m_hub.SetName( SectionHub );
    m_plugins.SetName( SectionPlugins );
}

/*-------------------------------------------------------------------------*/

CLauncherSettings::CLauncherSettings( const CLauncherSettings& src )
    : CORE::CIDataNodeSerializable( src )
{GUCEF_TRACE;

    *this = src;
}

/*-------------------------------------------------------------------------*/

CLauncherSettings::~CLauncherSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLauncherSettings&
CLauncherSettings::operator=( const CLauncherSettings& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_guiDriver = src.m_guiDriver;
        m_windowWidth = src.m_windowWidth;
        m_windowHeight = src.m_windowHeight;
        m_fullscreen = src.m_fullscreen;
        m_frameCap = src.m_frameCap;
        m_language = src.m_language;
        m_fallbackLanguage = src.m_fallbackLanguage;
        m_closeAfterLaunch = src.m_closeAfterLaunch;
        m_reducedMotion = src.m_reducedMotion;
        m_reducedData = src.m_reducedData;
        m_textScalePercent = src.m_textScalePercent;
        m_newsAdvanceMs = src.m_newsAdvanceMs;
        m_defaultUpdatePolicy = src.m_defaultUpdatePolicy;
        m_guiUpdate = src.m_guiUpdate;
        m_dataDirectory = src.m_dataDirectory;
        m_installBase = src.m_installBase;
        m_langFolder = src.m_langFolder;
        m_checkIntervalMinutes = src.m_checkIntervalMinutes;
        m_catalogueProvider = src.m_catalogueProvider;
        m_catalogueLocation = src.m_catalogueLocation;
        m_catalogueRefreshIntervalMinutes = src.m_catalogueRefreshIntervalMinutes;
        m_artMount = src.m_artMount;
        m_artDirectory = src.m_artDirectory;
        m_packFile = src.m_packFile;
        m_bundledPackPath = src.m_bundledPackPath;
        m_contentRefreshIntervalMinutes = src.m_contentRefreshIntervalMinutes;
        m_repositories = src.m_repositories;
        m_productInstallRoots = src.m_productInstallRoots;
        m_productChannels = src.m_productChannels;
        m_productPolicies = src.m_productPolicies;
        m_keyHex = src.m_keyHex;
        m_keyValidFrom = src.m_keyValidFrom;
        m_keyValidTo = src.m_keyValidTo;
        m_keysFile = src.m_keysFile;
        m_activeStore = src.m_activeStore;
        m_storeArguments = src.m_storeArguments;
        m_downloadLimitKiB = src.m_downloadLimitKiB;
        m_uploadLimitKiB = src.m_uploadLimitKiB;
        m_parallelDownloads = src.m_parallelDownloads;
        m_allowSeeding = src.m_allowSeeding;
        m_sourceOrder = src.m_sourceOrder;
        m_contentUpdate = src.m_contentUpdate;
        m_selfUpdateEnabled = src.m_selfUpdateEnabled;
        m_selfUpdateInstallPath = src.m_selfUpdateInstallPath;
        m_selfUpdateRepository = src.m_selfUpdateRepository;
        m_selfUpdateProduct = src.m_selfUpdateProduct;
        m_selfUpdateChannel = src.m_selfUpdateChannel;
        m_selfUpdateLaunchExecutable = src.m_selfUpdateLaunchExecutable;
        m_selfUpdateHealthMinimumRunningMs = src.m_selfUpdateHealthMinimumRunningMs;
        m_selfUpdateKeepCopies = src.m_selfUpdateKeepCopies;
        m_selfUpdateLaunchCommand = src.m_selfUpdateLaunchCommand;
        m_selfUpdateLaunchOptions = src.m_selfUpdateLaunchOptions;
        m_hub = src.m_hub;
        m_plugins = src.m_plugins;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::operator==( const CLauncherSettings& other ) const
{GUCEF_TRACE;

    if ( m_repositories.size() != other.m_repositories.size() )
        return false;
    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        const PRODMAN::CUpdateRepositorySettings& a = m_repositories[ i ];
        const PRODMAN::CUpdateRepositorySettings& b = other.m_repositories[ i ];
        if ( a.id != b.id || a.type != b.type || a.source != b.source || a.share != b.share || a.mountPath != b.mountPath ||
             a.mountSettings != b.mountSettings || a.retryInitialMs != b.retryInitialMs || a.retryMaxMs != b.retryMaxMs ||
             a.refreshIntervalMs != b.refreshIntervalMs )
            return false;
    }
    return m_guiDriver == other.m_guiDriver && m_windowWidth == other.m_windowWidth && m_windowHeight == other.m_windowHeight &&
           m_fullscreen == other.m_fullscreen && m_frameCap == other.m_frameCap && m_language == other.m_language &&
           m_fallbackLanguage == other.m_fallbackLanguage && m_closeAfterLaunch == other.m_closeAfterLaunch &&
           m_reducedMotion == other.m_reducedMotion && m_reducedData == other.m_reducedData && m_textScalePercent == other.m_textScalePercent &&
           m_newsAdvanceMs == other.m_newsAdvanceMs && m_defaultUpdatePolicy == other.m_defaultUpdatePolicy && m_guiUpdate == other.m_guiUpdate &&
           m_dataDirectory == other.m_dataDirectory && m_installBase == other.m_installBase && m_langFolder == other.m_langFolder &&
           m_checkIntervalMinutes == other.m_checkIntervalMinutes && m_catalogueProvider == other.m_catalogueProvider &&
           m_catalogueLocation == other.m_catalogueLocation && m_catalogueRefreshIntervalMinutes == other.m_catalogueRefreshIntervalMinutes &&
           m_artMount == other.m_artMount && m_artDirectory == other.m_artDirectory && m_packFile == other.m_packFile &&
           m_bundledPackPath == other.m_bundledPackPath && m_contentRefreshIntervalMinutes == other.m_contentRefreshIntervalMinutes &&
           m_productInstallRoots == other.m_productInstallRoots && m_productChannels == other.m_productChannels && m_productPolicies == other.m_productPolicies &&
           m_keyHex == other.m_keyHex && m_keyValidFrom == other.m_keyValidFrom && m_keyValidTo == other.m_keyValidTo && m_keysFile == other.m_keysFile &&
           m_activeStore == other.m_activeStore && m_storeArguments == other.m_storeArguments && m_downloadLimitKiB == other.m_downloadLimitKiB && m_uploadLimitKiB == other.m_uploadLimitKiB &&
           m_parallelDownloads == other.m_parallelDownloads && m_allowSeeding == other.m_allowSeeding && m_sourceOrder == other.m_sourceOrder &&
           m_contentUpdate.trustedPackKeys == other.m_contentUpdate.trustedPackKeys && m_contentUpdate.channel == other.m_contentUpdate.channel &&
           m_contentUpdate.requiredProfile == other.m_contentUpdate.requiredProfile && m_contentUpdate.useWorkers == other.m_contentUpdate.useWorkers &&
           m_selfUpdateEnabled == other.m_selfUpdateEnabled &&
           m_selfUpdateInstallPath == other.m_selfUpdateInstallPath && m_selfUpdateRepository == other.m_selfUpdateRepository &&
           m_selfUpdateProduct == other.m_selfUpdateProduct && m_selfUpdateChannel == other.m_selfUpdateChannel &&
           m_selfUpdateLaunchExecutable == other.m_selfUpdateLaunchExecutable &&
           m_selfUpdateHealthMinimumRunningMs == other.m_selfUpdateHealthMinimumRunningMs && m_selfUpdateKeepCopies == other.m_selfUpdateKeepCopies &&
           m_selfUpdateLaunchCommand == other.m_selfUpdateLaunchCommand && m_selfUpdateLaunchOptions == other.m_selfUpdateLaunchOptions &&
           m_hub == other.m_hub && m_plugins == other.m_plugins;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::operator!=( const CLauncherSettings& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLauncherSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLauncherSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLauncherSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::LAUNCHER::CLauncherSettings";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::Load( const CORE::CDataNode& config, CORE::CString& error )
{GUCEF_TRACE;

    error.Clear();
    if ( !CheckKeys( config, CORE::CString::Empty, SectionKeys, LAUNCHER_ARRAY_COUNT( SectionKeys ), error ) )
        return false;

    const CORE::CDataNode* section = config.FindChild( SectionLauncher );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionLauncher, LauncherKeys, LAUNCHER_ARRAY_COUNT( LauncherKeys ), error ) )
            return false;
        m_guiDriver = ReadString( *section, "guiDriver", m_guiDriver );
        m_windowWidth = ReadUInt32( *section, "windowWidth", m_windowWidth );
        m_windowHeight = ReadUInt32( *section, "windowHeight", m_windowHeight );
        m_fullscreen = ReadBool( *section, "fullscreen", m_fullscreen );
        m_frameCap = ReadUInt32( *section, "frameCap", m_frameCap );
        m_language = ReadString( *section, "language", m_language );
        m_fallbackLanguage = ReadString( *section, "fallbackLanguage", m_fallbackLanguage );
        m_closeAfterLaunch = ReadBool( *section, "closeAfterLaunch", m_closeAfterLaunch );
        m_reducedMotion = ReadBool( *section, "reducedMotion", m_reducedMotion );
        m_reducedData = ReadBool( *section, "reducedData", m_reducedData );
        m_textScalePercent = ReadUInt32( *section, "textScalePercent", m_textScalePercent );
        m_newsAdvanceMs = ReadUInt32( *section, "newsAdvanceMs", m_newsAdvanceMs );
        m_defaultUpdatePolicy = ReadString( *section, "defaultUpdatePolicy", m_defaultUpdatePolicy );
        m_guiUpdate = ReadBool( *section, "guiUpdate", m_guiUpdate );
        m_dataDirectory = ReadString( *section, "dataDirectory", m_dataDirectory );
        m_installBase = ReadString( *section, "installBase", m_installBase );
        m_langFolder = ReadString( *section, "langFolder", m_langFolder );
        m_checkIntervalMinutes = ReadUInt32( *section, "checkIntervalMinutes", m_checkIntervalMinutes );
    }

    section = config.FindChild( SectionCatalogue );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionCatalogue, CatalogueKeys, LAUNCHER_ARRAY_COUNT( CatalogueKeys ), error ) )
            return false;
        m_catalogueProvider = ReadString( *section, "provider", m_catalogueProvider );
        m_catalogueLocation = ReadString( *section, "location", m_catalogueLocation );
        m_catalogueRefreshIntervalMinutes = ReadUInt32( *section, "refreshIntervalMinutes", m_catalogueRefreshIntervalMinutes );
    }

    section = config.FindChild( SectionContent );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionContent, ContentKeys, LAUNCHER_ARRAY_COUNT( ContentKeys ), error ) )
            return false;
        m_artMount = ReadString( *section, "artMount", m_artMount );
        m_artDirectory = ReadString( *section, "artDirectory", m_artDirectory );
        m_packFile = ReadString( *section, "packFile", m_packFile );
        m_bundledPackPath = ReadString( *section, "bundledPackPath", m_bundledPackPath );
        m_contentRefreshIntervalMinutes = ReadUInt32( *section, "refreshIntervalMinutes", m_contentRefreshIntervalMinutes );
    }

    section = config.FindChild( SectionRepositories );
    if ( GUCEF_NULL != section )
    {
        m_repositories.clear();
        UInt32 index = 0;
        for ( CORE::CDataNode::const_iterator i = section->ConstBegin(); i != section->ConstEnd(); ++i, ++index )
        {
            PRODMAN::CUpdateRepositorySettings repository;
            if ( !repository.LoadConfig( *(*i) ) )
            {
                error = "the repository " + CORE::ToString( index + 1 ) + " of the section Repositories cannot be read (a mount setting is not one value)";
                return false;
            }
            m_repositories.push_back( repository );
        }
    }

    section = config.FindChild( SectionProducts );
    if ( GUCEF_NULL != section )
    {
        m_productInstallRoots.clear();
        m_productChannels.clear();
        m_productPolicies.clear();
        for ( CORE::CDataNode::const_iterator i = section->ConstBegin(); i != section->ConstEnd(); ++i )
        {
            const CORE::CDataNode& product = *(*i);
            const CORE::CString& productId = product.GetName();
            if ( !IsPlainId( productId ) )
            {
                error = "the section Products has the product id \"" + productId + "\", which is not a plain id";
                return false;
            }
            if ( !CheckKeys( product, CORE::CString( SectionProducts ) + "/" + productId, ProductKeys, LAUNCHER_ARRAY_COUNT( ProductKeys ), error ) )
                return false;
            const CORE::CString root = ReadString( product, "installRoot", CORE::CString::Empty );
            const CORE::CString channel = ReadString( product, "channel", CORE::CString::Empty );
            const CORE::CString policy = ReadString( product, "updatePolicy", CORE::CString::Empty );
            if ( !root.IsNULLOrEmpty() )
                m_productInstallRoots[ productId ] = root;
            if ( !channel.IsNULLOrEmpty() )
                m_productChannels[ productId ] = channel;
            if ( !policy.IsNULLOrEmpty() )
                m_productPolicies[ productId ] = policy;
        }
    }

    section = config.FindChild( SectionTrustedKeys );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionTrustedKeys, TrustedKeysKeys, LAUNCHER_ARRAY_COUNT( TrustedKeysKeys ), error ) )
            return false;
        m_keysFile = ReadString( *section, "keysFile", m_keysFile );
        const CORE::CDataNode* keys = section->FindChild( "keys" );
        if ( GUCEF_NULL != keys )
        {
            m_keyHex.clear();
            m_keyValidFrom.clear();
            m_keyValidTo.clear();
            for ( CORE::CDataNode::const_iterator i = keys->ConstBegin(); i != keys->ConstEnd(); ++i )
            {
                const CORE::CDataNode& key = *(*i);
                if ( !CheckKeys( key, "TrustedKeys/keys", TrustedKeyKeys, LAUNCHER_ARRAY_COUNT( TrustedKeyKeys ), error ) )
                    return false;
                m_keyHex.push_back( ReadString( key, "publicKey", CORE::CString::Empty ) );
                m_keyValidFrom.push_back( key.GetAttributeValueOrChildValueByName( "validFromUtc" ).AsUInt64( 0, false ) );
                m_keyValidTo.push_back( key.GetAttributeValueOrChildValueByName( "validToUtc" ).AsUInt64( 0, false ) );
            }
        }
    }

    section = config.FindChild( SectionStores );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionStores, StoresKeys, LAUNCHER_ARRAY_COUNT( StoresKeys ), error ) )
            return false;
        m_activeStore = ReadString( *section, "active", m_activeStore );
        ReadList( *section, "arguments", m_storeArguments );
    }

    section = config.FindChild( SectionDownloads );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionDownloads, DownloadsKeys, LAUNCHER_ARRAY_COUNT( DownloadsKeys ), error ) )
            return false;
        m_downloadLimitKiB = ReadUInt32( *section, "downloadLimitKiB", m_downloadLimitKiB );
        m_uploadLimitKiB = ReadUInt32( *section, "uploadLimitKiB", m_uploadLimitKiB );
        m_parallelDownloads = ReadUInt32( *section, "parallelDownloads", m_parallelDownloads );
        m_allowSeeding = ReadBool( *section, "allowSeeding", m_allowSeeding );
        ReadList( *section, "sourceOrder", m_sourceOrder );
    }

    section = config.FindChild( SectionContentUpdate );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionContentUpdate, ContentUpdateKeys, LAUNCHER_ARRAY_COUNT( ContentUpdateKeys ), error ) )
            return false;
        if ( !m_contentUpdate.LoadConfig( *section ) )
        {
            error = "the section ContentUpdate holds a pack key that is not 64 lower case hex digits";
            return false;
        }
    }

    section = config.FindChild( SectionSelfUpdate );
    if ( GUCEF_NULL != section )
    {
        if ( !CheckKeys( *section, SectionSelfUpdate, SelfUpdateKeys, LAUNCHER_ARRAY_COUNT( SelfUpdateKeys ), error ) )
            return false;
        m_selfUpdateEnabled = ReadBool( *section, "enabled", m_selfUpdateEnabled );
        m_selfUpdateInstallPath = ReadString( *section, "installPath", m_selfUpdateInstallPath );
        m_selfUpdateRepository = ReadString( *section, "repository", m_selfUpdateRepository );
        m_selfUpdateProduct = ReadString( *section, "product", m_selfUpdateProduct );
        m_selfUpdateChannel = ReadString( *section, "channel", m_selfUpdateChannel );
        m_selfUpdateLaunchExecutable = ReadString( *section, "launchExecutable", m_selfUpdateLaunchExecutable );
        m_selfUpdateHealthMinimumRunningMs = ReadUInt32( *section, "healthMinimumRunningMs", m_selfUpdateHealthMinimumRunningMs );
        m_selfUpdateKeepCopies = ReadUInt32( *section, "keepCopies", m_selfUpdateKeepCopies );
        m_selfUpdateLaunchCommand = ReadString( *section, "launchCommand", m_selfUpdateLaunchCommand );
        ReadList( *section, "launchOptions", m_selfUpdateLaunchOptions );
    }

    section = config.FindChild( SectionHub );
    if ( GUCEF_NULL != section )
    {
        m_hub = *section;
        m_hub.SetName( SectionHub );
    }
    section = config.FindChild( SectionPlugins );
    if ( GUCEF_NULL != section )
    {
        m_plugins = *section;
        m_plugins.SetName( SectionPlugins );
    }

    return IsValid( error );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::LoadConfig( const CORE::CDataNode& merged, CORE::CString& reason )
{GUCEF_TRACE;

    CLauncherSettings loaded( *this );
    if ( !loaded.Load( merged, reason ) )
        return false;
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( !LoadConfig( domRootNode, reason ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LauncherSettings: The settings are refused: " << reason );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<LAUNCHER_ARRAY_COUNT( SectionKeys ); ++i )
        domRootNode.DelChild( SectionKeys[ i ] );

    CORE::CDataNode* node = domRootNode.AddChild( SectionLauncher, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "guiDriver", m_guiDriver );
    node->SetAttribute( "windowWidth", m_windowWidth );
    node->SetAttribute( "windowHeight", m_windowHeight );
    node->SetAttribute( "fullscreen", m_fullscreen );
    node->SetAttribute( "frameCap", m_frameCap );
    node->SetAttribute( "language", m_language );
    node->SetAttribute( "fallbackLanguage", m_fallbackLanguage );
    node->SetAttribute( "closeAfterLaunch", m_closeAfterLaunch );
    node->SetAttribute( "reducedMotion", m_reducedMotion );
    node->SetAttribute( "reducedData", m_reducedData );
    node->SetAttribute( "textScalePercent", m_textScalePercent );
    node->SetAttribute( "newsAdvanceMs", m_newsAdvanceMs );
    node->SetAttribute( "defaultUpdatePolicy", m_defaultUpdatePolicy );
    node->SetAttribute( "guiUpdate", m_guiUpdate );
    node->SetAttribute( "dataDirectory", m_dataDirectory );
    node->SetAttribute( "installBase", m_installBase );
    node->SetAttribute( "langFolder", m_langFolder );
    node->SetAttribute( "checkIntervalMinutes", m_checkIntervalMinutes );

    node = domRootNode.AddChild( SectionCatalogue, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "provider", m_catalogueProvider );
    node->SetAttribute( "location", m_catalogueLocation );
    node->SetAttribute( "refreshIntervalMinutes", m_catalogueRefreshIntervalMinutes );

    node = domRootNode.AddChild( SectionContent, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "artMount", m_artMount );
    node->SetAttribute( "artDirectory", m_artDirectory );
    node->SetAttribute( "packFile", m_packFile );
    node->SetAttribute( "bundledPackPath", m_bundledPackPath );
    node->SetAttribute( "refreshIntervalMinutes", m_contentRefreshIntervalMinutes );

    node = domRootNode.AddChild( SectionRepositories, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == node )
        return false;
    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        CORE::CDataNode* element = node->AddChild( "repository", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element || !m_repositories[ i ].Serialize( *element, settings ) )
            return false;
    }

    node = domRootNode.AddChild( SectionProducts, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    CORE::CString::StringVector productIds;
    GetProductOverrideIds( productIds );
    for ( size_t i=0; i<productIds.size(); ++i )
    {
        CORE::CDataNode* element = node->AddChild( productIds[ i ], GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element )
            return false;
        element->SetAttribute( "installRoot", GetProductInstallRoot( productIds[ i ] ) );
        element->SetAttribute( "channel", GetProductChannel( productIds[ i ] ) );
        element->SetAttribute( "updatePolicy", GetProductUpdatePolicy( productIds[ i ] ) );
    }

    node = domRootNode.AddChild( SectionTrustedKeys, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "keysFile", m_keysFile );
    CORE::CDataNode* keys = node->AddChild( "keys", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == keys )
        return false;
    for ( size_t i=0; i<m_keyHex.size(); ++i )
    {
        CORE::CDataNode* element = keys->AddChild( "key", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element )
            return false;
        element->SetAttribute( "publicKey", m_keyHex[ i ] );
        element->SetAttribute( "validFromUtc", m_keyValidFrom[ i ] );
        element->SetAttribute( "validToUtc", m_keyValidTo[ i ] );
    }

    node = domRootNode.AddChild( SectionStores, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "active", m_activeStore );
    if ( !node->SetValuesOfChildByName( "arguments", m_storeArguments ) )
        return false;

    node = domRootNode.AddChild( SectionDownloads, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "downloadLimitKiB", m_downloadLimitKiB );
    node->SetAttribute( "uploadLimitKiB", m_uploadLimitKiB );
    node->SetAttribute( "parallelDownloads", m_parallelDownloads );
    node->SetAttribute( "allowSeeding", m_allowSeeding );
    if ( !node->SetValuesOfChildByName( "sourceOrder", m_sourceOrder ) )
        return false;

    node = domRootNode.AddChild( SectionContentUpdate, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    if ( !node->SetValuesOfChildByName( "trustedPackKeys", m_contentUpdate.trustedPackKeys ) )
        return false;
    node->SetAttribute( "channel", m_contentUpdate.channel );
    node->SetAttribute( "requiredProfile", m_contentUpdate.requiredProfile );
    node->SetAttribute( "useWorkers", m_contentUpdate.useWorkers );

    node = domRootNode.AddChild( SectionSelfUpdate, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "enabled", m_selfUpdateEnabled );
    node->SetAttribute( "installPath", m_selfUpdateInstallPath );
    node->SetAttribute( "repository", m_selfUpdateRepository );
    node->SetAttribute( "product", m_selfUpdateProduct );
    node->SetAttribute( "channel", m_selfUpdateChannel );
    node->SetAttribute( "launchExecutable", m_selfUpdateLaunchExecutable );
    node->SetAttribute( "healthMinimumRunningMs", m_selfUpdateHealthMinimumRunningMs );
    node->SetAttribute( "keepCopies", m_selfUpdateKeepCopies );
    node->SetAttribute( "launchCommand", m_selfUpdateLaunchCommand );
    if ( !node->SetValuesOfChildByName( "launchOptions", m_selfUpdateLaunchOptions ) )
        return false;

    CORE::CDataNode* hub = domRootNode.AddChild( m_hub );
    if ( GUCEF_NULL == hub )
        return false;
    hub->SetName( SectionHub );
    CORE::CDataNode* plugins = domRootNode.AddChild( m_plugins );
    if ( GUCEF_NULL == plugins )
        return false;
    plugins->SetName( SectionPlugins );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::SaveConfig( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    return Serialize( root, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::MergeOverDefaults( CORE::CDataNode& base, const CORE::CDataNode& owner )
{GUCEF_TRACE;

    if ( owner.HasValue() )
        base.SetValue( owner.GetValue() );

    // the scalars of the owner win; where the defaults hold an object or an array of that name, the scalar replaces it
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = owner.AttributeBegin(); a != owner.AttributeEnd(); ++a )
    {
        base.DelChild( (*a).first );
        base.SetAttribute( (*a).first, (*a).second );
    }

    for ( CORE::CDataNode::const_iterator c = owner.ConstBegin(); c != owner.ConstEnd(); ++c )
    {
        const CORE::CDataNode& ownerChild = *(*c);
        const CORE::CString& name = ownerChild.GetName();
        if ( name.IsNULLOrEmpty() )
        {
            // an unnamed child is an element of a list: it belongs to the list as a whole
            base.AddChild( ownerChild );
            continue;
        }

        base.DelAttribute( name );
        CORE::CDataNode* baseChild = base.FindChild( name );
        if ( GUCEF_NULL == baseChild )
        {
            base.AddChild( ownerChild );
        }
        else
        if ( GUCEF_DATATYPE_OBJECT == ownerChild.GetNodeType() && GUCEF_DATATYPE_OBJECT == baseChild->GetNodeType() )
        {
            MergeOverDefaults( *baseChild, ownerChild );
        }
        else
        if ( GUCEF_DATATYPE_ARRAY == ownerChild.GetNodeType() && GUCEF_DATATYPE_ARRAY == baseChild->GetNodeType() &&
             IsArrayOfNamedElements( ownerChild ) && IsArrayOfNamedElements( *baseChild ) )
        {
            // by name: the element of the owner over the element of the defaults with its name, the other names appended
            for ( CORE::CDataNode::const_iterator e = ownerChild.ConstBegin(); e != ownerChild.ConstEnd(); ++e )
            {
                CORE::CDataNode* baseElement = FindElement( *baseChild, ElementName( *(*e) ) );
                if ( GUCEF_NULL != baseElement )
                    MergeOverDefaults( *baseElement, *(*e) );
                else
                    baseChild->AddChild( *(*e) );
            }
        }
        else
        {
            // a list of values, an array without names, or members of another kind: the owner's as a whole
            base.DelChild( name );
            base.AddChild( ownerChild );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::LoadOverDefaultsFile( const CORE::CString& defaultsPath, const CORE::CDataNode& owner, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode defaults;
    if ( !LoadJsonFile( defaultsPath, defaults, reason ) )
        return false;
    MergeOverDefaults( defaults, owner );
    return LoadConfig( defaults, reason );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::LoadFromFiles( const CORE::CString& defaultsPath, const CORE::CString& ownerPath, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CDataNode defaults;
    if ( !LoadJsonFile( defaultsPath, defaults, reason ) )
        return false;
    if ( !ownerPath.IsNULLOrEmpty() && CORE::FileExists( ownerPath ) )
    {
        CORE::CDataNode owner;
        if ( !LoadJsonFile( ownerPath, owner, reason ) )
            return false;
        MergeOverDefaults( defaults, owner );
    }
    return LoadConfig( defaults, reason );
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::ApplyCommandLine( const CLauncherCommandLine& commandLine )
{GUCEF_TRACE;

    if ( !commandLine.GetLanguage().IsNULLOrEmpty() )
        m_language = commandLine.GetLanguage();
    if ( commandLine.GetNoGuiUpdate() )
        m_guiUpdate = false;
    if ( commandLine.HasSize() )
    {
        m_windowWidth = commandLine.GetWidth();
        m_windowHeight = commandLine.GetHeight();
    }
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( m_guiDriver != "RmlUi" && m_guiDriver != "Null" )
    {
        reason = "the guiDriver \"" + m_guiDriver + "\" is not RmlUi or Null";
        return false;
    }
    if ( m_windowWidth < MinWindowWidth || m_windowWidth > MaxWindowSize || m_windowHeight < MinWindowHeight || m_windowHeight > MaxWindowSize )
    {
        reason = "the window size " + CORE::ToString( m_windowWidth ) + "x" + CORE::ToString( m_windowHeight ) + " is outside " + CORE::ToString( MinWindowWidth ) + "x" +
                 CORE::ToString( MinWindowHeight ) + " to " + CORE::ToString( MaxWindowSize ) + "x" + CORE::ToString( MaxWindowSize );
        return false;
    }
    if ( m_frameCap < MinFrameCap || m_frameCap > MaxFrameCap )
    {
        reason = "the frameCap " + CORE::ToString( m_frameCap ) + " is not in " + CORE::ToString( MinFrameCap ) + " to " + CORE::ToString( MaxFrameCap );
        return false;
    }
    if ( m_textScalePercent < MinTextScalePercent || m_textScalePercent > MaxTextScalePercent )
    {
        reason = "the textScalePercent " + CORE::ToString( m_textScalePercent ) + " is not in " + CORE::ToString( MinTextScalePercent ) + " to " + CORE::ToString( MaxTextScalePercent );
        return false;
    }
    if ( m_language.IsNULLOrEmpty() || m_fallbackLanguage.IsNULLOrEmpty() )
    {
        reason = "the language and the fallbackLanguage need a value";
        return false;
    }
    if ( !IsPolicy( m_defaultUpdatePolicy ) )
    {
        reason = "the defaultUpdatePolicy \"" + m_defaultUpdatePolicy + "\" is not manual, download-only or automatic";
        return false;
    }
    if ( m_checkIntervalMinutes < 1 || m_catalogueRefreshIntervalMinutes < 1 || m_contentRefreshIntervalMinutes < 1 )
    {
        reason = "the intervals in minutes are 1 or more";
        return false;
    }
    if ( m_catalogueProvider.IsNULLOrEmpty() )
    {
        reason = "the catalogue provider needs a value";
        return false;
    }
    if ( m_artMount.IsNULLOrEmpty() || m_packFile.IsNULLOrEmpty() )
    {
        reason = "the artMount and the packFile need a value";
        return false;
    }
    if ( m_activeStore.IsNULLOrEmpty() )
    {
        reason = "the active store needs a value (direct for none)";
        return false;
    }

    for ( TStringMap::const_iterator i = m_productPolicies.begin(); i != m_productPolicies.end(); ++i )
    {
        if ( !IsPolicy( (*i).second ) )
        {
            reason = "the updatePolicy \"" + (*i).second + "\" of the product \"" + (*i).first + "\" is not manual, download-only or automatic";
            return false;
        }
    }

    if ( m_repositories.size() > MaxRepositories )
    {
        reason = "there are more than " + CORE::ToString( MaxRepositories ) + " repositories";
        return false;
    }
    PRODMAN::TUpdateRepositorySettingsVector effective;
    GetEffectiveRepositories( effective );
    CORE::CString::StringSet ids;
    for ( size_t i=0; i<effective.size(); ++i )
    {
        CORE::CString repositoryReason;
        if ( !effective[ i ].IsValid( repositoryReason ) )
        {
            reason = "the repository \"" + effective[ i ].id + "\" is not valid: " + repositoryReason;
            return false;
        }
        if ( !ids.insert( effective[ i ].id ).second )
        {
            reason = "the repository id \"" + effective[ i ].id + "\" is used twice";
            return false;
        }
    }

    for ( size_t i=0; i<m_keyHex.size(); ++i )
    {
        CORE::CString keyId;
        if ( !PATCHER::CTrustedKeySet::ComputeKeyId( m_keyHex[ i ], keyId ) )
        {
            reason = "the trusted key " + CORE::ToString( (UInt32) i + 1 ) + " is not an Ed25519 public key of 64 hex digits";
            return false;
        }
        if ( 0 != m_keyValidTo[ i ] && m_keyValidTo[ i ] <= m_keyValidFrom[ i ] )
        {
            reason = "the trusted key " + CORE::ToString( (UInt32) i + 1 ) + " is valid until a time before it starts";
            return false;
        }
    }

    if ( m_selfUpdateEnabled && !m_selfUpdateInstallPath.IsNULLOrEmpty() )
    {
        if ( m_selfUpdateRepository.IsNULLOrEmpty() || GUCEF_NULL == FindRepository( m_selfUpdateRepository ) )
        {
            reason = "the self update of the install \"" + m_selfUpdateInstallPath + "\" names the repository \"" + m_selfUpdateRepository + "\", which is not one of the Repositories";
            return false;
        }
        if ( m_selfUpdateLaunchExecutable.IsNULLOrEmpty() )
        {
            reason = "the self update of the install \"" + m_selfUpdateInstallPath + "\" names no launchExecutable: the helper has to start the new launcher to see that it works";
            return false;
        }
        if ( m_selfUpdateKeepCopies > 100 )
        {
            reason = "the self update keeps at most 100 copies of the helper";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherSettings::GetTrustedKeys( PATCHER::CTrustedKeySet& keys, CORE::CString* reason ) const
{GUCEF_TRACE;

    keys.Clear();
    for ( size_t i=0; i<m_keyHex.size(); ++i )
    {
        if ( !keys.AddKey( m_keyHex[ i ], m_keyValidFrom[ i ], m_keyValidTo[ i ] ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the trusted key " + CORE::ToString( (UInt32) i + 1 ) + " is not an Ed25519 public key of 64 hex digits";
            return false;
        }
    }
    if ( !m_keysFile.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer content;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, m_keysFile, "rb" ) )
        {
            if ( GUCEF_NULL != reason )
                *reason = "the trusted keys file \"" + m_keysFile + "\" cannot be read through the VFS";
            return false;
        }
        CORE::CString text;
        if ( content.GetDataSize() > 0 )
            text.Set( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
        CORE::CString::StringVector lines = text.ParseElements( '\n', false );
        for ( CORE::CString::StringVector::const_iterator i = lines.begin(); i != lines.end(); ++i )
        {
            const CORE::CString line = (*i).RemoveChar( '\r' ).Trim( true ).Trim( false );
            if ( line.IsNULLOrEmpty() || line.StartsWith( "#" ) )
                continue;
            if ( !keys.AddKey( line ) )
            {
                if ( GUCEF_NULL != reason )
                    *reason = "\"" + line + "\" in the trusted keys file is not an Ed25519 public key of 64 hex digits";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::GetEffectiveRepositories( PRODMAN::TUpdateRepositorySettingsVector& repositories ) const
{GUCEF_TRACE;

    repositories = m_repositories;
    CORE::CString keyTexts;
    for ( size_t i=0; i<m_keyHex.size(); ++i )
        keyTexts += ( i > 0 ? ";" : "" ) + m_keyHex[ i ];
    if ( keyTexts.IsNULLOrEmpty() && m_keysFile.IsNULLOrEmpty() )
        return;

    for ( size_t i=0; i<repositories.size(); ++i )
    {
        PRODMAN::CUpdateRepositorySettings& repository = repositories[ i ];
        if ( !repository.type.Equals( PRODMAN::CUpdateRepositorySettings::PatcherType, false ) )
            continue;
        if ( !repository.GetMountSetting( "trustedKeys" ).IsNULLOrEmpty() || !repository.GetMountSetting( "trustedKeysFile" ).IsNULLOrEmpty() )
            continue;
        if ( !keyTexts.IsNULLOrEmpty() )
            repository.mountSettings[ "trustedKeys" ] = keyTexts;
        if ( !m_keysFile.IsNULLOrEmpty() )
            repository.mountSettings[ "trustedKeysFile" ] = m_keysFile;
    }
}

/*-------------------------------------------------------------------------*/

const PRODMAN::CUpdateRepositorySettings*
CLauncherSettings::FindRepository( const CORE::CString& id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_repositories.size(); ++i )
        if ( m_repositories[ i ].id == id )
            return &m_repositories[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::GetProductOverrideIds( CORE::CString::StringVector& productIds ) const
{GUCEF_TRACE;

    productIds.clear();
    CORE::CString::StringSet ids;
    for ( TStringMap::const_iterator i = m_productInstallRoots.begin(); i != m_productInstallRoots.end(); ++i )
        ids.insert( (*i).first );
    for ( TStringMap::const_iterator i = m_productChannels.begin(); i != m_productChannels.end(); ++i )
        ids.insert( (*i).first );
    for ( TStringMap::const_iterator i = m_productPolicies.begin(); i != m_productPolicies.end(); ++i )
        ids.insert( (*i).first );
    for ( CORE::CString::StringSet::const_iterator i = ids.begin(); i != ids.end(); ++i )
        productIds.push_back( *i );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FindIn( const GUCEF::map< CORE::CString, CORE::CString >& values, const CORE::CString& key )
{
    GUCEF::map< CORE::CString, CORE::CString >::const_iterator i = values.find( key );
    return i != values.end() ? (*i).second : CORE::CString::Empty;
}

CORE::CString CLauncherSettings::GetProductInstallRoot( const CORE::CString& productId ) const { return FindIn( m_productInstallRoots, productId ); }
CORE::CString CLauncherSettings::GetProductChannel( const CORE::CString& productId ) const { return FindIn( m_productChannels, productId ); }
CORE::CString CLauncherSettings::GetProductUpdatePolicy( const CORE::CString& productId ) const { return FindIn( m_productPolicies, productId ); }

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::SetProductOverride( const CORE::CString& productId, const CORE::CString& installRoot, const CORE::CString& channel, const CORE::CString& updatePolicy )
{GUCEF_TRACE;

    RemoveProductOverride( productId );
    if ( !installRoot.IsNULLOrEmpty() )
        m_productInstallRoots[ productId ] = installRoot;
    if ( !channel.IsNULLOrEmpty() )
        m_productChannels[ productId ] = channel;
    if ( !updatePolicy.IsNULLOrEmpty() )
        m_productPolicies[ productId ] = updatePolicy;
}

/*-------------------------------------------------------------------------*/

void
CLauncherSettings::RemoveProductOverride( const CORE::CString& productId )
{GUCEF_TRACE;

    m_productInstallRoots.erase( productId );
    m_productChannels.erase( productId );
    m_productPolicies.erase( productId );
}

/*-------------------------------------------------------------------------*/

UInt32 CLauncherSettings::GetTrustedKeyCount( void ) const { return (UInt32) m_keyHex.size(); }
const CORE::CString& CLauncherSettings::GetTrustedKeyHex( UInt32 index ) const { return index < m_keyHex.size() ? m_keyHex[ index ] : CORE::CString::Empty; }
UInt64 CLauncherSettings::GetTrustedKeyValidFromUtc( UInt32 index ) const { return index < m_keyValidFrom.size() ? m_keyValidFrom[ index ] : 0; }
UInt64 CLauncherSettings::GetTrustedKeyValidToUtc( UInt32 index ) const { return index < m_keyValidTo.size() ? m_keyValidTo[ index ] : 0; }

void
CLauncherSettings::AddTrustedKey( const CORE::CString& publicKeyHex, UInt64 validFromUtc, UInt64 validToUtc )
{GUCEF_TRACE;

    m_keyHex.push_back( publicKeyHex );
    m_keyValidFrom.push_back( validFromUtc );
    m_keyValidTo.push_back( validToUtc );
}

void
CLauncherSettings::ClearTrustedKeys( void )
{GUCEF_TRACE;

    m_keyHex.clear();
    m_keyValidFrom.clear();
    m_keyValidTo.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString CLauncherSettings::GetPackPath( void ) const { return m_artMount + "/" + m_packFile; }

const CORE::CString& CLauncherSettings::GetGuiDriver( void ) const { return m_guiDriver; }
void CLauncherSettings::SetGuiDriver( const CORE::CString& value ) { m_guiDriver = value; }
UInt32 CLauncherSettings::GetWindowWidth( void ) const { return m_windowWidth; }
UInt32 CLauncherSettings::GetWindowHeight( void ) const { return m_windowHeight; }
void CLauncherSettings::SetWindowSize( UInt32 width, UInt32 height ) { m_windowWidth = width; m_windowHeight = height; }
bool CLauncherSettings::GetFullscreen( void ) const { return m_fullscreen; }
void CLauncherSettings::SetFullscreen( bool value ) { m_fullscreen = value; }
UInt32 CLauncherSettings::GetFrameCap( void ) const { return m_frameCap; }
void CLauncherSettings::SetFrameCap( UInt32 value ) { m_frameCap = value; }
const CORE::CString& CLauncherSettings::GetLanguage( void ) const { return m_language; }
void CLauncherSettings::SetLanguage( const CORE::CString& value ) { m_language = value; }
const CORE::CString& CLauncherSettings::GetFallbackLanguage( void ) const { return m_fallbackLanguage; }
void CLauncherSettings::SetFallbackLanguage( const CORE::CString& value ) { m_fallbackLanguage = value; }
bool CLauncherSettings::GetCloseAfterLaunch( void ) const { return m_closeAfterLaunch; }
void CLauncherSettings::SetCloseAfterLaunch( bool value ) { m_closeAfterLaunch = value; }
bool CLauncherSettings::GetReducedMotion( void ) const { return m_reducedMotion; }
void CLauncherSettings::SetReducedMotion( bool value ) { m_reducedMotion = value; }
bool CLauncherSettings::GetReducedData( void ) const { return m_reducedData; }
void CLauncherSettings::SetReducedData( bool value ) { m_reducedData = value; }
UInt32 CLauncherSettings::GetTextScalePercent( void ) const { return m_textScalePercent; }
void CLauncherSettings::SetTextScalePercent( UInt32 value ) { m_textScalePercent = value; }
UInt32 CLauncherSettings::GetNewsAdvanceMs( void ) const { return m_newsAdvanceMs; }
void CLauncherSettings::SetNewsAdvanceMs( UInt32 value ) { m_newsAdvanceMs = value; }
const CORE::CString& CLauncherSettings::GetDefaultUpdatePolicy( void ) const { return m_defaultUpdatePolicy; }
void CLauncherSettings::SetDefaultUpdatePolicy( const CORE::CString& value ) { m_defaultUpdatePolicy = value; }
bool CLauncherSettings::GetGuiUpdate( void ) const { return m_guiUpdate; }
void CLauncherSettings::SetGuiUpdate( bool value ) { m_guiUpdate = value; }
const CORE::CString& CLauncherSettings::GetDataDirectory( void ) const { return m_dataDirectory; }
void CLauncherSettings::SetDataDirectory( const CORE::CString& value ) { m_dataDirectory = value; }
const CORE::CString& CLauncherSettings::GetInstallBase( void ) const { return m_installBase; }
void CLauncherSettings::SetInstallBase( const CORE::CString& value ) { m_installBase = value; }
const CORE::CString& CLauncherSettings::GetLangFolder( void ) const { return m_langFolder; }
void CLauncherSettings::SetLangFolder( const CORE::CString& value ) { m_langFolder = value; }
UInt32 CLauncherSettings::GetCheckIntervalMinutes( void ) const { return m_checkIntervalMinutes; }
void CLauncherSettings::SetCheckIntervalMinutes( UInt32 value ) { m_checkIntervalMinutes = value; }

const CORE::CString& CLauncherSettings::GetCatalogueProvider( void ) const { return m_catalogueProvider; }
void CLauncherSettings::SetCatalogueProvider( const CORE::CString& value ) { m_catalogueProvider = value; }
const CORE::CString& CLauncherSettings::GetCatalogueLocation( void ) const { return m_catalogueLocation; }
void CLauncherSettings::SetCatalogueLocation( const CORE::CString& value ) { m_catalogueLocation = value; }
UInt32 CLauncherSettings::GetCatalogueRefreshIntervalMinutes( void ) const { return m_catalogueRefreshIntervalMinutes; }
void CLauncherSettings::SetCatalogueRefreshIntervalMinutes( UInt32 value ) { m_catalogueRefreshIntervalMinutes = value; }

const CORE::CString& CLauncherSettings::GetArtMount( void ) const { return m_artMount; }
void CLauncherSettings::SetArtMount( const CORE::CString& value ) { m_artMount = value; }
const CORE::CString& CLauncherSettings::GetArtDirectory( void ) const { return m_artDirectory; }
void CLauncherSettings::SetArtDirectory( const CORE::CString& value ) { m_artDirectory = value; }
const CORE::CString& CLauncherSettings::GetPackFile( void ) const { return m_packFile; }
void CLauncherSettings::SetPackFile( const CORE::CString& value ) { m_packFile = value; }
const CORE::CString& CLauncherSettings::GetBundledPackPath( void ) const { return m_bundledPackPath; }
void CLauncherSettings::SetBundledPackPath( const CORE::CString& value ) { m_bundledPackPath = value; }
UInt32 CLauncherSettings::GetContentRefreshIntervalMinutes( void ) const { return m_contentRefreshIntervalMinutes; }
void CLauncherSettings::SetContentRefreshIntervalMinutes( UInt32 value ) { m_contentRefreshIntervalMinutes = value; }

const PRODMAN::TUpdateRepositorySettingsVector& CLauncherSettings::GetRepositories( void ) const { return m_repositories; }
void CLauncherSettings::SetRepositories( const PRODMAN::TUpdateRepositorySettingsVector& repositories ) { m_repositories = repositories; }
void CLauncherSettings::AddRepository( const PRODMAN::CUpdateRepositorySettings& repository ) { m_repositories.push_back( repository ); }

const PATCHER::CGupPackContentUpdateSettings& CLauncherSettings::GetContentUpdate( void ) const { return m_contentUpdate; }
void CLauncherSettings::SetContentUpdate( const PATCHER::CGupPackContentUpdateSettings& value ) { m_contentUpdate = value; }
const CORE::CString& CLauncherSettings::GetTrustedKeysFile( void ) const { return m_keysFile; }
void CLauncherSettings::SetTrustedKeysFile( const CORE::CString& value ) { m_keysFile = value; }

UInt32 CLauncherSettings::GetDownloadLimitKiBPerSecond( void ) const { return m_downloadLimitKiB; }
void CLauncherSettings::SetDownloadLimitKiBPerSecond( UInt32 value ) { m_downloadLimitKiB = value; }
UInt32 CLauncherSettings::GetUploadLimitKiBPerSecond( void ) const { return m_uploadLimitKiB; }
void CLauncherSettings::SetUploadLimitKiBPerSecond( UInt32 value ) { m_uploadLimitKiB = value; }
UInt32 CLauncherSettings::GetParallelDownloads( void ) const { return m_parallelDownloads; }
void CLauncherSettings::SetParallelDownloads( UInt32 value ) { m_parallelDownloads = value < 1 ? 1 : ( value > 16 ? 16 : value ); }
bool CLauncherSettings::GetAllowSeeding( void ) const { return m_allowSeeding; }
void CLauncherSettings::SetAllowSeeding( bool value ) { m_allowSeeding = value; }
const CORE::CString::StringVector& CLauncherSettings::GetSourceOrder( void ) const { return m_sourceOrder; }
void CLauncherSettings::SetSourceOrder( const CORE::CString::StringVector& value ) { m_sourceOrder = value; }
const CORE::CString& CLauncherSettings::GetActiveStore( void ) const { return m_activeStore; }
void CLauncherSettings::SetActiveStore( const CORE::CString& value ) { m_activeStore = value; }
const CORE::CString::StringVector& CLauncherSettings::GetStoreArguments( void ) const { return m_storeArguments; }
void CLauncherSettings::SetStoreArguments( const CORE::CString::StringVector& value ) { m_storeArguments = value; }

bool CLauncherSettings::GetSelfUpdateEnabled( void ) const { return m_selfUpdateEnabled; }
void CLauncherSettings::SetSelfUpdateEnabled( bool value ) { m_selfUpdateEnabled = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateInstallPath( void ) const { return m_selfUpdateInstallPath; }
void CLauncherSettings::SetSelfUpdateInstallPath( const CORE::CString& value ) { m_selfUpdateInstallPath = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateRepository( void ) const { return m_selfUpdateRepository; }
void CLauncherSettings::SetSelfUpdateRepository( const CORE::CString& value ) { m_selfUpdateRepository = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateProduct( void ) const { return m_selfUpdateProduct; }
void CLauncherSettings::SetSelfUpdateProduct( const CORE::CString& value ) { m_selfUpdateProduct = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateChannel( void ) const { return m_selfUpdateChannel; }
void CLauncherSettings::SetSelfUpdateChannel( const CORE::CString& value ) { m_selfUpdateChannel = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateLaunchExecutable( void ) const { return m_selfUpdateLaunchExecutable; }
void CLauncherSettings::SetSelfUpdateLaunchExecutable( const CORE::CString& value ) { m_selfUpdateLaunchExecutable = value; }
UInt32 CLauncherSettings::GetSelfUpdateHealthMinimumRunningMs( void ) const { return m_selfUpdateHealthMinimumRunningMs; }
void CLauncherSettings::SetSelfUpdateHealthMinimumRunningMs( UInt32 value ) { m_selfUpdateHealthMinimumRunningMs = value; }
UInt32 CLauncherSettings::GetSelfUpdateKeepCopies( void ) const { return m_selfUpdateKeepCopies; }
void CLauncherSettings::SetSelfUpdateKeepCopies( UInt32 value ) { m_selfUpdateKeepCopies = value; }
const CORE::CString& CLauncherSettings::GetSelfUpdateLaunchCommand( void ) const { return m_selfUpdateLaunchCommand; }
void CLauncherSettings::SetSelfUpdateLaunchCommand( const CORE::CString& value ) { m_selfUpdateLaunchCommand = value; }
const CORE::CString::StringVector& CLauncherSettings::GetSelfUpdateLaunchOptions( void ) const { return m_selfUpdateLaunchOptions; }
void CLauncherSettings::SetSelfUpdateLaunchOptions( const CORE::CString::StringVector& value ) { m_selfUpdateLaunchOptions = value; }

const CORE::CDataNode& CLauncherSettings::GetHubSection( void ) const { return m_hub; }
void CLauncherSettings::SetHubSection( const CORE::CDataNode& section ) { m_hub = section; m_hub.SetName( SectionHub ); }
const CORE::CDataNode& CLauncherSettings::GetPluginsSection( void ) const { return m_plugins; }
void CLauncherSettings::SetPluginsSection( const CORE::CDataNode& section ) { m_plugins = section; m_plugins.SetName( SectionPlugins ); }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
