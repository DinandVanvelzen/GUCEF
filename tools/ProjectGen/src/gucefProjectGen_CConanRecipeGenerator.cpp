/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
 *
 *  Copyright (C) 1998 - 2025.  Dinand Vanvelzen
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

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#include "gucefProjectGen_CConanRecipeGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

// The module roots of CCMakeProjectGenerator decide which modules are packaged and what they need, the recipes follow them
TModuleType
GetCMakeModuleRootType( const CModuleInfoEntryPtr& moduleInfoEntry );

void
GetCMakeModuleRootDependencies( const CProjectInfo& projectInfo   ,
                                const CModuleInfoPtr& moduleInfo  ,
                                const CORE::CString& platformName ,
                                TStringSet& dependencies          );

bool
ShouldModuleBeIgnored( const CModuleInfoEntryPtr& moduleInfo ,
                       const CORE::CString& platformName     );

/*-------------------------------------------------------------------------*/

namespace {

/**
 *  Every module of a CMake build has the common headers on its include path
 */
const CORE::CString commonHeadersModule = "gucefHeaders";

/**
 *  The package of the build files, which the common headers package needs
 */
const CORE::CString buildFilesPackage = "gucef-cmake-dev";

/*-------------------------------------------------------------------------*/

CORE::CString
ToPythonStrings( const TStringSet& values )
{GUCEF_TRACE;

    CORE::CString result;
    TStringSet::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        result += "\"" + (*i) + "\", ";
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  A path relative to the project root with '/' separators, empty when it leaves the project root
 */
CORE::CString
NormalizeProjectPath( const CORE::CString& baseDir, const CORE::CString& relativeDir )
{GUCEF_TRACE;

    if ( CORE::IsAbsolutePath( relativeDir ) || 0 <= relativeDir.HasSubstr( "ENVVAR", true ) )
        return CORE::CString::Empty;

    CORE::CString path = baseDir.ReplaceChar( '\\', '/' ) + "/" + relativeDir.ReplaceChar( '\\', '/' );
    CORE::CString::StringVector parts = path.ParseElements( '/', false );
    CORE::CString::StringVector kept;
    CORE::CString::StringVector::const_iterator i = parts.begin();
    while ( i != parts.end() )
    {
        if ( (*i).IsNULLOrEmpty() || (*i) == "." )
        {
            // nothing to add
        }
        else
        if ( (*i) == ".." )
        {
            if ( kept.empty() )
                return CORE::CString::Empty;
            kept.pop_back();
        }
        else
        {
            kept.push_back( (*i) );
        }
        ++i;
    }

    CORE::CString result;
    for ( size_t n=0; n<kept.size(); ++n )
        result += ( n > 0 ? "/" : "" ) + kept[ n ];
    return result;
}

/*-------------------------------------------------------------------------*/

bool
IsDirAtOrBelow( const CORE::CString& dir, const CORE::CString& rootDir )
{GUCEF_TRACE;

    return dir == rootDir || dir.StartsWith( rootDir + "/" );
}

/*-------------------------------------------------------------------------*/

/**
 *  The dirs of the project the build of a module reads besides its own dir: sources of other dirs that are part of the
 *  module, and include dirs that no module of the project owns
 */
void
GetExtraSourceDirs( const CProjectInfo& projectInfo            ,
                    const CModuleInfoEntryPtr& moduleInfoEntry ,
                    const CORE::CString& moduleDir             ,
                    TStringSet& dirs                           )
{GUCEF_TRACE;

    TStringSet ownedDirs;
    TStringToModuleInfoEntryPtrMap::const_iterator m = projectInfo.modules.begin();
    while ( m != projectInfo.modules.end() )
    {
        if ( !(*m).second.IsNULL() && MODULETYPE_UNDEFINED != GetCMakeModuleRootType( (*m).second ) )
            ownedDirs.insert( (*m).second->GetProjectRelativePathToModuleRootDir().ReplaceChar( '\\', '/' ) );
        ++m;
    }
    // The common headers are part of every build
    ownedDirs.insert( "common/include" );

    TModuleInfoPtrMap::const_iterator p = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( p != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CModuleInfoPtr& moduleInfo = (*p).second;
        for ( int kind=0; kind<2; ++kind )
        {
            const TStringSetMap& map = 0 == kind ? moduleInfo->GetSourceDirs() : moduleInfo->GetIncludeDirs();
            TStringSetMap::const_iterator i = map.begin();
            while ( i != map.end() )
            {
                CORE::CString dir = NormalizeProjectPath( moduleDir, (*i).first );
                if ( !dir.IsNULLOrEmpty() && !IsDirAtOrBelow( dir, moduleDir ) )
                {
                    bool owned = false;
                    TStringSet::const_iterator o = ownedDirs.begin();
                    while ( !owned && o != ownedDirs.end() )
                    {
                        owned = IsDirAtOrBelow( dir, (*o) );
                        ++o;
                    }
                    // sources are part of the module wherever they are, include dirs of other modules come with those
                    if ( 0 == kind || !owned )
                        dirs.insert( dir );
                }
                ++i;
            }
        }
        ++p;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetPlatformRequiresText( const CProjectInfo& projectInfo            ,
                         const CModuleInfoEntryPtr& moduleInfoEntry ,
                         const TStringSet& allPlatformsRequires     )
{GUCEF_TRACE;

    CORE::CString text;
    TModuleInfoPtrMap::const_iterator p = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( p != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        if ( (*p).first != KnownPlatforms::AllPlatforms )
        {
            TStringSet requiredModules;
            GetCMakeModuleRootDependencies( projectInfo, (*p).second, (*p).first, requiredModules );
            requiredModules.erase( moduleInfoEntry->GetConsensusName() );
            TStringSet::const_iterator a = allPlatformsRequires.begin();
            while ( a != allPlatformsRequires.end() )
            {
                requiredModules.erase( (*a) );
                ++a;
            }
            if ( !requiredModules.empty() )
                text += "\"" + (*p).first + "\": ( " + ToPythonStrings( requiredModules ) + "), ";
        }
        ++p;
    }
    return text;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CORE::CString
CConanRecipeGenerator::GetPackageName( const CORE::CString& moduleName )
{GUCEF_TRACE;

    CORE::CString name = moduleName.Lowercase().ReplaceChar( '_', '-' );
    if ( name.StartsWith( "gucef" ) || name.StartsWith( "gup" ) )
        return name;
    return "gucef-" + name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CConanRecipeGenerator::GetPackageName( const CORE::CString& moduleName        ,
                                       const CORE::CString& packageNamePrefix ,
                                       const TStringVector& keepNamePrefixes  )
{GUCEF_TRACE;

    CORE::CString name = moduleName.Lowercase().ReplaceChar( '_', '-' );
    TStringVector::const_iterator i = keepNamePrefixes.begin();
    while ( i != keepNamePrefixes.end() )
    {
        if ( !(*i).IsNULLOrEmpty() && name.StartsWith( (*i).Lowercase() ) )
            return name;
        ++i;
    }
    return packageNamePrefix + name;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The package names of the given modules as dict entries of Python: own modules with the naming of this project */
CORE::CString
GetPackageNamesText( const CProjectInfo& projectInfo        ,
                     const TStringSet& modules              ,
                     const CORE::CString& packageNamePrefix ,
                     const TStringVector& keepNamePrefixes  )
{GUCEF_TRACE;

    CORE::CString text;
    TStringSet::const_iterator m = modules.begin();
    while ( m != modules.end() )
    {
        CModuleInfoEntryPtr entry = projectInfo.GetModuleInfoEntry( (*m) );
        bool ownModule = !entry.IsNULL() && !entry->IsExternalModule();
        CORE::CString packageName = ownModule ? CConanRecipeGenerator::GetPackageName( (*m), packageNamePrefix, keepNamePrefixes )
                                              : CConanRecipeGenerator::GetPackageName( (*m) );
        text += "\"" + (*m) + "\": \"" + packageName + "\", ";
        ++m;
    }
    return text;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CORE::CString
CConanRecipeGenerator::GenerateRecipe( const CProjectInfo& projectInfo            ,
                                       const CModuleInfoEntryPtr& moduleInfoEntry ,
                                       const CORE::CString& recipeTemplate        )
{GUCEF_TRACE;

    TStringVector keepNamePrefixes;
    keepNamePrefixes.push_back( "gucef" );
    keepNamePrefixes.push_back( "gup" );
    return GenerateRecipe( projectInfo, moduleInfoEntry, recipeTemplate, "gucef-", keepNamePrefixes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CConanRecipeGenerator::GenerateRecipe( const CProjectInfo& projectInfo            ,
                                       const CModuleInfoEntryPtr& moduleInfoEntry ,
                                       const CORE::CString& recipeTemplate        ,
                                       const CORE::CString& packageNamePrefix     ,
                                       const TStringVector& keepNamePrefixes      )
{GUCEF_TRACE;

    if ( moduleInfoEntry.IsNULL() || moduleInfoEntry->IsExternalModule() || ShouldModuleBeIgnored( moduleInfoEntry, KnownPlatforms::AllPlatforms ) )
        return CORE::CString::Empty;

    const TModuleType moduleType = GetCMakeModuleRootType( moduleInfoEntry );
    CORE::CString kind;
    CORE::CString packageType;
    switch ( moduleType )
    {
        case MODULETYPE_SHARED_LIBRARY:         { kind = "shared";  packageType = "shared-library"; break; }
        case MODULETYPE_STATIC_LIBRARY:         { kind = "static";  packageType = "static-library"; break; }
        case MODULETYPE_HEADER_INCLUDE_LOCATION:{ kind = "headers"; packageType = "header-library"; break; }
        default:                                { return CORE::CString::Empty; }
    }

    const CORE::CString moduleName = moduleInfoEntry->GetConsensusName();
    const CORE::CString moduleDir = moduleInfoEntry->GetProjectRelativePathToModuleRootDir().ReplaceChar( '\\', '/' );
    const bool isCommonHeadersModule = moduleName == commonHeadersModule;

    // What the module needs, as the module root finds it: the dependencies of all platforms, then those of each platform
    TStringSet requiredModules;
    if ( !isCommonHeadersModule )
        requiredModules.insert( commonHeadersModule );
    TModuleInfoPtrMap::const_iterator p = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( p != moduleInfoEntry->GetModulesPerPlatform().end() )
        GetCMakeModuleRootDependencies( projectInfo, (*p).second, KnownPlatforms::AllPlatforms, requiredModules );
    requiredModules.erase( moduleName );

    TStringSet platforms;
    p = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( p != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        platforms.insert( (*p).first );
        ++p;
    }
    // A module that has no definition for all platforms is only defined for the platforms it names. A module that has one is
    // defined for the platforms whose dependency chains hold it, whether or not it also has an entry of its own for a platform:
    // such an entry only exists when the build order of the platform differs from the one of all platforms
    if ( platforms.find( KnownPlatforms::AllPlatforms ) != platforms.end() )
    {
        TStringSet knownPlatforms;
        projectInfo.GetKnownEnabledPlatforms( knownPlatforms, true );
        TStringSet::const_iterator k = knownPlatforms.begin();
        while ( k != knownPlatforms.end() )
        {
            CModuleDependencyNodePtr dependencyChain;
            if ( projectInfo.TryGetModuleDependencyChain( dependencyChain, moduleInfoEntry->GetConsensusName(), (*k), true ) )
                platforms.insert( (*k) );
            ++k;
        }
    }

    TStringSet extraSourceDirs;
    GetExtraSourceDirs( projectInfo, moduleInfoEntry, moduleDir, extraSourceDirs );

    // The required modules that are no shared libraries have no 'shared' option to pass on to
    TStringSet allRequires = requiredModules;
    p = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( p != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        if ( (*p).first != KnownPlatforms::AllPlatforms )
            GetCMakeModuleRootDependencies( projectInfo, (*p).second, (*p).first, allRequires );
        ++p;
    }
    allRequires.erase( moduleName );
    TStringSet notSharedRequires;
    TStringSet::const_iterator r = allRequires.begin();
    while ( r != allRequires.end() )
    {
        CModuleInfoEntryPtr required = projectInfo.GetModuleInfoEntry( (*r) );
        if ( required.IsNULL() || MODULETYPE_SHARED_LIBRARY != GetCMakeModuleRootType( required ) )
            notSharedRequires.insert( (*r) );
        ++r;
    }

    TStringSet supportRequires;
    if ( isCommonHeadersModule )
        supportRequires.insert( buildFilesPackage );

    CORE::CString description = moduleName;
    CORE::CString recipe = recipeTemplate;
    TStringSet namedModules = allRequires;
    namedModules.insert( moduleName );
    recipe = recipe.ReplaceSubstr( "$#$PACKAGE_NAMES$#$", GetPackageNamesText( projectInfo, namedModules, packageNamePrefix, keepNamePrefixes ) );
    recipe = recipe.ReplaceSubstr( "$#$PROJECT_NAME$#$", projectInfo.GetProjectName() );
    recipe = recipe.ReplaceSubstr( "$#$PACKAGE_NAME$#$", GetPackageName( moduleName, packageNamePrefix, keepNamePrefixes ) );
    recipe = recipe.ReplaceSubstr( "$#$MODULE_DIR$#$", moduleDir );
    recipe = recipe.ReplaceSubstr( "$#$MODULE$#$", moduleName );
    recipe = recipe.ReplaceSubstr( "$#$PACKAGE_TYPE$#$", packageType );
    recipe = recipe.ReplaceSubstr( "$#$SHARED_DEFAULT$#$", "shared" == kind ? "True" : "False" );
    recipe = recipe.ReplaceSubstr( "$#$KIND$#$", kind );
    recipe = recipe.ReplaceSubstr( "$#$PLATFORMS$#$", ToPythonStrings( platforms ) );
    recipe = recipe.ReplaceSubstr( "$#$SUPPORT_REQUIRES$#$", ToPythonStrings( supportRequires ) );
    recipe = recipe.ReplaceSubstr( "$#$PLATFORM_REQUIRES$#$", GetPlatformRequiresText( projectInfo, moduleInfoEntry, requiredModules ) );
    recipe = recipe.ReplaceSubstr( "$#$NOT_SHARED_REQUIRES$#$", ToPythonStrings( notSharedRequires ) );
    recipe = recipe.ReplaceSubstr( "$#$REQUIRES$#$", ToPythonStrings( requiredModules ) );
    recipe = recipe.ReplaceSubstr( "$#$EXTRA_SOURCE_DIRS$#$", ToPythonStrings( extraSourceDirs ) );
    return recipe;
}

/*-------------------------------------------------------------------------*/

bool
CConanRecipeGenerator::GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities = m_capabilities;
    return true;
}

/*-------------------------------------------------------------------------*/

CConanRecipeGenerator::CConanRecipeGenerator( void )
    : CIProjectGenerator()
    , m_capabilities()
{GUCEF_TRACE;

    m_capabilities.AddSupportedPlatform( KnownPlatforms::AllPlatforms );
}

/*-------------------------------------------------------------------------*/

CConanRecipeGenerator::~CConanRecipeGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CConanRecipeGenerator::GenerateProject( const CProjectInfo& projectInfo      ,
                                        const CORE::CString& outputDir       ,
                                        bool addGeneratorCompileTimeToOutput ,
                                        const CORE::CValueList& params       )
{GUCEF_TRACE;

    CORE::CString modulesDir = params.GetValueAlways( "conangen:ModulesDir" ).AsString( CORE::CString::Empty, true );
    if ( modulesDir.IsNULLOrEmpty() )
        modulesDir = params.GetValueAlways( "cmakegen:ModulesDir" ).AsString( CORE::CString::Empty, true );
    CORE::CString templateDir = params.GetValueAlways( "conangen:TemplateDir" ).AsString( CORE::CString::Empty, true );
    if ( templateDir.IsNULLOrEmpty() )
        templateDir = params.GetValueAlways( "cmakegen:TemplateDir" ).AsString( CORE::CString::Empty, true );
    if ( modulesDir.IsNULLOrEmpty() || templateDir.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CConanRecipeGenerator: conangen:ModulesDir and conangen:TemplateDir (or the cmakegen ones) are needed" );
        return false;
    }

    CORE::CString packageNamePrefix = params.GetValueAlways( "conangen:PackageNamePrefix" ).AsString( "gucef-", true );
    CORE::CString keepNamePrefixesText = params.GetValueAlways( "conangen:KeepNamePrefixes" ).AsString( "gucef,gup", true );
    TStringVector keepNamePrefixes = keepNamePrefixesText.ReplaceChar( ';', ',' ).ParseElements( ',', false );

    // A project that depends on other projects requires their packages and gets the GUCEF build files as a package
    const char* templateName = projectInfo.GetDependencyProjects().empty() ? "ConanRecipe.cnt" : "ProjectConanRecipe.cnt";
    CORE::CString templatePath = CORE::CombinePath( CORE::RelativePath( templateDir ), templateName );
    CORE::CString recipeTemplate;
    if ( !CORE::LoadTextFileAsString( templatePath, recipeTemplate ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CConanRecipeGenerator: Failed to load the recipe template " + templatePath );
        return false;
    }

    bool totalSuccess = true;
    UInt32 recipeCount = 0;
    TStringToModuleInfoEntryPtrMap::const_iterator m = projectInfo.modules.begin();
    while ( m != projectInfo.modules.end() )
    {
        CORE::CString recipe = GenerateRecipe( projectInfo, (*m).second, recipeTemplate, packageNamePrefix, keepNamePrefixes );
        if ( !recipe.IsNULLOrEmpty() )
        {
            CORE::CString rootDir = CORE::CombinePath( modulesDir, (*m).second->GetConsensusName() );
            CORE::CString recipePath = CORE::CombinePath( rootDir, "conanfile.py" );
            if ( CORE::CreateDirs( rootDir ) && CORE::WriteStringAsTextFile( recipePath, recipe, true, "\n", true ) )
            {
                ++recipeCount;
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CConanRecipeGenerator: Failed to write " + recipePath );
                totalSuccess = false;
            }
        }
        ++m;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CConanRecipeGenerator: Wrote " + CORE::ToString( recipeCount ) + " Conan recipes to: " + modulesDir );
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
