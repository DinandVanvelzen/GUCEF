/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#define GUCEF_CORE_CPLUGINCONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#include "gucefCORE_CGloballyConfigurable.h"
#define GUCEF_CORE_CGLOBALLYCONFIGURABLE_H
#endif /* GUCEF_CORE_CGLOBALLYCONFIGURABLE_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CIPLUGINLOADLOGIC_H
#include "gucefCORE_CIPluginLoadLogic.h"
#define GUCEF_CORE_CIPLUGINLOADLOGIC_H
#endif /* GUCEF_CORE_CIPLUGINLOADLOGIC_H ? */

#ifndef GUCEF_CORE_CPLUGINGROUP_H
#include "gucefCORE_CPluginGroup.h"
#define GUCEF_CORE_CPLUGINGROUP_H
#endif /* GUCEF_CORE_CPLUGINGROUP_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Forward declarations of framework classes used here
 */
class CPluginManager;

/*-------------------------------------------------------------------------*/

/**
 *  Global framework plugin control center
 *
 *  All plugin managers derived from CPluginManager automaticly register here.
 *  By seperating the logic of loading modules from the specifics of module interfaces
 *  we can support any plugin interface as long as a plugin manager is registered capable
 *  of handling the given plugin's interface.
 */
class GUCEF_CORE_PUBLIC_CPP CPluginControl : public CTSGNotifier          ,
                                             public CGloballyConfigurable
{
    public:

    typedef CString::StringSet  TStringSet;

    static const CEvent LoadingOfAllPluginsStartedEvent;         /**< event fired when all plugins are about to be loaded into the process */
    static const CEvent LoadingOfAllPluginsFinishedEvent;        /**< event fired when all plugins have been loaded into the process */
    static const CEvent RegisteringOfAllPluginsStartedEvent;     /**< event fired when functionality for all plugins is about to be registered as usable by the process. */
    static const CEvent RegisteringOfAllPluginsFinishedEvent;    /**< event fired when functionality for all plugins has been registered as usable by the process. */
    static const CEvent PluginLoadedEvent;                       /**< event fired when the module of a given plugin has been loaded into the process */
    static const CEvent PluginUnregisterStartedEvent;            /**< event fired when a given plugin's functionality is about to be unregistered as usable by the process */
    static const CEvent PluginUnregisteredEvent;                 /**< event fired when a given plugin's functionality has been unregistered from being usable by the process */
    static const CEvent PluginUnloadStartedEvent;                /**< event fired when the module of a given plugin is about to be unloaded from the process */
    static const CEvent PluginUnloadedEvent;                     /**< event fired when the module of a given plugin has been unloaded from the process */
    static const CEvent UnregisterOfAllPluginsStartedEvent;      /**< event fired when functionality for all plugins is about to be unregistered as usable by the process. Use this to trigger factory unregistrations etc */
    static const CEvent UnloadOfAllPluginsStartedEvent;          /**< event fired when the modules of all plugins are about to be unloaded from the process */

    typedef TCloneableStringPair    TPluginLoadedEventData;
    typedef TCloneableStringPair    TPluginUnregisteredEventData;
    typedef TCloneableStringPair    TPluginUnregisterStartedEventData;
    typedef TCloneableStringPair    TPluginUnloadedEventData;
    typedef TCloneableStringPair    TPluginUnloadStartedEventData;

    static void RegisterEvents( void );

    public:

    typedef GUCEF::vector< CString > TStringVector;

    bool LoadAll( bool registerAll = true                   ,
                  bool loadOnlyIfLoadImmediatelySet = false );

    bool LoadAllPluginsOfType( const CString& pluginTypeToLoad );

    bool LoadAllPluginsOfTypeInGroup( const CString& pluginTypeToLoad ,
                                      const CString& groupName        );

    bool LoadPluginGroup( const CString& groupName );

    /**
     *  Unregisters and unloads all plugins. A plugin that refuses to be unregistered because it is in use
     *  (CIPlugin::IsModuleInUse()) stays registered and loaded and makes this fail.
     *
     *  The plugin control does this itself when the application has shut down. The objects of the application can
     *  still exist then, so at that moment a plugin in use is no failure: it stays until a later call, the one
     *  made when the global objects of the process go at the latest.
     */
    bool UnloadAll( void );

    /**
     *  Unloads the modules whose unload was put off because their plugin was still in use (CIPlugin::IsModuleInUse()),
     *  as far as the plugin is not in use any more. Called by the plugin control itself before it loads or unloads
     *  anything and when it unloads everything; call it when objects of such a plugin are released to have the module go.
     *  With force set the modules that are still in use stay loaded, are logged as errors and are forgotten: nothing
     *  outlives its code. Returns the number of modules that are still waiting.
     */
    UInt32 ProcessDeferredModuleUnloads( bool force = false );

    /** The number of modules whose unload is waiting for their plugin to be released */
    UInt32 GetDeferredModuleUnloadCount( void ) const;

    bool UnloadAllPluginsOfTypeInGroup( const CString& pluginTypeToLoad ,
                                        const CString& groupName        );

    bool UnloadAllPluginsOfType( const CString& pluginTypeToUnload );

    bool UnloadPluginGroup( const CString& groupName );

    bool UnregisterPlugin( const CString& groupName  ,
                           const CString& moduleName );

    bool UnloadPlugin( const CString& groupName  ,
                       const CString& moduleName );

    bool RegisterAll( bool registerOnlyIfLoadImmediatelySet = false );
    
    bool UnregisterAll( void );    

    void GetAvailablePluginGroups( TStringSet& groupNames ) const;

    void GetAvailablePluginsForGroup( const CString& groupName , 
                                      TStringSet& modules      ) const;

    void ClearMetaDataFromGroup( const CString& groupName );

    /**
     *  Adds a plugin to the group. A group has a plugin, named by its module file name, once: metadata that the group kept of a plugin that is
     *  not loaded is replaced, in its place in the load order, and a plugin that is loaded stays as it is.
     */
    bool AddPluginMetaData( const CIPluginMetaData& pluginMetaData ,
                            const CString& groupName               ,
                            bool loadImmediately                   ,
                            bool registerImmediately = true        );

    bool AddAllPluginsFromDir( const CString& pluginDir ,
                               const CString& groupName ,
                               bool loadImmediately     );

    /**
     *  Utility function: defines limited plugin meta data from the limited information
     *  available and then performs a trial and error load.
     *  If you have more information regarding the plugin you should use
     *      AddPluginMetaData() instead and pass that information
     */
    bool AddPluginFromDir( const CString& pluginPath ,
                           const CString& groupName  ,
                           bool loadImmediatly       );

    /**
     *  Utility function: defines limited plugin meta data from the limited information
     *  available and then performs a trial and error load.
     *  If you have more information regarding the plugin you should use
     *      AddPluginMetaData() instead and pass that information
     *  Note that the directories set as plugin dirs will be used as the directories to
     *  search. See AddPluginDir()
     */
    bool SearchForPluginInPluginDirs( const CString& pluginFileName ,
                                      const CString& groupName      ,
                                      bool loadImmediately          );

    /**
     *  Adds a plugin root dir to the dirs that will be used to load
     *  modules from if the plugin metadata does not already specify a directory to use
     *  Variables in the path are automatically resolved.
     */
    void AddPluginDir( const CString& path );

    /**
     *  Removes a plugin root dir to the dirs that will be used to load
     *  modules from if the plugin metadata does not already specify a directory to use
     *  Variables in the path are automatically resolved.
     */
    void RemovePluginDir( const CString& path );

    /**
     *  Gets a list of all supported plugin types.
     *  The types of plugins supported is determined by the types of
     *  plugin managers registered.
     */
    void GetSupportedPluginTypes( TStringVector& supportedTypes ) const;

    /**
     *  Registers the given loader with the plugin controller.
     *  Note that ownership is not assumed and the given object is assumed to be
     *  alive for the duration of its registration.
     */
    void RegisterPluginLoadLogic( CIPluginLoadLogic* pluginLoaderLogic );

    /**
     *  Unregisters the given loader with the plugin controller.
     */
    void UnregisterPluginLoadLogic( const CString& loaderLogicTypeName );

    /**
     *  Sets the default loading logic type to be used for loading modules.
     *  Note that if the plugin metadata specifies loading logic type then that
     *  type will be used instead of the default.
     */
    void SetDefaultPluginLoadLogicType( const CString& loaderLogicTypeName );

    /**
     *  Gets the default loading logic type to be used for loading modules.
     */
    CString GetDefaultPluginLoadLogicType( void ) const;

    /**
     *  Attempts to store the given tree in the file
     *  given according to the method of the codec metadata
     *
     *  @param tree the data tree you wish to store
     *  @return wheter storing the tree was successfull
     */
    virtual bool SaveConfig( CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Takes the plugin groups ("PluginGroup" nodes) and their plugins ("PluginMetaData" nodes) of the config, and
     *  loads and registers the plugins that are to be loaded at once.
     *
     *  Load order: the groups load in the order of the config, from top to bottom, and the plugins of a group in the
     *  order of the group, from top to bottom; unregistering and unloading go in the reverse order. A group with
     *  "GroupPriority" and a plugin with "PriorityInGroup" (1 and up) take that place instead: lower places load first,
     *  the place implied by the config is the position of the group in the config (1 for the first) and the position
     *  of the plugin in its group (after what the group had already, when the group was there before). Groups with the
     *  same place load by name, plugins with the same place in the order they were added. A plugin that its group knows
     *  already is not added again: it keeps its place unless it has a "PriorityInGroup".
     *
     *  Plugins that were unloaded or unregistered stay so, unless the config lists them.
     *
     *  @param treeroot pointer to the node that is to act as root of the data tree
     *  @return whether building the tree from the given file was successfull.
     */
    virtual bool LoadConfig( const CDataNode& treeroot ) GUCEF_VIRTUAL_OVERRIDE;

    /** The names of the plugin groups in the order they load */
    void GetPluginGroupsInLoadOrder( TStringVector& groupNames ) const;

    /** The module file names of the plugins of a group, registered or not, in the order they load */
    void GetPluginsInLoadOrder( const CString& groupName      ,
                                TStringVector& moduleFilenames ) const;

    bool AdjustGroupPriority( const CString& groupName , UInt32 newPriority );

    /**
     *  Called by a framework module's global singleton on construction to announce
     *  that its LinkBack interface is now available.
     *  Generic (C++ link-back) plugins that list this module name in their
     *  GetAllLinkBackModules() metadata will be safe to stay loaded while this
     *  registration is active.
     */
    bool ListModuleForLinkBack( const CString& moduleName );

    /**
     *  Called by a framework module's global singleton on destruction to announce
     *  that its LinkBack interface is about to be torn down.
     *  All generic plugins that declared a dependency on this module name via
     *  GetAllLinkBackModules() will be immediately unloaded to prevent
     *  use-after-free crashes at process exit.
     */
    bool UnlistModuleForLinkBack( const CString& moduleName );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPumpedNotify( CNotifier* notifier                 ,
                                 const CEvent& eventid               ,
                                 CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CPluginManager;

    void Register( CPluginManager* pman );

    void Unregister( CPluginManager* pman );

    private:
    friend class CCoreGlobal;

    CPluginControl( void );

    virtual ~CPluginControl() GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CString, CIPluginLoadLogic* > TPluginLoadLogicMap;
    typedef GUCEF::map< CString, TPluginGroupPtr > TStringToPluginGroupMap;
    typedef GUCEF::map< UInt32, TStringToPluginGroupMap > TPluginGroupMap;
    typedef GUCEF::set< CPluginManager* > TPluginManagerSet;    

    /** A module whose plugin was unregistered but is still in use: the module stays loaded until it is not */
    class SDeferredModuleUnload
    {
        public:

        TPluginPtr plugin;
        void* modulePtr;
        CString loaderLogicTypeName;
        CString groupName;
        CString moduleFilename;
        TVersion version;

        SDeferredModuleUnload( void )
            : plugin()
            , modulePtr( GUCEF_NULL )
            , loaderLogicTypeName()
            , groupName()
            , moduleFilename()
            , version()
        {}
    };
    typedef GUCEF::vector< SDeferredModuleUnload > TDeferredModuleUnloadVector;

    bool UnloadModule( void* modulePtr                    ,
                       const CString& loaderLogicTypeName ,
                       const CString& groupName           ,
                       const CString& moduleFilename      ,
                       const TVersion& version            ,
                       CPluginGroup* pluginGroup          );

    CPluginControl( const CPluginControl& src );

    CPluginControl& operator=( const CPluginControl& src );

    TPluginGroupPtr GetOrCreatePluginGroup( const CString& groupName, UInt32 priorityIfNotExist = GUCEF_UINT32MAX );

    /** priorityInGroup 0 places the plugin after what the group has, or where the group has it already (see LoadConfig()) */
    bool AddPluginMetaDataImpl( TPluginMetaDataStoragePtr pluginMetaData ,
                                const CString& groupName                 ,
                                bool loadImmediately                     ,
                                bool registerImmediately = true          ,
                                UInt32 priorityInGroup = 0               );

    bool LoadPlugin( TPluginMetaDataStoragePtr& pluginMetaData ,
                     CPluginGroup& pluginGroup                 ,
                     const CString& groupName                  ,
                     bool registerPlugin                       );

    bool UnloadPlugin( TPluginPtr& plugin        ,
                       CPluginGroup& pluginGroup ,
                       const CString& groupName  );

    bool RegisterPlugin( TPluginMetaDataStoragePtr& pluginMetaData ,
                         CPluginGroup& pluginGroup                 ,
                         const CString& groupName                  );

    bool UnregisterPlugin( TPluginPtr& pluginPtr     ,
                           CPluginGroup& pluginGroup ,
                           const CString& groupName  );

    /** Whether the module of the group is left as it is for now because it is in use, which is no failure then */
    bool IsKeptInUse( const CString& groupName  ,
                      const CString& moduleName ) const;

    CPluginManager* GetPluginManagerForType( const CString& pluginType );

    /** The meta data of a module of a group, of the plugin if it is loaded and else of what is known of it */
    TPluginMetaDataPtr GetMetaDataOfModule( const CString& groupName  ,
                                            const CString& moduleName ) const;

    TPluginLoadLogicMap m_pluginLoadLogicProviders;
    CString m_defaultPluginLoadLogicType;
    TPluginGroupMap m_pluginGroupsByPriority;
    TStringToPluginGroupMap m_pluginGroupsByName;
    TStringSet m_rootDirs;
    TPluginManagerSet m_pluginManagers;
    TStringSet m_listedLinkBackModules;
    TDeferredModuleUnloadVector m_deferredModuleUnloads;
    bool m_keepPluginsInUse;    /**< set while the unload that follows the application shutdown runs */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */
