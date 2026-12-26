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

#include <deque>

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

struct SShortcutDef
{
    CORE::CString moduleName;
    CORE::CString displayName;
};

struct SConfigDirDef
{
    CORE::CString moduleName;
    CORE::CString relDir;
};

struct SPluginInfo
{
    CORE::CString moduleName;
    CORE::CString componentId;
    CORE::CString description;
    TNameSet crossDeps;              // other selectable plugins in this group that this plugin requires
    TNameSet exclusiveModules;       // this plugin + any helper shared libs not in core or crossDeps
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

typedef GUCEF::vector< SShortcutDef >      TShortcutVector;
typedef GUCEF::vector< SConfigDirDef >     TConfigDirVector;
typedef GUCEF::vector< SPluginInfo >       TPluginInfoVector;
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

struct SGroupDef
{
    CORE::CString id;
    CORE::CString safeId;
    CORE::CString displayName;
    CORE::CString description;
    TNameVector exeModules;
    bool defaultSelected;
    bool expanded;
    CORE::CString installSubDir;
    TShortcutVector shortcuts;
    TConfigDirVector configDirs;
    bool includeModuleDataDirs;
    TExtraFileVector extraFiles;
    TOptionalPackVector optionalPacks;
    CORE::CString installScript;
    CORE::CString uninstallScript;
    CORE::CString serviceName;

    // Resolved dependency graph
    TNameSet coreModules;
    TNameSet foldedOptionalModules;
    TNameSet excludedBaseModules;
    TPluginInfoVector selectablePlugins;
};

typedef GUCEF::vector< SGroupDef > TGroupDefVector;

struct SInstallerDef
{
    CORE::CString id;
    CORE::CString safeId;
    CORE::CString displayName;
    CORE::CString vendor;
    CORE::CString contact;
    CORE::CString description;
    CORE::CString version;
    CORE::CString installDir;
    CORE::CString registryKey;
    CORE::CString platform;
    CORE::CString iconFile;
    CORE::CString extraDefinesNsh;
    CORE::CString extraInstallNsh;
    CORE::CString extraUninstallNsh;
    GUCEF::map< CORE::CString, TNameVector > bundledCompanions;
    TGroupDefVector groups;

    // Additive (plugin-addon) installer fields (active when isAddon == true)
    bool isAddon;
    CORE::CString baseRegistryKey;
    CORE::CString baseVendor;
    CORE::CString baseDisplayName;
    CORE::CString baseInstallDir;
    CORE::CString baseInstallSubDir;
    TNameVector baseModules;
    TNameVector baseMarkerFiles;
    CORE::CString additiveTarget;
    TNameVector targetIniFiles;
    CORE::CString pluginGroupName;
    CORE::CString pluginGroupPriority;
    bool defaultAutoLoad;
    TPluginIniMetaMap pluginIniMeta;
    TNameSet baseCoreModules;
};

/*-------------------------------------------------------------------------*/

static CORE::CString
ToForwardSlashes( const CORE::CString& path )
{GUCEF_TRACE;

    return path.ReplaceChar( '\\', '/' );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
ToBackSlashes( const CORE::CString& path )
{GUCEF_TRACE;

    return path.ReplaceChar( '/', '\\' );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
TrimStr( const CORE::CString& text )
{GUCEF_TRACE;

    return text.Trim( true ).Trim( false );
}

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
        CORE::CString item = TrimStr( (*i) );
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

    CORE::CString norm = ToForwardSlashes( path );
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
        CORE::CString rest = ToForwardSlashes( CORE::GetRelativePathToOtherPathRoot( dependencyProject->rootDir, absPath, false ) );
        if ( rest.IsNULLOrEmpty() || rest == "." )
            return "${" + dependencyProject->rootVariable + "}";
        return "${" + dependencyProject->rootVariable + "}/" + rest;
    }

    CORE::CString rel = ToForwardSlashes( CORE::GetRelativePathToOtherPathRoot( installerDir, absPath, false ) );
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

    std::deque< CORE::CString > queue;
    TNameSet visited;

    TNameSet::const_iterator s = seedModules.begin();
    while ( s != seedModules.end() )
    {
        if ( visited.insert( (*s) ).second )
            queue.push_back( (*s) );
        ++s;
    }

    while ( !queue.empty() )
    {
        CORE::CString currentName = queue.front();
        queue.pop_front();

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
                   SGroupDef& group                                                   )
{GUCEF_TRACE;

    TNameSet seedModules;
    TNameVector::const_iterator m = group.exeModules.begin();
    while ( m != group.exeModules.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m), platform );
        if ( entry.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: group '" + group.id +
                "' references module '" + (*m) + "' which was not found for platform '" + platform + "'" );
            return false;
        }
        seedModules.insert( entry->GetConsensusName() );
        ++m;
    }

    TNameSet candidateOptional;
    CollectRequiredClosure( projectInfo, seedModules, platform, group.coreModules, candidateOptional );

    // Identify companion plugins bundled with a primary selectable plugin in this group
    TNameSet bundledCompanionNames;
    GUCEF::map< CORE::CString, TNameVector >::const_iterator bIt = bundledCompanions.begin();
    while ( bIt != bundledCompanions.end() )
    {
        const CORE::CString& primaryName = (*bIt).first;
        if ( candidateOptional.find( primaryName ) != candidateOptional.end() &&
             group.coreModules.find( primaryName ) == group.coreModules.end() )
        {
            const TNameVector& companions = (*bIt).second;
            for ( size_t ci = 0; ci < companions.size(); ++ci )
            {
                if ( candidateOptional.find( companions[ ci ] ) != candidateOptional.end() &&
                     group.coreModules.find( companions[ ci ] ) == group.coreModules.end() )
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
        if ( group.coreModules.find( pluginName ) != group.coreModules.end() )
        {
            group.foldedOptionalModules.insert( pluginName );
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: optional runtime dependency '" + pluginName +
                "' of group '" + group.id + "' is also required via build/link or non-optional runtime dependencies; bundling in " +
                group.safeId + "_core" );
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

    // Build SPluginInfo entries with cross-plugin deps and exclusive module sets
    sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        const TNameSet& closure = pluginClosures[ pluginName ];
        CModuleInfoEntryPtr pluginEntry = projectInfo.GetModuleInfoEntry( pluginName, platform );

        SPluginInfo pInfo;
        pInfo.moduleName = pluginName;
        pInfo.componentId = group.safeId + "_plugin_" + SanitizeIdentifier( pluginName );
        pInfo.description = GetModuleDescription( pluginEntry, platform );

        // Detect cross-plugin dependencies: any other selectable plugin Q inside closure[P]
        TNameSet coveredByCrossDeps;
        TNameSet::const_iterator q = selectableNames.begin();
        while ( q != selectableNames.end() )
        {
            const CORE::CString& otherName = (*q);
            if ( otherName != pluginName && closure.find( otherName ) != closure.end() )
            {
                pInfo.crossDeps.insert( otherName );
                const TNameSet& otherClosure = pluginClosures[ otherName ];
                coveredByCrossDeps.insert( otherClosure.begin(), otherClosure.end() );
            }
            ++q;
        }

        // Exclusive modules = closure[P] - core - coveredByCrossDeps (always includes P itself)
        pInfo.exclusiveModules.insert( pluginName );
        TNameSet::const_iterator cm = closure.begin();
        while ( cm != closure.end() )
        {
            if ( group.coreModules.find( (*cm) ) == group.coreModules.end() &&
                 coveredByCrossDeps.find( (*cm) ) == coveredByCrossDeps.end() )
            {
                pInfo.exclusiveModules.insert( (*cm) );
            }
            ++cm;
        }

        group.selectablePlugins.push_back( pInfo );
        ++sp;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ResolveAddonGroupGraph( const CProjectInfo& projectInfo                                   ,
                        const SInstallerDef& installer                                    ,
                        SGroupDef& group                                                  )
{GUCEF_TRACE;

    const CORE::CString& platform = installer.platform;
    const TNameSet& baseCore = installer.baseCoreModules;

    TNameSet seedModules;
    TNameVector::const_iterator m = group.exeModules.begin();
    while ( m != group.exeModules.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m), platform );
        if ( entry.IsNULL() )
            entry = projectInfo.GetModuleInfoEntry( (*m) );
        if ( entry.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: addon group '" << group.id <<
                "' references module '" << (*m) << "' which was not found for platform '" << platform << "'" );
            return false;
        }
        seedModules.insert( entry->GetConsensusName() );
        ++m;
    }

    // Identify companion plugins bundled with a primary selectable plugin
    TNameSet bundledCompanionNames;
    GUCEF::map< CORE::CString, TNameVector >::const_iterator bIt = installer.bundledCompanions.begin();
    while ( bIt != installer.bundledCompanions.end() )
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
        GUCEF::map< CORE::CString, TNameVector >::const_iterator bc = installer.bundledCompanions.find( pluginName );
        if ( bc != installer.bundledCompanions.end() )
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
                group.excludedBaseModules.insert( (*cm) );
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

    // Build SPluginInfo entries with cross-plugin deps and exclusive module sets (minus base product core)
    sp = selectableNames.begin();
    while ( sp != selectableNames.end() )
    {
        const CORE::CString& pluginName = (*sp);
        const TNameSet& closure = pluginClosures[ pluginName ];
        CModuleInfoEntryPtr pluginEntry = projectInfo.GetModuleInfoEntry( pluginName, platform );
        if ( pluginEntry.IsNULL() )
            pluginEntry = projectInfo.GetModuleInfoEntry( pluginName );

        SPluginInfo pInfo;
        pInfo.moduleName = pluginName;
        pInfo.componentId = group.safeId + "_plugin_" + SanitizeIdentifier( pluginName );
        TPluginIniMetaMap::const_iterator metaIt = installer.pluginIniMeta.find( pluginName );
        if ( metaIt != installer.pluginIniMeta.end() && !metaIt->second.m_description.IsNULLOrEmpty() )
            pInfo.description = metaIt->second.m_description;
        else
            pInfo.description = GetModuleDescription( pluginEntry, platform );

        TNameSet coveredByCrossDeps;
        TNameSet::const_iterator q = selectableNames.begin();
        while ( q != selectableNames.end() )
        {
            const CORE::CString& otherName = (*q);
            if ( otherName != pluginName && closure.find( otherName ) != closure.end() )
            {
                pInfo.crossDeps.insert( otherName );
                const TNameSet& otherClosure = pluginClosures[ otherName ];
                coveredByCrossDeps.insert( otherClosure.begin(), otherClosure.end() );
            }
            ++q;
        }

        // Always include the plugin itself unless it is already part of baseCore
        if ( baseCore.find( pluginName ) == baseCore.end() )
            pInfo.exclusiveModules.insert( pluginName );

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
                group.coreModules.insert( modName );
            }
            else
            {
                pInfo.exclusiveModules.insert( modName );
            }
            ++cm;
        }

        group.selectablePlugins.push_back( pInfo );
        ++sp;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateAddonHooksNsh( const SInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString nsh;
    nsh += "; Generated by ProjectGenerator (nsis) for additive installer '" + installer.id + "'.\n";
    nsh += "; Do not edit: regenerate from ProjectGenerator.ini.\n\n";

    CORE::CString baseVendor = NsisEscapeString( installer.baseVendor );
    CORE::CString baseKey = NsisEscapeString( installer.baseRegistryKey );
    CORE::CString baseDisplay = NsisEscapeString( installer.baseDisplayName );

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
    if ( !installer.baseMarkerFiles.empty() )
    {
        for ( size_t i = 0; i < installer.baseMarkerFiles.size(); ++i )
        {
            CORE::CString marker = NsisEscapeString( ToBackSlashes( installer.baseMarkerFiles[ i ] ) );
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
                            const SInstallerDef& installer   )
{GUCEF_TRACE;

    CORE::CString ps;
    ps += "# Generated by ProjectGenerator (nsis) for additive installer '" + installer.id + "'.\n";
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
    ps += "$AddonId = '" + PsSingleQuoteEscape( installer.id ) + "'\n";
    ps += "$DefaultGroupName = '" + PsSingleQuoteEscape( installer.pluginGroupName ) + "'\n";
    ps += "$GroupPriority = '" + PsSingleQuoteEscape( installer.pluginGroupPriority ) + "'\n";
    ps += "$BeginMarker = \"; >>> BEGIN GUCEF_ADDON:$AddonId >>>\"\n";
    ps += "$EndMarker   = \"; <<< END GUCEF_ADDON:$AddonId <<<\"\n\n";

    ps += "$TargetIniFiles = @(\n";
    for ( size_t i = 0; i < installer.targetIniFiles.size(); ++i )
    {
        CORE::CString iniRel = ToBackSlashes( installer.targetIniFiles[ i ] );
        ps += "    '" + PsSingleQuoteEscape( iniRel ) + "'";
        if ( i + 1 < installer.targetIniFiles.size() )
            ps += ",";
        ps += "\n";
    }
    ps += ")\n\n";

    ps += "$PluginCatalog = @(\n";
    bool firstPlugin = true;
    TGroupDefVector::const_iterator g = installer.groups.begin();
    while ( g != installer.groups.end() )
    {
        TPluginInfoVector::const_iterator p = g->selectablePlugins.begin();
        while ( p != g->selectablePlugins.end() )
        {
            if ( !firstPlugin )
                ps += ",\n";
            firstPlugin = false;

            TPluginIniMetaMap::const_iterator mIt = installer.pluginIniMeta.find( p->moduleName );
            CORE::CString pType = ( mIt != installer.pluginIniMeta.end() && !mIt->second.m_pluginType.IsNULLOrEmpty() )
                                  ? mIt->second.m_pluginType : CORE::CString( "GucefGenericPlugin" );
            CORE::CString pLoadFail = ( mIt != installer.pluginIniMeta.end() && !mIt->second.m_loadFailAllowed.IsNULLOrEmpty() )
                                      ? mIt->second.m_loadFailAllowed : CORE::CString( "true" );
            CORE::CString pParam = ( mIt != installer.pluginIniMeta.end() ) ? mIt->second.m_param : CORE::CString::Empty;
            CORE::CString pGroup = ( mIt != installer.pluginIniMeta.end() && !mIt->second.m_groupName.IsNULLOrEmpty() )
                                   ? mIt->second.m_groupName : installer.pluginGroupName;
            CORE::CString pDesc = p->description;
            if ( pDesc.IsNULLOrEmpty() )
                pDesc = "Addon plugin " + p->moduleName;
            pDesc = pDesc.ReplaceSubstr( "\r\n", " " ).ReplaceSubstr( "\n", " " ).ReplaceSubstr( "\"", "'" );

            CORE::CString altName = p->moduleName + "_d";
            CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( p->moduleName, installer.platform );
            if ( entry.IsNULL() )
                entry = projectInfo.GetModuleInfoEntry( p->moduleName );
            CORE::CString fileName = p->moduleName;
            if ( !entry.IsNULL() )
            {
                CORE::CString targetName = entry->GetModuleTargetName( installer.platform, true );
                if ( !targetName.IsNULLOrEmpty() )
                {
                    fileName = targetName;
                    altName = targetName + "_d";
                }
            }

            ps += "    @{ Name = '" + PsSingleQuoteEscape( p->moduleName ) +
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
GenerateNshDefines( const SInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";

    if ( !installer.extraDefinesNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.extraDefinesNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra defines from " + ExtractFileName( installer.extraDefinesNsh ) + " ----\n";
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
                    const SInstallerDef& installer  )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    // Include here (in addition to installer-defines.nsh) because CPack 4.2 overwrites CPACK_NSIS_DEFINES internally
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";
    if ( installer.platform == KnownPlatforms::Win64 )
    {
        content += "  ${IfNot} ${RunningX64}\n";
        content += "    MessageBox MB_OK|MB_ICONSTOP \"" + NsisEscapeString( installer.displayName ) + " requires 64-bit Windows.\" /SD IDOK\n";
        content += "    SetErrorLevel 3\n";
        content += "    Abort\n";
        content += "  ${EndIf}\n";
        // Remove any stale 64-bit Uninstall shadow key and restore 32-bit view so CPack's
        // registry entries stay in one hive instead of splitting across WOW6432Node and HKLM64.
        content += "  SetRegView 64\n";
        content += "  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + NsisEscapeString( installer.registryKey ) + "\"\n";
        content += "  SetRegView 32\n";
    }

    // Conditional Start Menu shortcuts (only for executables actually installed)
    TGroupDefVector::const_iterator g = installer.groups.begin();
    while ( g != installer.groups.end() )
    {
        const SGroupDef& group = (*g);
        CORE::CString subDirBack = ToBackSlashes( group.installSubDir );
        CORE::CString binPath = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\bin" ) : ( "$INSTDIR\\" + subDirBack + "\\bin" );

        TShortcutVector::const_iterator sc = group.shortcuts.begin();
        while ( sc != group.shortcuts.end() )
        {
            CModuleInfoEntryPtr scEntry = projectInfo.GetModuleInfoEntry( sc->moduleName, installer.platform );
            CORE::CString exeFile = !scEntry.IsNULL() ? GetModuleBinaryFileName( scEntry, installer.platform ) : ( sc->moduleName + ".exe" );
            if ( exeFile.IsNULLOrEmpty() )
                exeFile = sc->moduleName + ".exe";
            CORE::CString exePath = binPath + "\\" + exeFile;
            CORE::CString label = "skip_shortcut_" + group.safeId + "_" + SanitizeIdentifier( sc->moduleName );
            content += "\n";
            content += "  IfFileExists \"" + exePath + "\" 0 " + label + "\n";
            content += "    CreateDirectory \"$SMPROGRAMS\\$STARTMENU_FOLDER\"\n";
            content += "    SetOutPath \"" + binPath + "\"\n";
            content += "    CreateShortCut \"$SMPROGRAMS\\$STARTMENU_FOLDER\\" + NsisEscapeString( sc->displayName ) + ".lnk\" \"" + exePath + "\"\n";
            content += "  " + label + ":\n";
            ++sc;
        }

        if ( !group.installScript.IsNULLOrEmpty() )
        {
            CORE::CString scriptFile = ExtractFileName( group.installScript );
            CORE::CString groupInstDir = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR" ) : ( "$INSTDIR\\" + subDirBack );
            CORE::CString scriptPath = groupInstDir + "\\scripts\\" + scriptFile;
            CORE::CString skipLabel = "skip_install_script_" + group.safeId;

            content += "\n";
            content += "  IfFileExists \"" + scriptPath + "\" 0 " + skipLabel + "\n";
            content += "    StrCpy $R2 \"\"\n";
            if ( !group.serviceName.IsNULLOrEmpty() )
            {
                content += "    ReadRegStr $R3 HKLM \"SYSTEM\\CurrentControlSet\\Services\\" + NsisEscapeString( group.serviceName ) + "\" \"ImagePath\"\n";
                content += "    ${If} $R3 != \"\"\n";
                content += "      StrCpy $R2 \" -Upgrade\"\n";
                content += "    ${EndIf}\n";
            }
            content += "    DetailPrint \"Configuring " + NsisEscapeString( group.displayName ) + "\"\n";
            content += "    ${DisableX64FSRedirection}\n";
            content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + scriptPath + "\" -InstallDir \"" + groupInstDir + "\"$R2'\n";
            content += "    Pop $R4\n";
            content += "    ${EnableX64FSRedirection}\n";
            content += "    ${If} $R4 != \"0\"\n";
            content += "      MessageBox MB_OK|MB_ICONSTOP \"Failed to configure " + NsisEscapeString( group.displayName ) + " (exit code $R4).\" /SD IDOK\n";
            content += "      SetErrorLevel 2\n";
            content += "      Abort\n";
            content += "    ${EndIf}\n";
            content += "  " + skipLabel + ":\n";
        }
        ++g;
    }

    if ( installer.isAddon && !installer.targetIniFiles.empty() )
    {
        CORE::CString baseSubBack = ToBackSlashes( installer.baseInstallSubDir );
        CORE::CString scriptsDir = baseSubBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\scripts" ) : ( "$INSTDIR\\" + baseSubBack + "\\scripts" );
        CORE::CString updaterPath = scriptsDir + "\\update-" + installer.id + "-plugins.ps1";
        CORE::CString skipLabel = "skip_addon_ini_install_" + installer.safeId;

        content += "\n  ; ---- Update host product INI files for addon '" + installer.id + "' ----\n";
        content += "  IfFileExists \"" + updaterPath + "\" 0 " + skipLabel + "\n";
        content += "    StrCpy $R1 \"false\"\n";
        content += "    SectionGetFlags ${addon_autoload} $R0\n";
        content += "    IntOp $R0 $R0 & ${SF_SELECTED}\n";
        content += "    ${If} $R0 != 0\n";
        content += "      StrCpy $R1 \"true\"\n";
        content += "    ${EndIf}\n";
        content += "    StrCpy $R2 \"\"\n";
        TGroupDefVector::const_iterator ag = installer.groups.begin();
        while ( ag != installer.groups.end() )
        {
            TPluginInfoVector::const_iterator ap = ag->selectablePlugins.begin();
            while ( ap != ag->selectablePlugins.end() )
            {
                content += "    SectionGetFlags ${" + ap->componentId + "} $R0\n";
                content += "    IntOp $R0 $R0 & ${SF_SELECTED}\n";
                content += "    ${If} $R0 != 0\n";
                content += "      ${If} $R2 != \"\"\n";
                content += "        StrCpy $R2 \"$R2," + NsisEscapeString( ap->moduleName ) + "\"\n";
                content += "      ${Else}\n";
                content += "        StrCpy $R2 \"" + NsisEscapeString( ap->moduleName ) + "\"\n";
                content += "      ${EndIf}\n";
                content += "    ${EndIf}\n";
                ++ap;
            }
            ++ag;
        }
        content += "    DetailPrint \"Updating configuration for " + NsisEscapeString( installer.displayName ) + "\"\n";
        content += "    ${DisableX64FSRedirection}\n";
        content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + updaterPath + "\" -Action Install -InstallDir \"$INSTDIR\" -AutoLoad \"$R1\" -Plugins \"$R2\"'\n";
        content += "    Pop $R4\n";
        content += "    ${EnableX64FSRedirection}\n";
        content += "    ${If} $R4 != \"0\"\n";
        content += "      MessageBox MB_OK|MB_ICONEXCLAMATION \"Warning: updating host configuration for " + NsisEscapeString( installer.displayName ) + " returned exit code $R4.\" /SD IDOK\n";
        content += "    ${EndIf}\n";
        content += "  " + skipLabel + ":\n";
    }

    if ( !installer.extraInstallNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.extraInstallNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra install commands from " + ExtractFileName( installer.extraInstallNsh ) + " ----\n";
            content += extra;
            if ( content.Length() == 0 || content[ content.Length() - 1 ] != '\n' )
                content += "\n";
        }
    }

    return content;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GenerateNshUninstall( const SInstallerDef& installer )
{GUCEF_TRACE;

    CORE::CString content;
    content += "; Generated by ProjectGenerator (nsis). Do not edit: regenerate from ProjectGenerator.ini.\n";
    // Include here (in addition to installer-defines.nsh) because CPack 4.2 overwrites CPACK_NSIS_DEFINES internally
    content += "  !include \"LogicLib.nsh\"\n";
    content += "  !include \"x64.nsh\"\n";
    if ( installer.platform == KnownPlatforms::Win64 )
    {
        content += "  SetRegView 64\n";
        content += "  DeleteRegKey HKLM \"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" + NsisEscapeString( installer.registryKey ) + "\"\n";
        content += "  SetRegView 32\n";
    }

    if ( installer.isAddon && !installer.targetIniFiles.empty() )
    {
        CORE::CString baseSubBack = ToBackSlashes( installer.baseInstallSubDir );
        CORE::CString scriptsDir = baseSubBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR\\scripts" ) : ( "$INSTDIR\\" + baseSubBack + "\\scripts" );
        CORE::CString updaterPath = scriptsDir + "\\update-" + installer.id + "-plugins.ps1";
        CORE::CString skipLabel = "skip_addon_ini_uninstall_" + installer.safeId;

        content += "\n  ; ---- Remove addon '" + installer.id + "' block from host INI files before deleting files ----\n";
        content += "  IfFileExists \"" + updaterPath + "\" 0 " + skipLabel + "\n";
        content += "    DetailPrint \"Removing configuration entries for " + NsisEscapeString( installer.displayName ) + "\"\n";
        content += "    ${DisableX64FSRedirection}\n";
        content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + updaterPath + "\" -Action Uninstall -InstallDir \"$INSTDIR\"'\n";
        content += "    Pop $R0\n";
        content += "    ${EnableX64FSRedirection}\n";
        content += "    ${If} $R0 != \"0\"\n";
        content += "      DetailPrint \"Warning: failed to remove addon configuration entries (exit code $R0).\"\n";
        content += "    ${EndIf}\n";
        content += "  " + skipLabel + ":\n";
    }

    TGroupDefVector::const_iterator g = installer.groups.begin();
    while ( g != installer.groups.end() )
    {
        const SGroupDef& group = (*g);
        CORE::CString subDirBack = ToBackSlashes( group.installSubDir );

        if ( !group.uninstallScript.IsNULLOrEmpty() )
        {
            CORE::CString scriptFile = ExtractFileName( group.uninstallScript );
            CORE::CString groupInstDir = subDirBack.IsNULLOrEmpty() ? CORE::CString( "$INSTDIR" ) : ( "$INSTDIR\\" + subDirBack );
            CORE::CString scriptPath = groupInstDir + "\\scripts\\" + scriptFile;
            CORE::CString skipLabel = "skip_uninstall_script_" + group.safeId;

            content += "\n";
            content += "  IfFileExists \"" + scriptPath + "\" 0 " + skipLabel + "\n";
            content += "    DetailPrint \"Removing " + NsisEscapeString( group.displayName ) + "\"\n";
            content += "    ${DisableX64FSRedirection}\n";
            content += "    nsExec::ExecToLog '\"$SYSDIR\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + scriptPath + "\"'\n";
            content += "    Pop $R0\n";
            content += "    ${EnableX64FSRedirection}\n";
            content += "    ${If} $R0 != \"0\"\n";
            content += "      MessageBox MB_OK|MB_ICONEXCLAMATION \"Failed to cleanly remove " + NsisEscapeString( group.displayName ) + " (exit code $R0).\" /SD IDOK\n";
            content += "    ${EndIf}\n";
            content += "  " + skipLabel + ":\n";
        }

        TShortcutVector::const_iterator sc = group.shortcuts.begin();
        while ( sc != group.shortcuts.end() )
        {
            content += "  Delete \"$SMPROGRAMS\\$START_MENU\\" + NsisEscapeString( sc->displayName ) + ".lnk\"\n";
            ++sc;
        }
        ++g;
    }

    if ( !installer.extraUninstallNsh.IsNULLOrEmpty() )
    {
        CORE::CString extra;
        if ( CORE::LoadTextFileAsString( installer.extraUninstallNsh, extra, true, "\n" ) )
        {
            content += "\n  ; ---- Extra uninstall commands from " + ExtractFileName( installer.extraUninstallNsh ) + " ----\n";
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
                    const SInstallerDef& installer    ,
                    const CORE::CString& installerDir )
{GUCEF_TRACE;

    TUsedRootMap usedRoots;
    CORE::CString body;

    // Collect unique targets
    TNameSet uniqueTargets;
    TNameVector targetList;
    if ( installer.isAddon )
    {
        if ( !installer.additiveTarget.IsNULLOrEmpty() )
        {
            targetList.push_back( installer.additiveTarget );
            uniqueTargets.insert( installer.additiveTarget );
        }
    }
    else
    {
        TGroupDefVector::const_iterator tg = installer.groups.begin();
        while ( tg != installer.groups.end() )
        {
            TNameVector::const_iterator m = tg->exeModules.begin();
            while ( m != tg->exeModules.end() )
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
    TGroupDefVector::const_iterator g = installer.groups.begin();
    while ( g != installer.groups.end() )
    {
        const SGroupDef& group = (*g);
        CORE::CString coreComp = group.safeId + "_core";
        allComponents.push_back( coreComp );

        body += "# ---------------------------------------------------------------------------\n";
        body += "# Group: " + group.displayName + " (" + group.id + ")\n";
        body += "# ---------------------------------------------------------------------------\n";
        if ( !group.foldedOptionalModules.empty() )
        {
            body += "# NOTE: The following Optional=\"true\" runtime dependencies are also required\n";
            body += "# via build/link or non-optional runtime dependencies and are bundled in " + coreComp + ":\n";
            TNameSet::const_iterator f = group.foldedOptionalModules.begin();
            while ( f != group.foldedOptionalModules.end() )
            {
                body += "#   - " + (*f) + "\n";
                ++f;
            }
        }
        if ( !group.excludedBaseModules.empty() )
        {
            body += "# NOTE: The following modules belong to the base product and are excluded from this addon:\n";
            TNameSet::const_iterator eb = group.excludedBaseModules.begin();
            while ( eb != group.excludedBaseModules.end() )
            {
                body += "#   - " + (*eb) + "\n";
                ++eb;
            }
        }

        AppendInstallModuleFiles( body, projectInfo, installerDir, installer.platform, group.coreModules, group.installSubDir, coreComp, group.includeModuleDataDirs, usedRoots );

        // Config dirs
        CORE::CString binDest = JoinSubDir( group.installSubDir, "bin" );
        TConfigDirVector::const_iterator cd = group.configDirs.begin();
        while ( cd != group.configDirs.end() )
        {
            CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( cd->moduleName, installer.platform );
            if ( !entry.IsNULL() )
            {
                CORE::CString absConfigDir = CORE::CombinePath( entry->GetAbsolutePathToModuleRootDir(), cd->relDir );
                if ( CORE::DirExists( absConfigDir ) )
                {
                    CORE::CString configExpr = ResolveCMakePath( projectInfo, installerDir, absConfigDir, usedRoots );
                    CORE::CString varPrefix = "CFG_" + group.safeId.Uppercase() + "_" + SanitizeIdentifier( cd->moduleName ).Uppercase();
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
        TExtraFileVector::const_iterator ef = group.extraFiles.begin();
        while ( ef != group.extraFiles.end() )
        {
            if ( CORE::FileExists( ef->m_srcPath ) )
            {
                CORE::CString srcExpr = ResolveCMakePath( projectInfo, installerDir, ef->m_srcPath, usedRoots );
                CORE::CString destNorm = ToForwardSlashes( ef->m_destRelPath );
                Int32 lastSlash = destNorm.HasChar( '/', false );
                CORE::CString destDir = lastSlash >= 0 ? destNorm.SubstrToIndex( (UInt32) lastSlash, true ) : CORE::CString::Empty;
                CORE::CString destFile = lastSlash >= 0 ? destNorm.CutChars( (UInt32) ( lastSlash + 1 ), true ) : destNorm;
                destDir = JoinSubDir( group.installSubDir, destDir );
                if ( destDir.IsNULLOrEmpty() )
                    destDir = ".";
                body += "install( FILES \"" + srcExpr + "\" DESTINATION \"" + destDir + "\" RENAME \"" + CMakeEscape( destFile ) + "\" COMPONENT " + coreComp + " )\n";
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CNsisInstallerGenerator: extra file '" << ef->m_srcPath <<
                    "' in group '" << group.id << "' was not found and will be skipped" );
            }
            ++ef;
        }

        // Optional resource pack files
        TOptionalPackVector::const_iterator op = group.optionalPacks.begin();
        while ( op != group.optionalPacks.end() )
        {
            CORE::CString packVar = "GUCEF_PACK_" + SanitizeIdentifier( op->m_cmakeVar ).Uppercase();
            CORE::CString destDir = JoinSubDir( group.installSubDir, op->m_destRelDir );
            if ( destDir.IsNULLOrEmpty() )
                destDir = ".";
            body += "# Optional resource pack: " + op->m_destFileName + "\n";
            body += "set( " + packVar + " \"\" )\n";
            body += "if( " + op->m_cmakeVar + " AND EXISTS \"${" + op->m_cmakeVar + "}\" )\n";
            body += "    set( " + packVar + " \"${" + op->m_cmakeVar + "}\" )\n";
            body += "else()\n";
            body += "    foreach( dir IN LISTS GUCEF_NSIS_BIN_SEARCH_DIRS )\n";
            body += "        if( EXISTS \"${dir}/../" + ToForwardSlashes( JoinSubDir( op->m_destRelDir, op->m_destFileName ) ) + "\" )\n";
            body += "            get_filename_component( " + packVar + " \"${dir}/../" + ToForwardSlashes( JoinSubDir( op->m_destRelDir, op->m_destFileName ) ) + "\" ABSOLUTE )\n";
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
        CORE::CString scriptsDest = JoinSubDir( group.installSubDir, "scripts" );
        if ( !group.installScript.IsNULLOrEmpty() )
        {
            CORE::CString expr = ResolveCMakePath( projectInfo, installerDir, group.installScript, usedRoots );
            body += "install( FILES \"" + expr + "\" DESTINATION \"" + scriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }
        if ( !group.uninstallScript.IsNULLOrEmpty() )
        {
            CORE::CString expr = ResolveCMakePath( projectInfo, installerDir, group.uninstallScript, usedRoots );
            body += "install( FILES \"" + expr + "\" DESTINATION \"" + scriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }

        // Addon INI updater script installed with the first group's core component
        if ( installer.isAddon && g == installer.groups.begin() && !installer.targetIniFiles.empty() )
        {
            CORE::CString addonScriptsDest = JoinSubDir( installer.baseInstallSubDir, "scripts" );
            body += "install( FILES \"${CMAKE_CURRENT_SOURCE_DIR}/scripts/update-" + installer.id + "-plugins.ps1\" DESTINATION \"" + addonScriptsDest + "\" COMPONENT " + coreComp + " )\n";
        }

        // Selectable plugins
        TPluginInfoVector::const_iterator p = group.selectablePlugins.begin();
        while ( p != group.selectablePlugins.end() )
        {
            allComponents.push_back( p->componentId );
            body += "\n# Optional plugin: " + p->moduleName + "\n";
            AppendInstallModuleFiles( body, projectInfo, installerDir, installer.platform, p->exclusiveModules, group.installSubDir, p->componentId, group.includeModuleDataDirs, usedRoots );
            ++p;
        }
        body += "\n";
        ++g;
    }

    // Auto-load toggle component for addon installers
    if ( installer.isAddon )
    {
        CORE::CString addonScriptsDest = JoinSubDir( installer.baseInstallSubDir, "scripts" );
        allComponents.push_back( "addon_autoload" );
        body += "# Addon auto-load option marker\n";
        body += "install( FILES \"${CMAKE_CURRENT_SOURCE_DIR}/scripts/addon-" + installer.safeId + "-autoload.txt\" DESTINATION \"" + addonScriptsDest + "\" COMPONENT addon_autoload )\n\n";
    }

    CORE::CString iconExpr;
    if ( !installer.iconFile.IsNULLOrEmpty() )
        iconExpr = ResolveCMakePath( projectInfo, installerDir, installer.iconFile, usedRoots );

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
    out += "project( " + SanitizeIdentifier( installer.id ) + "WindowsInstaller NONE )\n\n";
    out += "set( STAGING_BIN_DIR \"\" CACHE PATH \"Optional single directory containing built .exe and .dll files\" )\n";
    out += "set( INSTALLER_VERSION \"" + CMakeEscape( installer.version ) + "\" CACHE STRING \"Version of the installer package\" )\n";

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
    TGroupDefVector::const_iterator pg = installer.groups.begin();
    while ( pg != installer.groups.end() )
    {
        TOptionalPackVector::const_iterator op = pg->optionalPacks.begin();
        while ( op != pg->optionalPacks.end() )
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
            CORE::CString fallbackRel = ToForwardSlashes( CORE::GetRelativePathToOtherPathRoot( installerDir, dep->rootDir, false ) );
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
    out += "set( CPACK_PACKAGE_NAME \"" + CMakeEscape( installer.id ) + "\" )\n";
    out += "set( CPACK_PACKAGE_VENDOR \"" + CMakeEscape( installer.vendor ) + "\" )\n";
    if ( !installer.contact.IsNULLOrEmpty() )
        out += "set( CPACK_PACKAGE_CONTACT \"" + CMakeEscape( installer.contact ) + "\" )\n";
    out += "set( CPACK_PACKAGE_DESCRIPTION_SUMMARY \"" + CMakeEscape( installer.description ) + "\" )\n";
    out += "set( CPACK_PACKAGE_VERSION \"${INSTALLER_VERSION}\" )\n";
    out += "set( CPACK_PACKAGE_FILE_NAME \"" + CMakeEscape( installer.id ) + "-${INSTALLER_VERSION}-setup\" )\n";
    // Escape backslashes twice: once for CMakeLists.txt parsing and once for CPackConfig.cmake parsing
    CORE::CString effectiveInstallDir = installer.isAddon ? installer.baseInstallDir : installer.installDir;
    out += "set( CPACK_PACKAGE_INSTALL_DIRECTORY \"" + CMakeEscape( ToBackSlashes( effectiveInstallDir ).ReplaceSubstr( "\\", "\\\\" ) ) + "\" )\n";
    out += "set( CPACK_PACKAGE_INSTALL_REGISTRY_KEY \"" + CMakeEscape( installer.registryKey ) + "\" )\n";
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

    out += "set( CPACK_NSIS_PACKAGE_NAME \"" + CMakeEscape( installer.displayName ) + "\" )\n";
    out += "set( CPACK_NSIS_DISPLAY_NAME \"" + CMakeEscape( installer.displayName ) + "\" )\n";
    if ( !installer.contact.IsNULLOrEmpty() )
        out += "set( CPACK_NSIS_CONTACT \"${CPACK_PACKAGE_CONTACT}\" )\n";
    out += "set( CPACK_NSIS_INSTALL_ROOT \"$PROGRAMFILES64\" )\n";
    out += "set( CPACK_NSIS_COMPRESSOR \"/SOLID lzma\" )\n";
    out += "set( CPACK_NSIS_MODIFY_PATH OFF )\n";
    out += "set( CPACK_NSIS_IGNORE_LICENSE_PAGE ON )\n";
    if ( installer.isAddon )
    {
        out += "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL OFF )\n";
        out += "set( CPACK_NSIS_UNINSTALL_NAME \"Uninstall-" + CMakeEscape( installer.id ) + "\" )\n";
    }
    else
    {
        out += "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON )\n";
    }

    if ( !installer.iconFile.IsNULLOrEmpty() )
    {
        out += "file( TO_NATIVE_PATH \"" + iconExpr + "\" GUCEF_NSIS_ICON_NATIVE )\n";
        out += "string( REPLACE \"\\\\\" \"\\\\\\\\\" GUCEF_NSIS_ICON_CPACK \"${GUCEF_NSIS_ICON_NATIVE}\" )\n";
        out += "set( CPACK_NSIS_MUI_ICON \"${GUCEF_NSIS_ICON_CPACK}\" )\n";
        out += "set( CPACK_NSIS_MUI_UNIICON \"${GUCEF_NSIS_ICON_CPACK}\" )\n";
    }

    // Set Installed Apps icon to the first declared shortcut executable when present
    CORE::CString installedIcon;
    g = installer.groups.begin();
    while ( g != installer.groups.end() && installedIcon.IsNULLOrEmpty() )
    {
        const SGroupDef& group = (*g);
        if ( !group.shortcuts.empty() )
        {
            const SShortcutDef& sc = group.shortcuts[ 0 ];
            CModuleInfoEntryPtr scEntry = projectInfo.GetModuleInfoEntry( sc.moduleName, installer.platform );
            CORE::CString exeFile = !scEntry.IsNULL() ? GetModuleBinaryFileName( scEntry, installer.platform ) : ( sc.moduleName + ".exe" );
            if ( exeFile.IsNULLOrEmpty() )
                exeFile = sc.moduleName + ".exe";
            CORE::CString subDirBack = ToBackSlashes( group.installSubDir );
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
    g = installer.groups.begin();
    while ( g != installer.groups.end() )
    {
        const SGroupDef& group = (*g);
        out += "cpack_add_component_group( " + group.safeId + "\n";
        out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( group.displayName ) + "\"\n";
        if ( !group.description.IsNULLOrEmpty() )
            out += "    DESCRIPTION \"" + CPackDescriptionEscape( group.description ) + "\"\n";
        if ( group.expanded )
            out += "    EXPANDED\n";
        out += "    BOLD_TITLE )\n";

        out += "cpack_add_component( " + group.safeId + "_core\n";
        out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( group.displayName + " Core" ) + "\"\n";
        if ( !group.description.IsNULLOrEmpty() )
            out += "    DESCRIPTION \"" + CPackDescriptionEscape( group.description ) + "\"\n";
        out += "    GROUP " + group.safeId;
        if ( !group.defaultSelected )
            out += "\n    DISABLED";
        out += " )\n";

        if ( !group.selectablePlugins.empty() )
        {
            CORE::CString pluginsGroupId = group.safeId + "_plugins";
            out += "cpack_add_component_group( " + pluginsGroupId + "\n";
            out += "    DISPLAY_NAME \"Plugins\"\n";
            out += "    DESCRIPTION \"Optional plugins for " + CPackDescriptionEscape( group.displayName ) + "\"\n";
            out += "    PARENT_GROUP " + group.safeId;
            if ( group.expanded )
                out += "\n    EXPANDED";
            out += " )\n";

            TPluginInfoVector::const_iterator p = group.selectablePlugins.begin();
            while ( p != group.selectablePlugins.end() )
            {
                out += "cpack_add_component( " + p->componentId + "\n";
                out += "    DISPLAY_NAME \"" + CPackDescriptionEscape( p->moduleName ) + "\"\n";
                if ( !p->description.IsNULLOrEmpty() )
                    out += "    DESCRIPTION \"" + CPackDescriptionEscape( p->description ) + "\"\n";
                out += "    GROUP " + pluginsGroupId + "\n";
                out += "    DEPENDS " + group.safeId + "_core";
                TNameSet::const_iterator cd = p->crossDeps.begin();
                while ( cd != p->crossDeps.end() )
                {
                    out += " " + group.safeId + "_plugin_" + SanitizeIdentifier( (*cd) );
                    ++cd;
                }
                if ( !group.defaultSelected )
                    out += "\n    DISABLED";
                out += " )\n";
                ++p;
            }
        }
        out += "\n";
        ++g;
    }

    if ( installer.isAddon )
    {
        out += "cpack_add_component( addon_autoload\n";
        out += "    DISPLAY_NAME \"Enable plugins for automatic loading on startup\"\n";
        out += "    DESCRIPTION \"Set LoadImmediately=true for the installed plugins in the host product configuration\"";
        if ( !installer.defaultAutoLoad )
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
                      const SInstallerDef& installer  )
{GUCEF_TRACE;

    TNameSet uniqueTargets;
    TNameVector targetList;
    if ( installer.isAddon )
    {
        if ( !installer.additiveTarget.IsNULLOrEmpty() )
        {
            targetList.push_back( installer.additiveTarget );
            uniqueTargets.insert( installer.additiveTarget );
        }
    }
    else
    {
        TGroupDefVector::const_iterator g = installer.groups.begin();
        while ( g != installer.groups.end() )
        {
            TNameVector::const_iterator m = g->exeModules.begin();
            while ( m != g->exeModules.end() )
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
    json += "  \"id\": \"" + JsonEscape( installer.id ) + "\",\n";
    json += "  \"type\": \"" + CORE::CString( installer.isAddon ? "addon" : "product" ) + "\",\n";
    if ( installer.isAddon )
    {
        json += "  \"baseRegistryKey\": \"" + JsonEscape( installer.baseRegistryKey ) + "\",\n";
        json += "  \"baseVendor\": \"" + JsonEscape( installer.baseVendor ) + "\",\n";
        json += "  \"targetIniFiles\": " + WriteJsonStringArray( installer.targetIniFiles ) + ",\n";
        json += "  \"pluginGroupName\": \"" + JsonEscape( installer.pluginGroupName ) + "\",\n";
        json += "  \"defaultAutoLoad\": " + CORE::CString( installer.defaultAutoLoad ? "true" : "false" ) + ",\n";
    }
    json += "  \"displayName\": \"" + JsonEscape( installer.displayName ) + "\",\n";
    json += "  \"vendor\": \"" + JsonEscape( installer.vendor ) + "\",\n";
    json += "  \"version\": \"" + JsonEscape( installer.version ) + "\",\n";
    json += "  \"platform\": \"" + JsonEscape( installer.platform ) + "\",\n";
    json += "  \"projectName\": \"" + JsonEscape( projectInfo.GetProjectName() ) + "\",\n";
    json += "  \"targets\": " + WriteJsonStringArray( targetList ) + ",\n";
    json += "  \"groups\": [\n";
    for ( size_t gi = 0; gi < installer.groups.size(); ++gi )
    {
        const SGroupDef& group = installer.groups[ gi ];
        json += "    {\n";
        json += "      \"id\": \"" + JsonEscape( group.id ) + "\",\n";
        json += "      \"displayName\": \"" + JsonEscape( group.displayName ) + "\",\n";
        json += "      \"defaultSelected\": " + CORE::CString( group.defaultSelected ? "true" : "false" ) + ",\n";
        json += "      \"installSubDir\": \"" + JsonEscape( group.installSubDir ) + "\",\n";
        json += "      \"modules\": " + WriteJsonStringArray( group.exeModules ) + ",\n";
        json += "      \"coreModules\": " + WriteJsonStringArrayFromSet( group.coreModules ) + ",\n";
        json += "      \"foldedOptionalModules\": " + WriteJsonStringArrayFromSet( group.foldedOptionalModules ) + ",\n";
        if ( installer.isAddon )
            json += "      \"excludedBaseModules\": " + WriteJsonStringArrayFromSet( group.excludedBaseModules ) + ",\n";
        json += "      \"optionalPlugins\": [\n";
        for ( size_t pi = 0; pi < group.selectablePlugins.size(); ++pi )
        {
            const SPluginInfo& p = group.selectablePlugins[ pi ];
            json += "        { \"module\": \"" + JsonEscape( p.moduleName ) + "\", "
                    "\"component\": \"" + JsonEscape( p.componentId ) + "\", "
                    "\"crossDeps\": " + WriteJsonStringArrayFromSet( p.crossDeps ) + ", "
                    "\"exclusiveModules\": " + WriteJsonStringArrayFromSet( p.exclusiveModules ) + " }";
            if ( pi + 1 < group.selectablePlugins.size() )
                json += ",";
            json += "\n";
        }
        json += "      ]\n";
        json += "    }";
        if ( gi + 1 < installer.groups.size() )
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
                        const SInstallerDef& installer    ,
                        const CORE::CString& installerDir ,
                        const CORE::CString& outputDir    )
{GUCEF_TRACE;

    CORE::CString relToRoot = ToBackSlashes( CORE::GetRelativePathToOtherPathRoot( installerDir, outputDir, false ) );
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
    ps += "if ( $OutDir -eq \"\" ) { $OutDir = Join-Path $ProjectRoot \"common\\bin\\" + installer.id + "-windows-installer\" }\n";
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

        SInstallerDef installer;
        installer.id = id;
        installer.safeId = SanitizeIdentifier( id );
        installer.displayName = params.GetValueAlways( prefix + "DisplayName" ).AsString( id, true );
        installer.vendor = params.GetValueAlways( prefix + "Vendor" ).AsString( "Vanvelzen LLC", true );
        installer.contact = params.GetValueAlways( prefix + "Contact" ).AsString( CORE::CString::Empty, true );
        installer.description = params.GetValueAlways( prefix + "Description" ).AsString( installer.displayName, true );
        installer.version = params.GetValueAlways( prefix + "Version" ).AsString( CORE::CString::Empty, true );
        installer.installDir = params.GetValueAlways( prefix + "InstallDir" ).AsString( id, true );
        installer.registryKey = params.GetValueAlways( prefix + "RegistryKey" ).AsString( id, true );
        installer.platform = params.GetValueAlways( prefix + "Platform" ).AsString( KnownPlatforms::Win64, true ).Lowercase();
        installer.iconFile = params.GetValueAlways( prefix + "Icon" ).AsString( CORE::CString::Empty, true );
        installer.extraDefinesNsh = params.GetValueAlways( prefix + "ExtraDefinesNsh" ).AsString( CORE::CString::Empty, true );
        installer.extraInstallNsh = params.GetValueAlways( prefix + "ExtraInstallNsh" ).AsString( CORE::CString::Empty, true );
        installer.extraUninstallNsh = params.GetValueAlways( prefix + "ExtraUninstallNsh" ).AsString( CORE::CString::Empty, true );

        if ( !installer.iconFile.IsNULLOrEmpty() )
            installer.iconFile = CORE::RelativePath( installer.iconFile, true );
        if ( !installer.extraDefinesNsh.IsNULLOrEmpty() )
            installer.extraDefinesNsh = CORE::RelativePath( installer.extraDefinesNsh, true );
        if ( !installer.extraInstallNsh.IsNULLOrEmpty() )
            installer.extraInstallNsh = CORE::RelativePath( installer.extraInstallNsh, true );
        if ( !installer.extraUninstallNsh.IsNULLOrEmpty() )
            installer.extraUninstallNsh = CORE::RelativePath( installer.extraUninstallNsh, true );

        CORE::CString installerType = params.GetValueAlways( prefix + "Type" ).AsString( "product", true ).Lowercase();
        installer.isAddon = ( installerType == "addon" );
        installer.defaultAutoLoad = true;
        if ( installer.isAddon )
        {
            installer.baseRegistryKey = params.GetValueAlways( prefix + "BaseRegistryKey" ).AsString( CORE::CString::Empty, true );
            installer.baseVendor = params.GetValueAlways( prefix + "BaseVendor" ).AsString( installer.vendor, true );
            installer.baseDisplayName = params.GetValueAlways( prefix + "BaseDisplayName" ).AsString( installer.baseRegistryKey, true );
            installer.baseInstallDir = params.GetValueAlways( prefix + "BaseInstallDir" ).AsString( installer.installDir, true );
            installer.baseInstallSubDir = ToForwardSlashes( params.GetValueAlways( prefix + "BaseInstallSubDir" ).AsString( CORE::CString::Empty, true ) );
            installer.baseModules = ParseCsvList( params.GetValueAlways( prefix + "BaseModules" ).AsString( CORE::CString::Empty, true ) );
            installer.baseMarkerFiles = ParseCsvList( params.GetValueAlways( prefix + "BaseMarkerFiles" ).AsString( CORE::CString::Empty, true ) );
            installer.targetIniFiles = ParseCsvList( params.GetValueAlways( prefix + "TargetIniFiles" ).AsString( CORE::CString::Empty, true ) );
            installer.pluginGroupName = params.GetValueAlways( prefix + "PluginGroupName" ).AsString( "addon_" + installer.safeId, true );
            installer.pluginGroupPriority = params.GetValueAlways( prefix + "PluginGroupPriority" ).AsString( "50", true );
            installer.defaultAutoLoad = CORE::StringToBool( params.GetValueAlways( prefix + "DefaultAutoLoad" ).AsString( "true", true ), true );

            CORE::CString addTarget = params.GetValueAlways( prefix + "AdditiveTarget" ).AsString( CORE::CString::Empty, true );
            if ( !addTarget.IsNULLOrEmpty() )
            {
                if ( addTarget.HasSubstr( "_addon_", true ) < 0 )
                    addTarget = projectInfo.GetProjectName() + "_addon_" + addTarget;
                installer.additiveTarget = addTarget;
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
                    CORE::CString modName = TrimStr( rest.SubstrToIndex( (UInt32) colon, true ) );
                    CORE::CString field = TrimStr( rest.CutChars( (UInt32) ( colon + 1 ), true ) ).Lowercase();
                    CORE::CString val = params.GetValueAlways( metaKeys[ mk ] ).AsString( CORE::CString::Empty, true );
                    if ( !modName.IsNULLOrEmpty() )
                    {
                        CPluginIniMeta& meta = installer.pluginIniMeta[ modName ];
                        if ( field == "type" ) meta.m_pluginType = val;
                        else if ( field == "description" ) meta.m_description = val;
                        else if ( field == "param" ) meta.m_param = val;
                        else if ( field == "loadfailallowed" ) meta.m_loadFailAllowed = val;
                        else if ( field == "groupname" ) meta.m_groupName = val;
                    }
                }
            }

            // Compute base product core closure to exclude already-shipped DLLs from addon payload
            if ( !installer.baseModules.empty() )
            {
                TNameSet baseSeed;
                for ( size_t bi = 0; bi < installer.baseModules.size(); ++bi )
                {
                    CModuleInfoEntryPtr bEntry = projectInfo.GetModuleInfoEntry( installer.baseModules[ bi ], installer.platform );
                    if ( bEntry.IsNULL() )
                        bEntry = projectInfo.GetModuleInfoEntry( installer.baseModules[ bi ] );
                    if ( !bEntry.IsNULL() )
                        baseSeed.insert( bEntry->GetConsensusName() );
                }
                TNameSet baseOptionalIgnored;
                CollectRequiredClosure( projectInfo, baseSeed, installer.platform, installer.baseCoreModules, baseOptionalIgnored );
            }

            // Auto-derive host directory validation marker files when not explicitly specified
            if ( installer.baseMarkerFiles.empty() )
            {
                CORE::CString subDirBack = ToBackSlashes( installer.baseInstallSubDir );
                for ( size_t bi = 0; bi < installer.baseModules.size(); ++bi )
                {
                    CModuleInfoEntryPtr bEntry = projectInfo.GetModuleInfoEntry( installer.baseModules[ bi ], installer.platform );
                    if ( !bEntry.IsNULL() && MODULETYPE_EXECUTABLE == bEntry->GetModuleType( installer.platform ) )
                    {
                        CORE::CString exeFile = GetModuleBinaryFileName( bEntry, installer.platform );
                        if ( !exeFile.IsNULLOrEmpty() )
                        {
                            CORE::CString relExe = subDirBack.IsNULLOrEmpty() ? ( "bin\\" + exeFile ) : ( subDirBack + "\\bin\\" + exeFile );
                            installer.baseMarkerFiles.push_back( relExe );
                        }
                    }
                }
                for ( size_t ii = 0; ii < installer.targetIniFiles.size(); ++ii )
                    installer.baseMarkerFiles.push_back( ToBackSlashes( installer.targetIniFiles[ ii ] ) );
            }
        }

        // Optional companion plugin bundling: nsisgen:Installer:<id>:BundleWithPlugin:<primary>=<companion1,companion2>
        CORE::CString bundlePrefix = prefix + "BundleWithPlugin:";
        TStringVector bundleKeys = params.GetKeysWithWildcardKeyMatch( bundlePrefix + "*", '*', true );
        for ( size_t bk = 0; bk < bundleKeys.size(); ++bk )
        {
            CORE::CString primary = TrimStr( bundleKeys[ bk ].CutChars( bundlePrefix.Length(), true ) );
            TNameVector companions = ParseCsvList( params.GetValueAlways( bundleKeys[ bk ] ).AsString( CORE::CString::Empty, true ) );
            if ( !primary.IsNULLOrEmpty() && !companions.empty() )
                installer.bundledCompanions[ primary ] = companions;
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

            SGroupDef group;
            group.id = gid;
            group.safeId = SanitizeIdentifier( gid );
            group.displayName = params.GetValueAlways( gPrefix + "DisplayName" ).AsString( gid, true );
            group.description = params.GetValueAlways( gPrefix + "Description" ).AsString( CORE::CString::Empty, true );
            group.exeModules = ParseCsvList( params.GetValueAlways( gPrefix + "Modules" ).AsString( CORE::CString::Empty, true ) );
            group.defaultSelected = CORE::StringToBool( params.GetValueAlways( gPrefix + "DefaultSelected" ).AsString( "true", true ), true );
            group.expanded = CORE::StringToBool( params.GetValueAlways( gPrefix + "Expanded" ).AsString( group.defaultSelected ? "true" : "false", true ), group.defaultSelected );
            CORE::CString defaultSubDir = groupIds.size() > 1 ? gid : CORE::CString::Empty;
            group.installSubDir = ToForwardSlashes( params.GetValueAlways( gPrefix + "InstallSubDir" ).AsString( defaultSubDir, true ) );
            group.serviceName = params.GetValueAlways( gPrefix + "ServiceName" ).AsString( CORE::CString::Empty, true );
            group.installScript = params.GetValueAlways( gPrefix + "InstallScript" ).AsString( CORE::CString::Empty, true );
            group.uninstallScript = params.GetValueAlways( gPrefix + "UninstallScript" ).AsString( CORE::CString::Empty, true );
            if ( !group.installScript.IsNULLOrEmpty() )
                group.installScript = CORE::RelativePath( group.installScript, true );
            if ( !group.uninstallScript.IsNULLOrEmpty() )
                group.uninstallScript = CORE::RelativePath( group.uninstallScript, true );

            TNameVector shortcuts = ParseCsvList( params.GetValueAlways( gPrefix + "Shortcuts" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t s = 0; s < shortcuts.size(); ++s )
            {
                Int32 colon = shortcuts[ s ].HasChar( ':', true );
                if ( colon > 0 )
                {
                    SShortcutDef sc;
                    sc.moduleName = TrimStr( shortcuts[ s ].SubstrToIndex( (UInt32) colon, true ) );
                    sc.displayName = TrimStr( shortcuts[ s ].CutChars( (UInt32) ( colon + 1 ), true ) );
                    if ( !sc.moduleName.IsNULLOrEmpty() && !sc.displayName.IsNULLOrEmpty() )
                        group.shortcuts.push_back( sc );
                }
            }

            TNameVector configDirs = ParseCsvList( params.GetValueAlways( gPrefix + "ConfigDirs" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t c = 0; c < configDirs.size(); ++c )
            {
                Int32 colon = configDirs[ c ].HasChar( ':', true );
                if ( colon > 0 )
                {
                    SConfigDirDef cd;
                    cd.moduleName = TrimStr( configDirs[ c ].SubstrToIndex( (UInt32) colon, true ) );
                    cd.relDir = TrimStr( configDirs[ c ].CutChars( (UInt32) ( colon + 1 ), true ) );
                    if ( !cd.moduleName.IsNULLOrEmpty() && !cd.relDir.IsNULLOrEmpty() )
                        group.configDirs.push_back( cd );
                }
            }

            group.includeModuleDataDirs = CORE::StringToBool( params.GetValueAlways( gPrefix + "IncludeModuleDataDirs" ).AsString( "true", true ), true );

            TNameVector extraFiles = ParseCsvList( params.GetValueAlways( gPrefix + "ExtraFiles" ).AsString( CORE::CString::Empty, true ) );
            for ( size_t ef = 0; ef < extraFiles.size(); ++ef )
            {
                // Split on the LAST ':' so Windows drive letters like C:\... remain intact
                Int32 colon = extraFiles[ ef ].HasChar( ':', false );
                if ( colon > 0 )
                {
                    CExtraFileDef item;
                    item.m_srcPath = TrimStr( extraFiles[ ef ].SubstrToIndex( (UInt32) colon, true ) );
                    item.m_destRelPath = ToForwardSlashes( TrimStr( extraFiles[ ef ].CutChars( (UInt32) ( colon + 1 ), true ) ) );
                    if ( !item.m_srcPath.IsNULLOrEmpty() && !item.m_destRelPath.IsNULLOrEmpty() )
                    {
                        item.m_srcPath = CORE::RelativePath( item.m_srcPath, true );
                        group.extraFiles.push_back( item );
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
                    pack.m_cmakeVar = TrimStr( parts[ 0 ] );
                    pack.m_destRelDir = ToForwardSlashes( TrimStr( parts[ 1 ] ) );
                    pack.m_destFileName = TrimStr( parts[ 2 ] );
                    if ( !pack.m_cmakeVar.IsNULLOrEmpty() && !pack.m_destFileName.IsNULLOrEmpty() )
                        group.optionalPacks.push_back( pack );
                }
            }

            if ( group.exeModules.empty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: group '" + gid + "' of installer '" + id + "' has no Modules configured" );
                installerOk = false;
                break;
            }

            bool groupResolved = installer.isAddon
                ? ResolveAddonGroupGraph( projectInfo, installer, group )
                : ResolveGroupGraph( projectInfo, installer.platform, installer.bundledCompanions, group );
            if ( !groupResolved )
            {
                installerOk = false;
                break;
            }

            // Default version from the first executable module's SemVer
            if ( installer.version.IsNULLOrEmpty() && !group.exeModules.empty() )
            {
                CModuleInfoEntryPtr firstExe = projectInfo.GetModuleInfoEntry( group.exeModules[ 0 ], installer.platform );
                installer.version = GetModuleSemVerShort( firstExe, installer.platform );
            }

            installer.groups.push_back( group );
            ++gIt;
        }

        if ( installer.version.IsNULLOrEmpty() )
            installer.version = "0.1.0";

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

        if ( installer.isAddon )
        {
            CORE::CString scriptsDir = CORE::CombinePath( installerDir, "scripts" );
            if ( !CORE::CreateDirs( scriptsDir ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: Failed to create scripts directory: " << scriptsDir );
                totalSuccess = false;
            }
            else
            {
                CORE::CString markerText = "Addon auto-load option marker for " + installer.id + ".\n";
                totalSuccess = WriteGeneratedFile( scriptsDir, "addon-" + installer.safeId + "-autoload.txt", markerText ) && totalSuccess;
                if ( !installer.targetIniFiles.empty() )
                    totalSuccess = WriteGeneratedFile( scriptsDir, "update-" + installer.id + "-plugins.ps1", GenerateAddonIniUpdaterPs1( projectInfo, installer ) ) && totalSuccess;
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
