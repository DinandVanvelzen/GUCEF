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

typedef GUCEF::vector< SShortcutDef >  TShortcutVector;
typedef GUCEF::vector< SConfigDirDef > TConfigDirVector;
typedef GUCEF::vector< SPluginInfo >   TPluginInfoVector;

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
    CORE::CString installScript;
    CORE::CString uninstallScript;
    CORE::CString serviceName;

    // Resolved dependency graph
    TNameSet coreModules;
    TNameSet foldedOptionalModules;
    TPluginInfoVector selectablePlugins;
};

typedef GUCEF::vector< SGroupDef > TGroupDefVector;

struct SInstallerDef
{
    CORE::CString id;
    CORE::CString displayName;
    CORE::CString vendor;
    CORE::CString contact;
    CORE::CString description;
    CORE::CString version;
    CORE::CString installDir;
    CORE::CString registryKey;
    CORE::CString platform;
    CORE::CString extraDefinesNsh;
    CORE::CString extraInstallNsh;
    CORE::CString extraUninstallNsh;
    GUCEF::map< CORE::CString, TNameVector > bundledCompanions;
    TGroupDefVector groups;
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
    TStringVector parts = text.ParseElements( ',', false );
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

        CORE::CString dataDir = CORE::CombinePath( entry->GetAbsolutePathToModuleRootDir(), "data" );
        if ( CORE::DirExists( dataDir ) )
        {
            CORE::CString dataExpr = ResolveCMakePath( projectInfo, installerDir, dataDir, usedRoots );
            CORE::CString dataDest = JoinSubDir( installSubDir, "data/" + entry->GetConsensusName() );
            body += "install( DIRECTORY \"" + dataExpr + "/\" DESTINATION \"" + dataDest + "\" COMPONENT " + componentId + " )\n";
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

    // Collect unique executable targets
    TNameSet uniqueTargets;
    TNameVector targetList;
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

    // Install rules per group
    TNameVector allComponents;
    g = installer.groups.begin();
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

        AppendInstallModuleFiles( body, projectInfo, installerDir, installer.platform, group.coreModules, group.installSubDir, coreComp, usedRoots );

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

        // Selectable plugins
        TPluginInfoVector::const_iterator p = group.selectablePlugins.begin();
        while ( p != group.selectablePlugins.end() )
        {
            allComponents.push_back( p->componentId );
            body += "\n# Optional plugin: " + p->moduleName + "\n";
            AppendInstallModuleFiles( body, projectInfo, installerDir, installer.platform, p->exclusiveModules, group.installSubDir, p->componentId, usedRoots );
            ++p;
        }
        body += "\n";
        ++g;
    }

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
    out += "set( CPACK_PACKAGE_INSTALL_DIRECTORY \"" + CMakeEscape( ToBackSlashes( installer.installDir ).ReplaceSubstr( "\\", "\\\\" ) ) + "\" )\n";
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
    out += "set( CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON )\n";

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

    CORE::CString json;
    json += "{\n";
    json += "  \"id\": \"" + JsonEscape( installer.id ) + "\",\n";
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
        installer.displayName = params.GetValueAlways( prefix + "DisplayName" ).AsString( id, true );
        installer.vendor = params.GetValueAlways( prefix + "Vendor" ).AsString( "Vanvelzen LLC", true );
        installer.contact = params.GetValueAlways( prefix + "Contact" ).AsString( CORE::CString::Empty, true );
        installer.description = params.GetValueAlways( prefix + "Description" ).AsString( installer.displayName, true );
        installer.version = params.GetValueAlways( prefix + "Version" ).AsString( CORE::CString::Empty, true );
        installer.installDir = params.GetValueAlways( prefix + "InstallDir" ).AsString( id, true );
        installer.registryKey = params.GetValueAlways( prefix + "RegistryKey" ).AsString( id, true );
        installer.platform = params.GetValueAlways( prefix + "Platform" ).AsString( KnownPlatforms::Win64, true ).Lowercase();
        installer.extraDefinesNsh = params.GetValueAlways( prefix + "ExtraDefinesNsh" ).AsString( CORE::CString::Empty, true );
        installer.extraInstallNsh = params.GetValueAlways( prefix + "ExtraInstallNsh" ).AsString( CORE::CString::Empty, true );
        installer.extraUninstallNsh = params.GetValueAlways( prefix + "ExtraUninstallNsh" ).AsString( CORE::CString::Empty, true );

        if ( !installer.extraDefinesNsh.IsNULLOrEmpty() )
            installer.extraDefinesNsh = CORE::RelativePath( installer.extraDefinesNsh, true );
        if ( !installer.extraInstallNsh.IsNULLOrEmpty() )
            installer.extraInstallNsh = CORE::RelativePath( installer.extraInstallNsh, true );
        if ( !installer.extraUninstallNsh.IsNULLOrEmpty() )
            installer.extraUninstallNsh = CORE::RelativePath( installer.extraUninstallNsh, true );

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

            if ( group.exeModules.empty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CNsisInstallerGenerator: group '" + gid + "' of installer '" + id + "' has no Modules configured" );
                installerOk = false;
                break;
            }

            if ( !ResolveGroupGraph( projectInfo, installer.platform, installer.bundledCompanions, group ) )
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
