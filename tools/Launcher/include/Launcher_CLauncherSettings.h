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

#ifndef LAUNCHER_LAUNCHERSETTINGS_H
#define LAUNCHER_LAUNCHERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#include "gucefPATCHER_CGupPackContentUpdateSettings.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */

#ifndef GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#include "gucefPRODMAN_CUpdateRepositorySettings.h"
#define GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATEREPOSITORYSETTINGS_H ? */

#ifndef LAUNCHER_LAUNCHERCOMMANDLINE_H
#include "Launcher_CLauncherCommandLine.h"
#define LAUNCHER_LAUNCHERCOMMANDLINE_H
#endif /* LAUNCHER_LAUNCHERCOMMANDLINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of the Launcher (PatcherLauncher design section 4): the document Launcher.json. The defaults are
 *  copied from tools/Launcher/config/Launcher_DefaultConfig.json to the place of the user on the first start; every
 *  start reads the document of the user over the defaults and merges them by member (MergeOverDefaults()), so a default
 *  that was added after the document of the user was made applies and a member of the document of the user wins.
 *
 *  Sections (every key of them is documented at its accessor; a key that is not known is refused with its name, so a typing
 *  error is found when the settings are read):
 *    Launcher      the window, the language, the behaviour: guiDriver, windowWidth, windowHeight, fullscreen, frameCap,
 *                  language, fallbackLanguage, closeAfterLaunch, reducedMotion, reducedData, textScalePercent,
 *                  newsAdvanceMs, defaultUpdatePolicy, guiUpdate, dataDirectory, installBase, langFolder,
 *                  checkIntervalMinutes. There is no setting that starts the program with the operating system.
 *    Catalogue     provider, location, refreshIntervalMinutes
 *    Content       artMount, artDirectory, packFile, bundledPackPath, refreshIntervalMinutes
 *    Repositories  a list of PRODMAN::CUpdateRepositorySettings (the same class and the same checks as the update service)
 *    Products      per product id: installRoot, channel, updatePolicy (overrides)
 *    TrustedKeys   a list of {publicKey, validFromUtc, validToUtc} and keysFile
 *    Stores        active, arguments
 *    ContentUpdate trustedPackKeys, channel, requiredProfile, useWorkers: what the guppack content update strategy of the
 *                  engine trusts (the section contentUpdate of the update service); no key trusted, no pack delta accepted
 *    SelfUpdate    enabled, installPath, repository, product, channel, launchExecutable, healthMinimumRunningMs,
 *                  keepCopies, launchCommand, launchOptions
 *    Hub, Plugins  opaque: kept as they are for the private plugins and the components that read them
 *
 *  The settings that name a directory or a file of the file system (dataDirectory, installBase, artDirectory, installRoot,
 *  installPath) hold the text as it was written, with its $VARIABLES$ (CORE::ResolveVars()): the application resolves them
 *  when it uses them, so the document written back is the document that was read.
 *
 *  Plain data with accessors; no locks. Not copied by the forms: they get the values.
 */
class CLauncherSettings : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const SectionLauncher;
    static const char* const SectionCatalogue;
    static const char* const SectionContent;
    static const char* const SectionRepositories;
    static const char* const SectionProducts;
    static const char* const SectionTrustedKeys;
    static const char* const SectionStores;
    static const char* const SectionDownloads;
    static const char* const SectionContentUpdate;
    static const char* const SectionSelfUpdate;
    static const char* const SectionHub;
    static const char* const SectionPlugins;

    static const UInt32 MinWindowWidth = 320;
    static const UInt32 MinWindowHeight = 240;
    static const UInt32 MaxWindowSize = 16384;
    static const UInt32 MinFrameCap = 5;
    static const UInt32 MaxFrameCap = 240;
    static const UInt32 MinTextScalePercent = 50;
    static const UInt32 MaxTextScalePercent = 300;
    static const UInt32 MaxRepositories = 256;

    CLauncherSettings( void );

    CLauncherSettings( const CLauncherSettings& src );

    virtual ~CLauncherSettings();

    CLauncherSettings& operator=( const CLauncherSettings& src );

    bool operator==( const CLauncherSettings& other ) const;

    bool operator!=( const CLauncherSettings& other ) const;

    // ---- loading and saving ---------------------------------------------------------------------------------------

    /**
     *  Takes the settings of a document in which the defaults and the settings of the user are merged already: a value that
     *  the document does not give keeps what it had. All or nothing: for a key that is not known, a value that is out of its
     *  range or a repository that is not valid the settings stay as they were and the reason says what to change.
     */
    bool LoadConfig( const CORE::CDataNode& merged, CORE::CString& reason );

    /** Writes the sections to the root of a document (those that are there already are replaced); the document merges again over the defaults */
    bool SaveConfig( CORE::CDataNode& root ) const;

    /**
     *  Merges the document of the user over the defaults, by member: the scalars of the owner win, objects merge
     *  recursively, arrays of elements that have a "name" or an "id" merge by that name and the other arrays and values of the
     *  owner replace the default as a whole. The result is in 'defaults'.
     */
    static void MergeOverDefaults( CORE::CDataNode& defaults, const CORE::CDataNode& owner );

    /**
     *  Reads the files of the file system (the settings are read before anything is mounted in the VFS), merges the one of
     *  the user over the defaults and takes the result. An empty or missing file of the user means the defaults alone; the
     *  file of the defaults has to be there. Needs the JSON codec (dstorepluginJSONPARSER).
     */
    bool LoadFromFiles( const CORE::CString& defaultsPath, const CORE::CString& ownerPath, CORE::CString& reason );

    /** The same with the document of the user already read (the global configuration of the configuration store) */
    bool LoadOverDefaultsFile( const CORE::CString& defaultsPath, const CORE::CDataNode& owner, CORE::CString& reason );

    /** Puts the options of the command line over the settings: --language, --no-gui-update, --size */
    void ApplyCommandLine( const CLauncherCommandLine& commandLine );

    /** Whether the settings can be used as they are: ranges, known names, valid repositories without a repeated id, a self update that names a repository that is there; the reason says what is wrong */
    bool IsValid( CORE::CString& reason ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    // ---- Launcher -------------------------------------------------------------------------------------------------

    /** "RmlUi" (a window of the platform, default) or "Null" (the software renderer, without a window) */
    const CORE::CString& GetGuiDriver( void ) const;
    void SetGuiDriver( const CORE::CString& value );
    UInt32 GetWindowWidth( void ) const;
    UInt32 GetWindowHeight( void ) const;
    void SetWindowSize( UInt32 width, UInt32 height );
    bool GetFullscreen( void ) const;
    void SetFullscreen( bool value );
    /** The frames a second a window draws at most, 5 to 240, 60 by default */
    UInt32 GetFrameCap( void ) const;
    void SetFrameCap( UInt32 value );
    /** The language of the texts ("en", "de", "pt-BR") and the one a missing text falls back to */
    const CORE::CString& GetLanguage( void ) const;
    void SetLanguage( const CORE::CString& value );
    const CORE::CString& GetFallbackLanguage( void ) const;
    void SetFallbackLanguage( const CORE::CString& value );
    /** The launcher closes itself once a product that it started runs; true by default */
    bool GetCloseAfterLaunch( void ) const;
    void SetCloseAfterLaunch( bool value );
    /** No carousel rotation and no transitions or animated art */
    bool GetReducedMotion( void ) const;
    void SetReducedMotion( bool value );
    /** The data saving mode: images of news are left out unless they have a thumbnail */
    bool GetReducedData( void ) const;
    void SetReducedData( bool value );
    /** The size of the text in percent of the standard size, 50 to 300 */
    UInt32 GetTextScalePercent( void ) const;
    void SetTextScalePercent( UInt32 value );
    /** The time a news card stays, 0 for no rotation */
    UInt32 GetNewsAdvanceMs( void ) const;
    void SetNewsAdvanceMs( UInt32 value );
    /** "manual", "download-only" or "automatic": what a new install does about newer releases */
    const CORE::CString& GetDefaultUpdatePolicy( void ) const;
    void SetDefaultUpdatePolicy( const CORE::CString& value );
    /** Whether the launcher updates itself (--no-gui-update turns it off for a run) */
    bool GetGuiUpdate( void ) const;
    void SetGuiUpdate( bool value );
    /** The directory of the file system with the registry of the installed products and the state of the launcher */
    const CORE::CString& GetDataDirectory( void ) const;
    void SetDataDirectory( const CORE::CString& value );
    /** The directory of the file system where products install by default: "<installBase>/<product id>" */
    const CORE::CString& GetInstallBase( void ) const;
    void SetInstallBase( const CORE::CString& value );
    /** The VFS folder with the translation files (one .json per language) */
    const CORE::CString& GetLangFolder( void ) const;
    void SetLangFolder( const CORE::CString& value );
    /** How often the products are checked for newer releases, in minutes */
    UInt32 GetCheckIntervalMinutes( void ) const;
    void SetCheckIntervalMinutes( UInt32 value );

    // ---- Catalogue ------------------------------------------------------------------------------------------------

    /** The id of the catalogue provider ("signed") */
    const CORE::CString& GetCatalogueProvider( void ) const;
    void SetCatalogueProvider( const CORE::CString& value );
    /** A VFS path or a URI of the signed catalogue; empty: no catalogue is set */
    const CORE::CString& GetCatalogueLocation( void ) const;
    void SetCatalogueLocation( const CORE::CString& value );
    UInt32 GetCatalogueRefreshIntervalMinutes( void ) const;
    void SetCatalogueRefreshIntervalMinutes( UInt32 value );

    // ---- Content --------------------------------------------------------------------------------------------------

    /** The VFS mount path of the art and the news pack ("art/launcher") */
    const CORE::CString& GetArtMount( void ) const;
    void SetArtMount( const CORE::CString& value );
    /** The directory of the file system that is mounted there; empty: nothing is mounted by the launcher */
    const CORE::CString& GetArtDirectory( void ) const;
    void SetArtDirectory( const CORE::CString& value );
    /** The name of the pack in the mount ("launcher-content.json") */
    const CORE::CString& GetPackFile( void ) const;
    void SetPackFile( const CORE::CString& value );
    /** The VFS path of the pack that comes with the program; empty for none */
    const CORE::CString& GetBundledPackPath( void ) const;
    void SetBundledPackPath( const CORE::CString& value );
    UInt32 GetContentRefreshIntervalMinutes( void ) const;
    void SetContentRefreshIntervalMinutes( UInt32 value );
    /** The VFS path of the pack: the art mount and the pack file */
    CORE::CString GetPackPath( void ) const;

    // ---- Repositories ---------------------------------------------------------------------------------------------

    const PRODMAN::TUpdateRepositorySettingsVector& GetRepositories( void ) const;
    void SetRepositories( const PRODMAN::TUpdateRepositorySettingsVector& repositories );
    void AddRepository( const PRODMAN::CUpdateRepositorySettings& repository );
    /** The repository with the id; NULL when there is none */
    const PRODMAN::CUpdateRepositorySettings* FindRepository( const CORE::CString& id ) const;
    /**
     *  The repositories as they are mounted: a repository of the type "patcher" that names no trusted keys of its own gets
     *  the keys of the section TrustedKeys (the key texts of the list, joined with ';', and the keys file), so the keys of the
     *  launcher are given in one place. The validity period of a key is not part of the mount setting.
     */
    void GetEffectiveRepositories( PRODMAN::TUpdateRepositorySettingsVector& repositories ) const;

    // ---- Products -------------------------------------------------------------------------------------------------

    /** The ids of the products that have an override, in the order of the ids */
    void GetProductOverrideIds( CORE::CString::StringVector& productIds ) const;
    /** The directory of the file system the product installs in instead of "<installBase>/<id>"; empty for none */
    CORE::CString GetProductInstallRoot( const CORE::CString& productId ) const;
    /** The channel to install; empty for the default channel of the product */
    CORE::CString GetProductChannel( const CORE::CString& productId ) const;
    /** The update policy of the product; empty for the default one */
    CORE::CString GetProductUpdatePolicy( const CORE::CString& productId ) const;
    void SetProductOverride( const CORE::CString& productId, const CORE::CString& installRoot, const CORE::CString& channel, const CORE::CString& updatePolicy );
    void RemoveProductOverride( const CORE::CString& productId );

    // ---- TrustedKeys ----------------------------------------------------------------------------------------------

    UInt32 GetTrustedKeyCount( void ) const;
    const CORE::CString& GetTrustedKeyHex( UInt32 index ) const;
    UInt64 GetTrustedKeyValidFromUtc( UInt32 index ) const;
    UInt64 GetTrustedKeyValidToUtc( UInt32 index ) const;
    void AddTrustedKey( const CORE::CString& publicKeyHex, UInt64 validFromUtc, UInt64 validToUtc );
    void ClearTrustedKeys( void );
    /** The VFS path of a file with one public key of 64 hex digits per line ('#' starts a comment); empty for none */
    const CORE::CString& GetTrustedKeysFile( void ) const;
    void SetTrustedKeysFile( const CORE::CString& value );
    /**
     *  The keys of the list and of the keys file (read through the VFS) as the set the catalogue, the pack and the releases
     *  are verified with. False with the reason for a key that is not 64 hex digits, or a file that cannot be read
     */
    bool GetTrustedKeys( PATCHER::CTrustedKeySet& keys, CORE::CString* reason = GUCEF_NULL ) const;

    // ---- Stores ---------------------------------------------------------------------------------------------------

    /** The store the program runs under: "direct" or the id of a store integration (what the store plugin registered) */
    const CORE::CString& GetActiveStore( void ) const;
    void SetActiveStore( const CORE::CString& value );
    /** The arguments of the program as the store started it, for the detection of the store (PRODMAN::CStoreInstallContext) */
    const CORE::CString::StringVector& GetStoreArguments( void ) const;
    void SetStoreArguments( const CORE::CString::StringVector& value );

    // ---- Downloads ------------------------------------------------------------------------------------------------

    /** The limit of the download rate in KiB a second, 0 for none */
    UInt32 GetDownloadLimitKiBPerSecond( void ) const;
    void SetDownloadLimitKiBPerSecond( UInt32 value );
    /** The limit of the upload rate in KiB a second, 0 for none; only used when seeding is allowed */
    UInt32 GetUploadLimitKiBPerSecond( void ) const;
    void SetUploadLimitKiBPerSecond( UInt32 value );
    /** How many files are transferred side by side, 1 to 16 (default 4) */
    UInt32 GetParallelDownloads( void ) const;
    void SetParallelDownloads( UInt32 value );
    /** Whether downloaded content may be shared with others (a source that seeds: none exists yet) */
    bool GetAllowSeeding( void ) const;
    void SetAllowSeeding( bool value );
    /** The order the sources are asked in, by the id of the repository */
    const CORE::CString::StringVector& GetSourceOrder( void ) const;
    void SetSourceOrder( const CORE::CString::StringVector& value );

    // ---- ContentUpdate --------------------------------------------------------------------------------------------

    /** The pack keys, channel and profile that the guppack strategy accepts packs and deltas under; no key: a pack is fetched whole */
    const PATCHER::CGupPackContentUpdateSettings& GetContentUpdate( void ) const;
    void SetContentUpdate( const PATCHER::CGupPackContentUpdateSettings& value );

    // ---- SelfUpdate -----------------------------------------------------------------------------------------------

    bool GetSelfUpdateEnabled( void ) const;
    void SetSelfUpdateEnabled( bool value );
    /** The directory of the file system the launcher is installed in (<installPath>/current is the release that runs); empty: not an installed launcher, no self update */
    const CORE::CString& GetSelfUpdateInstallPath( void ) const;
    void SetSelfUpdateInstallPath( const CORE::CString& value );
    /** The id of the repository above the release of the launcher is read from */
    const CORE::CString& GetSelfUpdateRepository( void ) const;
    void SetSelfUpdateRepository( const CORE::CString& value );
    /** The product and the channel of the release of the launcher; empty: those of the repository */
    const CORE::CString& GetSelfUpdateProduct( void ) const;
    void SetSelfUpdateProduct( const CORE::CString& value );
    const CORE::CString& GetSelfUpdateChannel( void ) const;
    void SetSelfUpdateChannel( const CORE::CString& value );
    /** The program of a release, relative to <installPath>/current (the helper starts it when the release is switched) */
    const CORE::CString& GetSelfUpdateLaunchExecutable( void ) const;
    void SetSelfUpdateLaunchExecutable( const CORE::CString& value );
    /** How long the new launcher has to run without a break before the update counts as healthy */
    UInt32 GetSelfUpdateHealthMinimumRunningMs( void ) const;
    void SetSelfUpdateHealthMinimumRunningMs( UInt32 value );
    UInt32 GetSelfUpdateKeepCopies( void ) const;
    void SetSelfUpdateKeepCopies( UInt32 value );
    /** How the helper is started: empty for the default of the platform, "none" to start it directly */
    const CORE::CString& GetSelfUpdateLaunchCommand( void ) const;
    void SetSelfUpdateLaunchCommand( const CORE::CString& value );
    const CORE::CString::StringVector& GetSelfUpdateLaunchOptions( void ) const;
    void SetSelfUpdateLaunchOptions( const CORE::CString::StringVector& value );

    // ---- Hub and Plugins ------------------------------------------------------------------------------------------

    /** The section Hub as it was read: the components that use it read it; empty when there is none */
    const CORE::CDataNode& GetHubSection( void ) const;
    void SetHubSection( const CORE::CDataNode& section );
    /** The section Plugins: the options of the plugins by plugin name, as they were read */
    const CORE::CDataNode& GetPluginsSection( void ) const;
    void SetPluginsSection( const CORE::CDataNode& section );

    private:

    bool Load( const CORE::CDataNode& merged, CORE::CString& reason );

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;
    typedef GUCEF::vector< UInt64 > TUInt64Vector;

    // Launcher
    CORE::CString m_guiDriver;
    UInt32 m_windowWidth;
    UInt32 m_windowHeight;
    bool m_fullscreen;
    UInt32 m_frameCap;
    CORE::CString m_language;
    CORE::CString m_fallbackLanguage;
    bool m_closeAfterLaunch;
    bool m_reducedMotion;
    bool m_reducedData;
    UInt32 m_textScalePercent;
    UInt32 m_newsAdvanceMs;
    CORE::CString m_defaultUpdatePolicy;
    bool m_guiUpdate;
    CORE::CString m_dataDirectory;
    CORE::CString m_installBase;
    CORE::CString m_langFolder;
    UInt32 m_checkIntervalMinutes;
    // Catalogue
    CORE::CString m_catalogueProvider;
    CORE::CString m_catalogueLocation;
    UInt32 m_catalogueRefreshIntervalMinutes;
    // Content
    CORE::CString m_artMount;
    CORE::CString m_artDirectory;
    CORE::CString m_packFile;
    CORE::CString m_bundledPackPath;
    UInt32 m_contentRefreshIntervalMinutes;
    // Repositories and Products
    PRODMAN::TUpdateRepositorySettingsVector m_repositories;
    TStringMap m_productInstallRoots;
    TStringMap m_productChannels;
    TStringMap m_productPolicies;
    // TrustedKeys
    CORE::CString::StringVector m_keyHex;
    TUInt64Vector m_keyValidFrom;
    TUInt64Vector m_keyValidTo;
    CORE::CString m_keysFile;
    // Stores
    CORE::CString m_activeStore;
    CORE::CString::StringVector m_storeArguments;
    // Downloads
    UInt32 m_downloadLimitKiB;
    UInt32 m_uploadLimitKiB;
    UInt32 m_parallelDownloads;
    bool m_allowSeeding;
    CORE::CString::StringVector m_sourceOrder;
    // ContentUpdate
    PATCHER::CGupPackContentUpdateSettings m_contentUpdate;
    // SelfUpdate
    bool m_selfUpdateEnabled;
    CORE::CString m_selfUpdateInstallPath;
    CORE::CString m_selfUpdateRepository;
    CORE::CString m_selfUpdateProduct;
    CORE::CString m_selfUpdateChannel;
    CORE::CString m_selfUpdateLaunchExecutable;
    UInt32 m_selfUpdateHealthMinimumRunningMs;
    UInt32 m_selfUpdateKeepCopies;
    CORE::CString m_selfUpdateLaunchCommand;
    CORE::CString::StringVector m_selfUpdateLaunchOptions;
    // Hub and Plugins
    CORE::CDataNode m_hub;
    CORE::CDataNode m_plugins;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_LAUNCHERSETTINGS_H ? */
