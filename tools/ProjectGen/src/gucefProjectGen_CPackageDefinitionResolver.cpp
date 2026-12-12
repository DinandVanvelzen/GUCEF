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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#include "gucefProjectGen_CModuleInfoEntry.h"
#define GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#endif /* GUCEF_PROJECTGEN_CMODULEINFOENTRY_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#include "gucefProjectGen_CPackageDefinitionResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A BinaryPackage module on a platform that names a package and that modules depend on */
struct SNeededPackage
{
    CModuleInfoEntryPtr entry;
    CModuleInfoPtr moduleInfo;
    CORE::CString moduleName;
};

/*-------------------------------------------------------------------------*/

/** The dir of the package as a path from the dir of the definition, with '/' as separator */
CORE::CString
GetPackageDirRelativeToDefinition( const CPackageReference& package )
{GUCEF_TRACE;

    return package.feedName + "/" + CPackageManager::GetPackageDirName( package.externalPackageName );
}

/*-------------------------------------------------------------------------*/

CORE::CString
RebasePath( const CORE::CString& packageDirPrefix, const CORE::CString& path )
{GUCEF_TRACE;

    // what has an environment variable in it or is absolute does not hang off the dir of the package
    if ( CORE::IsAbsolutePath( path ) || 0 == path.HasSubstr( "#$#ENVVAR:", true ) )
        return path;
    return packageDirPrefix + "/" + path.ReplaceChar( '\\', '/' );
}

/*-------------------------------------------------------------------------*/

/**
 *  Adds what the provider wrote about the package to the module: its include dirs, library dirs and the rest of what a
 *  ModuleInfo.xml says. The paths in the file are relative to the dir of the package.
 */
bool
AddPackageDescription( CProjectInfo& projectInfo        ,
                       const CPackageManager& manager   ,
                       const SNeededPackage& needed     ,
                       bool mustBeInPlace               )
{GUCEF_TRACE;

    const CPackageReference& package = needed.moduleInfo->package;
    CORE::CString packageDir = manager.GetPackageDir( package.feedName, package.externalPackageName );
    CORE::CString descriptionFile = CORE::CombinePath( packageDir, CPackageManager::DefinitionsFileName );
    if ( !mustBeInPlace && !CORE::FileExists( descriptionFile ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageDefinitionResolver: Module " + needed.moduleName + " is the package " + package.externalPackageName +
            " of feed " + package.feedName + ", which is not in place. Its paths are not added to the modules that depend on it" );
        return true;
    }
    if ( !CORE::FileExists( descriptionFile ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageDefinitionResolver: Module " + needed.moduleName + " is the package " + package.externalPackageName +
            " of feed " + package.feedName + ", which is not in place: " + descriptionFile + " is missing. Fetch it with packages=fetch" );
        return false;
    }

    CORE::CDataNodeSerializableSettings settings;
    settings.SetUserData( &projectInfo );
    TStringToModuleInfoEntryPtrMap entries;
    if ( !CProjectInfo::DeserializeModuleEntries( descriptionFile, settings, entries ) || entries.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageDefinitionResolver: Unable to read the description of the package, " + descriptionFile );
        return false;
    }

    const CORE::CString prefix = GetPackageDirRelativeToDefinition( package );
    TStringToModuleInfoEntryPtrMap::const_iterator e = entries.begin();
    while ( e != entries.end() )
    {
        CModuleInfoPtr description = (*e).second->FindModuleInfoForPlatform( needed.moduleInfo->GetPlatformName() );
        if ( description.IsNULL() )
            description = (*e).second->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms );
        if ( !description.IsNULL() )
        {
            // paths given relative to the dir of the package
            TStringSetMap includeDirs = description->GetIncludeDirs();
            TStringSetMap::const_iterator i = includeDirs.begin();
            while ( i != includeDirs.end() )
            {
                description->RemoveIncludeDir( (*i).first, false );
                description->AddIncludeDir( RebasePath( prefix, (*i).first ) );
                ++i;
            }
            TStringSet libraryDirs;
            const TStringSet& originalLibraryDirs = description->linkerSettings.GetLibraryPaths();
            TStringSet::const_iterator l = originalLibraryDirs.begin();
            while ( l != originalLibraryDirs.end() )
            {
                libraryDirs.insert( RebasePath( prefix, (*l) ) );
                ++l;
            }
            description->linkerSettings.SetLibraryPaths( libraryDirs );

            description->package.Clear();
            CModuleInfoPtr target = needed.moduleInfo;
            target->Merge( description, true );
        }
        ++e;
    }
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackageDefinitionResolver::ResolvePackageDefinitions( CProjectInfo& projectInfo )
{GUCEF_TRACE;

    TModuleInfoEntryPtrSet binaryPackageModules;
    if ( !projectInfo.FindModulesWithModuleType( MODULETYPE_BINARY_PACKAGE, binaryPackageModules ) )
        return true;

    std::vector< SNeededPackage > neededPackages;
    std::map< CORE::CString, CORE::CStringSet > aliasesPerPackagesDir;

    TModuleInfoEntryPtrSet::const_iterator m = binaryPackageModules.begin();
    while ( m != binaryPackageModules.end() )
    {
        const CModuleInfoEntryPtr& entry = (*m);
        ++m;

        TModuleInfoPtrSet platformInfos;
        entry->FindAllModuleInfoWithModuleType( MODULETYPE_BINARY_PACKAGE, platformInfos );
        TModuleInfoPtrSet::const_iterator p = platformInfos.begin();
        while ( p != platformInfos.end() )
        {
            const CModuleInfoPtr& moduleInfo = (*p);
            ++p;
            if ( !moduleInfo->package.IsSet() )
                continue;

            // a package that nothing depends on is not fetched
            CORE::CString moduleName = entry->GetModuleNameAlways( moduleInfo->GetPlatformName() );
            // the same rule as the merge of binary package info into the modules that depend on it
            TMutableModuleInfoEntryPairVector dependents;
            projectInfo.FindModulesWhichDependOnModuleForPlatform( dependents, moduleInfo->GetPlatformName(), moduleName, false, false );
            if ( dependents.empty() )
                continue;

            SNeededPackage needed;
            needed.entry = entry;
            needed.moduleInfo = moduleInfo;
            needed.moduleName = moduleName;
            neededPackages.push_back( needed );
            aliasesPerPackagesDir[ entry->GetAbsolutePathToModuleRootDir() ].insert( moduleName );
        }
    }
    if ( neededPackages.empty() )
        return true;

    CORE::CString mode = projectInfo.GetSettings().GetValueAlways( "packagesOnGenerate" ).AsString( "lock", true ).Lowercase();
    if ( mode != "lock" && mode != "fetch" && mode != "off" )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageDefinitionResolver: packagesOnGenerate is \"" + mode + "\", it has to be lock, fetch or off" );
        return false;
    }

    if ( mode != "off" )
    {
        std::map< CORE::CString, CORE::CStringSet >::const_iterator d = aliasesPerPackagesDir.begin();
        while ( d != aliasesPerPackagesDir.end() )
        {
            CPackageManager manager( (*d).first );
            manager.SetTargetPlatforms( projectInfo.GetSettings().GetValueAlways( "packagePlatforms" ).AsString( CORE::CString::Empty, true ) );
            if ( !manager.EnsureDefinitions( (*d).second, mode == "lock" ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageDefinitionResolver: Unable to make the packages named in " + (*d).first + " available" );
                return false;
            }
            ++d;
        }
    }

    bool totalSuccess = true;
    for ( size_t i=0; i<neededPackages.size(); ++i )
    {
        CPackageManager manager( neededPackages[ i ].entry->GetAbsolutePathToModuleRootDir() );
        manager.SetTargetPlatforms( projectInfo.GetSettings().GetValueAlways( "packagePlatforms" ).AsString( CORE::CString::Empty, true ) );
        totalSuccess = AddPackageDescription( projectInfo, manager, neededPackages[ i ], mode != "off" ) && totalSuccess;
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
