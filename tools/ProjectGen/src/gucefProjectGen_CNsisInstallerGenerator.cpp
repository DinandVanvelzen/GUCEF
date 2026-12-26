/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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


#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#include "gucefProjectGen_CNsisInstallerGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL TYPES & HELPERS                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::set< CORE::CString >                        TNameSet;
typedef GUCEF::vector< CORE::CString >                     TNameVector;
typedef GUCEF::map< CORE::CString, TNameSet >              TNameToSetMap;
typedef GUCEF::map< CORE::CString, CORE::CString >         TNameToStringMap;
typedef GUCEF::map< CORE::CString, const TDependencyProject* > TUsedRootMap;

/*-------------------------------------------------------------------------*/

class CShortcutDef
{
    public:

    CORE::CString m_moduleName;
    CORE::CString m_displayName;

    CShortcutDef( void )
        : m_moduleName()
        , m_displayName()
    {
    }
};

class CConfigDirDef
{
    public:

    CORE::CString m_moduleName;
    CORE::CString m_relDir;

    CConfigDirDef( void )
        : m_moduleName()
        , m_relDir()
    {
    }
};

class CPluginInfo
{
    public:

    CORE::CString m_moduleName;
    CORE::CString m_componentId;
    CORE::CString m_description;
    TNameSet m_crossDeps;            // other selectable plugins in this group that this plugin requires
    TNameSet m_exclusiveModules;     // this plugin + any helper shared libs not in core or crossDeps

    CPluginInfo( void )
        : m_moduleName()
        , m_componentId()
        , m_description()
        , m_crossDeps()
        , m_exclusiveModules()
    {
    }
};

class CExtraFileDef
{
    public:

    CORE::CString m_srcPath;
    CORE::CString m_destRelPath;

    CExtraFileDef( void )
        : m_srcPath()
        , m_destRelPath()
    {
    }
};

class COptionalPackDef
{
    public:

    CORE::CString m_cmakeVar;
    CORE::CString m_destRelDir;
    CORE::CString m_destFileName;

    COptionalPackDef( void )
        : m_cmakeVar()
        , m_destRelDir()
        , m_destFileName()
    {
    }
};

typedef GUCEF::vector< CShortcutDef >      TShortcutVector;
typedef GUCEF::vector< CConfigDirDef >     TConfigDirVector;
typedef GUCEF::vector< CPluginInfo >       TPluginInfoVector;
typedef GUCEF::vector< CExtraFileDef >     TExtraFileVector;
typedef GUCEF::vector< COptionalPackDef >  TOptionalPackVector;

class CPluginIniMeta
{
    public:

    CORE::CString m_pluginType;
    CORE::CString m_description;
    CORE::CString m_param;
    CORE::CString m_loadFailAllowed;
    CORE::CString m_groupName;

    CPluginIniMeta( void )
        : m_pluginType( "GucefGenericPlugin" )
        , m_description()
        , m_param()
        , m_loadFailAllowed( "true" )
        , m_groupName()
    {
    }
};

typedef GUCEF::map< CORE::CString, CPluginIniMeta > TPluginIniMetaMap;

class CGroupDef
{
    public:

    CORE::CString m_id;
    CORE::CString m_safeId;
    CORE::CString m_displayName;
    CORE::CString m_description;
    TNameVector m_exeModules;
    bool m_defaultSelected;
    bool m_expanded;
    CORE::CString m_installSubDir;
    TShortcutVector m_shortcuts;
    TConfigDirVector m_configDirs;
    bool m_includeModuleDataDirs;
    TExtraFileVector m_extraFiles;
    TOptionalPackVector m_optionalPacks;
    CORE::CString m_installScript;
    CORE::CString m_uninstallScript;
    CORE::CString m_serviceName;

    // Resolved dependency graph
    TNameSet m_coreModules;
    TNameSet m_foldedOptionalModules;
    TNameSet m_excludedBaseModules;
    TPluginInfoVector m_selectablePlugins;

    CGroupDef( void )
        : m_id()
        , m_safeId()
        , m_displayName()
        , m_description()
        , m_exeModules()
        , m_defaultSelected( true )
        , m_expanded( true )
        , m_installSubDir()
        , m_shortcuts()
        , m_configDirs()
        , m_includeModuleDataDirs( true )
        , m_extraFiles()
        , m_optionalPacks()
        , m_installScript()
        , m_uninstallScript()
        , m_serviceName()
        , m_coreModules()
        , m_foldedOptionalModules()
        , m_excludedBaseModules()
        , m_selectablePlugins()
    {
    }
};

typedef GUCEF::vector< CGroupDef > TGroupDefVector;

class CInstallerDef
{
    public:

    CORE::CString m_id;
    CORE::CString m_safeId;
    CORE::CString m_displayName;
    CORE::CString m_vendor;
    CORE::CString m_contact;
    CORE::CString m_description;
    CORE::CString m_version;
    CORE::CString m_installDir;
    CORE::CString m_registryKey;
    CORE::CString m_platform;
    CORE::CString m_iconFile;
    CORE::CString m_extraDefinesNsh;
    CORE::CString m_extraInstallNsh;
    CORE::CString m_extraUninstallNsh;
    GUCEF::map< CORE::CString, TNameVector > m_bundledCompanions;
    TGroupDefVector m_groups;

    // Additive (plugin-addon) installer fields (active when m_isAddon == true)
    bool m_isAddon;
    CORE::CString m_baseRegistryKey;
    CORE::CString m_baseVendor;
    CORE::CString m_baseDisplayName;
    CORE::CString m_baseInstallDir;
    CORE::CString m_baseInstallSubDir;
    TNameVector m_baseModules;
    TNameVector m_baseMarkerFiles;
    CORE::CString m_additiveTarget;
    TNameVector m_targetIniFiles;
    CORE::CString m_pluginGroupName;
    CORE::CString m_pluginGroupPriority;
    bool m_defaultAutoLoad;
    TPluginIniMetaMap m_pluginIniMeta;
    TNameSet m_baseCoreModules;

    CInstallerDef( void )
        : m_id()
        , m_safeId()
        , m_displayName()
        , m_vendor()
        , m_contact()
        , m_description()
        , m_version()
        , m_installDir()
        , m_registryKey()
        , m_platform()
        , m_iconFile()
        , m_extraDefinesNsh()
        , m_extraInstallNsh()
        , m_extraUninstallNsh()
        , m_bundledCompanions()
        , m_groups()
        , m_isAddon( false )
        , m_baseRegistryKey()
        , m_baseVendor()
        , m_baseDisplayName()
        , m_baseInstallDir()
        , m_baseInstallSubDir()
        , m_baseModules()
        , m_baseMarkerFiles()
        , m_additiveTarget()
        , m_targetIniFiles()
        , m_pluginGroupName()
        , m_pluginGroupPriority()
        , m_defaultAutoLoad( true )
        , m_pluginIniMeta()
        , m_baseCoreModules()
    {
    }
};

/*-------------------------------------------------------------------------*/

static TNameVector
ParseCsvList( const CORE::CString& text )
{GUCEF_TRACE;

    TNameVector result;
    CORE::CString normalized = text.ReplaceChar( ';', ',' );
    TStringVector parts = normalized.ParseElements( ',', false );
    TStringVector::const_iterator i = parts.begin();
    while ( i != parts.end() )
    {
        CORE::CString item = (*i).Trim( true ).Trim( false );
        if ( !item.IsNULLOrEmpty() )
            result.push_back( item );
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
PsSingleQuoteEscape( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceSubstr( "'", "''" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
SanitizeIdentifier( const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString result;
    for ( UInt32 i = 0; i < name.Length(); ++i )
    {
        char c = (char) name[ i ];
        bool isAlnum = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' );
        result += ( isAlnum || c == '_' ) ? c : '_';
    }
    if ( result.IsNULLOrEmpty() )
        result = "component";
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
CMakeEscape( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceSubstr( "\\", "\\\\" )
               .ReplaceSubstr( "\"", "\\\"" )
               .ReplaceSubstr( "\r\n", "\\n" )
               .ReplaceSubstr( "\n", "\\n" );
}

/*-------------------------------------------------------------------------*/

// CPack writes component DISPLAY_NAME and DESCRIPTION unescaped into CPackConfig.cmake and NSIS MUI_DESCRIPTION_TEXT.
static CORE::CString
CPackDescriptionEscape( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceSubstr( "\\", "\\\\" )
               .ReplaceSubstr( "\"", "'" )
               .ReplaceSubstr( "\r\n", " " )
               .ReplaceSubstr( "\n", " " );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JsonEscape( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceSubstr( "\\", "\\\\" )
               .ReplaceSubstr( "\"", "\\\"" )
               .ReplaceSubstr( "\r", "\\r" )
               .ReplaceSubstr( "\n", "\\n" )
               .ReplaceSubstr( "\t", "\\t" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
NsisEscapeString( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ReplaceSubstr( "$", "$$" )
               .ReplaceSubstr( "\"", "$\\\"" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ExtractFileName( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString norm = path.ReplaceChar( '\\', '/' );
    Int32 slash = norm.HasChar( '/', false );
    if ( slash >= 0 )
        return norm.CutChars( (UInt32) ( slash + 1 ), true );
    return norm;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinSubDir( const CORE::CString& base, const CORE::CString& sub )
{GUCEF_TRACE;

    if ( base.IsNULLOrEmpty() || base == "." )
        return sub;
    if ( sub.IsNULLOrEmpty() || sub == "." )
        return base;
    return base + "/" + sub;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ResolveCMakePath( const CProjectInfo& projectInfo   ,
                  const CORE::CString& installerDir ,
                  const CORE::CString& absPath      ,
                  TUsedRootMap& usedRoots           )
{GUCEF_TRACE;

    const TDependencyProject* dependencyProject = projectInfo.FindDependencyProjectForDir( absPath );
    if ( GUCEF_NULL != dependencyProject )
    {
        usedRoots[ dependencyProject->rootVariable ] = dependencyProject;
        CORE::CString rest = CORE::GetRelativePathToOtherPathRoot( dependencyProject->rootDir, absPath, false ).ReplaceChar( '\\', '/' );
        if ( rest.IsNULLOrEmpty() || rest == "." )
            return "${" + dependencyProject->rootVariable + "}";
        return "${" + dependencyProject->rootVariable + "}/" + rest;
    }

    CORE::CString rel = CORE::GetRelativePathToOtherPathRoot( installerDir, absPath, false ).ReplaceChar( '\\', '/' );
    if ( rel.IsNULLOrEmpty() || rel == "." )
        return "${CMAKE_CURRENT_SOURCE_DIR}";
    return "${CMAKE_CURRENT_SOURCE_DIR}/" + rel;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetModuleDescription( const CModuleInfoEntryPtr& entry ,
                      const CORE::CString& platform    )
{GUCEF_TRACE;

    if ( entry.IsNULL() )
        return CORE::CString::Empty;

    CModuleInfoPtr info = entry->FindModuleInfoForPlatform( platform, false );
    if ( !info.IsNULL() && !info->metadata.descriptionHeadline.IsNULLOrEmpty() )
        return info->metadata.descriptionHeadline;

    info = entry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms, false );
    if ( !info.IsNULL() && !info->metadata.descriptionHeadline.IsNULLOrEmpty() )
        return info->metadata.descriptionHeadline;

    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetModuleSemVerShort( const CModuleInfoEntryPtr& entry ,
                      const CORE::CString& platform    )
{GUCEF_TRACE;

    if ( entry.IsNULL() )
        return CORE::CString::Empty;

    CORE::CVersion semver;
    bool found = false;
    CModuleInfoPtr info = entry->FindModuleInfoForPlatform( platform, false );
    if ( !info.IsNULL() && info->metadata.HasSemVer() )
    {
        semver = info->metadata.GetSemVer();
        found = !semver.IsAllZero();
    }
    if ( !found )
    {
        info = entry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms, false );
        if ( !info.IsNULL() && info->metadata.HasSemVer() )
        {
            semver = info->metadata.GetSemVer();
            found = !semver.IsAllZero();
        }
    }
    if ( !found )
        return CORE::CString::Empty;

    return CORE::ToString( semver.GetMajor() ) + "." +
           CORE::ToString( semver.GetMinor() ) + "." +
           CORE::ToString( semver.GetPatch() );
}

/*-------------------------------------------------------------------------*/

static bool
IsInstallableBinaryType( TModuleType moduleType )
{GUCEF_TRACE;

    return MODULETYPE_EXECUTABLE == moduleType || MODULETYPE_SHARED_LIBRARY == moduleType;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetModuleBinaryFileName( const CModuleInfoEntryPtr& entry ,
                         const CORE::CString& platform    )
{GUCEF_TRACE;

    TModuleType moduleType = entry->GetModuleType( platform );
    CORE::CString targetName = entry->GetModuleTargetName( platform, true );
    if ( MODULETYPE_EXECUTABLE == moduleType )
        return targetName + ".exe";
    if ( MODULETYPE_SHARED_LIBRARY == moduleType )
        return targetName + ".dll";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

static void
CollectRequiredClosure( const CProjectInfo& projectInfo   ,
                        const TNameSet& seedModules       ,
                        const CORE::CString& platform     ,
                        TNameSet& outRequiredModules      ,
                        TNameSet& outOptionalRuntimeDeps  )
{GUCEF_TRACE;

    CORE::CString::StringVector queue;
    size_t queueIndex = 0;
    TNameSet visited;

    TNameSet::const_iterator s = seedModules.begin();
    while ( s != seedModules.end() )
    {
        if ( visited.insert( (*s) ).second )
            queue.push_back( (*s) );
        ++s;
    }

    while ( queueIndex < queue.size() )
    {
        const CORE::CString currentName = queue[ queueIndex++ ];

        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( currentName, platform );
        if ( entry.IsNULL() )
            entry = projectInfo.GetModuleInfoEntry( currentName );
        if ( entry.IsNULL() )
            continue;

        TModuleType moduleType = entry->GetModuleType( platform );
        if ( MODULETYPE_UNDEFINED == moduleType || MODULETYPE_UNKNOWN == moduleType )
            continue;

        outRequiredModules.insert( entry->GetConsensusName() );

        // 1. Build-time dependencies
        TStringSet buildDeps;
        entry->GetModuleDependencyNames( platform, buildDeps );
        TStringSet::const_iterator d = buildDeps.begin();
        while ( d != buildDeps.end() )
        {
            CModuleInfoEntryPtr depEntry = projectInfo.GetModuleInfoEntry( (*d), platform );
            if ( depEntry.IsNULL() )
                depEntry = projectInfo.GetModuleInfoEntry( (*d) );
            if ( !depEntry.IsNULL() )
            {
                TModuleType depType = depEntry->GetModuleType( platform );
                if ( MODULETYPE_EXECUTABLE == depType || MODULETYPE_SHARED_LIBRARY == depType || MODULETYPE_STATIC_LIBRARY == depType )
                {
                    CORE::CString depName = depEntry->GetConsensusName();
                    if ( visited.insert( depName ).second )
                        queue.push_back( depName );
                }
            }
            ++d;
        }

        // 2. Linker dependencies (may include modules not repeated in <Dependencies>)
        TStringSet linkerDeps;
        entry->GetModuleLinkerDependencyNames( platform, linkerDeps );
        d = linkerDeps.begin();
        while ( d != linkerDeps.end() )
        {
            CModuleInfoEntryPtr depEntry = projectInfo.GetModuleInfoEntry( (*d), platform );
            if ( depEntry.IsNULL() )
                depEntry = projectInfo.GetModuleInfoEntry( (*d) );
            if ( !depEntry.IsNULL() )
            {
                TModuleType depType = depEntry->GetModuleType( platform );
                if ( MODULETYPE_EXECUTABLE == depType || MODULETYPE_SHARED_LIBRARY == depType || MODULETYPE_STATIC_LIBRARY == depType )
                {
                    CORE::CString depName = depEntry->GetConsensusName();
                    if ( visited.insert( depName ).second )
                        queue.push_back( depName );
                }
            }
            ++d;
        }

        // 3. Runtime dependencies: non-optional are required; optional are collected as selectable plugins
        TStringSet runtimeDeps;
        TStringSet optionalRuntimeDeps;
        entry->GetModuleRuntimeDependencyNames( platform, runtimeDeps );
        entry->GetModuleOptionalRuntimeDependencyNames( platform, optionalRuntimeDeps );

        d = runtimeDeps.begin();
        while ( d != runtimeDeps.end() )
        {
            const CORE::CString& depName = (*d);
            CModuleInfoEntryPtr depEntry = projectInfo.GetModuleInfoEntry( depName, platform );
            if ( !depEntry.IsNULL() && !depEntry->IsBroken() )
            {
                CORE::CString canonicalName = depEntry->GetConsensusName();
                if ( optionalRuntimeDeps.find( depName ) != optionalRuntimeDeps.end() )
                {
                    outOptionalRuntimeDeps.insert( canonicalName );
                }
                else
                {
                    if ( visited.insert( canonicalName ).second )
                        queue.push_back( canonicalName );
                }
            }
            ++d;
        }
    }
}

/*-------------------------------------------------------------------------*/

static bool
ResolveGroupGraph( const CProjectInfo& projectInfo                                    ,
                   const CORE::CString& platform                                      ,
                   const GUCEF::map< CORE::CString, TNameVector >& bundledCompanions  ,
                   CGroupDef& group                                                   )
{GUCEF_TRACE;

    TNameSet seedModules;
    TNameVector::const_iterator m = group.m_exeModules.begin();
    while ( m != group.m_exeModules.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m), platform );
        if ( entry.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: group '" + group.m_id +
                "' references module '" + (*m) + "' which was not found for platform '" + platform + "'" );
            return false;
        }
        seedModules.insert( entry->GetConsensusName() );
        ++m;
    }

    TNameSet candidateOptional;
    CollectRequiredClosure( projectInfo, seedModules, platform, group.m_coreModules, candidateOptional );

    // Identify companion plugins bundled with a primary selectable plugin in this group
    TNameSet bundledCompanionNames;
    GUCEF::map< CORE::CString, TNameVector >::const_iterator bIt = bundledCompanions.begin();
    while ( bIt != bundledCompanions.end() )
    {
        const CORE::CString& primaryName = (*bIt).first;
        if ( candidateOptional.find( primaryName ) != candidateOptional.end() &&
             group.m_coreModules.find( primaryName ) == group.m_coreModules.end() )
        {
            const TNameVector& companions = (*bIt).second;
            for ( size_t ci = 0; ci < companions.size(); ++ci )
            {
                if ( candidateOptional.find( companions[ ci ] ) != candidateOptional.end() &&
                     group.m_coreModules.find( companions[ ci ] ) == group.m_coreModules.end() )
                {
                    bundledCompanionNames.insert( companions[ ci ] );
                }
            }
        }
        ++bIt;
    }

    // Partition candidate optional plugins into folded-into-core vs genuinely selectable
    TNameSet selectableNames;
    TNameSet::const_iterator opt = candidateOptional.begin();
    while ( opt != candidateOptional.end() )
    {
        const CORE::CString& pluginName = (*opt);
        if ( bundledCompanionNames.find( pluginName ) != bundledCompanionNames.end() )
        {
            ++opt;
            continue;
        }
        if ( group.m_coreModules.find( pluginName ) != group.m_coreModules.end() )
        {
            group.m_foldedOptionalModules.insert( pluginName );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: optional runtime dependency '" + pluginName +
                "' of group '" + group.m_id + "' is also required via build/link or non-optional runtime dependencies; bundling in " +
                group.m_safeId + "_core" );
        }
        else
        {
            selectableNames.insert( pluginName );
        }
        ++opt;
    }

    // Compute each selectable plugin's full required closure (including bundled companions)
    TNameToSetMap pluginClosures;
    TNameSet::const_iterator sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        TNameSet pluginSeed;
        pluginSeed.insert( pluginName );
        GUCEF::map< CORE::CString, TNameVector >::const_iterator bc = bundledCompanions.find( pluginName );
        if ( bc != bundledCompanions.end() )
        {
            const TNameVector& companions = (*bc).second;
            for ( size_t ci = 0; ci < companions.size(); ++ci )
            {
                if ( bundledCompanionNames.find( companions[ ci ] ) != bundledCompanionNames.end() )
                    pluginSeed.insert( companions[ ci ] );
            }
        }
        TNameSet pluginReq;
        TNameSet pluginOpt;
        CollectRequiredClosure( projectInfo, pluginSeed, platform, pluginReq, pluginOpt );
        pluginClosures[ pluginName ] = pluginReq;
        ++sp;
    }

    // Build CPluginInfo entries with cross-plugin deps and exclusive module sets
    sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        const TNameSet& closure = pluginClosures[ pluginName ];
        CModuleInfoEntryPtr pluginEntry = projectInfo.GetModuleInfoEntry( pluginName, platform );

        CPluginInfo pInfo;
        pInfo.m_moduleName = pluginName;
        pInfo.m_componentId = group.m_safeId + "_plugin_" + SanitizeIdentifier( pluginName );
        pInfo.m_description = GetModuleDescription( pluginEntry, platform );

        // Detect cross-plugin dependencies: any other selectable plugin Q inside closure[P]
        TNameSet coveredByCrossDeps;
        TNameSet::const_iterator q = selectableNames.begin();
        while ( q != selectableNames.end() )
        {
            const CORE::CString& otherName = (*q);
            if ( otherName != pluginName && closure.find( otherName ) != closure.end() )
            {
                pInfo.m_crossDeps.insert( otherName );
                const TNameSet& otherClosure = pluginClosures[ otherName ];
                coveredByCrossDeps.insert( otherClosure.begin(), otherClosure.end() );
            }
            ++q;
        }

        // Exclusive modules = closure[P] - core - coveredByCrossDeps (always includes P itself)
        pInfo.m_exclusiveModules.insert( pluginName );
        TNameSet::const_iterator cm = closure.begin();
        while ( cm != closure.end() )
        {
            if ( group.m_coreModules.find( (*cm) ) == group.m_coreModules.end() &&
                 coveredByCrossDeps.find( (*cm) ) == coveredByCrossDeps.end() )
            {
                pInfo.m_exclusiveModules.insert( (*cm) );
            }
            ++cm;
        }

        group.m_selectablePlugins.push_back( pInfo );
        ++sp;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ResolveAddonGroupGraph( const CProjectInfo& projectInfo                                   ,
                        const CInstallerDef& installer                                    ,
                        CGroupDef& group                                                  )
{GUCEF_TRACE;

    const CORE::CString& platform = installer.m_platform;
    const TNameSet& baseCore = installer.m_baseCoreModules;

    TNameSet seedModules;
    TNameVector::const_iterator m = group.m_exeModules.begin();
    while ( m != group.m_exeModules.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m), platform );
        if ( entry.IsNULL() )
            entry = projectInfo.GetModuleInfoEntry( (*m) );
        if ( entry.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: addon group '" << group.m_id <<
                "' references module '" << (*m) << "' which was not found for platform '" << platform << "'" );
            return false;
        }
        seedModules.insert( entry->GetConsensusName() );
        ++m;
    }

    // Identify companion plugins bundled with a primary selectable plugin
    TNameSet bundledCompanionNames;
    GUCEF::map< CORE::CString, TNameVector >::const_iterator bIt = installer.m_bundledCompanions.begin();
    while ( bIt != installer.m_bundledCompanions.end() )
    {
        const CORE::CString& primaryName = (*bIt).first;
        if ( seedModules.find( primaryName ) != seedModules.end() )
        {
            const TNameVector& companions = (*bIt).second;
            for ( size_t ci = 0; ci < companions.size(); ++ci )
            {
                if ( seedModules.find( companions[ ci ] ) != seedModules.end() )
                    bundledCompanionNames.insert( companions[ ci ] );
            }
        }
        ++bIt;
    }

    TNameSet selectableNames;
    TNameSet::const_iterator s = seedModules.begin();
    while ( s != seedModules.end() )
    {
        if ( bundledCompanionNames.find( (*s) ) == bundledCompanionNames.end() )
            selectableNames.insert( (*s) );
        ++s;
    }

    // Compute each addon plugin's full required closure (including bundled companions)
    TNameToSetMap pluginClosures;
    TNameSet::const_iterator sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        TNameSet pluginSeed;
        pluginSeed.insert( pluginName );
        GUCEF::map< CORE::CString, TNameVector >::const_iterator bc = installer.m_bundledCompanions.find( pluginName );
        if ( bc != installer.m_bundledCompanions.end() )
        {
            const TNameVector& companions = (*bc).second;
            for ( size_t ci = 0; ci < companions.size(); ++ci )
            {
                if ( bundledCompanionNames.find( companions[ ci ] ) != bundledCompanionNames.end() )
                    pluginSeed.insert( companions[ ci ] );
            }
        }
        TNameSet pluginReq;
        TNameSet pluginOpt;
        CollectRequiredClosure( projectInfo, pluginSeed, platform, pluginReq, pluginOpt );
        pluginClosures[ pluginName ] = pluginReq;
        ++sp;
    }

    // Track non-base helper modules referenced by more than one independent selectable plugin
    GUCEF::map< CORE::CString, UInt32 > helperRefCount;
    sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        const TNameSet& closure = pluginClosures[ pluginName ];
        TNameSet::const_iterator cm = closure.begin();
        while ( cm != closure.end() )
        {
            if ( baseCore.find( (*cm) ) != baseCore.end() )
            {
                group.m_excludedBaseModules.insert( (*cm) );
            }
            else if ( selectableNames.find( (*cm) ) == selectableNames.end() &&
                      bundledCompanionNames.find( (*cm) ) == bundledCompanionNames.end() )
            {
                helperRefCount[ (*cm) ] += 1;
            }
            ++cm;
        }
        ++sp;
    }

    // Build CPluginInfo entries with cross-plugin deps and exclusive module sets (minus base product core)
    sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        const TNameSet& closure = pluginClosures[ pluginName ];
        CModuleInfoEntryPtr pluginEntry = projectInfo.GetModuleInfoEntry( pluginName, platform );
        if ( pluginEntry.IsNULL() )
            pluginEntry = projectInfo.GetModuleInfoEntry( pluginName );

        CPluginInfo pInfo;
        pInfo.m_moduleName = pluginName;
        pInfo.m_componentId = group.m_safeId + "_plugin_" + SanitizeIdentifier( pluginName );
        TPluginIniMetaMap::const_iterator metaIt = installer.m_pluginIniMeta.find( pluginName );
        if ( metaIt != installer.m_pluginIniMeta.end() && !metaIt->second.m_description.IsNULLOrEmpty() )
            pInfo.m_description = metaIt->second.m_description;
        else
            pInfo.m_description = GetModuleDescription( pluginEntry, platform );

        TNameSet coveredByCrossDeps;
        TNameSet::const_iterator q = selectableNames.begin();
        while ( q != selectableNames.end() )
        {
            const CORE::CString& otherName = (*q);
            if ( otherName != pluginName && closure.find( otherName ) != closure.end() )
            {
                pInfo.m_crossDeps.insert( otherName );
                const TNameSet& otherClosure = pluginClosures[ otherName ];
                coveredByCrossDeps.insert( otherClosure.begin(), otherClosure.end() );
            }
            ++q;
        }

        // Always include the plugin itself unless it is already part of baseCore
        if ( baseCore.find( pluginName ) == baseCore.end() )
            pInfo.m_exclusiveModules.insert( pluginName );

        TNameSet::const_iterator cm = closure.begin();
        while ( cm != closure.end() )
        {
            const CORE::CString& modName = (*cm);
            if ( baseCore.find( modName ) != baseCore.end() ||
                 coveredByCrossDeps.find( modName ) != coveredByCrossDeps.end() )
            {
                ++cm;
                continue;
            }

            GUCEF::map< CORE::CString, UInt32 >::const_iterator rc = helperRefCount.find( modName );
            if ( rc != helperRefCount.end() && rc->second > 1 )
            {
                group.m_coreModules.insert( modName );
            }
            else
            {
                pInfo.m_exclusiveModules.insert( modName );
            }
            ++cm;
        }

        group.m_selectablePlugins.push_back( pInfo );
        ++sp;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateAddonHooksNsh( const CInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString nsh;
    nsh += "; Generated by ProjectGenerator (nsis) for additive installer '" + installer.m_id + "'.\n";
    nsh += "; Do not edit: regenerate from ProjectGenerator.ini.\n\n";

    CORE::CString baseVendor = NsisEscapeString( installer.m_baseVendor );
    CORE::CString baseKey = NsisEscapeString( installer.m_baseRegistryKey );
    CORE::CString baseDisplay = NsisEscapeString( installer.m_baseDisplayName );

    nsh += "Function GUCEF_AddonStripUninstallExe\n";
    nsh += "  Exch $R0\n";
    nsh += "  Push $R1\n";
    nsh += "  Push $R2\n";
    nsh += "  StrCpy $R1 $R0 1 0\n";
    nsh += "  StrCmp $R1 \"$\\\"\" 0 +2\n";
    nsh += "    StrCpy $R0 $R0 \"\" 1\n";
    nsh += "  StrCpy $R1 $R0 1 -1\n";
    nsh += "  StrCmp $R1 \"$\\\"\" 0 +2\n";
    nsh += "    StrCpy $R0 $R0 -1\n";
    nsh += "  ; Walk backwards to the last backslash to drop \\Uninstall*.exe\n";
    nsh += "  StrLen $R2 $R0\n";
    nsh += "  ${DoWhile} $R2 > 0\n";
    nsh += "    IntOp $R2 $R2 - 1\n";
    nsh += "    StrCpy $R1 $R0 1 $R2\n";
    nsh += "    ${If} $R1 == \"\\\"\n";
    nsh += "      StrCpy $R0 $R0 $R2\n";
    nsh += "      ${ExitDo}\n";
    nsh += "    ${EndIf}\n";
    nsh += "  ${Loop}\n";
    nsh += "  Pop $R2\n";
    nsh += "  Pop $R1\n";
    nsh += "  Exch $R0\n";
    nsh += "FunctionEnd\n\n";

    nsh += "Function GUCEF_AddonProbeHostInView\n";
    nsh += "  ; Outputs candidate host directory on top of stack (empty if not found)\n";
    nsh += "  ReadRegStr $R0 HKLM \"Software\\" + baseVendor + "\\" + baseKey + "\" \"\"\n";
    nsh += "  ${If} $R0 != \"\"\n";
    nsh += "    IfFileExists \"$R0\\*.*\" done_probe\n";
    nsh += "  ${EndIf}\n";
    nsh += "  ReadRegStr $R0 HKCU \"Software\\" + baseVendor + "\\" + baseKey + "\" \"\"\n";
    nsh += "  ${If} $R0 != \"\"\n";
    nsh += "    IfFileExists \"$R0\\*.*\" done_probe\n";
    nsh += "  ${EndIf}\n";
    nsh += "  ReadRegStr $R0 HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + baseKey + "\" \"InstallLocation\"\n";
    nsh += "  ${If} $R0 != \"\"\n";
    nsh += "    IfFileExists \"$R0\\*.*\" done_probe\n";
    nsh += "  ${EndIf}\n";
    nsh += "  ReadRegStr $R0 HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + baseKey + "\" \"UninstallString\"\n";
    nsh += "  ${If} $R0 != \"\"\n";
    nsh += "    Push $R0\n";
    nsh += "    Call GUCEF_AddonStripUninstallExe\n";
    nsh += "    Pop $R0\n";
    nsh += "    ${If} $R0 != \"\"\n";
    nsh += "      IfFileExists \"$R0\\*.*\" done_probe\n";
    nsh += "    ${EndIf}\n";
    nsh += "  ${EndIf}\n";
    nsh += "  StrCpy $R0 \"\"\n";
    nsh += "  done_probe:\n";
    nsh += "  Push $R0\n";
    nsh += "FunctionEnd\n\n";

    nsh += "Function GUCEF_AddonDetectHostDir\n";
    nsh += "  StrCmp \"$IS_DEFAULT_INSTALLDIR\" \"1\" 0 done_detect\n";
    nsh += "  Push $R0\n";
    nsh += "  SetRegView 64\n";
    nsh += "  Call GUCEF_AddonProbeHostInView\n";
    nsh += "  Pop $R0\n";
    nsh += "  ${If} $R0 == \"\"\n";
    nsh += "    SetRegView 32\n";
    nsh += "    Call GUCEF_AddonProbeHostInView\n";
    nsh += "    Pop $R0\n";
    nsh += "  ${EndIf}\n";
    nsh += "  SetRegView 32\n";
    nsh += "  ${If} $R0 != \"\"\n";
    nsh += "    StrCpy $INSTDIR \"$R0\"\n";
    nsh += "    StrCpy $IS_DEFAULT_INSTALLDIR 0\n";
    nsh += "  ${EndIf}\n";
    nsh += "  Pop $R0\n";
    nsh += "  done_detect:\n";
    nsh += "FunctionEnd\n\n";

    nsh += "Function GUCEF_AddonValidateHostDir\n";
    if ( !installer.m_baseMarkerFiles.empty() )
    {
        for ( size_t i = 0; i < installer.m_baseMarkerFiles.size(); ++i )
        {
            CORE::CString marker = NsisEscapeString( installer.m_baseMarkerFiles[ i ].ReplaceChar( '/', '\\' ) );
            nsh += "  IfFileExists \"$INSTDIR\\" + marker + "\" host_valid\n";
        }
        nsh += "  MessageBox MB_YESNO|MB_ICONEXCLAMATION \"" + baseDisplay +
               " was not detected in:$\\n$\\n$INSTDIR$\\n$\\nDo you want to install these plugins here anyway?\" /SD IDNO IDYES host_valid\n";
        nsh += "  Abort\n";
        nsh += "  host_valid:\n";
    }
    nsh += "FunctionEnd\n";

    return nsh;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateAddonIniUpdaterPs1( const CProjectInfo& projectInfo  ,
                            const CInstallerDef& installer   )
{GUCEF_TRACE;

    CORE::CString ps;
    ps += "# Generated by ProjectGenerator (nsis) for additive installer '" + installer.m_id + "'.\n";
    ps += "# Do not edit: regenerate from ProjectGenerator.ini.\n";
    ps += "param(\n";
    ps += "    [Parameter(Mandatory = $true)]\n";
    ps += "    [ValidateSet('Install', 'Uninstall')]\n";
    ps += "    [string]$Action,\n";
    ps += "    [Parameter(Mandatory = $true)]\n";
    ps += "    [string]$InstallDir,\n";
    ps += "    [string]$AutoLoad = 'true',\n";
    ps += "    [string]$Plugins = ''\n";
    ps += ")\n\n";
    ps += "Set-StrictMode -Version 2.0\n";
    ps += "$ErrorActionPreference = 'Stop'\n\n";
    ps += "$AddonId = '" + PsSingleQuoteEscape( installer.m_id ) + "'\n";
    ps += "$DefaultGroupName = '" + PsSingleQuoteEscape( installer.m_pluginGroupName ) + "'\n";
    ps += "$GroupPriority = '" + PsSingleQuoteEscape( installer.m_pluginGroupPriority ) + "'\n";
    ps += "$BeginMarker = \"; >>> BEGIN GUCEF_ADDON:$AddonId >>>\"\n";
    ps += "$EndMarker   = \"; <<< END GUCEF_ADDON:$AddonId <<<\"\n\n";

    ps += "$TargetIniFiles = @(\n";
    for ( size_t i = 0; i < installer.m_targetIniFiles.size(); ++i )
    {
        CORE::CString iniRel = installer.m_targetIniFiles[ i ].ReplaceChar( '/', '\\' );
        ps += "    '" + PsSingleQuoteEscape( iniRel ) + "'";
        if ( i + 1 < installer.m_targetIniFiles.size() )
            ps += ",";
        ps += "\n";
    }
    ps += ")\n\n";

    ps += "$PluginCatalog = @(\n";
    bool firstPlugin = true;
    TGroupDefVector::const_iterator g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() )
    {
        TPluginInfoVector::const_iterator p = g->m_selectablePlugins.begin();
        while ( p != g->m_selectablePlugins.end() )
        {
            if ( !firstPlugin )
                ps += ",\n";
            firstPlugin = false;

            TPluginIniMetaMap::const_iterator mIt = installer.m_pluginIniMeta.find( p->m_moduleName );
            CORE::CString pType = ( mIt != installer.m_pluginIniMeta.end() && !mIt->second.m_pluginType.IsNULLOrEmpty() )
                                  ? mIt->second.m_pluginType : CORE::CString( "GucefGenericPlugin" );
            CORE::CString pLoadFail = ( mIt != installer.m_pluginIniMeta.end() && !mIt->second.m_loadFailAllowed.IsNULLOrEmpty() )
                                      ? mIt->second.m_loadFailAllowed : CORE::CString( "true" );
            CORE::CString pParam = ( mIt != installer.m_pluginIniMeta.end() ) ? mIt->second.m_param : CORE::CString::Empty;
            CORE::CString pGroup = ( mIt != installer.m_pluginIniMeta.end() && !mIt->second.m_groupName.IsNULLOrEmpty() )
                                   ? mIt->second.m_groupName : installer.m_pluginGroupName;
            CORE::CString pDesc = p->m_description;
            if ( pDesc.IsNULLOrEmpty() )
                pDesc = "Addon plugin " + p->m_moduleName;
            pDesc = pDesc.ReplaceSubstr( "\r\n", " " ).ReplaceSubstr( "\n", " " ).ReplaceSubstr( "\"", "'" );

            CORE::CString altName = p->m_moduleName + "_d";
            CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( p->m_moduleName, installer.m_platform );
            if ( entry.IsNULL() )
                entry = projectInfo.GetModuleInfoEntry( p->m_moduleName );
            CORE::CString fileName = p->m_moduleName;
            if ( !entry.IsNULL() )
            {
                CORE::CString targetName = entry->GetModuleTargetName( installer.m_platform, true );
                if ( !targetName.IsNULLOrEmpty() )
                {
                    fileName = targetName;
                    altName = targetName + "_d";
                }
            }

            ps += "    @{ Name = '" + PsSingleQuoteEscape( p->m_moduleName ) +
                  "'; Filename = '" + PsSingleQuoteEscape( fileName ) +
                  "'; AltFilename = '" + PsSingleQuoteEscape( altName ) +
                  "'; Type = '" + PsSingleQuoteEscape( pType ) +
                  "'; Description = '" + PsSingleQuoteEscape( pDesc ) +
                  "'; LoadFailAllowed = '" + PsSingleQuoteEscape( pLoadFail ) +
                  "'; Param = '" + PsSingleQuoteEscape( pParam ) +
                  "'; GroupName = '" + PsSingleQuoteEscape( pGroup ) + "' }";
            ++p;
        }
        ++g;
    }
    ps += "\n)\n\n";

    ps += "function Strip-AddonBlock([string]$Text, [string]$Begin, [string]$End) {\n";
    ps += "    $lines = $Text -split \"`r?`n\"\n";
    ps += "    $out = New-Object System.Collections.Generic.List[string]\n";
    ps += "    $inBlock = $false\n";
    ps += "    foreach ($line in $lines) {\n";
    ps += "        $trimmed = $line.Trim()\n";
    ps += "        if ($trimmed -eq $Begin) {\n";
    ps += "            $inBlock = $true\n";
    ps += "            continue\n";
    ps += "        }\n";
    ps += "        if ($inBlock) {\n";
    ps += "            if ($trimmed -eq $End) {\n";
    ps += "                $inBlock = $false\n";
    ps += "            }\n";
    ps += "            continue\n";
    ps += "        }\n";
    ps += "        $out.Add($line)\n";
    ps += "    }\n";
    ps += "    while ($out.Count -gt 0 -and $out[$out.Count - 1].Trim() -eq '') {\n";
    ps += "        $out.RemoveAt($out.Count - 1)\n";
    ps += "    }\n";
    ps += "    return ($out -join \"`r`n\")\n";
    ps += "}\n\n";

    ps += "$utf8NoBom = New-Object System.Text.UTF8Encoding($false)\n";
    ps += "$autoLoadVal = if ($AutoLoad -match '^(1|true|yes)$') { 'true' } else { 'false' }\n";
    ps += "$selectedSet = @{}\n";
    ps += "if ($Plugins -ne '') {\n";
    ps += "    foreach ($p in ($Plugins -split '[,;]')) {\n";
    ps += "        $pn = $p.Trim()\n";
    ps += "        if ($pn -ne '') { $selectedSet[$pn] = $true }\n";
    ps += "    }\n";
    ps += "}\n\n";

    ps += "$selectedEntries = @()\n";
    ps += "foreach ($entry in $PluginCatalog) {\n";
    ps += "    if ($selectedSet.ContainsKey($entry.Name)) {\n";
    ps += "        $selectedEntries += $entry\n";
    ps += "    }\n";
    ps += "}\n\n";

    ps += "foreach ($relIni in $TargetIniFiles) {\n";
    ps += "    $iniPath = Join-Path $InstallDir $relIni\n";
    ps += "    $iniParent = Split-Path -Parent $iniPath\n";
    ps += "    $exists = Test-Path -LiteralPath $iniPath\n";
    ps += "    if ($Action -eq 'Uninstall') {\n";
    ps += "        if (-not $exists) {\n";
    ps += "            Write-Host \"[GUCEF Addon] INI not found, skipping uninstall cleanup: $iniPath\"\n";
    ps += "            continue\n";
    ps += "        }\n";
    ps += "        $orig = [System.IO.File]::ReadAllText($iniPath)\n";
    ps += "        $cleaned = Strip-AddonBlock $orig $BeginMarker $EndMarker\n";
    ps += "        if ($cleaned -ne '') { $cleaned += \"`r`n\" }\n";
    ps += "        [System.IO.File]::WriteAllText($iniPath, $cleaned, $utf8NoBom)\n";
    ps += "        Write-Host \"[GUCEF Addon] Removed $AddonId block from $iniPath\"\n";
    ps += "        continue\n";
    ps += "    }\n\n";

    ps += "    if (-not $exists -and -not (Test-Path -LiteralPath $iniParent)) {\n";
    ps += "        Write-Warning \"[GUCEF Addon] Target INI directory does not exist, skipping: $iniPath\"\n";
    ps += "        continue\n";
    ps += "    }\n\n";

    ps += "    $baseText = ''\n";
    ps += "    if ($exists) {\n";
    ps += "        $orig = [System.IO.File]::ReadAllText($iniPath)\n";
    ps += "        $baseText = Strip-AddonBlock $orig $BeginMarker $EndMarker\n";
    ps += "    }\n\n";

    ps += "    if ($selectedEntries.Count -eq 0) {\n";
    ps += "        if ($exists) {\n";
    ps += "            $outText = $baseText\n";
    ps += "            if ($outText -ne '') { $outText += \"`r`n\" }\n";
    ps += "            [System.IO.File]::WriteAllText($iniPath, $outText, $utf8NoBom)\n";
    ps += "        }\n";
    ps += "        Write-Host \"[GUCEF Addon] No plugins selected for $AddonId; cleared block in $iniPath\"\n";
    ps += "        continue\n";
    ps += "    }\n\n";

    ps += "    $blockLines = New-Object System.Collections.Generic.List[string]\n";
    ps += "    $blockLines.Add($BeginMarker)\n";
    ps += "    $groupOrder = New-Object System.Collections.Generic.List[string]\n";
    ps += "    $grouped = @{}\n";
    ps += "    foreach ($entry in $selectedEntries) {\n";
    ps += "        $gn = if ($entry.GroupName -ne '') { $entry.GroupName } else { $DefaultGroupName }\n";
    ps += "        if (-not $grouped.ContainsKey($gn)) {\n";
    ps += "            $grouped[$gn] = New-Object System.Collections.Generic.List[hashtable]\n";
    ps += "            $groupOrder.Add($gn)\n";
    ps += "        }\n";
    ps += "        $grouped[$gn].Add($entry)\n";
    ps += "    }\n\n";

    ps += "    foreach ($gn in $groupOrder) {\n";
    ps += "        $blockLines.Add('[Bootstrap\\PluginGroup]')\n";
    ps += "        $blockLines.Add('\"GroupName\"=\"' + $gn + '\"')\n";
    ps += "        $blockLines.Add('\"LoadImmediately\"=\"' + $autoLoadVal + '\"')\n";
    ps += "        $blockLines.Add('\"GroupPriority\"=\"' + $GroupPriority + '\"')\n";
    ps += "        foreach ($entry in $grouped[$gn]) {\n";
    ps += "            $blockLines.Add('')\n";
    ps += "            $blockLines.Add('[Bootstrap\\PluginGroup\\PluginMetaData]')\n";
    ps += "            $blockLines.Add('\"Description\"=\"' + $entry.Description + '\"')\n";
    ps += "            $blockLines.Add('\"Path\"=\"$MODULEDIR$\"')\n";
    ps += "            $blockLines.Add('\"Filename\"=\"' + $entry.Filename + '\"')\n";
    ps += "            $blockLines.Add('\"AltFilename\"=\"' + $entry.AltFilename + '\"')\n";
    ps += "            $blockLines.Add('\"Type\"=\"' + $entry.Type + '\"')\n";
    ps += "            $blockLines.Add('\"LoadFailAllowed\"=\"' + $entry.LoadFailAllowed + '\"')\n";
    ps += "            if ($entry.Param -ne '') {\n";
    ps += "                $blockLines.Add('\"Param\"=\"' + $entry.Param + '\"')\n";
    ps += "            }\n";
    ps += "        }\n";
    ps += "        $blockLines.Add('')\n";
    ps += "    }\n";
    ps += "    $blockLines.Add($EndMarker)\n\n";

    ps += "    $blockText = ($blockLines -join \"`r`n\") + \"`r`n\"\n";
    ps += "    if ($baseText -ne '') {\n";
    ps += "        $finalText = $baseText + \"`r`n`r`n\" + $blockText\n";
    ps += "    } else {\n";
    ps += "        $finalText = $blockText\n";
    ps += "    }\n";
    ps += "    [System.IO.File]::WriteAllText($iniPath, $finalText, $utf8NoBom)\n";
    ps += "    Write-Host \"[GUCEF Addon] Updated $iniPath with $($selectedEntries.Count) plugin(s) (LoadImmediately=$autoLoadVal)\"\n";
    ps += "}\n";

    return ps;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateNshDefines( const CInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";

    if ( !installer.m_extraDefinesNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.m_extraDefinesNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra defines from " + ExtractFileName( installer.m_extraDefinesNsh ) + " ----\n";
            content += extra;
            if ( content.Length() == 0 || content[ content.Length() - 1 ] != '\n' )
                content += "\n";
        }
    }
    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateNshInstall( const CProjectInfo& projectInfo ,
                    const CInstallerDef& installer  )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    // Include here (in addition to installer-defines.nsh) because CPack 4.2 overwrites CPACK_NSIS_DEFINES internally
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";
    if ( installer.m_platform == KnownPlatforms::Win64 )
    {
        content += "  ${IfNot} ${RunningX64}\n";
        content += "    MessageBox MB_OK|MB_ICONSTOP \"" + NsisEscapeString( installer.m_displayName ) + " requires 64-bit Windows.\" /SD IDOK\n";
        content += "    SetErrorLevel 3\n";
        content += "    Abort\n";
        content += "  ${EndIf}\n";
        // Remove any stale 64-bit Uninstall shadow key and restore 32-bit view so CPack's
        // registry entries stay in one hive instead of splitting across WOW6432Node and HKLM64.
        content += "  SetRegView 64\n";
        content += "  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + NsisEscapeString( installer.m_registryKey ) + "\"\n";
        content += "  SetRegView 32\n";
    }

    // Conditional Start Menu shortcuts (only for executables actually installed)
    TGroupDefVector::const_iterator g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() )
    {
        const CGroupDef& group = (*g);
        CORE::CString subDirBack = group.m_installSubDir.ReplaceChar( '/', '\\' );
        CORE::CString binPath = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\bin" ) : ( "$INSTDIR\\" + subDirBack + "\\bin" );

        TShortcutVector::const_iterator sc = group.m_shortcuts.begin();
        while ( sc != group.m_shortcuts.end() )
        {
            CModuleInfoEntryPtr scEntry = projectInfo.GetModuleInfoEntry( sc->m_moduleName, installer.m_platform );
            CORE::CString exeFile = !scEntry.IsNULL() ? GetModuleBinaryFileName( scEntry, installer.m_platform ) : ( sc->m_moduleName + ".exe" );
            if ( exeFile.IsNULLOrEmpty() )
                exeFile = sc->m_moduleName + ".exe";
            CORE::CString exePath = binPath + "\\" + exeFile;
            CORE::CString label = "skip_shortcut_" + group.m_safeId + "_" + SanitizeIdentifier( sc->m_moduleName );
            content += "\n";
            content += "  IfFileExists \"" + exePath + "\" 0 " + label + "\n";
            content += "    CreateDirectory \"$SMPROGRAMS\\$STARTMENU_FOLDER\"\n";
            content += "    SetOutPath \"" + binPath + "\"\n";
            content += "    CreateShortCut \"$SMPROGRAMS\\$STARTMENU_FOLDER\\" + NsisEscapeString( sc->m_displayName ) + ".lnk\" \"" + exePath + "\"\n";
            content += "  " + label + ":\n";
            ++sc;
        }

        if ( !group.m_installScript.IsNULLOrEmpty() )
        {
            CORE::CString scriptFile = ExtractFileName( group.m_installScript );
            CORE::CString groupInstDir = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR" ) : ( "$INSTDIR\\" + subDirBack );
            CORE::CString scriptPath = groupInstDir + "\\scripts\\" + scriptFile;
            CORE::CString skipLabel = "skip_install_script_" + group.m_safeId;

            content += "\n";
            content += "  IfFileExists \"" + scriptPath + "\" 0 " + skipLabel + "\n";
            content += "    StrCpy $R2 \"\"\n";
            if ( !group.m_serviceName.IsNULLOrEmpty() )
            {
                content += "    ReadRegStr $R3 HKLM \"SYSTEM\\CurrentControlSet\\Services\\" + NsisEscapeString( group.m_serviceName ) + "\" \"ImagePath\"\n";
                content += "    ${If} $R3 != \"\"\n";
                content += "      StrCpy $R2 \" -Upgrade\"\n";
                content += "    ${EndIf}\n";
            }
            content += "    DetailPrint \"Configuring " + NsisEscapeString( group.m_displayName ) + "\"\n";
            content += "    ${DisableX64FSRedirection}\n";
            content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + scriptPath + "\" -InstallDir \"" + groupInstDir + "\"$R2'\n";
            content += "    Pop $R4\n";
            content += "    ${EnableX64FSRedirection}\n";
            content += "    ${If} $R4 != \"0\"\n";
            content += "      MessageBox MB_OK|MB_ICONSTOP \"Failed to configure " + NsisEscapeString( group.m_displayName ) + " (exit code $R4).\" /SD IDOK\n";
            content += "      SetErrorLevel 2\n";
            content += "      Abort\n";
            content += "    ${EndIf}\n";
            content += "  " + skipLabel + ":\n";
        }
        ++g;
    }

    if ( installer.m_isAddon && !installer.m_targetIniFiles.empty() )
    {
        CORE::CString baseSubBack = installer.m_baseInstallSubDir.ReplaceChar( '/', '\\' );
        CORE::CString scriptsDir = baseSubBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\scripts" ) : ( "$INSTDIR\\" + baseSubBack + "\\scripts" );
        CORE::CString updaterPath = scriptsDir + "\\update-" + installer.m_id + "-plugins.ps1";
        CORE::CString skipLabel = "skip_addon_ini_install_" + installer.m_safeId;

        content += "\n  ; ---- Update host product INI files for addon '" + installer.m_id + "' ----\n";
        content += "  IfFileExists \"" + updaterPath + "\" 0 " + skipLabel + "\n";
        content += "    StrCpy $R1 \"false\"\n";
        content += "    SectionGetFlags ${addon_autoload} $R0\n";
        content += "    IntOp $R0 $R0 & ${SF_SELECTED}\n";
        content += "    ${If} $R0 != 0\n";
        content += "      StrCpy $R1 \"true\"\n";
        content += "    ${EndIf}\n";
        content += "    StrCpy $R2 \"\"\n";
        TGroupDefVector::const_iterator ag = installer.m_groups.begin();
        while ( ag != installer.m_groups.end() )
        {
            TPluginInfoVector::const_iterator ap = ag->m_selectablePlugins.begin();
            while ( ap != ag->m_selectablePlugins.end() )
            {
                content += "    SectionGetFlags ${" + ap->m_componentId + "} $R0\n";
                content += "    IntOp $R0 $R0 & ${SF_SELECTED}\n";
                content += "    ${If} $R0 != 0\n";
                content += "      ${If} $R2 != \"\"\n";
                content += "        StrCpy $R2 \"$R2," + NsisEscapeString( ap->m_moduleName ) + "\"\n";
                content += "      ${Else}\n";
                content += "        StrCpy $R2 \"" + NsisEscapeString( ap->m_moduleName ) + "\"\n";
                content += "      ${EndIf}\n";
                content += "    ${EndIf}\n";
                ++ap;
            }
            ++ag;
        }
        content += "    DetailPrint \"Updating configuration for " + NsisEscapeString( installer.m_displayName ) + "\"\n";
        content += "    ${DisableX64FSRedirection}\n";
        content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + updaterPath + "\" -Action Install -InstallDir \"$INSTDIR\" -AutoLoad \"$R1\" -Plugins \"$R2\"'\n";
        content += "    Pop $R4\n";
        content += "    ${EnableX64FSRedirection}\n";
        content += "    ${If} $R4 != \"0\"\n";
        content += "      MessageBox MB_OK|MB_ICONEXCLAMATION \"Warning: updating host configuration for " + NsisEscapeString( installer.m_displayName ) + " returned exit code $R4.\" /SD IDOK\n";
        content += "    ${EndIf}\n";
        content += "  " + skipLabel + ":\n";
    }

    if ( !installer.m_extraInstallNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.m_extraInstallNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra install commands from " + ExtractFileName( installer.m_extraInstallNsh ) + " ----\n";
            content += extra;
            if ( content.Length() == 0 || content[ content.Length() - 1 ] != '\n' )
                content += "\n";
        }
    }

    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateNshUninstall( const CInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    // Include here (in addition to installer-defines.nsh) because CPack 4.2 overwrites CPACK_NSIS_DEFINES internally
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";
    if ( installer.m_platform == KnownPlatforms::Win64 )
    {
        content += "  SetRegView 64\n";
        content += "  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + NsisEscapeString( installer.m_registryKey ) + "\"\n";
        content += "  SetRegView 32\n";
    }

    if ( installer.m_isAddon && !installer.m_targetIniFiles.empty() )
    {
        CORE::CString baseSubBack = installer.m_baseInstallSubDir.ReplaceChar( '/', '\\' );
        CORE::CString scriptsDir = baseSubBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\scripts" ) : ( "$INSTDIR\\" + baseSubBack + "\\scripts" );
        CORE::CString updaterPath = scriptsDir + "\\update-" + installer.m_id + "-plugins.ps1";
        CORE::CString skipLabel = "skip_addon_ini_uninstall_" + installer.m_safeId;

        content += "\n  ; ---- Remove addon '" + installer.m_id + "' block from host INI files before deleting files ----\n";
        content += "  IfFileExists \"" + updaterPath + "\" 0 " + skipLabel + "\n";
        content += "    DetailPrint \"Removing configuration entries for " + NsisEscapeString( installer.m_displayName ) + "\"\n";
        content += "    ${DisableX64FSRedirection}\n";
        content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + updaterPath + "\" -Action Uninstall -InstallDir \"$INSTDIR\"'\n";
        content += "    Pop $R0\n";
        content += "    ${EnableX64FSRedirection}\n";
        content += "    ${If} $R0 != \"0\"\n";
        content += "      DetailPrint \"Warning: failed to remove addon configuration entries (exit code $R0).\"\n";
        content += "    ${EndIf}\n";
        content += "  " + skipLabel + ":\n";
    }

    TGroupDefVector::const_iterator g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() )
    {
        const CGroupDef& group = (*g);
        CORE::CString subDirBack = group.m_installSubDir.ReplaceChar( '/', '\\' );

        if ( !group.m_uninstallScript.IsNULLOrEmpty() )
        {
            CORE::CString scriptFile = ExtractFileName( group.m_uninstallScript );
            CORE::CString groupInstDir = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR" ) : ( "$INSTDIR\\" + subDirBack );
            CORE::CString scriptPath = groupInstDir + "\\scripts\\" + scriptFile;
            CORE::CString skipLabel = "skip_uninstall_script_" + group.m_safeId;

            content += "\n";
            content += "  IfFileExists \"" + scriptPath + "\" 0 " + skipLabel + "\n";
            content += "    DetailPrint \"Removing " + NsisEscapeString( group.m_displayName ) + "\"\n";
            content += "    ${DisableX64FSRedirection}\n";
            content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + scriptPath + "\"'\n";
            content += "    Pop $R0\n";
            content += "    ${EnableX64FSRedirection}\n";
            content += "    ${If} $R0 != \"0\"\n";
            content += "      MessageBox MB_OK|MB_ICONEXCLAMATION \"Failed to cleanly remove " + NsisEscapeString( group.m_displayName ) + " (exit code $R0).\" /SD IDOK\n";
            content += "    ${EndIf}\n";
            content += "  " + skipLabel + ":\n";
        }

        TShortcutVector::const_iterator sc = group.m_shortcuts.begin();
        while ( sc != group.m_shortcuts.end() )
        {
            content += "  Delete \"$SMPROGRAMS\\$START_MENU\\" + NsisEscapeString( sc->m_displayName ) + ".lnk\"\n";
            ++sc;
        }
        ++g;
    }

    if ( !installer.m_extraUninstallNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.m_extraUninstallNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra uninstall commands from " + ExtractFileName( installer.m_extraUninstallNsh ) + " ----\n";
            content += extra;
            if ( content.Length() == 0 || content[ content.Length() - 1 ] != '\n' )
                content += "\n";
        }
    }

    return content;
}

/*-------------------------------------------------------------------------*/

static void
AppendInstallModuleFiles( CORE::CString& body                    ,
                          const CProjectInfo& projectInfo        ,
                          const CORE::CString& installerDir      ,
                          const CORE::CString& platform          ,
                          const TNameSet& moduleNames            ,
                          const CORE::CString& installSubDir     ,
                          const CORE::CString& componentId       ,
                          bool includeModuleDataDirs             ,
                          TUsedRootMap& usedRoots                )
{GUCEF_TRACE;

    CORE::CString binDest = JoinSubDir( installSubDir, "bin" );

    TNameSet::const_iterator m = moduleNames.begin();
    while ( m != moduleNames.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m), platform );
        if ( entry.IsNULL() )
            entry = projectInfo.GetModuleInfoEntry( (*m) );
        if ( entry.IsNULL() )
        {
            ++m;
            continue;
        }

        TModuleType moduleType = entry->GetModuleType( platform );
        if ( IsInstallableBinaryType( moduleType ) )
        {
            CORE::CString fileName = GetModuleBinaryFileName( entry, platform );
            CORE::CString varName = "BIN_" + SanitizeIdentifier( (*m) ).Uppercase();
            body += "gucef_nsis_find_binary( " + varName + " \"" + CMakeEscape( fileName ) + "\" )\n";
            body += "install( FILES \"${" + varName + "}\" DESTINATION \"" + binDest + "\" COMPONENT " + componentId + " )\n";
        }

        if ( includeModuleDataDirs )
        {
            CORE::CString dataDir = CORE::CombinePath( entry->GetAbsolutePathToModuleRootDir(), "data" );
            if ( CORE::DirExists( dataDir ) )
            {
                CORE::CString dataExpr = ResolveCMakePath( projectInfo, installerDir, dataDir, usedRoots );
                CORE::CString dataDest = JoinSubDir( installSubDir, "data/" + entry->GetConsensusName() );
                body += "install( DIRECTORY \"" + dataExpr + "/\" DESTINATION \"" + dataDest + "\" COMPONENT " + componentId + " )\n";
            }
        }
        ++m;
    }
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateCMakeLists( const CProjectInfo& projectInfo   ,
                    const CInstallerDef& installer    ,
                    const CORE::CString& installerDir )
{GUCEF_TRACE;

    TUsedRootMap usedRoots;
    CORE::CString body;

    // Collect unique targets
    TNameSet uniqueTargets;
    TNameVector targetList;
    if ( installer.m_isAddon )
    {
        if ( !installer.m_additiveTarget.IsNULLOrEmpty() )
        {
            targetList.push_back( installer.m_additiveTarget );
            uniqueTargets.insert( installer.m_additiveTarget );
        }
    }
    else
    {
        TGroupDefVector::const_iterator tg = installer.m_groups.begin();
        while ( tg != installer.m_groups.end() )
        {
            TNameVector::const_iterator m = tg->m_exeModules.begin();
            while ( m != tg->m_exeModules.end() )
            {
                CORE::CString targetName = projectInfo.GetProjectName() + "_exe_" + (*m);
                if ( uniqueTargets.insert( targetName ).second )
                    targetList.push_back( targetName );
                ++m;
            }
            ++tg;
        }
    }

    // Install rules per group
    TNameVector allComponents;
    TGroupDefVector::const_iterator g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() )
    {
        const CGroupDef& group = (*g);
        CORE::CString coreComp = group.m_safeId + "_core";
        allComponents.push_back( coreComp );

        body += "# ---------------------------------------------------------------------------\n";
        body += "# Group: " + group.m_displayName + " (" + group.m_id + ")\n";
        body += "# ---------------------------------------------------------------------------\n";
        if ( !group.m_foldedOptionalModules.empty() )
        {
            body += "# NOTE: The following Optional=\"true\" runtime dependencies are also required\n";
            body += "# via build/link or non-optional runtime dependencies and are bundled in " + coreComp + ":\n";
            TNameSet::const_iterator f = group.m_foldedOptionalModules.begin();
            while ( f != group.m_foldedOptionalModules.end() )
            {
                body += "#   - " + (*f) + "\n";
                ++f;
            }
        }
        if ( !group.m_excludedBaseModules.empty() )
        {
            body += "# NOTE: The following modules belong to the base product and are excluded from this addon:\n";
            TNameSet::const_iterator eb = group.m_excludedBaseModules.begin();
            while ( eb != group.m_excludedBaseModules.end() )
            {
                body += "#   - " + (*eb) + "\n";
                ++eb;
            }
        }

        AppendInstallModuleFiles( body, projectInfo, installerDir, installer.m_platform, group.m_coreModules, group.m_installSubDir, coreComp, group.m_includeModuleDataDirs, usedRoots );

        // Config dirs
        CORE::CString binDest = JoinSubDir( group.m_installSubDir, "bin" );
        TConfigDirVector::const_iterator cd = group.m_configDirs.begin();
        while ( cd != group.m_configDirs.end() )
        {
            CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( cd->m_moduleName, installer.m_platform );
            if ( !entry.IsNULL() )
            {
                CORE::CString absConfigDir = CORE::CombinePath( entry->GetAbsolutePathToModuleRootDir(), cd->m_relDir );
                if ( CORE::DirExists( absConfigDir ) )
                {
                    CORE::CString configExpr = ResolveCMakePath( projectInfo, installerDir, absConfigDir, usedRoots );
                    CORE::CString varPrefix = "CFG_" + group.m_safeId.Uppercase() + "_" + SanitizeIdentifier( cd->m_moduleName ).Uppercase();
                    body += "file( GLOB " + varPrefix + "_FILES \"" + configExpr + "/*.ini\" \"" + configExpr + "/*.json\" )\n";
                    body += "foreach( cfgFile ${" + varPrefix + "_FILES} )\n";
                    body += "    get_filename_component( cfgName \"${cfgFile}\" NAME )\n";
                    body += "    if( NOT cfgName MATCHES \"_android\" AND NOT cfgName MATCHES \"_d\\\\.ini$\" )\n";
                    body += "        install( FILES \"${cfgFile}\" DESTINATION \"" + binDest + "\" COMPONENT " + coreComp + " )\n";
                    body += "    endif()\n";
                    body += "endforeach()\n";
                }
            }
            ++cd;
        }

        // Extra explicit files
        TExtraFileVector::const_iterator ef = group.m_extraFiles.begin();
        while ( ef != group.m_extraFiles.end() )
        {
            if ( CORE::FileExists( ef->m_srcPath ) )
            {
                CORE::CString srcExpr = ResolveCMakePath( projectInfo, installerDir, ef->m_srcPath, usedRoots );
                CORE::CString destNorm = ef->m_destRelPath.ReplaceChar( '\\', '/' );
                Int32 lastSlash = destNorm.HasChar( '/', false );
                CORE::CString destDir = lastSlash >= 0 ? destNorm.SubstrToIndex( (UInt32) lastSlash, true ) : CORE::CString::Empty;
                CORE::CString destFile = lastSlash >= 0 ? destNorm.CutChars( (UInt32) ( lastSlash + 1 ), true ) : destNorm;
                destDir = JoinSubDir( group.m_installSubDir, destDir );
                if ( destDir.IsNULLOrEmpty() )
                    destDir = ".";
                body += "install( FILES \"" + srcExpr + "\" DESTINATION \"" + destDir + "\" RENAME \"" + CMakeEscape( destFile ) + "\" COMPONENT " + coreComp + " )\n";
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: extra file '" << ef->m_srcPath <<
                    "' in group '" << group.m_id << "' was not found and will be skipped" );
            }
            ++ef;
        }

        // Optional resource pack files
        TOptionalPackVector::const_iterator op = group.m_optionalPacks.begin();
        while ( op != group.m_optionalPacks.end() )
        {
            CORE::CString packVar = "GUCEF_PACK_" + SanitizeIdentifier( op->m_cmakeVar ).Uppercase();
            CORE::CString destDir = JoinSubDir( group.m_installSubDir, op->m_destRelDir );
            if ( destDir.IsNULLOrEmpty() )
                destDir = ".";
            body += "# Optional resource pack: " + op->m_destFileName + "\n";
            body += "set( " + packVar + " \"\" )\n";
            body += "if( " + op->m_cmakeVar + " AND EXISTS \"${" + op->m_cmakeVar + "}\" )\n";
            body += "    set( " + packVar + " \"${" + op->m_cmakeVar + "}\" )\n";
            body += "else()\n";
            body += "    foreach( dir IN LISTS GUCEF_NSIS_BIN_SEARCH_DIRS )\n";
            body += "        if( EXISTS \"${dir}/../" + JoinSubDir( op->m_destRelDir, op->m_destFileName ).ReplaceChar( '\\', '/' ) + "\" )\n";
            body += "            get_filename_component( " + packVar + " \"${dir}/../" + JoinSubDir( op->m_destRelDir, op->m_destFileName ).ReplaceChar( '\\', '/' ) + "\" ABSOLUTE )\n";
            body += "            break()\n";
            body += "        endif()\n";
            body += "    endforeach()\n";
            body += "endif()\n";
            body += "if( " + packVar + " )\n";
            body += "    message( STATUS \"Bundling optional resource pack: ${" + packVar + "}\" )\n";
            body += "    install( FILES \"${" + packVar + "}\" DESTINATION \"" + destDir + "\" RENAME \"" + CMakeEscape( op->m_destFileName ) + "\" COMPONENT " + coreComp + " )\n";
            body += "else()\n";
            body += "    message( STATUS \"Optional resource pack '" + CMakeEscape( op->m_destFileName ) + "' not found (pass -D" + op->m_cmakeVar + "=<path> or set " + op->m_cmakeVar + " env var to bundle it)\" )\n";
            body += "endif()\n";
            ++op;
        }

        // Service scripts
        CORE::CString scriptsDest = JoinSubDir( group.m_installSubDir, "scripts" );
        if ( !group.m_installScript.IsNULLOrEmpty() )
        {
            CORE::CString expr = ResolveCMakePath( projectInfo, installerDir, group.m_installScript, usedRoots );
            body += "install( FILES \"" + expr + "\" DESTINATION \"" + scriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }
        if ( !group.m_uninstallScript.IsNULLOrEmpty() )
        {
            CORE::CString expr = ResolveCMakePath( projectInfo, installerDir, group.m_uninstallScript, usedRoots );
            body += "install( FILES \"" + expr + "\" DESTINATION \"" + scriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }

        // Addon INI updater script installed with the first group's core component
        if ( installer.m_isAddon && g == installer.m_groups.begin() && !installer.m_targetIniFiles.empty() )
        {
            CORE::CString addonScriptsDest = JoinSubDir( installer.m_baseInstallSubDir, "scripts" );
            body += "install( FILES \"${CMAKE_CURRENT_SOURCE_DIR}/scripts/update-" + installer.m_id + "-plugins.ps1\" DESTINATION \"" + addonScriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }

        // Selectable plugins
        TPluginInfoVector::const_iterator p = group.m_selectablePlugins.begin();
        while ( p != group.m_selectablePlugins.end() )
        {
            allComponents.push_back( p->m_componentId );
            body += "\n# Optional plugin: " + p->m_moduleName + "\n";
            AppendInstallModuleFiles( body, projectInfo, installerDir, installer.m_platform, p->m_exclusiveModules, group.m_installSubDir, p->m_componentId, group.m_includeModuleDataDirs, usedRoots );
            ++p;
        }
        body += "\n";
        ++g;
    }

    // Auto-load toggle component for addon installers
    if ( installer.m_isAddon )
    {
        CORE::CString addonScriptsDest = JoinSubDir( installer.m_baseInstallSubDir, "scripts" );
        allComponents.push_back( "addon_autoload" );
        body += "# Addon auto-load option marker\n";
        body += "install( FILES \"${CMAKE_CURRENT_SOURCE_DIR}/scripts/addon-" + installer.m_safeId + "-autoload.txt\" DESTINATION \"" + addonScriptsDest + "\" COMPONENT addon_autoload )\n\n";
    }

    CORE::CString iconExpr;
    if ( !installer.m_iconFile.IsNULLOrEmpty() )
        iconExpr = ResolveCMakePath( projectInfo, installerDir, installer.m_iconFile, usedRoots );

    // Header + bin dir options + project root discovery
    CORE::CString out;
    out += "# ---------------------------------------------------------------------------\n";
    out += "# Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    out += "#\n";
    out += "# Usage:\n";
    out += "#   cmake -S <this dir> -B <build dir> -DSTAGING_BIN_DIR=<dir with .exe/.dll>\n";
    out += "#   (or pass -D<TARGET>_BIN_DIR=<dir> per target)\n";
    out += "#   cpack --config <build dir>/CPackConfig.cmake -B <out dir>\n";
    out += "# ---------------------------------------------------------------------------\n\n";
    out += "cmake_minimum_required( VERSION 3.20 )\n";
    out += "project( " + SanitizeIdentifier( installer.m_id ) + "WindowsInstaller NONE )\n\n";
    out += "set( STAGING_BIN_DIR \"\" CACHE PATH \"Optional single directory containing built .exe and .dll files\" )\n";
    out += "set( INSTALLER_VERSION \"" + CMakeEscape( installer.m_version ) + "\" CACHE STRING \"Version of the installer package\" )\n";

    TNameVector::const_iterator t = targetList.begin();
    while ( t != targetList.end() )
    {
        CORE::CString varName = SanitizeIdentifier( (*t) ).Uppercase() + "_BIN_DIR";
        out += "set( " + varName + " \"\" CACHE PATH \"Build bin directory for target " + (*t) + "\" )\n";
        ++t;
    }
    out += "\n";

    // Optional resource pack cache variables
    TNameSet emittedPackVars;
    TGroupDefVector::const_iterator pg = installer.m_groups.begin();
    while ( pg != installer.m_groups.end() )
    {
        TOptionalPackVector::const_iterator op = pg->m_optionalPacks.begin();
        while ( op != pg->m_optionalPacks.end() )
        {
            if ( emittedPackVars.insert( op->m_cmakeVar ).second )
                out += "set( " + op->m_cmakeVar + " \"$ENV{" + op->m_cmakeVar + "}\" CACHE FILEPATH \"Optional resource pack file for " + CMakeEscape( op->m_destFileName ) + "\" )\n";
            ++op;
        }
        ++pg;
    }
    if ( !emittedPackVars.empty() )
        out += "\n";

    // Resolve any dependency project roots referenced by data/scripts
    if ( !usedRoots.empty() )
    {
        out += "# Dependency project roots for module data directories\n";
        TUsedRootMap::const_iterator r = usedRoots.begin();
        while ( r != usedRoots.end() )
        {
            const TDependencyProject* dep = (*r).second;
            CORE::CString homeVar = CProjectInfo::GetProjectHomeVariableName( dep->rootVariable );
            CORE::CString fallbackRel = CORE::GetRelativePathToOtherPathRoot( installerDir, dep->rootDir, false ).ReplaceChar( '\\', '/' );
            out += "if( NOT " + dep->rootVariable + " )\n";
            out += "    if( DEFINED ENV{" + dep->rootVariable + "} )\n";
            out += "        set( " + dep->rootVariable + " \"$ENV{" + dep->rootVariable + "}\" )\n";
            out += "    elseif( DEFINED ENV{" + homeVar + "} )\n";
            out += "        set( " + dep->rootVariable + " \"$ENV{" + homeVar + "}\" )\n";
            out += "    else()\n";
            out += "        get_filename_component( " + dep->rootVariable + " \"${CMAKE_CURRENT_SOURCE_DIR}/" + fallbackRel + "\" ABSOLUTE )\n";
            out += "    endif()\n";
            out += "endif()\n";
            out += "string( REPLACE \"\\\\\" \"/\" " + dep->rootVariable + " \"${" + dep->rootVariable + "}\" )\n";
            ++r;
        }
        out += "\n";
    }

    // Build ordered search directory list for gucef_nsis_find_binary
    out += "set( GUCEF_NSIS_BIN_SEARCH_DIRS \"\" )\n";
    out += "if( STAGING_BIN_DIR )\n";
    out += "    list( APPEND GUCEF_NSIS_BIN_SEARCH_DIRS \"${STAGING_BIN_DIR}\" )\n";
    out += "endif()\n";
    t = targetList.begin();
    while ( t != targetList.end() )
    {
        CORE::CString varName = SanitizeIdentifier( (*t) ).Uppercase() + "_BIN_DIR";
        out += "if( " + varName + " )\n";
        out += "    list( APPEND GUCEF_NSIS_BIN_SEARCH_DIRS \"${" + varName + "}\" )\n";
        out += "endif()\n";
        ++t;
    }
    out += "if( NOT GUCEF_NSIS_BIN_SEARCH_DIRS )\n";
    out += "    message( FATAL_ERROR \"Specify -DSTAGING_BIN_DIR=<dir> or at least one -D<TARGET>_BIN_DIR=<dir>\" )\n";
    out += "endif()\n\n";

    out += "function( gucef_nsis_find_binary outVar fileName )\n";
    out += "    foreach( dir IN LISTS GUCEF_NSIS_BIN_SEARCH_DIRS )\n";
    out += "        if( EXISTS \"${dir}/${fileName}\" )\n";
    out += "            set( ${outVar} \"${dir}/${fileName}\" PARENT_SCOPE )\n";
    out += "            return()\n";
    out += "        endif()\n";
    out += "    endforeach()\n";
    out += "    message( FATAL_ERROR \"Required binary '${fileName}' was not found in: ${GUCEF_NSIS_BIN_SEARCH_DIRS}\" )\n";
    out += "endfunction()\n\n";

    out += body;

    // CPack configuration
    out += "# ---------------------------------------------------------------------------\n";
    out += "# CPack + NSIS\n";
    out += "# ---------------------------------------------------------------------------\n";
    out += "set( CPACK_PACKAGE_NAME \"" + CMakeEscape( installer.m_id ) + "\" )\n";
    out += "set( CPACK_PACKAGE_VENDOR \"" + CMakeEscape( installer.m_vendor ) + "\" )\n";
    if ( !installer.m_contact.IsNULLOrEmpty() )
        out += "set( CPACK_PACKAGE_CONTACT \"" + CMakeEscape( installer.m_contact ) + "\" )\n";
    out += "set( CPACK_PACKAGE_DESCRIPTION_SUMMARY \"" + CMakeEscape( installer.m_description ) + "\" )\n";
    out += "set( CPACK_PACKAGE_VERSION \"${INSTALLER_VERSION}\" )\n";
    out += "set( CPACK_PACKAGE_FILE_NAME \"" + CMakeEscape( installer.m_id ) + "-${INSTALLER_VERSION}-setup\" )\n";
    // Escape backslashes twice: once for CMakeLists.txt parsing and once for CPackConfig.cmake parsing
    CORE::CString effectiveInstallDir = installer.m_isAddon ? installer.m_baseInstallDir : installer.m_installDir;
    out += "set( CPACK_PACKAGE_INSTALL_DIRECTORY \"" + CMakeEscape( effectiveInstallDir.ReplaceChar( '/', '\\' ).ReplaceSubstr( "\\", "\\\\" ) ) + "\" )\n";
    out += "set( CPACK_PACKAGE_INSTALL_REGISTRY_KEY \"" + CMakeEscape( installer.m_registryKey ) + "\" )\n";
    out += "set( CPACK_MONOLITHIC_INSTALL OFF )\n";
    out += "set( CPACK_STRIP_FILES FALSE )\n";
    out += "set( CPACK_COMPONENTS_ALL";
    for ( size_t c = 0; c < allComponents.size(); ++c )
        out += " " + allComponents[ c ];
    out += " )\n\n";

    out += "set( programFiles86 \"ProgramFiles(x86)\" )\n";
    out += "find_program( MAKENSIS_EXECUTABLE makensis\n";
    out += "    HINTS \"$ENV{ProgramFiles}/NSIS\" \"$ENV{${programFiles86}}/NSIS\" \"$ENV{ProgramW6432}/NSIS\" )\n";
    out += "if( MAKENSIS_EXECUTABLE )\n";
    out += "    set( CPACK_GENERATOR \"NSIS\" )\n";
    out += "    set( CPACK_NSIS_EXECUTABLE \"${MAKENSIS_EXECUTABLE}\" )\n";
    out += "    message( STATUS \"Package generation: NSIS setup program (${MAKENSIS_EXECUTABLE})\" )\n";
    out += "else()\n";
    out += "    set( CPACK_GENERATOR \"ZIP\" )\n";
    out += "    message( STATUS \"Package generation: makensis not found, falling back to ZIP\" )\n";
    out += "endif()\n\n";

    out += "set( CPACK_NSIS_PACKAGE_NAME \"" + CMakeEscape( installer.m_displayName ) + "\" )\n";
    out += "set( CPACK_NSIS_DISPLAY_NAME \"" + CMakeEscape( installer.m_displayName ) + "\" )\n";
    if ( !installer.m_contact.IsNULLOrEmpty() )
        out += "set( CPACK_NSIS_CONTACT \"${CPACK_PACKAGE_CONTACT}\" )\n";
    out += "set( CPACK_NSIS_INSTALL_ROOT \"$PROGRAMFILES64\" )\n";
    out += "set( CPACK_NSIS_COMPRESSOR \"/SOLID lzma\" )\n";
    out += "set( CPACK_NSIS_MODIFY_PATH OFF )\n";
    out += "set( CPACK_NSIS_IGNORE_LICENSE_PAGE ON )\n";
    if ( installer.m_isAddon )
    {
        out += "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL OFF )\n";
        out += "set( CPACK_NSIS_UNINSTALL_NAME \"Uninstall-" + CMakeEscape( installer.m_id ) + "\" )\n";
    }
    else
    {
        out += "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON )\n";
    }

    if ( !installer.m_iconFile.IsNULLOrEmpty() )
    {
        out += "file( TO_NATIVE_PATH \"" + iconExpr + "\" GUCEF_NSIS_ICON_NATIVE )\n";
        out += "string( REPLACE \"\\\\\" \"\\\\\\\\\" GUCEF_NSIS_ICON_CPACK \"${GUCEF_NSIS_ICON_NATIVE}\" )\n";
        out += "set( CPACK_NSIS_MUI_ICON \"${GUCEF_NSIS_ICON_CPACK}\" )\n";
        out += "set( CPACK_NSIS_MUI_UNIICON \"${GUCEF_NSIS_ICON_CPACK}\" )\n";
    }

    // Set Installed Apps icon to the first declared shortcut executable when present
    CORE::CString installedIcon;
    g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() && installedIcon.IsNULLOrEmpty() )
    {
        const CGroupDef& group = (*g);
        if ( !group.m_shortcuts.empty() )
        {
            const CShortcutDef& sc = group.m_shortcuts[ 0 ];
            CModuleInfoEntryPtr scEntry = projectInfo.GetModuleInfoEntry( sc.m_moduleName, installer.m_platform );
            CORE::CString exeFile = !scEntry.IsNULL() ? GetModuleBinaryFileName( scEntry, installer.m_platform ) : ( sc.m_moduleName + ".exe" );
            if ( exeFile.IsNULLOrEmpty() )
                exeFile = sc.m_moduleName + ".exe";
            CORE::CString subDirBack = group.m_installSubDir.ReplaceChar( '/', '\\' );
            CORE::CString relBin = subDirBack.IsNULLOrEmpty() ? CORE::CString( "bin" ) : ( subDirBack + "\\bin" );
            installedIcon = relBin + "\\" + exeFile;
        }
        ++g;
    }
    if ( !installedIcon.IsNULLOrEmpty() )
        out += "set( CPACK_NSIS_INSTALLED_ICON_NAME \"" + CMakeEscape( installedIcon.ReplaceSubstr( "\\", "\\\\" ) ) + "\" )\n";
    out += "\n";

    // Escape external .nsh fragments for CPack config file (lablink pattern)
    out += "foreach( part DEFINES:defines EXTRA_INSTALL_COMMANDS:install EXTRA_UNINSTALL_COMMANDS:uninstall )\n";
    out += "    string( REPLACE \":\" \";\" partInfo \"${part}\" )\n";
    out += "    list( GET partInfo 0 partVariable )\n";
    out += "    list( GET partInfo 1 partFile )\n";
    out += "    file( READ \"${CMAKE_CURRENT_SOURCE_DIR}/installer-${partFile}.nsh\" nsisCode )\n";
    out += "    string( REPLACE \"\\\\\" \"\\\\\\\\\" nsisCode \"${nsisCode}\" )\n";
    out += "    string( REPLACE \"\\\"\" \"\\\\\\\"\" nsisCode \"${nsisCode}\" )\n";
    out += "    string( REPLACE \"$\" \"\\\\$\" nsisCode \"${nsisCode}\" )\n";
    out += "    set( CPACK_NSIS_${partVariable} \"${nsisCode}\" )\n";
    out += "endforeach()\n\n";

    // Component groups & components (must be configured via CPackComponent before include(CPack))
    out += "include( CPackComponent )\n\n";
    g = installer.m_groups.begin();
    while ( g != installer.m_groups.end() )
    {
        const CGroupDef& group = (*g);
        out += "cpack_add_component_group( " + group.m_safeId + "\n";
        out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( group.m_displayName ) + "\"\n";
        if ( !group.m_description.IsNULLOrEmpty() )
            out += "    DESCRIPTION \"" + CPackDescriptionEscape( group.m_description ) + "\"\n";
        if ( group.m_expanded )
            out += "    EXPANDED\n";
        out += "    BOLD_TITLE )\n";

        out += "cpack_add_component( " + group.m_safeId + "_core\n";
        out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( group.m_displayName + " Core" ) + "\"\n";
        if ( !group.m_description.IsNULLOrEmpty() )
            out += "    DESCRIPTION \"" + CPackDescriptionEscape( group.m_description ) + "\"\n";
        out += "    GROUP " + group.m_safeId;
        if ( !group.m_defaultSelected )
            out += "\n    DISABLED";
        out += " )\n";

        if ( !group.m_selectablePlugins.empty() )
        {
            CORE::CString pluginsGroupId = group.m_safeId + "_plugins";
            out += "cpack_add_component_group( " + pluginsGroupId + "\n";
            out += "    DISPLAY_NAME \"Plugins\"\n";
            out += "    DESCRIPTION \"Optional plugins for " + CPackDescriptionEscape( group.m_displayName ) + "\"\n";
            out += "    PARENT_GROUP " + group.m_safeId;
            if ( group.m_expanded )
                out += "\n    EXPANDED";
            out += " )\n";

            TPluginInfoVector::const_iterator p = group.m_selectablePlugins.begin();
            while ( p != group.m_selectablePlugins.end() )
            {
                out += "cpack_add_component( " + p->m_componentId + "\n";
                out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( p->m_moduleName ) + "\"\n";
                if ( !p->m_description.IsNULLOrEmpty() )
                    out += "    DESCRIPTION \"" + CPackDescriptionEscape( p->m_description ) + "\"\n";
                out += "    GROUP " + pluginsGroupId + "\n";
                out += "    DEPENDS " + group.m_safeId + "_core";
                TNameSet::const_iterator cd = p->m_crossDeps.begin();
                while ( cd != p->m_crossDeps.end() )
                {
                    out += " " + group.m_safeId + "_plugin_" + SanitizeIdentifier( (*cd) );
                    ++cd;
                }
                if ( !group.m_defaultSelected )
                    out += "\n    DISABLED";
                out += " )\n";
                ++p;
            }
        }
        out += "\n";
        ++g;
    }

    if ( installer.m_isAddon )
    {
        out += "cpack_add_component( addon_autoload\n";
        out += "    DISPLAY_NAME \"Enable plugins for automatic loading on startup\"\n";
        out += "    DESCRIPTION \"Set LoadImmediately=true for the installed plugins in the host product configuration\"";
        if ( !installer.m_defaultAutoLoad )
            out += "\n    DISABLED";
        out += " )\n\n";

        out += "# Patch CPack NSIS template to inject host install discovery & validation hooks\n";
        out += "set( GUCEF_NSIS_TEMPLATE_DIR \"${CMAKE_CURRENT_BINARY_DIR}/cpack_templates\" )\n";
        out += "file( MAKE_DIRECTORY \"${GUCEF_NSIS_TEMPLATE_DIR}\" )\n";
        out += "file( READ \"${CMAKE_ROOT}/Modules/Internal/CPack/NSIS.template.in\" GUCEF_NSIS_TPL )\n";
        out += "file( TO_NATIVE_PATH \"${CMAKE_CURRENT_SOURCE_DIR}/installer-addon-hooks.nsh\" GUCEF_ADDON_HOOKS_NATIVE )\n";
        out += "string( REPLACE \"  !insertmacro MUI_PAGE_DIRECTORY\"\n";
        out += "    \"  !define MUI_PAGE_CUSTOMFUNCTION_PRE GUCEF_AddonDetectHostDir\\n  !define MUI_PAGE_CUSTOMFUNCTION_LEAVE GUCEF_AddonValidateHostDir\\n  !insertmacro MUI_PAGE_DIRECTORY\"\n";
        out += "    GUCEF_NSIS_TPL \"${GUCEF_NSIS_TPL}\" )\n";
        out += "string( REPLACE \"Function .onInit\"\n";
        out += "    \"!include \\\"${GUCEF_ADDON_HOOKS_NATIVE}\\\"\\n\\nFunction .onInit\"\n";
        out += "    GUCEF_NSIS_TPL \"${GUCEF_NSIS_TPL}\" )\n";
        out += "string( REPLACE \"  noOptionsPage:\"\n";
        out += "    \"  noOptionsPage:\\n  IfSilent 0 +2\\n    Call GUCEF_AddonDetectHostDir\"\n";
        out += "    GUCEF_NSIS_TPL \"${GUCEF_NSIS_TPL}\" )\n";
        out += "file( WRITE \"${GUCEF_NSIS_TEMPLATE_DIR}/NSIS.template.in\" \"${GUCEF_NSIS_TPL}\" )\n";
        out += "list( PREPEND CMAKE_MODULE_PATH \"${GUCEF_NSIS_TEMPLATE_DIR}\" )\n\n";
    }

    out += "include( CPack )\n";
    return out;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
WriteJsonStringArray( const TNameVector& items )
{GUCEF_TRACE;

    CORE::CString s = "[";
    for ( size_t i = 0; i < items.size(); ++i )
    {
        if ( i > 0 ) s += ", ";
        s += "\"" + JsonEscape( items[ i ] ) + "\"";
    }
    s += "]";
    return s;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
WriteJsonStringArrayFromSet( const TNameSet& items )
{GUCEF_TRACE;

    CORE::CString s = "[";
    bool first = true;
    TNameSet::const_iterator i = items.begin();
    while ( i != items.end() )
    {
        if ( !first ) s += ", ";
        first = false;
        s += "\"" + JsonEscape( (*i) ) + "\"";
        ++i;
    }
    s += "]";
    return s;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateManifestJson( const CProjectInfo& projectInfo ,
                      const CInstallerDef& installer  )
{GUCEF_TRACE;

    TNameSet uniqueTargets;
    TNameVector targetList;
    if ( installer.m_isAddon )
    {
        if ( !installer.m_additiveTarget.IsNULLOrEmpty() )
        {
            targetList.push_back( installer.m_additiveTarget );
            uniqueTargets.insert( installer.m_additiveTarget );
        }
    }
    else
    {
        TGroupDefVector::const_iterator g = installer.m_groups.begin();
        while ( g != installer.m_groups.end() )
        {
            TNameVector::const_iterator m = g->m_exeModules.begin();
            while ( m != g->m_exeModules.end() )
            {
                CORE::CString targetName = projectInfo.GetProjectName() + "_exe_" + (*m);
                if ( uniqueTargets.insert( targetName ).second )
                    targetList.push_back( targetName );
                ++m;
            }
            ++g;
        }
    }

    CORE::CString json;
    json += "{\n";
    json += "  \"id\": \"" + JsonEscape( installer.m_id ) + "\",\n";
    json += "  \"type\": \"" + CORE::CString( installer.m_isAddon ? "addon" : "product" ) + "\",\n";
    if ( installer.m_isAddon )
    {
        json += "  \"baseRegistryKey\": \"" + JsonEscape( installer.m_baseRegistryKey ) + "\",\n";
        json += "  \"baseVendor\": \"" + JsonEscape( installer.m_baseVendor ) + "\",\n";
        json += "  \"targetIniFiles\": " + WriteJsonStringArray( installer.m_targetIniFiles ) + ",\n";
        json += "  \"pluginGroupName\": \"" + JsonEscape( installer.m_pluginGroupName ) + "\",\n";
        json += "  \"defaultAutoLoad\": " + CORE::CString( installer.m_defaultAutoLoad ? "true" : "false" ) + ",\n";
    }
    json += "  \"displayName\": \"" + JsonEscape( installer.m_displayName ) + "\",\n";
    json += "  \"vendor\": \"" + JsonEscape( installer.m_vendor ) + "\",\n";
    json += "  \"version\": \"" + JsonEscape( installer.m_version ) + "\",\n";
    json += "  \"platform\": \"" + JsonEscape( installer.m_platform ) + "\",\n";
    json += "  \"projectName\": \"" + JsonEscape( projectInfo.GetProjectName() ) + "\",\n";
    json += "  \"targets\": " + WriteJsonStringArray( targetList ) + ",\n";
    json += "  \"groups\": [\n";
    for ( size_t gi = 0; gi < installer.m_groups.size(); ++gi )
    {
        const CGroupDef& group = installer.m_groups[ gi ];
        json += "    {\n";
        json += "      \"id\": \"" + JsonEscape( group.m_id ) + "\",\n";
        json += "      \"displayName\": \"" + JsonEscape( group.m_displayName ) + "\",\n";
        json += "      \"defaultSelected\": " + CORE::CString( group.m_defaultSelected ? "true" : "false" ) + ",\n";
        json += "      \"installSubDir\": \"" + JsonEscape( group.m_installSubDir ) + "\",\n";
        json += "      \"modules\": " + WriteJsonStringArray( group.m_exeModules ) + ",\n";
        json += "      \"coreModules\": " + WriteJsonStringArrayFromSet( group.m_coreModules ) + ",\n";
        json += "      \"foldedOptionalModules\": " + WriteJsonStringArrayFromSet( group.m_foldedOptionalModules ) + ",\n";
        if ( installer.m_isAddon )
            json += "      \"excludedBaseModules\": " + WriteJsonStringArrayFromSet( group.m_excludedBaseModules ) + ",\n";
        json += "      \"optionalPlugins\": [\n";
        for ( size_t pi = 0; pi < group.m_selectablePlugins.size(); ++pi )
        {
            const CPluginInfo& p = group.m_selectablePlugins[ pi ];
            json += "        { \"module\": \"" + JsonEscape( p.m_moduleName ) + "\", "
                    "\"component\": \"" + JsonEscape( p.m_componentId ) + "\", "
                    "\"crossDeps\": " + WriteJsonStringArrayFromSet( p.m_crossDeps ) + ", "
                    "\"exclusiveModules\": " + WriteJsonStringArrayFromSet( p.m_exclusiveModules ) + " }";
            if ( pi + 1 < group.m_selectablePlugins.size() )
                json += ",";
            json += "\n";
        }
        json += "      ]\n";
        json += "    }";
        if ( gi + 1 < installer.m_groups.size() )
            json += ",";
        json += "\n";
    }
    json += "  ]\n";
    json += "}\n";
    return json;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateBuildScriptPs1( const CProjectInfo& projectInfo   ,
                        const CInstallerDef& installer    ,
                        const CORE::CString& installerDir ,
                        const CORE::CString& outputDir    )
{GUCEF_TRACE;

    CORE::CString relToRoot = CORE::GetRelativePathToOtherPathRoot( installerDir, outputDir, false ).ReplaceChar( '/', '\\' );
    if ( relToRoot.IsNULLOrEmpty() )
        relToRoot = ".";

    CORE::CString ps;
    ps += "# Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    ps += "param(\n";
    ps += "    [string] $Prebuilt = \"\",\n";
    ps += "    [string] $OutDir = \"\",\n";
    ps += "    [string] $BuildRoot = \"\",\n";
    ps += "    [string] $Version = \"\",\n";
    ps += "    [hashtable] $TargetBinDirs = @{}\n";
    ps += ")\n\n";
    ps += "Set-StrictMode -Version 2.0\n";
    ps += "$ErrorActionPreference = \"Stop\"\n\n";
    ps += "$InstallerDir = Split-Path -Parent $MyInvocation.MyCommand.Path\n";
    ps += "$ProjectRoot = ( Resolve-Path -LiteralPath ( Join-Path $InstallerDir \"" + relToRoot + "\" ) ).Path\n";
    ps += "$Manifest = Get-Content -LiteralPath ( Join-Path $InstallerDir \"installer-manifest.json\" ) -Raw | ConvertFrom-Json\n";
    ps += "if ( $OutDir -eq \"\" ) { $OutDir = Join-Path $ProjectRoot \"common\\bin\\" + installer.m_id + "-windows-installer\" }\n";
    ps += "if ( $BuildRoot -eq \"\" ) { $BuildRoot = Join-Path $ProjectRoot \"common\\bin\" }\n";
    ps += "if ( $Version -eq \"\" ) { $Version = $Manifest.version }\n";
    ps += "$Work = Join-Path $OutDir \"work\"\n";
    ps += "New-Item -ItemType Directory -Force -Path $OutDir, $Work | Out-Null\n\n";
    ps += "$cmakeArgs = @( \"-S\", $InstallerDir, \"-B\", ( Join-Path $Work \"package\" ), \"-G\", \"Ninja\", \"-DINSTALLER_VERSION=$Version\" )\n";
    ps += "if ( $Prebuilt -ne \"\" )\n";
    ps += "{\n";
    ps += "    $cmakeArgs += \"-DSTAGING_BIN_DIR=$( ( Resolve-Path -LiteralPath $Prebuilt ).Path )\"\n";
    ps += "}\n";
    ps += "elseif ( $TargetBinDirs.Count -gt 0 )\n";
    ps += "{\n";
    ps += "    foreach ( $key in $TargetBinDirs.Keys )\n";
    ps += "    {\n";
    ps += "        $varName = ( $key -replace '[^A-Za-z0-9_]', '_' ).ToUpperInvariant() + \"_BIN_DIR\"\n";
    ps += "        $cmakeArgs += \"-D$varName=$( ( Resolve-Path -LiteralPath $TargetBinDirs[ $key ] ).Path )\"\n";
    ps += "    }\n";
    ps += "}\n";
    ps += "else\n";
    ps += "{\n";
    ps += "    foreach ( $target in $Manifest.targets )\n";
    ps += "    {\n";
    ps += "        $targetSource = Join-Path $ProjectRoot \"projects\\CMake\\targets\\$target\"\n";
    ps += "        $targetBuild = Join-Path $BuildRoot $target\n";
    ps += "        Write-Host \"Building $target\"\n";
    ps += "        & cmake -S $targetSource -B $targetBuild -G Ninja \"-DCMAKE_POLICY_VERSION_MINIMUM=3.5\" \"-DCMAKE_BUILD_TYPE=Release\" \"-DBUILD_SHARED_LIBS=ON\"\n";
    ps += "        if ( $LASTEXITCODE -ne 0 ) { exit $LASTEXITCODE }\n";
    ps += "        & cmake --build $targetBuild\n";
    ps += "        if ( $LASTEXITCODE -ne 0 ) { exit $LASTEXITCODE }\n";
    ps += "        $varName = ( $target -replace '[^A-Za-z0-9_]', '_' ).ToUpperInvariant() + \"_BIN_DIR\"\n";
    ps += "        $cmakeArgs += \"-D$varName=$( Join-Path $targetBuild 'bin' )\"\n";
    ps += "    }\n";
    ps += "}\n\n";
    ps += "& cmake @cmakeArgs\n";
    ps += "if ( $LASTEXITCODE -ne 0 ) { exit $LASTEXITCODE }\n";
    ps += "& cpack --config ( Join-Path $Work \"package\\CPackConfig.cmake\" ) -B $OutDir\n";
    ps += "if ( $LASTEXITCODE -ne 0 ) { exit $LASTEXITCODE }\n";
    ps += "Write-Host \"Installer output in $OutDir\"\n";
    return ps;
}

/*-------------------------------------------------------------------------*/

static bool
WriteGeneratedFile( const CORE::CString& dir      ,
                    const CORE::CString& fileName ,
                    const CORE::CString& content  )
{GUCEF_TRACE;

    CORE::CString fullPath = CORE::CombinePath( dir, fileName );
    if ( CORE::WriteStringAsTextFile( fullPath, content ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: Wrote " + fullPath );
        return true;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: Failed to write " + fullPath );
    return false;
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CNsisInstallerGenerator::CNsisInstallerGenerator( void )
    : CIProjectGenerator()
    , m_capabilities()
{GUCEF_TRACE;

    m_capabilities.AddSupportedPlatform( KnownPlatforms::Win32 );
    m_capabilities.AddSupportedPlatform( KnownPlatforms::Win64 );
    m_capabilities.AddSupportedPlatform( KnownPlatforms::AllPlatforms );
}

/*-------------------------------------------------------------------------*/

CNsisInstallerGenerator::~CNsisInstallerGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CNsisInstallerGenerator::GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities = m_capabilities;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNsisInstallerGenerator::GenerateProject( const CProjectInfo& projectInfo      ,
                                          const CORE::CString& outputDir       ,
                                          bool addGeneratorCompileTimeToOutput ,
                                          const CORE::CValueList& params       )
{GUCEF_TRACE;

    (void) addGeneratorCompileTimeToOutput;

    TNameVector installerIds = ParseCsvList( params.GetValueAlways( "nsisgen:Installers" ).AsString( CORE::CString::Empty, true ) );
    if ( installerIds.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: nsisgen:Installers is empty, nothing to generate" );
        return true;
    }

    CORE::CString absOutputDir = CORE::RelativePath( outputDir, true );
    CORE::CString nsisOutRoot = params.GetValueAlways( "nsisgen:OutputDir" ).AsString( CORE::CString::Empty, true );
    if ( nsisOutRoot.IsNULLOrEmpty() )
        nsisOutRoot = CORE::CombinePath( absOutputDir, "projects/NSIS" );
    else
        nsisOutRoot = CORE::RelativePath( nsisOutRoot, true );

    bool totalSuccess = true;
    TNameVector::const_iterator idIt = installerIds.begin();
    while ( idIt != installerIds.end() )
    {
        const CORE::CString& id = (*idIt);
        CORE::CString prefix = "nsisgen:Installer:" + id + ":";

        CInstallerDef installer;
        installer.m_id = id;
        installer.m_safeId = SanitizeIdentifier( id );
        installer.m_displayName = params.GetValueAlways( prefix + "DisplayName" ).AsString( id, true );
        installer.m_vendor = params.GetValueAlways( prefix + "Vendor" ).AsString( "Vanvelzen LLC", true );
        installer.m_contact = params.GetValueAlways( prefix + "Contact" ).AsString( CORE::CString::Empty, true );
        installer.m_description = params.GetValueAlways( prefix + "Description" ).AsString( installer.m_displayName, true );
        installer.m_version = params.GetValueAlways( prefix + "Version" ).AsString( CORE::CString::Empty, true );
        installer.m_installDir = params.GetValueAlways( prefix + "InstallDir" ).AsString( id, true );
        installer.m_registryKey = params.GetValueAlways( prefix + "RegistryKey" ).AsString( id, true );
        installer.m_platform = params.GetValueAlways( prefix + "Platform" ).AsString( KnownPlatforms::Win64, true ).Lowercase();
        installer.m_iconFile = params.GetValueAlways( prefix + "Icon" ).AsString( CORE::CString::Empty, true );
        installer.m_extraDefinesNsh = params.GetValueAlways( prefix + "ExtraDefinesNsh" ).AsString( CORE::CString::Empty, true );
        installer.m_extraInstallNsh = params.GetValueAlways( prefix + "ExtraInstallNsh" ).AsString( CORE::CString::Empty, true );
        installer.m_extraUninstallNsh = params.GetValueAlways( prefix + "ExtraUninstallNsh" ).AsString( CORE::CString::Empty, true );

        if ( !installer.m_iconFile.IsNULLOrEmpty() )
            installer.m_iconFile = CORE::RelativePath( installer.m_iconFile, true );
        if ( !installer.m_extraDefinesNsh.IsNULLOrEmpty() )
            installer.m_extraDefinesNsh = CORE::RelativePath( installer.m_extraDefinesNsh, true );
        if ( !installer.m_extraInstallNsh.IsNULLOrEmpty() )
            installer.m_extraInstallNsh = CORE::RelativePath( installer.m_extraInstallNsh, true );
        if ( !installer.m_extraUninstallNsh.IsNULLOrEmpty() )
            installer.m_extraUninstallNsh = CORE::RelativePath( installer.m_extraUninstallNsh, true );

        CORE::CString installerType = params.GetValueAlways( prefix + "Type" ).AsString( "product", true ).Lowercase();
        installer.m_isAddon = ( installerType == "addon" );
        installer.m_defaultAutoLoad = true;
        if ( installer.m_isAddon )
        {
            installer.m_baseRegistryKey = params.GetValueAlways( prefix + "BaseRegistryKey" ).AsString( CORE::CString::Empty, true );
            installer.m_baseVendor = params.GetValueAlways( prefix + "BaseVendor" ).AsString( installer.m_vendor, true );
            installer.m_baseDisplayName = params.GetValueAlways( prefix + "BaseDisplayName" ).AsString( installer.m_baseRegistryKey, true );
            installer.m_baseInstallDir = params.GetValueAlways( prefix + "BaseInstallDir" ).AsString( installer.m_installDir, true );
            installer.m_baseInstallSubDir = params.GetValueAlways( prefix + "BaseInstallSubDir" ).AsString( CORE::CString::Empty, true ).ReplaceChar( '\\', '/' );
            installer.m_baseModules = ParseCsvList( params.GetValueAlways( prefix + "BaseModules" ).AsString( CORE::CString::Empty, true ) );
            installer.m_baseMarkerFiles = ParseCsvList( params.GetValueAlways( prefix + "BaseMarkerFiles" ).AsString( CORE::CString::Empty, true ) );
            installer.m_targetIniFiles = ParseCsvList( params.GetValueAlways( prefix + "TargetIniFiles" ).AsString( CORE::CString::Empty, true ) );
            installer.m_pluginGroupName = params.GetValueAlways( prefix + "PluginGroupName" ).AsString( "addon_" + installer.m_safeId, true );
            installer.m_pluginGroupPriority = params.GetValueAlways( prefix + "PluginGroupPriority" ).AsString( "50", true );
            installer.m_defaultAutoLoad = CORE::StringToBool( params.GetValueAlways( prefix + "DefaultAutoLoad" ).AsString( "true", true ), true );

            CORE::CString addTarget = params.GetValueAlways( prefix + "AdditiveTarget" ).AsString( CORE::CString::Empty, true );
            if ( !addTarget.IsNULLOrEmpty() )
            {
                if ( addTarget.HasSubstr( "_addon_", true ) < 0 )
                    addTarget = projectInfo.GetProjectName() + "_addon_" + addTarget;
                installer.m_additiveTarget = addTarget;
            }

            // Per-plugin INI metadata overrides: nsisgen:Installer:<id>:Plugin:<mod>:{Type,Description,Param,LoadFailAllowed,GroupName}
            CORE::CString pluginMetaPrefix = prefix + "Plugin:";
            TStringVector metaKeys = params.GetKeysWithWildcardKeyMatch( pluginMetaPrefix + "*", '*', true );
            for ( size_t mk = 0; mk < metaKeys.size(); ++mk )
            {
                CORE::CString rest = metaKeys[ mk ].CutChars( pluginMetaPrefix.Length(), true );
                Int32 colon = rest.HasChar( ':', true );
                if ( colon > 0 )
                {
                    CORE::CString modName = rest.SubstrToIndex( (UInt32) colon, true ).Trim( true ).Trim( false );
                    CORE::CString field = rest.CutChars( (UInt32) ( colon + 1 ), true ).Trim( true ).Trim( false ).Lowercase();
                    CORE::CString val = params.GetValueAlways( metaKeys[ mk ] ).AsString( CORE::CString::Empty, true );
                    if ( !modName.IsNULLOrEmpty() )
                    {
                        CPluginIniMeta& meta = installer.m_pluginIniMeta[ modName ];
                        if ( field == "type" ) meta.m_pluginType = val;
                        else if ( field == "description" ) meta.m_description = val;
                        else if ( field == "param" ) meta.m_param = val;
                        else if ( field == "loadfailallowed" ) meta.m_loadFailAllowed = val;
                        else if ( field == "groupname" ) meta.m_groupName = val;
                    }
                }
            }

            // Compute base product core closure to exclude already-shipped DLLs from addon payload
            if ( !installer.m_baseModules.empty() )
            {
                TNameSet baseSeed;
                for ( size_t bi = 0; bi < installer.m_baseModules.size(); ++bi )
                {
                    CModuleInfoEntryPtr bEntry = projectInfo.GetModuleInfoEntry( installer.m_baseModules[ bi ], installer.m_platform );
                    if ( bEntry.IsNULL() )
                        bEntry = projectInfo.GetModuleInfoEntry( installer.m_baseModules[ bi ] );
                    if ( !bEntry.IsNULL() )
                        baseSeed.insert( bEntry->GetConsensusName() );
                }
                TNameSet baseOptionalIgnored;
                CollectRequiredClosure( projectInfo, baseSeed, installer.m_platform, installer.m_baseCoreModules, baseOptionalIgnored );
            }

            // Auto-derive host directory validation marker files when not explicitly specified
            if ( installer.m_baseMarkerFiles.empty() )
            {
                CORE::CString subDirBack = installer.m_baseInstallSubDir.ReplaceChar( '/', '\\' );
                for ( size_t bi = 0; bi < installer.m_baseModules.size(); ++bi )
                {
                    CModuleInfoEntryPtr bEntry = projectInfo.GetModuleInfoEntry( installer.m_baseModules[ bi ], installer.m_platform );
                    if ( !bEntry.IsNULL() && MODULETYPE_EXECUTABLE == bEntry->GetModuleType( installer.m_platform ) )
                    {
                        CORE::CString exeFile = GetModuleBinaryFileName( bEntry, installer.m_platform );
                        if ( !exeFile.IsNULLOrEmpty() )
                        {
                            CORE::CString relExe = subDirBack.IsNULLOrEmpty() ? ( "bin\\" + exeFile ) : ( subDirBack + "\\bin\\" + exeFile );
                            installer.m_baseMarkerFiles.push_back( relExe );
                        }
                    }
                }
                for ( size_t ii = 0; ii < installer.m_targetIniFiles.size(); ++ii )
                    installer.m_baseMarkerFiles.push_back( installer.m_targetIniFiles[ ii ].ReplaceChar( '/', '\\' ) );
            }
        }

        // Optional companion plugin bundling: nsisgen:Installer:<id>:BundleWithPlugin:<primary>=<companion1,companion2>
        CORE::CString bundlePrefix = prefix + "BundleWithPlugin:";
        TStringVector bundleKeys = params.GetKeysWithWildcardKeyMatch( bundlePrefix + "*", '*', true );
        for ( size_t bk = 0; bk < bundleKeys.size(); ++bk )
        {
            CORE::CString primary = bundleKeys[ bk ].CutChars( bundlePrefix.Length(), true ).Trim( true ).Trim( false );
            TNameVector companions = ParseCsvList( params.GetValueAlways( bundleKeys[ bk ] ).AsString( CORE::CString::Empty, true ) );
            if ( !primary.IsNULLOrEmpty() && !companions.empty() )
                installer.m_bundledCompanions[ primary ] = companions;
        }

        TNameVector groupIds = ParseCsvList( params.GetValueAlways( prefix + "Groups" ).AsString( CORE::CString::Empty, true ) );
        if ( groupIds.empty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: installer '" + id + "' has no Groups configured" );
            totalSuccess = false;
            ++idIt;
            continue;
        }

        bool installerOk = true;
        TNameVector::const_iterator gIt = groupIds.begin();
        while ( gIt != groupIds.end() )
        {
            const CORE::CString& gid = (*gIt);
            CORE::CString gPrefix = prefix + "Group:" + gid + ":";

            CGroupDef group;
            group.m_id = gid;
            group.m_safeId = SanitizeIdentifier( gid );
            group.m_displayName = params.GetValueAlways( gPrefix + "DisplayName" ).AsString( gid, true );
            group.m_description = params.GetValueAlways( gPrefix + "Description" ).AsString( CORE::CString::Empty, true );
            group.m_exeModules = ParseCsvList( params.GetValueAlways( gPrefix + "Modules" ).AsString( CORE::CString::Empty, true ) );
            group.m_defaultSelected = CORE::StringToBool( params.GetValueAlways( gPrefix + "DefaultSelected" ).AsString( "true", true ), true );
            group.m_expanded = CORE::StringToBool( params.GetValueAlways( gPrefix + "Expanded" ).AsString( group.m_defaultSelected ? "true" : "false", true ), group.m_defaultSelected );
            CORE::CString defaultSubDir = groupIds.size() > 1 ? gid : CORE::CString::Empty;
            group.m_installSubDir = params.GetValueAlways( gPrefix + "InstallSubDir" ).AsString( defaultSubDir, true ).ReplaceChar( '\\', '/' );
            group.m_serviceName = params.GetValueAlways( gPrefix + "ServiceName" ).AsString( CORE::CString::Empty, true );
            group.m_installScript = params.GetValueAlways( gPrefix + "InstallScript" ).AsString( CORE::CString::Empty, true );
            group.m_uninstallScript = params.GetValueAlways( gPrefix + "UninstallScript" ).AsString( CORE::CString::Empty, true );
            if ( !group.m_installScript.IsNULLOrEmpty() )
                group.m_installScript = CORE::RelativePath( group.m_installScript, true );
            if ( !group.m_uninstallScript.IsNULLOrEmpty() )
                group.m_uninstallScript = CORE::RelativePath( group.m_uninstallScript, true );

            TNameVector shortcuts = ParseCsvList( params.GetValueAlways( gPrefix + "Shortcuts" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t s = 0; s < shortcuts.size(); ++s )
            {
                Int32 colon = shortcuts[ s ].HasChar( ':', true );
                if ( colon > 0 )
                {
                    CShortcutDef sc;
                    sc.m_moduleName = shortcuts[ s ].SubstrToIndex( (UInt32) colon, true ).Trim( true ).Trim( false );
                    sc.m_displayName = shortcuts[ s ].CutChars( (UInt32) ( colon + 1 ), true ).Trim( true ).Trim( false );
                    if ( !sc.m_moduleName.IsNULLOrEmpty() && !sc.m_displayName.IsNULLOrEmpty() )
                        group.m_shortcuts.push_back( sc );
                }
            }

            TNameVector configDirs = ParseCsvList( params.GetValueAlways( gPrefix + "ConfigDirs" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t c = 0; c < configDirs.size(); ++c )
            {
                Int32 colon = configDirs[ c ].HasChar( ':', true );
                if ( colon > 0 )
                {
                    CConfigDirDef cd;
                    cd.m_moduleName = configDirs[ c ].SubstrToIndex( (UInt32) colon, true ).Trim( true ).Trim( false );
                    cd.m_relDir = configDirs[ c ].CutChars( (UInt32) ( colon + 1 ), true ).Trim( true ).Trim( false );
                    if ( !cd.m_moduleName.IsNULLOrEmpty() && !cd.m_relDir.IsNULLOrEmpty() )
                        group.m_configDirs.push_back( cd );
                }
            }

            group.m_includeModuleDataDirs = CORE::StringToBool( params.GetValueAlways( gPrefix + "IncludeModuleDataDirs" ).AsString( "true", true ), true );

            TNameVector extraFiles = ParseCsvList( params.GetValueAlways( gPrefix + "ExtraFiles" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t ef = 0; ef < extraFiles.size(); ++ef )
            {
                // Split on the LAST ':' so Windows drive letters like C:\... remain intact
                Int32 colon = extraFiles[ ef ].HasChar( ':', false );
                if ( colon > 0 )
                {
                    CExtraFileDef item;
                    item.m_srcPath = extraFiles[ ef ].SubstrToIndex( (UInt32) colon, true ).Trim( true ).Trim( false );
                    item.m_destRelPath = extraFiles[ ef ].CutChars( (UInt32) ( colon + 1 ), true ).Trim( true ).Trim( false ).ReplaceChar( '\\', '/' );
                    if ( !item.m_srcPath.IsNULLOrEmpty() && !item.m_destRelPath.IsNULLOrEmpty() )
                    {
                        item.m_srcPath = CORE::RelativePath( item.m_srcPath, true );
                        group.m_extraFiles.push_back( item );
                    }
                }
            }

            TNameVector optPacks = ParseCsvList( params.GetValueAlways( gPrefix + "OptionalPackFiles" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t op = 0; op < optPacks.size(); ++op )
            {
                TStringVector parts = optPacks[ op ].ParseElements( ':', false );
                if ( parts.size() >= 3 )
                {
                    COptionalPackDef pack;
                    pack.m_cmakeVar = parts[ 0 ].Trim( true ).Trim( false );
                    pack.m_destRelDir = parts[ 1 ].Trim( true ).Trim( false ).ReplaceChar( '\\', '/' );
                    pack.m_destFileName = parts[ 2 ].Trim( true ).Trim( false );
                    if ( !pack.m_cmakeVar.IsNULLOrEmpty() && !pack.m_destFileName.IsNULLOrEmpty() )
                        group.m_optionalPacks.push_back( pack );
                }
            }

            if ( group.m_exeModules.empty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: group '" + gid + "' of installer '" + id + "' has no Modules configured" );
                installerOk = false;
                break;
            }

            bool groupResolved = installer.m_isAddon
                ? ResolveAddonGroupGraph( projectInfo, installer, group )
                : ResolveGroupGraph( projectInfo, installer.m_platform, installer.m_bundledCompanions, group );
            if ( !groupResolved )
            {
                installerOk = false;
                break;
            }

            // Default version from the first executable module's SemVer
            if ( installer.m_version.IsNULLOrEmpty() && !group.m_exeModules.empty() )
            {
                CModuleInfoEntryPtr firstExe = projectInfo.GetModuleInfoEntry( group.m_exeModules[ 0 ], installer.m_platform );
                installer.m_version = GetModuleSemVerShort( firstExe, installer.m_platform );
            }

            installer.m_groups.push_back( group );
            ++gIt;
        }

        if ( installer.m_version.IsNULLOrEmpty() )
            installer.m_version = "0.1.0";

        if ( !installerOk )
        {
            totalSuccess = false;
            ++idIt;
            continue;
        }

        CORE::CString installerDir = CORE::CombinePath( nsisOutRoot, id );
        if ( !CORE::CreateDirs( installerDir ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: Failed to create output directory: " + installerDir );
            totalSuccess = false;
            ++idIt;
            continue;
        }

        if ( installer.m_isAddon )
        {
            CORE::CString scriptsDir = CORE::CombinePath( installerDir, "scripts" );
            if ( !CORE::CreateDirs( scriptsDir ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: Failed to create scripts directory: " << scriptsDir );
                totalSuccess = false;
            }
            else
            {
                CORE::CString markerText = "Addon auto-load option marker for " + installer.m_id + ".\n";
                totalSuccess = WriteGeneratedFile( scriptsDir, "addon-" + installer.m_safeId + "-autoload.txt", markerText ) && totalSuccess;
                if ( !installer.m_targetIniFiles.empty() )
                    totalSuccess = WriteGeneratedFile( scriptsDir, "update-" + installer.m_id + "-plugins.ps1", GenerateAddonIniUpdaterPs1( projectInfo, installer ) ) && totalSuccess;
            }
            totalSuccess = WriteGeneratedFile( installerDir, "installer-addon-hooks.nsh", GenerateAddonHooksNsh( installer ) ) && totalSuccess;
        }

        totalSuccess = WriteGeneratedFile( installerDir, "installer-defines.nsh", GenerateNshDefines( installer ) ) && totalSuccess;
        totalSuccess = WriteGeneratedFile( installerDir, "installer-install.nsh", GenerateNshInstall( projectInfo, installer ) ) && totalSuccess;
        totalSuccess = WriteGeneratedFile( installerDir, "installer-uninstall.nsh", GenerateNshUninstall( installer ) ) && totalSuccess;
        totalSuccess = WriteGeneratedFile( installerDir, "CMakeLists.txt", GenerateCMakeLists( projectInfo, installer, installerDir ) ) && totalSuccess;
        totalSuccess = WriteGeneratedFile( installerDir, "installer-manifest.json", GenerateManifestJson( projectInfo, installer ) ) && totalSuccess;
        totalSuccess = WriteGeneratedFile( installerDir, "build-installer.ps1", GenerateBuildScriptPs1( projectInfo, installer, installerDir, absOutputDir ) ) && totalSuccess;

        ++idIt;
    }

    return totalSuccess;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
