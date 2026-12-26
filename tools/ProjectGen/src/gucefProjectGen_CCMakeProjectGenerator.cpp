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

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H
#include "CDStoreCodecPluginManager.h"
#define GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H
#endif /* GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#include "gucefProjectGen_CCMakeProjectGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CStringMap cmakeAdditionTemplates;

// The CMake variable that stands for the root dir of a repository, per root dir. See cmakegen:RootVariable
static CORE::CStringMap cmakeRootVariables;

// The library and header location modules by their root dir: the owners of include dirs
static CORE::CStringMap cmakeModuleDirOwners;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CString
ConvertEnvVarStrings( const CString& inStr )
{GUCEF_TRACE;

    // We support 2 variants of this, 1 is the standard th GU platform uses but first we also
    // check for an alternate which would intentionally never be resolve by those functions
    // the ABI of the build is a CMake variable of the Android toolchain
    CString result = inStr.ReplaceSubstr( "#$#TARGETABI#$#", "${ANDROID_ABI}" );
    result = result.ReplaceEnvelopingSubstr( "#$#ENVVAR:", "#$#", "$ENV{", "}" );
    return result.ReplaceEnvelopingSubstr( "$ENVVAR:", "$", "$ENV{", "}" );
}

/*-------------------------------------------------------------------------*/

/**
 *  An absolute dir path in the form used to compare dirs: '/' separators and no trailing separator
 */
static CORE::CString
ToComparableDir( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString result = CORE::RelativePath( dir, true ).ReplaceChar( '\\', '/' );
    while ( result.Length() > 1 && result[ result.Length()-1 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
IsDirAtOrBelow( const CORE::CString& dir, const CORE::CString& rootDir )
{GUCEF_TRACE;

    return dir == rootDir || dir.StartsWith( rootDir + "/" );
}

/*-------------------------------------------------------------------------*/

/**
 *  The root dir with a CMake variable that holds the given dir, the innermost one if several do. Empty if there is none.
 */
static CORE::CString
FindCMakeRootDir( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString found;
    CORE::CStringMap::const_iterator i = cmakeRootVariables.begin();
    while ( i != cmakeRootVariables.end() )
    {
        if ( IsDirAtOrBelow( dir, (*i).first ) && (*i).first.Length() > found.Length() )
            found = (*i).first;
        ++i;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether 'toDir' is in another root than 'fromDir', as configured with cmakegen:RootVariable
 */
static bool
IsInForeignCMakeRoot( const CORE::CString& fromDir, const CORE::CString& toDir )
{GUCEF_TRACE;

    CORE::CString toRoot = FindCMakeRootDir( ToComparableDir( toDir ) );
    return !toRoot.IsNULLOrEmpty() && toRoot != FindCMakeRootDir( ToComparableDir( fromDir ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  A dir in another root than that of 'fromDir', written with the variable of its root: ${GUCEF_SOURCE_DIR}/...
 *  Empty for a dir within the root of 'fromDir': a path relative to 'fromDir' serves for that.
 */
static CORE::CString
GetCrossRootCMakePath( const CORE::CString& fromDir, const CORE::CString& toDir )
{GUCEF_TRACE;

    if ( !IsInForeignCMakeRoot( fromDir, toDir ) )
        return CORE::CString::Empty;

    CORE::CString dir = ToComparableDir( toDir );
    CORE::CString rootDir = FindCMakeRootDir( dir );
    CORE::CString result = "${" + cmakeRootVariables[ rootDir ] + "}";
    if ( dir.Length() > rootDir.Length() )
        result += dir.CutChars( rootDir.Length(), true );
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  Reads the root variables from the parameters, one per variable: cmakegen:RootVariable:<VARIABLE>=<dir>.
 *  The root of each dependency project uses its variable PROJECT_ROOT_<NAME>, also when a param names that dir.
 */
static void
LoadCMakeRootVariables( const CProjectInfo& projectInfo ,
                        const CORE::CValueList& params  )
{GUCEF_TRACE;

    static const CORE::CString keyPrefix = "cmakegen:RootVariable:";

    cmakeRootVariables.clear();
    CORE::CValueList::TStringVector keys = params.GetKeysWithWildcardKeyMatch( keyPrefix + "*", '*', true );
    CORE::CValueList::TStringVector::const_iterator i = keys.begin();
    while ( i != keys.end() )
    {
        CORE::CString variableName = (*i).CutChars( keyPrefix.Length(), true ).Trim( true ).Trim( false );
        CORE::CString dir = params.GetValueAlways( (*i) ).AsString( CORE::CString::Empty, true ).Trim( true ).Trim( false );
        if ( !variableName.IsNULLOrEmpty() && !dir.IsNULLOrEmpty() )
        {
            dir = ToComparableDir( dir );
            cmakeRootVariables[ dir ] = variableName;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CMake generator: paths from other roots into " + dir + " use the variable " + variableName );
        }
        ++i;
    }

    const TDependencyProjectVector& dependencyProjects = projectInfo.GetDependencyProjects();
    TDependencyProjectVector::const_iterator p = dependencyProjects.begin();
    while ( p != dependencyProjects.end() )
    {
        CORE::CString dir = ToComparableDir( (*p).rootDir );
        CORE::CStringMap::iterator existing = cmakeRootVariables.find( dir );
        if ( existing != cmakeRootVariables.end() && (*existing).second != (*p).rootVariable )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CMake generator: the root of project " + (*p).name + " uses the variable " + (*p).rootVariable +
                " instead of " + (*existing).second );
        }
        cmakeRootVariables[ dir ] = (*p).rootVariable;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CMake generator: paths into project " + (*p).name + " at " + dir + " use the variable " + (*p).rootVariable );
        ++p;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The lines that set the root variable of each dependency project, see GUCEF_project_root() in GUCEFBuildSetup.cmake.
 *  Empty for a project without project dependencies.
 */
static CORE::CString
GenerateCMakeProjectRootLines( const CProjectInfo& projectInfo )
{GUCEF_TRACE;

    const TDependencyProjectVector& dependencyProjects = projectInfo.GetDependencyProjects();
    if ( dependencyProjects.empty() )
        return CORE::CString::Empty;

    CORE::CString lines = "\n# The roots of the projects this project depends on\n";
    TDependencyProjectVector::const_iterator p = dependencyProjects.begin();
    while ( p != dependencyProjects.end() )
    {
        lines += "GUCEF_project_root( " + (*p).name + " )\n";
        ++p;
    }
    return lines;
}

/*-------------------------------------------------------------------------*/

/**
 *  Records which library or header location module each module root dir belongs to
 */
static bool
OwnsItsModuleDir( const CModuleInfoEntry& moduleInfoEntry )
{GUCEF_TRACE;

    // The search by type only covers platform specific definitions: the one for all platforms is checked separately
    const TModuleType types[] = { MODULETYPE_SHARED_LIBRARY, MODULETYPE_STATIC_LIBRARY, MODULETYPE_HEADER_INCLUDE_LOCATION };
    const TModuleType allPlatformsType = moduleInfoEntry.GetModuleType( KnownPlatforms::AllPlatforms );
    for ( UInt32 i=0; i<sizeof(types)/sizeof(types[0]); ++i )
    {
        if ( allPlatformsType == types[ i ] || moduleInfoEntry.HasAnyModuleInfoWithModuleType( types[ i ] ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
LoadCMakeModuleDirOwners( const CProjectInfo& projectInfo )
{GUCEF_TRACE;

    cmakeModuleDirOwners.clear();
    TStringToModuleInfoEntryPtrMap::const_iterator i = projectInfo.modules.begin();
    while ( i != projectInfo.modules.end() )
    {
        const CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;
        if ( !moduleInfoEntry.IsNULL() && !moduleInfoEntry->GetAbsolutePathToModuleRootDir().IsNULLOrEmpty() &&
             OwnsItsModuleDir( *moduleInfoEntry ) )
        {
            CORE::CString dir = ToComparableDir( moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
            if ( cmakeModuleDirOwners.find( dir ) == cmakeModuleDirOwners.end() )
                cmakeModuleDirOwners[ dir ] = moduleInfoEntry->GetConsensusName();
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The library or header location module whose directory tree holds the given dir, empty if none does
 */
static CORE::CString
FindModuleOwningDir( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString current = dir;
    while ( !current.IsNULLOrEmpty() )
    {
        CORE::CStringMap::const_iterator i = cmakeModuleDirOwners.find( current );
        if ( i != cmakeModuleDirOwners.end() )
            return (*i).second;

        UInt32 separator = current.Length();
        while ( separator > 0 && current[ separator-1 ] != '/' )
            --separator;
        if ( separator <= 1 )
            break;
        current = current.SubstrFromRange( 0, separator-1 );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/**
 *  The include commands of a module for one platform, for the given include dirs relative to the module root dir.
 *  Dirs of other modules are named with their module, so that a build which takes that module from a package uses the
 *  include dirs of the package instead of the sources. Dirs in another root are written with the variable of that root.
 *  The order of the dirs is that of the set.
 */
static CORE::CString
GenerateCMakeIncludeDirectoriesLines( const CORE::CString& moduleName ,
                                      const CORE::CString& moduleDir  ,
                                      const CORE::CStringSet& paths   )
{GUCEF_TRACE;

    CORE::CString lines;
    CORE::CString groupOwner;
    CORE::CString groupPaths;
    bool hasGroup = false;

    CORE::CStringSet::const_iterator i = paths.begin();
    while ( i != paths.end() )
    {
        CORE::CString path = (*i);
        CORE::CString owner;
        if ( !path.IsNULLOrEmpty() )
        {
            // only a plain relative path can be mapped to a dir
            if ( 0 > path.HasChar( '$', true ) && !CORE::IsAbsolutePath( path ) )
            {
                CORE::CString dir = ToComparableDir( CORE::CombinePath( moduleDir, path.ReplaceSubstr( "\\ ", " " ) ) );
                owner = FindModuleOwningDir( dir );
                if ( owner == moduleName )
                    owner.Clear();

                CORE::CString crossRootPath = GetCrossRootCMakePath( moduleDir, dir );
                if ( !crossRootPath.IsNULLOrEmpty() )
                    path = crossRootPath.ReplaceSubstr( " ", "\\ " );
            }
            else
            if ( 0 > path.HasChar( '$', true ) )
            {
                // an absolute path is mapped only when it is in another root that has a variable
                CORE::CString dir = ToComparableDir( path.ReplaceSubstr( "\\ ", " " ) );
                CORE::CString crossRootPath = GetCrossRootCMakePath( moduleDir, dir );
                if ( !crossRootPath.IsNULLOrEmpty() )
                {
                    owner = FindModuleOwningDir( dir );
                    if ( owner == moduleName )
                        owner.Clear();
                    path = crossRootPath.ReplaceSubstr( " ", "\\ " );
                }
            }

            if ( hasGroup && owner != groupOwner )
            {
                lines += groupOwner.IsNULLOrEmpty() ? "include_directories( " + groupPaths + ")\n"
                                                    : "GUCEF_dependency_include_directories( " + groupOwner + " " + groupPaths + ")\n";
                groupPaths.Clear();
            }
            hasGroup = true;
            groupOwner = owner;
            groupPaths += path + " ";
        }
        ++i;
    }
    if ( hasGroup )
    {
        lines += groupOwner.IsNULLOrEmpty() ? "include_directories( " + groupPaths + ")\n"
                                            : "GUCEF_dependency_include_directories( " + groupOwner + " " + groupPaths + ")\n";
    }
    return lines;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
GetCMakeListsFileHeader( bool addCompileDate = false )
{GUCEF_TRACE;

    static bool initialized = false;
    static CORE::CString fileHeader;
    static CORE::CString fileHeaderWithCompileDate;

    if ( !initialized )
    {
        fileHeader =
        "#-------------------------------------------------------------------\n"
        "# This file was automatically generated by ProjectGenerator\n"
        "# which is tooling part the build system designed for GUCEF\n"
        "#     (Galaxy Unlimited Framework)\n"
        "# For the latest info, see http://www.VanvelzenSoftware.com/\n"
        "#\n"
        "# The contents of this file are placed in the public domain. Feel\n"
        "# free to make use of it in any way you like.\n"
        "#-------------------------------------------------------------------\n"
        "#\n";

        fileHeaderWithCompileDate = fileHeader +
        "#\n"
        "# The ProjectGenerator tool used was compiled on: " __DATE__ " @ " __TIME__ "\n"
        "#\n"
        "#\n"
        "#\n";

        initialized = true;
    }

    if ( addCompileDate )
    {
        return fileHeaderWithCompileDate;
    }
    return fileHeader;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateAutoGenertedTemplatedAdditionSeperator( bool end )
{GUCEF_TRACE;

    CORE::CString seperator = "\n\n\n#********";
    if ( end )
    {
        seperator += " END OF AUTOGENERATED TEMPLATED ADDITION CONTENT ";
    }
    else
    {
        seperator += " START OF AUTOGENERATED TEMPLATED ADDITION CONTENT ";
    }
    seperator += "********\n\n\n";
    return seperator;
}

/*---------------------------------------------------------------------------*/

bool
LoadCMakeFileAdditionTemplates( const CORE::CString& templateDir )
{GUCEF_TRACE;

    CORE::CString pathToTemplates = CORE::RelativePath( templateDir );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Attempting to load CMake file addition templates from: " + pathToTemplates );

    CORE::SDI_Data* sdiData = CORE::DI_First_Dir_Entry( pathToTemplates.C_String() );
    if ( GUCEF_NULL != sdiData )
    {
        do
        {
            if ( 0 != DI_Is_It_A_File( sdiData ) )
            {
                CORE::CString filename = pathToTemplates;
                CORE::AppendToPath( filename, DI_Name( sdiData ) );

                // Filter 'bad' files based on extention in case someone uses a non-dedicated template dir
                CORE::CString fileExt = CORE::ExtractFileExtention( filename ).Lowercase();
                if ( fileExt == "cmt" )
                {
                    // Use the filename as the template name
                    CORE::CString templateName = DI_Name( sdiData );
                    templateName = templateName.CutChars( fileExt.Length()+1, false ).Lowercase();

                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Found template with name \"" + templateName + "\" in dir " + pathToTemplates );

                    CORE::CString templateText;
                    if ( CORE::LoadTextFileAsString( filename, templateText ) )
                    {
                        cmakeAdditionTemplates[ templateName ] = templateText;
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Successfully loaded template with name \"" + templateName + "\" from dir " + pathToTemplates );
                    }
                    else
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to load template with name \"" + templateName + "\" from dir " + pathToTemplates );
                    }
                }
            }
        }
        while ( 0 != DI_Next_Dir_Entry( sdiData ) );
        DI_Cleanup( sdiData );
    }
    return true;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeTemplatedAdditionSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                       const CORE::CString& platformName          )
{GUCEF_TRACE;

    CModuleInfoPtr moduleInfo;
    const CORE::CString* moduleName = moduleInfoEntry->GetModuleName( platformName, &moduleInfo );

    if ( ( GUCEF_NULL != moduleName ) && ( !moduleInfo.IsNULL() ) )
    {
        // Use the module type as the index to find a template.
        // We can make this more advanced later if needed but for now differentiating based on module
        // type provides enough flexibility since you can do the rest in CMake utility functions
        CORE::CString moduleTypeSttr = ModuleTypeToString( moduleInfoEntry->GetModuleType( platformName ) ).Lowercase();
        CORE::CStringMap::iterator i = cmakeAdditionTemplates.find( moduleTypeSttr );
        if ( i != cmakeAdditionTemplates.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processing template with name \"" + moduleTypeSttr + "\" for module with name " + *moduleName + " using platform " + platformName );

            const CORE::CString& templateContent = (*i).second;

            // Now perform the main task of a template,.. variable substitution
            CORE::CString sectionContent = templateContent.ReplaceSubstr( "$#$MODULENAME$#$", "${MODULE_NAME}" );

            // --> Later we could add additional replacements here as needed

            return sectionContent;
        }
    }

    return CORE::CString();
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeTemplatedAdditionSection( const CModuleInfoEntryPtr& moduleInfoEntry )

{GUCEF_TRACE;

    // First generate the template addition sections per platform
    CORE::CStringMap platformTemplateAdditions;
    const TModuleInfoPtrMap& modulesPerPlatform = moduleInfoEntry->GetModulesPerPlatform();
    TModuleInfoPtrMap::const_iterator i = modulesPerPlatform.begin();
    while ( i != modulesPerPlatform.end() )
    {
        const CORE::CString& platformName = (*i).first;

        CORE::CString templatedContent = GenerateCMakeTemplatedAdditionSection( moduleInfoEntry, platformName );
        if ( !templatedContent.IsNULLOrEmpty() )
        {
            platformTemplateAdditions[ platformName ] = templatedContent;
        }
        ++i;
    }

    // Now we check if we can deduplicate based on an 'all' platforms version
    // The module must have an 'all' platform definition
    bool hasOtherPlatforms = false;
    bool hasAllPlatformsSection = false;
    CORE::CStringSet platformsToDelete;
    CORE::CStringMap::iterator n = platformTemplateAdditions.find( KnownPlatforms::AllPlatforms );
    if ( n != platformTemplateAdditions.end() )
    {
        const CORE::CString& allPlatformsSection = (*n).second;
        hasAllPlatformsSection = true;

        CORE::CStringMap::iterator m = platformTemplateAdditions.begin();
        while ( m != platformTemplateAdditions.end() )
        {
            const CORE::CString& otherPlatform = (*m).first;
            const CORE::CString& otherPlatformsSection = (*m).second;

            if ( otherPlatform != KnownPlatforms::AllPlatforms )
            {
                if ( otherPlatformsSection == allPlatformsSection )
                {
                    // Nothing new was produced for this platform, its a redundant entry when considering
                    // the availability of an 'all' platforms section
                    platformsToDelete.insert( otherPlatform );
                }
                else
                {
                    hasOtherPlatforms = true;
                }
            }

            ++m;
        }
        CORE::CStringSet::iterator s = platformsToDelete.begin();
        while ( s != platformsToDelete.end() )
        {
            platformTemplateAdditions.erase( (*s) );
            ++s;
        }
    }
    else
    {
        hasOtherPlatforms = !platformTemplateAdditions.empty();
    }

    // Now format the if-else tree based on the unique platform sections
    CORE::CString sectionContent;
    bool firstOtherPlatform = true;
    n = platformTemplateAdditions.begin();
    while ( n != platformTemplateAdditions.end() )
    {
        const CORE::CString& platformName = (*n).first;
        const CORE::CString& platformSection = (*n).second;

        if ( KnownPlatforms::AllPlatforms != platformName )
        {
            if ( firstOtherPlatform )
            {
                sectionContent += "\n\nif (" + platformName.Uppercase() + ")\n" + platformSection;
                firstOtherPlatform = false;
            }
            else
            {
                sectionContent += "\nelseif (" + platformName.Uppercase() + ")\n" + platformSection;
            }
        }

        ++n;
    }

    // Close up the if-else tree (if any) with the all platforms definition (if any)
    if ( hasOtherPlatforms && hasAllPlatformsSection )
    {
        n = platformTemplateAdditions.find( KnownPlatforms::AllPlatforms );
        if ( n != platformTemplateAdditions.end() )
        {
            const CORE::CString& allPlatformsSection = (*n).second;
            sectionContent += "\nelse()\n" + allPlatformsSection + "\nendif()\n";
        }
    }
    else
    if ( hasOtherPlatforms )
    {
        sectionContent += "\nendif()\n";
    }
    else
    if ( hasAllPlatformsSection )
    {
        n = platformTemplateAdditions.find( KnownPlatforms::AllPlatforms );
        if ( n != platformTemplateAdditions.end() )
        {
            const CORE::CString& allPlatformsSection = (*n).second;
            sectionContent = allPlatformsSection;
        }
    }

    if ( hasOtherPlatforms || hasAllPlatformsSection )
    {
        sectionContent = GenerateAutoGenertedTemplatedAdditionSeperator( false ) +
                         sectionContent                                          +
                         GenerateAutoGenertedTemplatedAdditionSeperator( true );
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsFileSection( const CORE::CString& sectionContent ,
                               const TStringSetMap& fileMap        )
{GUCEF_TRACE;

    CORE::CString newSectionContent = sectionContent;
    TStringSetMap::const_iterator i = fileMap.begin();
    while ( i != fileMap.end() )
    {
        TStringSet::const_iterator n = (*i).second.begin();
        while ( n != (*i).second.end() )
        {
            CORE::CString path = (*i).first;
            path = ConvertEnvVarStrings( path );

            CORE::AppendToPath( path, (*n) );
            path = path.ReplaceChar( '\\', '/' );

            // CMake needs spaces in paths to be escaped
            path = path.ReplaceSubstr( " ", "\\ " );

            newSectionContent += "  " + path + "\n";
            ++n;
        }
        ++i;
    }
    newSectionContent += ")\n\n";
    return newSectionContent;
}

/*---------------------------------------------------------------------------*/

/**
 *  The files that are for certain CPU architectures only: which CPU a build is for is known when CMake configures it
 */
CORE::CString
GenerateCMakeListsCpuSpecificFilesSection( const TStringSetMapPerCpuSelection& filesPerCpuSelection ,
                                           const CORE::CString& variableName                        ,
                                           const CORE::CString& indentation                         )
{GUCEF_TRACE;

    CORE::CString sectionContent;
    TStringSetMapPerCpuSelection::const_iterator i = filesPerCpuSelection.begin();
    while ( i != filesPerCpuSelection.end() )
    {
        const CCpuSelection& cpus = (*i).first;
        sectionContent += indentation + "GUCEF_add_cpu_sources( " + variableName + ( cpus.IsAllExceptListed() ? " EXCEPT" : " ONLY" );
        CORE::CString::StringSet::const_iterator c = cpus.GetListedCpuNames().begin();
        while ( c != cpus.GetListedCpuNames().end() )
        {
            sectionContent += " " + (*c);
            ++c;
        }
        sectionContent += " FILES\n";

        TStringSetMap::const_iterator n = (*i).second.begin();
        while ( n != (*i).second.end() )
        {
            TStringSet::const_iterator m = (*n).second.begin();
            while ( m != (*n).second.end() )
            {
                CORE::CString path = CORE::CombinePath( ConvertEnvVarStrings( (*n).first ), (*m) );
                path = path.ReplaceChar( '\\', '/' );

                // CMake needs spaces in paths to be escaped
                path = path.ReplaceSubstr( " ", "\\ " );

                sectionContent += indentation + "  " + path + "\n";
                ++m;
            }
            ++n;
        }
        sectionContent += indentation + ")\n\n";
        ++i;
    }
    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsFileIncludeSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                      const CORE::CString& consensusModuleName   )
{GUCEF_TRACE;

    CORE::CString sectionContent;
    CModuleInfoPtr moduleInfo = moduleInfoEntry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms );
    if ( !moduleInfo.IsNULL() && moduleInfo->HasIndependentModuleType() )
    {
        const TStringSetMap& includeFiles = moduleInfo->GetIncludeDirs();
        if ( !includeFiles.empty() )
        {
            sectionContent = "set( HEADER_FILES \n";
            sectionContent = GenerateCMakeListsFileSection( sectionContent, includeFiles );

            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processed " + CORE::ToString( includeFiles.size() ) + " include dirs for module " + consensusModuleName );
            return sectionContent;
        }
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The module " + consensusModuleName + " does not have include directories which apply to all platforms, skipping general include section" );
    return CORE::CString();
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsFileSrcSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                  const CORE::CString& consensusModuleName   )
{GUCEF_TRACE;

    CORE::CString sectionContent;
    CModuleInfoPtr moduleInfo = moduleInfoEntry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms );
    if ( !moduleInfo.IsNULL() && moduleInfo->HasIndependentModuleType() )
    {
        const TStringSetMap& srcFiles = moduleInfo->GetSourceDirs();
        if ( !srcFiles.empty() )
        {
            TStringSetMap filesForEveryCpu;
            TStringSetMapPerCpuSelection filesForCertainCpus;
            SplitFilesPerCpuSelection( srcFiles, moduleInfo->GetSourceFileCpus(), filesForEveryCpu, filesForCertainCpus );

            sectionContent = "set( SOURCE_FILES \n";
            sectionContent = GenerateCMakeListsFileSection( sectionContent, filesForEveryCpu );
            sectionContent += GenerateCMakeListsCpuSpecificFilesSection( filesForCertainCpus, "SOURCE_FILES", CORE::CString::Empty );

            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processed " + CORE::ToString( srcFiles.size() ) + " include dirs for module " + consensusModuleName );
            return sectionContent;
        }
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The module " + consensusModuleName + " does not have include directories which apply to all platforms, skipping general include section" );
    return CORE::CString();
}

/*---------------------------------------------------------------------------*/

void
GenerateCMakeListsFilePlatformFilesSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                            const CORE::CString& platformName          ,
                                            CORE::CString& headerSection               ,
                                            CORE::CString& sourceSection               ,
                                            bool& hasPlatformHeaderFiles               ,
                                            bool& hasPlatformSourceFiles               )
{GUCEF_TRACE;

    bool hasAllPlatformsPlatform = moduleInfoEntry->HasAllPlatformsDefinition();

    if ( moduleInfoEntry->HasIndependentModuleTypeForPlatform( platformName ) )
    {
        TStringSetMap platformHeaderFiles;
        moduleInfoEntry->GetIncludeFilesForPlatform( platformName, platformHeaderFiles, !hasAllPlatformsPlatform );
        if ( !platformHeaderFiles.empty() )
        {
            hasPlatformHeaderFiles = true;
            headerSection = "  set( PLATFORM_HEADER_FILES \n";

            TStringSetMap::const_iterator n = platformHeaderFiles.begin();
            while ( n != platformHeaderFiles.end() )
            {
                const TStringSet& platformHeaderFilesDir = (*n).second;
                TStringSet::const_iterator i = platformHeaderFilesDir.begin();
                while ( i != platformHeaderFilesDir.end() )
                {
                    CORE::CString path = CORE::CombinePath( ConvertEnvVarStrings( (*n).first ), (*i) );
                    path = path.ReplaceChar( '\\', '/' );

                    // CMake needs spaces in paths to be escaped
                    path = path.ReplaceSubstr( " ", "\\ " );

                    headerSection += "    " + path + "\n";

                    ++i;
                }
                ++n;
            }
            headerSection += "  )\n\n";

            // Add additional platform specific includes
            //headerSection += "  include_directories( ";
            //n = platformHeaderFiles.begin();
            //while ( n != platformHeaderFiles.end() )
            //{
            //    headerSection += (*n).first + " ";
            //    ++n;
            //}
            //headerSection += ")\n";

            headerSection += "  set( PLATFORM_HEADER_INSTALL \"" + platformName.Uppercase() + "\" )\n";
            headerSection += "  source_group( \"Platform Header Files\" FILES ${PLATFORM_HEADER_FILES} )\n\n";
        }

        TStringSetMap platformSourceFiles;
        TCpuSelectionMapMap platformSourceFileCpus;
        moduleInfoEntry->GetSourceFilesForPlatform( platformName, platformSourceFiles, platformSourceFileCpus, !hasAllPlatformsPlatform );
        if ( !platformSourceFiles.empty() )
        {
            hasPlatformSourceFiles = true;
            sourceSection = "  set( PLATFORM_SOURCE_FILES \n";

            TStringSetMap filesForEveryCpu;
            TStringSetMapPerCpuSelection filesForCertainCpus;
            SplitFilesPerCpuSelection( platformSourceFiles, platformSourceFileCpus, filesForEveryCpu, filesForCertainCpus );

            TStringSetMap::const_iterator n = filesForEveryCpu.begin();
            while ( n != filesForEveryCpu.end() )
            {
                const TStringSet& platformSourceFilesDir = (*n).second;
                TStringSet::const_iterator i = platformSourceFilesDir.begin();
                while ( i != platformSourceFilesDir.end() )
                {
                    CORE::CString path = CORE::CombinePath( ConvertEnvVarStrings( (*n).first ), (*i) );
                    path = path.ReplaceChar( '\\', '/' );

                    // CMake needs spaces in paths to be escaped
                    path = path.ReplaceSubstr( " ", "\\ " );

                    sourceSection += "    " + path + "\n";
                    ++i;
                }
                ++n;
            }
            sourceSection += "  )\n\n";
            sourceSection += GenerateCMakeListsCpuSpecificFilesSection( filesForCertainCpus, "PLATFORM_SOURCE_FILES", "  " );

            sourceSection += "  set( PLATFORM_SOURCE_INSTALL \"" + platformName.Uppercase() + "\" )\n";
            sourceSection += "  source_group( \"Platform Source Files\" FILES ${PLATFORM_SOURCE_FILES} )\n\n";
        }
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Whether the name is that of a platform which a build is for, as opposed to a name for a group of platforms or for
 *  a kind of platform (android, linux, mswin, unix, ...). The CMake variable of a group is also set in the builds of
 *  its platforms.
 */
static bool
IsSpecificPlatformName( const CORE::CString& platformName )
{GUCEF_TRACE;

    return KnownPlatforms::Win32 == platformName         ||
           KnownPlatforms::Win64 == platformName         ||
           KnownPlatforms::Linux32 == platformName       ||
           KnownPlatforms::Linux64 == platformName       ||
           KnownPlatforms::Android32 == platformName     ||
           KnownPlatforms::Android64 == platformName     ||
           KnownPlatforms::Emscripten32 == platformName  ||
           KnownPlatforms::Emscripten64 == platformName  ||
           "osx" == platformName                         ||
           "ios" == platformName;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsFilePlatformFilesSection( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    bool hasPlatformHeaderFiles = false;
    bool hasPlatformSourceFiles = false;

    // The platforms are tested in one if-elseif chain, of which only the first branch that applies is used. The
    // platforms a build is for go first, so a build is not taken by the branch of a group it is part of (ANDROID
    // is set in every build with the NDK toolchain). That branch only has what is known of the group as such, and
    // not what is known of android64 specifically.
    CORE::CStringVector orderedPlatforms;
    const TModuleInfoPtrMap& modulesPerPlatform = moduleInfoEntry->GetModulesPerPlatform();
    for ( int pass=0; pass<2; ++pass )
    {
        TModuleInfoPtrMap::const_iterator p = modulesPerPlatform.begin();
        while ( p != modulesPerPlatform.end() )
        {
            if ( ( 0 == pass ) == IsSpecificPlatformName( (*p).first ) )
                orderedPlatforms.push_back( (*p).first );
            ++p;
        }
    }

    CORE::CString sectionContent;
    bool firstPlatform = true;
    CORE::CStringVector::const_iterator i = orderedPlatforms.begin();
    while ( i != orderedPlatforms.end() )
    {
        CORE::CString headerSection;
        CORE::CString sourceSection;
        const CORE::CString& platformName = (*i);

        if ( KnownPlatforms::AllPlatforms != platformName && !platformName.IsNULLOrEmpty() )
        {
            GenerateCMakeListsFilePlatformFilesSection( moduleInfoEntry        ,
                                                        platformName           ,
                                                        headerSection          ,
                                                        sourceSection          ,
                                                        hasPlatformHeaderFiles ,
                                                        hasPlatformSourceFiles );

            if ( !headerSection.IsNULLOrEmpty() || !sourceSection.IsNULLOrEmpty() )
            {
                if ( firstPlatform )
                {
                    sectionContent = "\n\nif (" + platformName.Uppercase() + ")\n" + headerSection + sourceSection;
                    firstPlatform = false;
                }
                else
                {
                    sectionContent += "elseif (" + platformName.Uppercase() + ")\n" + headerSection + sourceSection;
                }
            }
        }
        ++i;
    }

    if ( hasPlatformHeaderFiles || hasPlatformSourceFiles )
    {
        // since we added data we have to close the section
        sectionContent += "endif ()\n\n";
    }

    // Make sure the variable is defined even if we have no platform files
    // This allows people to always add the variable in the suffix file without knowing
    // if there are platform files
    if ( !hasPlatformHeaderFiles )
    {
        sectionContent += "# Make sure the PLATFORM_HEADER_FILES variable is always defined\n set( PLATFORM_HEADER_FILES \"\" )\n\n";
    }
    if ( !hasPlatformSourceFiles )
    {
        sectionContent += "# Make sure the PLATFORM_SOURCE_FILES variable is always defined\n set( PLATFORM_SOURCE_FILES \"\" )\n\n";
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleIncludesSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                    const CORE::CString& platformName          ,
                                    bool hasAllPlatformsPlatform               )
{GUCEF_TRACE;
    
    // Add include dirs for each dependency we know about
    const CORE::CString& rootDir = moduleInfoEntry->GetAbsolutePathToModuleRootDir().IsNULLOrEmpty() ?
                                            moduleInfoEntry->GetProjectRelativePathToModuleRootDir() : moduleInfoEntry->GetAbsolutePathToModuleRootDir();

    CORE::CStringSet allRelDependencyPathsSet;
    CORE::CStringSet allRelDependencyPathsSetRaw;

    moduleInfoEntry->GetIncludeDirsForPlatform( platformName, allRelDependencyPathsSetRaw, !hasAllPlatformsPlatform, true );

    // CMake needs spaces in paths to be escaped
    // We use / never \\ in our CMake since we want to keep things consistent across platforms wrt file diffs
    // We also trim extra spaces plus convert environment variables
    TStringSet::iterator i = allRelDependencyPathsSetRaw.begin();
    while ( i != allRelDependencyPathsSetRaw.end() )
    {
        CORE::CString path = ConvertEnvVarStrings( (*i) ).ReplaceChar( '\\', '/' ).ReplaceSubstr( " ", "\\ " );
        path = path.Trim( true ).Trim( false );

        if ( !path.IsNULLOrEmpty() )
        {
            allRelDependencyPathsSet.insert( path );
        }
        else
        {
            CModuleInfoPtr moduleInfo = moduleInfoEntry->FindModuleInfoForPlatform( platformName );
            if ( !moduleInfo.IsNULL() )
            {
                // If the module has multiple include dirs there may be relationships between them
                // in such a case they may need the path to the other dir specified
                // in the case of an empty dir (zero length) we must generate something more explicit to ensure its not dropped
                // otherwise it would break the cross-dir relationships
                if ( moduleInfo->GetIncludeDirs().size() > 1 )
                {
                    CORE::CString path = "../" + CORE::LastSubDir( rootDir );
                    path = path.ReplaceSubstr( " ", "\\ " );
                    allRelDependencyPathsSet.insert( path.ReplaceChar( '\\', '/' ).Trim( true ).Trim( false ) );
                }
            }
        }
        
        ++i;
    }

    // Now that we gathered all the paths, the entire set, we can turn it into a singular
    // string and thus later file section. We want to keep the ordering consistent
    // as such we want to sort & merge across sources into a single merged and sorted set

    CORE::CStringSet pathsToErase;
    CORE::CStringSet::iterator p = allRelDependencyPathsSet.begin();
    while ( p != allRelDependencyPathsSet.end() )
    {
        const CORE::CString& pathEntry = (*p);
        if ( !pathEntry.IsNULLOrEmpty() )
        {
            // For CMake include paths there is no need per se to add a trailing (back)slash
            // If we have one it can miss deduplication
            bool hasBackSlash = pathEntry.EndsWith( "\\" );
            bool hasSlash = pathEntry.EndsWith( "/" );
            if ( hasBackSlash || hasSlash )
            {
                CORE::CString withoutLastChar = pathEntry.CutChars( 1, false );
                CORE::CStringSet::iterator p2 = allRelDependencyPathsSet.find( withoutLastChar );
                if ( p2 != allRelDependencyPathsSet.end() )
                {
                    pathsToErase.insert( pathEntry );
                }
            }
        }
        ++p;
    }
    p = pathsToErase.begin();
    while ( p != pathsToErase.end() )
    {
        allRelDependencyPathsSet.erase( (*p) );
        ++p;
    }

    return GenerateCMakeIncludeDirectoriesLines( moduleInfoEntry->GetConsensusName(), rootDir, allRelDependencyPathsSet );
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleIncludesSection( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    CORE::CString sectionContent;
    bool hasAllPlatformsPlatform = moduleInfoEntry->HasAllPlatformsDefinition();

    // First add the include section which applies to all platforms
    // it should not have an 'if' check around it
    if ( hasAllPlatformsPlatform )
    {
        CModuleInfoPtr moduleInfo = moduleInfoEntry->FindModuleInfoForPlatform( KnownPlatforms::AllPlatforms );
        if ( !moduleInfo.IsNULL() )
        {
            sectionContent += "\n";
            sectionContent += GenerateCMakeModuleIncludesSection( moduleInfoEntry, KnownPlatforms::AllPlatforms, hasAllPlatformsPlatform );
        }
    }

    // Now add the include paths which are platform specific
    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            CORE::CString platformSection = GenerateCMakeModuleIncludesSection( moduleInfoEntry, platformName, hasAllPlatformsPlatform );
            if ( platformSection.Length() > 0 )
            {
                // indent every line of the block, the platform section ends with a line break
                platformSection = platformSection.CutChars( 1, false ).ReplaceSubstr( "\n", "\n  " );
                sectionContent += "\nif ( "+ platformName.Uppercase() + " )\n  ";
                sectionContent += platformSection;
                sectionContent += "\nendif( " + platformName.Uppercase() + " )\n";
            }
        }
        ++i;
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateAutoGenertedSeperator( bool end )
{GUCEF_TRACE;

    CORE::CString seperator = "\n\n\n#********";
    if ( end )
    {
        seperator += " END OF AUTOGENERATED CONTENT ";
    }
    else
    {
        seperator += " START OF AUTOGENERATED CONTENT ";
    }
    seperator += "********\n\n\n";
    return seperator;
}

/*---------------------------------------------------------------------------*/

CORE::CString
LoadLegacyCMakeListsSuffixFileFromDisk( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    // Mainly meant to support backwards compatibility with the old way this tool
    // used to work which is with the use of CMakeListsSuffix.txt files
    // Archives should be updated to the new way of working which is not CMake
    // specific

    CORE::CString suffixFilePath = moduleInfoEntry->GetAbsolutePathToModuleRootDir();
    CORE::AppendToPath( suffixFilePath, "CMakeListsSuffix.txt" );

    CORE::CString fileContent;
    CORE::LoadTextFileAsString( suffixFilePath, fileContent );
    return fileContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
LoadCMakeListsAdditionFileFromDisk( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    CORE::CString additionFilePath = moduleInfoEntry->GetAbsolutePathToModuleRootDir();
    CORE::AppendToPath( additionFilePath, "CMakeListsAddition.txt" );

    CORE::CString fileContent;
    CORE::LoadTextFileAsString( additionFilePath, fileContent );
    return fileContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleDescriptionLine( const CModuleInfoPtr& moduleInfo  ,
                                    const CORE::CString& moduleName   ,
                                    const CORE::CString& platformName )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module description line for module " + moduleName + " and platform " + platformName );

    switch ( moduleInfo->moduleType )
    {
        case MODULETYPE_EXECUTABLE:
        {
            if ( platformName == "win32" || platformName == "win64" )
            {
                return "add_executable( ${MODULE_NAME} WIN32 ${ALL_FILES} )\n";
            }
            else
            {
                return "add_executable( ${MODULE_NAME} ${ALL_FILES} )\n";
            }
        }
        case MODULETYPE_SHARED_LIBRARY:
        {
            return "add_library( ${MODULE_NAME} ${ALL_FILES} )\n";
        }
        case MODULETYPE_STATIC_LIBRARY:
        {
            return "add_library( ${MODULE_NAME} STATIC ${ALL_FILES} )\n";
        }
        case MODULETYPE_UNKNOWN:
        case MODULETYPE_UNDEFINED:
        default:
        {
            return CORE::CString();
        }
    }
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleDependenciesLine( const CProjectInfo& projectInfo   ,
                                     const CModuleInfoPtr& moduleInfo  ,
                                     const CORE::CString& moduleName   ,
                                     const CORE::CString& platformName )
{GUCEF_TRACE;

    if ( !moduleInfo->GetNamesOfDependencies().empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module dependencies line for module " + moduleName + " and platform " + platformName );

        CORE::CString sectionContent = "add_dependencies( ${MODULE_NAME}";

        TStringSet dependencies;
        TStringSet::const_iterator i = moduleInfo->GetNamesOfDependencies().begin();
        while ( i != moduleInfo->GetNamesOfDependencies().end() )
        {
            // We add all dependencies except for header include locations which are not real modules
            // and CMake will not be using a make file for those.
            const CModuleInfoEntryPtr dependencyModule = projectInfo.GetModuleInfoEntry( (*i), platformName );
            if ( !dependencyModule.IsNULL() )
            {
                TModuleType moduleType = dependencyModule->GetModuleType( platformName );
                if ( ( MODULETYPE_HEADER_INCLUDE_LOCATION != moduleType )   &&
                     ( MODULETYPE_HEADER_INTEGRATE_LOCATION != moduleType ) &&
                     ( MODULETYPE_CODE_INTEGRATE_LOCATION != moduleType )   &&
                     ( MODULETYPE_BINARY_PACKAGE != moduleType )             )
                {
                    dependencies.insert( (*i) );
                }
            }
            else
            {
                dependencies.insert( (*i) );
            }
            ++i;
        }

        // The reason we first put the dependency strings in a set is to sort them alphabetically.
        // this way the output remains the same regardless of what order the modules were processed in.
        TStringSet::iterator n = dependencies.begin();
        while ( n != dependencies.end() )
        {
            sectionContent += ' ' + ConvertEnvVarStrings( (*n) );
            ++n;
        }
        if ( !dependencies.empty() )
        {
            sectionContent += " )\n";
            return sectionContent;
        }
    }

    return CORE::CString();
}

/*---------------------------------------------------------------------------*/

CORE::CString
ConcatPaths( const TStringSet& pathList )
{
    CORE::CString allPaths;    
    TStringSet::const_iterator m = pathList.begin();
    while ( m != pathList.end() )
    {
        // CMake needs spaces in paths to be escaped
        CORE::CString path = ConvertEnvVarStrings( (*m) ).ReplaceChar( '\\', '/' ).ReplaceSubstr( " ", "\\ " );
        if ( allPaths.IsNULLOrEmpty() )
        {
            allPaths = path;
        }
        else
        {
            allPaths += ' ' + path;
        }
        ++m;
    }
    return allPaths;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleLinkerDirsLine( const CProjectInfo& projectInfo  ,
                                   const CModuleInfoPtr& moduleInfo ,
                                   const CORE::CString& moduleName  )
{GUCEF_TRACE;

    CORE::CString libPaths = ConcatPaths( moduleInfo->linkerSettings.GetLibraryPaths() );
        
    TLinkedLibrarySettingsPtrMap::const_iterator n = moduleInfo->linkerSettings.GetLinkedLibraries().begin();
    while ( n != moduleInfo->linkerSettings.GetLinkedLibraries().end() )
    {
        const CORE::CString& origPath = (*n).second->GetLibraryPath();
        if ( !origPath.IsNULLOrEmpty() )
        {
            CORE::CString path = ConvertEnvVarStrings( origPath ).ReplaceChar( '\\', '/' ).ReplaceSubstr( " ", "\\ " );
            if ( libPaths.IsNULLOrEmpty() )
            {
                libPaths = path;
            }
            else
            {
                libPaths += ' ' + path;
            }
        }
        ++n;
    }

    if ( !libPaths.IsNULLOrEmpty() )
    {
        return "link_directories( " + libPaths + " )\n";
    }
    return libPaths;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleLinkerDirsLines( const CProjectInfo& projectInfo            ,
                                    const CModuleInfoEntryPtr& moduleInfoEntry ,
                                    const CORE::CString& moduleName            )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module linker library dirs (if any) for module " + moduleName );
    CORE::CString sectionContent;

    // First take care of dirs for any platform
    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        CModuleInfoPtr moduleInfo = (*i).second;
        sectionContent = GenerateCMakeModuleLinkerDirsLine( projectInfo, moduleInfo, moduleName );
    }

    // Now the additional platforms if any. 
    i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            const CModuleInfoPtr& moduleInfo = (*i).second;
            CORE::CString libDirsLine = GenerateCMakeModuleLinkerDirsLine( projectInfo, moduleInfo, moduleName );
            if ( !libDirsLine.IsNULLOrEmpty() )
            {
                CORE::CString platformCondition = platformName.Uppercase();
                if ( KnownPlatforms::Win32 == platformName )
                    platformCondition = "WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4";
                else
                if ( KnownPlatforms::Win64 == platformName )
                    platformCondition = "WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8";

                sectionContent += "if ( " + platformCondition + " )\n  " + libDirsLine + "endif( " + platformCondition + " )\n";
            }
        }
        ++i;
    }
    if ( !sectionContent.IsNULLOrEmpty() )
    {
        sectionContent = "# Per CMake limitation, we must set any additional library search paths before defining the target\n" + sectionContent + "\n";
    }
    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleLinkerLine( const CProjectInfo& projectInfo   ,
                               const CModuleInfoPtr& moduleInfo  ,
                               const CORE::CString& moduleName   ,
                               const CORE::CString& platformName )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module linker line for module " + moduleName + " and platform " + platformName );
    CORE::CString sectionContent;

    if ( !moduleInfo->linkerSettings.GetTargetName().IsNULLOrEmpty() )
    {
        sectionContent += "set_target_properties( ${MODULE_NAME} PROPERTIES OUTPUT_NAME " + moduleInfo->linkerSettings.GetTargetName() + " )\n";
    }
        
    if ( !moduleInfo->linkerSettings.GetLinkedLibraries().empty() )
    {       
        CORE::CStringSet publicScopeLibs;
        CORE::CStringSet privateScopeLibs;
        TLinkedLibrarySettingsPtrMap::const_iterator i = moduleInfo->linkerSettings.GetLinkedLibraries().begin();
        while ( i != moduleInfo->linkerSettings.GetLinkedLibraries().end() )
        {
            const CString& rawLibName = (*i).first;
            CORE::CString libName = ConvertEnvVarStrings( rawLibName );
            const CLinkedLibrarySettingsPtr& linkedLibSettings = (*i).second;

            if ( !linkedLibSettings.IsNULL() )
            {
                TLinkedDependencyScope linkedLibScope = linkedLibSettings->GetLinkedDependencyScope();

                // We add all dependencies except for header include locations which are not real modules
                // and CMake will not be using a make file for those.
                const CModuleInfoEntryPtr dependencyModule = projectInfo.GetModuleInfoEntry( libName, platformName );
                if ( !dependencyModule.IsNULL() )
                {
                    TModuleType moduleType = dependencyModule->GetModuleType( platformName );
                    if ( ( MODULETYPE_HEADER_INCLUDE_LOCATION != moduleType )   &&
                         ( MODULETYPE_HEADER_INTEGRATE_LOCATION != moduleType ) &&
                         ( MODULETYPE_CODE_INTEGRATE_LOCATION != moduleType )   &&
                         ( MODULETYPE_BINARY_PACKAGE != moduleType )             )
                    {
                        if ( LINKEDDEPENDENCYSCOPE_PRIVATE != linkedLibScope )
                        {
                            // Considering its one module we control in the project depending on another module we control
                            // we will treat unknown / auto as public. Can create bulkier linkage but safer that way wrt at least getting a working build
                            // you can always explicitly set private if needed
                            publicScopeLibs.insert( libName );
                        }
                        else
                        {                            
                            // Adhere to the explicit private scope
                            privateScopeLibs.insert( libName );
                        }
                    }
                }
                else
                {
                    if ( LINKEDDEPENDENCYSCOPE_PUBLIC == linkedLibScope )
                    {
                        publicScopeLibs.insert( libName );
                    }
                    else
                    {
                        // unknown / auto treat as private
                        privateScopeLibs.insert( libName );
                    }
                }
            }
            else
            {
                privateScopeLibs.insert( libName );
            }

            ++i;
        }

        if ( !publicScopeLibs.empty() )
        {
            CORE::CString targetLinkLine = "target_link_libraries( ${MODULE_NAME} PUBLIC";
            CORE::CStringSet::iterator n = publicScopeLibs.begin();
            while ( n != publicScopeLibs.end() )
            {
                targetLinkLine += " " + (*n);
                ++n;
            }
            targetLinkLine += " )\n";
            sectionContent += targetLinkLine;
        }

        if ( !privateScopeLibs.empty() )
        {
            CORE::CString targetLinkLine = "target_link_libraries( ${MODULE_NAME} PRIVATE";
            CORE::CStringSet::iterator n = privateScopeLibs.begin();
            while ( n != privateScopeLibs.end() )
            {
                targetLinkLine += " " + (*n);
                ++n;
            }
            targetLinkLine += " )\n";
            sectionContent += targetLinkLine;
        }
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

/**
 *  Compile options which a module asks for per compiler, as given with CompilerFlags in the Compiler section of the
 *  module info. The compilers GCC (C code) and G++ (C++ code) are supported, the options are passed to the GNU and
 *  Clang compilers, which is what the names stand for.
 *  A -std option of G++ also becomes the CXX_STANDARD of the target: CMake can place the option that it makes of
 *  CMAKE_CXX_STANDARD after the options of the target, and the last one counts.
 */
CORE::CString
GenerateCMakeModuleCompilerFlagsLine( const CModuleInfoPtr& moduleInfo  ,
                                      const CORE::CString& moduleName   ,
                                      const CORE::CString& platformName )
{GUCEF_TRACE;

    CORE::CString sectionContent;

    // The minimum C++ standard as a compile feature. PUBLIC since code using the module's headers needs it as well.
    // Below C++11 there is nothing to request beyond what any C++ compiler provides
    UInt32 minCppStandardYear = CppStandardToYear( moduleInfo->compilerSettings.GetMinCppStandard() );
    if ( minCppStandardYear >= 2011 )
    {
        sectionContent += "target_compile_features( ${MODULE_NAME} PUBLIC cxx_std_" + CppStandardYearToName( minCppStandardYear ) + " )\n";
    }

    const CORE::CStringMap& flagsPerCompiler = moduleInfo->compilerSettings.GetCompilerFlags();

    CORE::CStringMap::const_iterator i = flagsPerCompiler.begin();
    while ( i != flagsPerCompiler.end() )
    {
        const CORE::CString& compilerName = (*i).first;
        bool isCxx = compilerName.Equals( "G++", false );
        bool isC = compilerName.Equals( "GCC", false );
        // MSVC (alias CL) is the Microsoft compiler, for both C and C++ code
        bool isMsvc = compilerName.Equals( "MSVC", false ) || compilerName.Equals( "CL", false );
        if ( isCxx || isC || isMsvc )
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module compiler options for module " + moduleName + " and platform " + platformName );

            CORE::CString::StringVector flags = (*i).second.ParseElements( ' ', false );
            CORE::CString flagList;
            CORE::CString cppStandardLine;
            for ( CORE::CString::StringVector::iterator f = flags.begin(); f != flags.end(); ++f )
            {
                if ( !(*f).IsNULLOrEmpty() )
                    flagList += ( flagList.IsNULLOrEmpty() ? "" : ";" ) + ConvertEnvVarStrings( (*f) );

                if ( isCxx && 0 == (*f).HasSubstr( "-std=", true ) )
                {
                    // CMake has no C++03: that is 98 there
                    UInt32 cppStandardYear = CppStandardToYear( (*f).CutChars( 5, true ) );
                    if ( 2003 == cppStandardYear )
                        cppStandardYear = 1998;
                    if ( cppStandardYear > 0 )
                        cppStandardLine = "  set_target_properties( ${MODULE_NAME} PROPERTIES CXX_STANDARD " + CppStandardYearToName( cppStandardYear ) + " )\n";
                }
            }

            if ( !flagList.IsNULLOrEmpty() && isMsvc )
            {
                // Target options come after the directory level ones (such as /fp:fast) so these win
                sectionContent += "if ( MSVC )\n"
                                  "  target_compile_options( ${MODULE_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:" + flagList + "> )\n"
                                  "endif()\n";
            }
            else if ( !flagList.IsNULLOrEmpty() )
            {
                CORE::CString language = isCxx ? "CXX" : "C";
                sectionContent += "if ( CMAKE_" + language + "_COMPILER_ID STREQUAL \"GNU\" OR CMAKE_" + language + "_COMPILER_ID MATCHES \"Clang\" )\n" +
                                  "  target_compile_options( ${MODULE_NAME} PRIVATE $<$<COMPILE_LANGUAGE:" + language + ">:" + flagList + "> )\n" +
                                  cppStandardLine +
                                  "endif()\n";
            }
        }
        ++i;
    }
    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleDefinesLine( const CModuleInfoPtr& moduleInfo  ,
                                const CORE::CString& moduleName   ,
                                const CORE::CString& platformName )
{GUCEF_TRACE;

    CORE::CString compilerFlagsSection = GenerateCMakeModuleCompilerFlagsLine( moduleInfo, moduleName, platformName );

    if ( !moduleInfo->preprocessorSettings.GetDefines().empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module preprocessor defines for module " + moduleName + " and platform " + platformName );

        CORE::CString sectionContent = "set_property( TARGET ${MODULE_NAME} APPEND_STRING PROPERTY COMPILE_DEFINITIONS \"";

        bool first = true;
        TStringSet::const_iterator i = moduleInfo->preprocessorSettings.GetDefines().begin();
        while ( i != moduleInfo->preprocessorSettings.GetDefines().end() )
        {
            if ( first )
            {
                sectionContent += ConvertEnvVarStrings( (*i) );
                first = false;
            }
            else
            {
                sectionContent += ';' + ConvertEnvVarStrings( (*i) );
            }
            ++i;
        }
        sectionContent += "\" )\n";
        return sectionContent + compilerFlagsSection;
    }

    return compilerFlagsSection;
}

/*---------------------------------------------------------------------------*/          

CORE::CString
GenerateCMakeModuleVersionLine( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                const CModuleInfoPtr& moduleInfo           ,
                                const CORE::CString& moduleName            ,
                                const CORE::CString& platformName          )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake section which defines the module version variable ${MODULE_VERSION} depending on the platform flags" );

    CORE::CString sectionContent;

    if ( moduleInfo->metadata.HasSemVer() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake module preprocessor defines for module " + moduleName + " and platform " + platformName );

        CORE::CString semverStr = moduleInfo->metadata.GetSemVer().ToString();
        CORE::CString sectionContent = ConvertEnvVarStrings( "set_property( TARGET ${MODULE_NAME} APPEND_STRING PROPERTY VERSION " + semverStr + " )\n" );

        TModuleType moduleType = moduleInfoEntry->GetModuleType( platformName );
        if ( MODULETYPE_SHARED_LIBRARY == moduleInfo->moduleType ||
             MODULETYPE_STATIC_LIBRARY == moduleInfo->moduleType )
        {
            sectionContent += ConvertEnvVarStrings( "set_property( TARGET ${MODULE_NAME} APPEND_STRING PROPERTY SOVERSION " + semverStr + " )\n" );
        }
        return sectionContent;
    }

    return CORE::CString::Empty;
}

/*---------------------------------------------------------------------------*/          

CORE::CString
GenerateCMakeListsModuleNameSection( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMake section which defines the module name variable ${MODULE_NAME} depending on the platform flags" );

    CORE::CString sectionContent;

    // First get a list of platforms for which a platform specific module name is defined
    TModuleInfoPtrMap moduleNameMap;
    GetModuleInfoWithUniqueModuleNames( moduleInfoEntry, moduleNameMap );

    // Now we will use this list to define the module name CMake variable
    bool platformAdded = false;
    TModuleInfoPtrMap::iterator i = moduleNameMap.begin();
    while ( i != moduleNameMap.end() )
    {
        const CORE::CString& platformName = (*i).first;
        const CORE::CString& moduleName = (*i).second->name;

        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            if ( platformAdded )
            {
                sectionContent += "elseif( " + platformName.Uppercase() + " )\n  set( MODULE_NAME \"" + moduleName + "\" )\n";
            }
            else
            {
                sectionContent += "\nif( " + platformName.Uppercase() + " )\n  set( MODULE_NAME \"" + moduleName + "\" )\n";
                platformAdded = true;
            }
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "${MODULE_NAME} = " + moduleName + " for platform " + platformName );
        }
        ++i;
    }

    i = moduleNameMap.find( KnownPlatforms::AllPlatforms );
    if ( i != moduleNameMap.end() )
    {
        const CORE::CString& platformName = (*i).first;
        const CORE::CString& moduleName = (*i).second->name;

        if ( platformAdded )
        {
            sectionContent += "else()\n  set( MODULE_NAME \"" + moduleName +"\" )\nendif()\n";
        }
        else
        {
            sectionContent += "set( MODULE_NAME \"" + moduleName +"\" )\n";
        }
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "${MODULE_NAME} = " + moduleName + " for platform " + platformName );
    }
    else
    {
        if ( platformAdded )
        {
            sectionContent += "endif()\n";
        }
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleDescriptionSection( const CModuleInfoEntryPtr& moduleInfoEntry ,
                                       const CORE::CString& consensusModuleName   )
{GUCEF_TRACE;

    // This bit of information is not additive and is in fact mutually exclusive per platform
    // As such we have to encompass each different definition in an if-else
    CORE::CString sectionContent;
    bool platformAdded = false;
    TModuleInfoPtrMap moduleTypeMap;
    GetModuleInfoWithUniqueModulesTypes( moduleInfoEntry, moduleTypeMap );
    TModuleInfoPtrMap::iterator n = moduleTypeMap.begin();
    while ( n != moduleTypeMap.end() )
    {
        const CORE::CString& platformName = (*n).first;
        const CModuleInfoPtr moduleInfo = (*n).second;

        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            if ( platformAdded )
            {
                sectionContent += "elseif( " + platformName.Uppercase() + " )\n  " + GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, platformName );
            }
            else
            {
                sectionContent += "if( " + platformName.Uppercase() + " )\n  " + GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, platformName );
                platformAdded = true;
            }
        }
        ++n;
    }

    n = moduleTypeMap.find( KnownPlatforms::AllPlatforms );
    if ( n != moduleTypeMap.end() )
    {
        const CModuleInfoPtr moduleInfo = (*n).second;

        if ( platformAdded )
        {
            // This module has platform module descriptions which override the AllPlatforms version which we will define here
            if ( moduleInfo->moduleType == MODULETYPE_EXECUTABLE )
            {
                // Same as for a module without overrides: on MS windows we still want the WinMain entry point
                sectionContent += "else()\n  if ( WIN32 )\n    " +
                                    GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::Win32 ) +
                                  "  else()\n    " +
                                    GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::AllPlatforms ) +
                                  "  endif()\nendif()\n";
            }
            else
            {
                sectionContent += "else()\n  " + GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::AllPlatforms ) + "endif()\n";
            }
        }
        else
        {
            // This module only has a AllPlatforms description and no deviating description for any platform
            // AllPlatforms means we also support MS windows. On that platform we still want to use the WinMain
            // entry point.
            if ( moduleInfo->moduleType == MODULETYPE_EXECUTABLE )
            {
                sectionContent += "if ( WIN32 )\n  " +
                                    GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::Win32 ) +
                                  "else()\n  " +
                                    GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::AllPlatforms ) +
                                  "endif()\n";
            }
            else
            {
                sectionContent += GenerateCMakeModuleDescriptionLine( moduleInfo, consensusModuleName, KnownPlatforms::AllPlatforms );
            }
        }
    }
    else
    {
        if ( platformAdded )
        {
            // This module only has platform specific module descriptions, no AllPlatforms version exists
            sectionContent += "endif()\n";
        }
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsModuleInfoSection( const CProjectInfo& projectInfo            ,
                                     const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    CORE::CString consensusName = moduleInfoEntry->GetConsensusName();

    // First we set the linker search directories where the linker is told to look as additional
    // library paths. Per CMake limitations, this must be done before the target itself is defined or it wont work
    CORE::CString sectionContent = GenerateCMakeModuleLinkerDirsLines( projectInfo, moduleInfoEntry, consensusName );
    
    // Next we define the module name which can differ per platform
    sectionContent += GenerateCMakeListsModuleNameSection( moduleInfoEntry );

    // Add the module description which says what type of module this is
    sectionContent += GenerateCMakeModuleDescriptionSection( moduleInfoEntry, consensusName );

    // Add module info which is additive meaning AllPlatforms info can be
    // supplemented with it and it is not mutually exclusive
    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        const CModuleInfoPtr& moduleInfo = (*i).second;

        // Generate the different instructions for all platforms (if any exist)
        CORE::CString moduleDependenciesStr = GenerateCMakeModuleDependenciesLine( projectInfo, moduleInfo, consensusName, platformName );
        CORE::CString moduleLinkingStr = GenerateCMakeModuleLinkerLine( projectInfo, moduleInfo, consensusName, platformName );
        CORE::CString moduleDefinesStr = GenerateCMakeModuleDefinesLine( moduleInfo, consensusName, platformName );
        CORE::CString moduleVersionStr = GenerateCMakeModuleVersionLine( moduleInfoEntry, moduleInfo, consensusName, platformName );

        // make sure we actually have any instructions
        if ( !moduleDependenciesStr.IsNULLOrEmpty() ||
             !moduleLinkingStr.IsNULLOrEmpty()      ||
             !moduleDefinesStr.IsNULLOrEmpty()      ||
             !moduleVersionStr.IsNULLOrEmpty()       )
        {
            sectionContent += ( moduleDependenciesStr + moduleLinkingStr + moduleDefinesStr + moduleVersionStr );
        }
    }

    // Now do the same for all adative platform specific info
    i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;

        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            const CModuleInfoPtr& moduleInfo = (*i).second;

            // Generate the different instructions for this platform (if any exist)
            CORE::CString moduleDependenciesStr = GenerateCMakeModuleDependenciesLine( projectInfo, moduleInfo, consensusName, platformName );
            CORE::CString moduleLinkingStr = GenerateCMakeModuleLinkerLine( projectInfo, moduleInfo, consensusName, platformName );
            CORE::CString moduleDefinesStr = GenerateCMakeModuleDefinesLine( moduleInfo, consensusName, platformName );

            // Encompass inside an if section if we have any instructions
            if ( !moduleDependenciesStr.IsNULLOrEmpty() ||
                 !moduleLinkingStr.IsNULLOrEmpty()      ||
                 !moduleDefinesStr.IsNULLOrEmpty()       )
            {
                CORE::CString platformSection;

                platformSection = "\nif ( "+ platformName.Uppercase() + " )\n";

                if ( !moduleDependenciesStr.IsNULLOrEmpty() )
                {
                    platformSection += "  " + moduleDependenciesStr;
                }
                if ( !moduleLinkingStr.IsNULLOrEmpty() )
                {
                    platformSection += "  " + moduleLinkingStr;
                }
                if ( !moduleDefinesStr.IsNULLOrEmpty() )
                {
                    platformSection += "  " + moduleDefinesStr;
                }
                platformSection += "endif( " + platformName.Uppercase() + " )\n";

                // Now that we finished generating the section for this platform add it to the entire info content section
                sectionContent += platformSection;
            }
        }
        ++i;
    }

    return sectionContent;
}

/*---------------------------------------------------------------------------*/

bool
IsCMakeTargetModuleType( const TModuleType moduleType )
{GUCEF_TRACE;

    return ( MODULETYPE_EXECUTABLE == moduleType )     ||
           ( MODULETYPE_SHARED_LIBRARY == moduleType ) ||
           ( MODULETYPE_STATIC_LIBRARY == moduleType );
}

/*---------------------------------------------------------------------------*/

bool
IsCMakeLibraryModuleType( const TModuleType moduleType )
{GUCEF_TRACE;

    return ( MODULETYPE_SHARED_LIBRARY == moduleType ) ||
           ( MODULETYPE_STATIC_LIBRARY == moduleType );
}

/*---------------------------------------------------------------------------*/

/**
 *  The include dirs of the module itself which are include search paths, relative to the module root dir with "." for
 *  the root dir itself. Dirs outside the module root, from integrated code of other modules, are left out: those reach
 *  dependents through the module they belong to.
 */
void
GetCMakeModuleOwnIncludeDirs( const CModuleInfoPtr& moduleInfo ,
                              TStringSet& ownIncludeDirs       )
{GUCEF_TRACE;

    const TStringSetMap& includeDirs = moduleInfo->GetIncludeDirs();
    TStringSetMap::const_iterator i = includeDirs.begin();
    while ( i != includeDirs.end() )
    {
        const CORE::CString& includeDirKey = (*i).first;
        if ( !moduleInfo->IsIncludeDirExcludedFromSearchPaths( includeDirKey ) )
        {
            CORE::CString includeDir = includeDirKey.ReplaceChar( '\\', '/' ).Trim( true ).Trim( false );
            while ( includeDir.Length() > 0 && includeDir[ includeDir.Length()-1 ] == '/' )
                includeDir = includeDir.CutChars( 1, false );

            if ( includeDir.IsNULLOrEmpty() || includeDir == "." )
            {
                ownIncludeDirs.insert( "." );
            }
            else
            if ( 0 != includeDir.HasSubstr( "..", true ) && 0 > includeDir.HasSubstr( "ENVVAR", true ) && !CORE::IsAbsolutePath( includeDir ) )
            {
                ownIncludeDirs.insert( includeDir.ReplaceSubstr( " ", "\\ " ) );
            }
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleUsageLines( const CProjectInfo& projectInfo   ,
                               const CModuleInfoPtr& moduleInfo  ,
                               const TModuleType moduleType      ,
                               const CORE::CString& platformName )
{GUCEF_TRACE;

    CORE::CString lines;

    // What dependents of a library need: its include dirs
    if ( IsCMakeLibraryModuleType( moduleType ) )
    {
        TStringSet ownIncludeDirs;
        GetCMakeModuleOwnIncludeDirs( moduleInfo, ownIncludeDirs );
        if ( !ownIncludeDirs.empty() )
        {
            lines += "GUCEF_module_usage( ${MODULE_NAME} INCLUDE_DIRS";
            TStringSet::iterator i = ownIncludeDirs.begin();
            while ( i != ownIncludeDirs.end() )
            {
                lines += ' ' + (*i);
                ++i;
            }
            lines += " )\n";
        }
    }

    // Dependencies of which the module only uses headers
    TStringSet headerModules;
    TStringSet includeOnlyModules;
    const TLinkedLibrarySettingsPtrMap& linkedLibraries = moduleInfo->linkerSettings.GetLinkedLibraries();

    // Dependencies on header locations have been moved to the logical dependencies during processing
    TStringSet dependencyNames = moduleInfo->GetNamesOfDependencies();
    dependencyNames.insert( moduleInfo->GetNamesOfLogicalDependencies().begin(), moduleInfo->GetNamesOfLogicalDependencies().end() );

    TStringSet::const_iterator d = dependencyNames.begin();
    while ( d != dependencyNames.end() )
    {
        const CORE::CString& dependencyName = (*d);
        const CModuleInfoEntryPtr dependencyModule = projectInfo.GetModuleInfoEntry( dependencyName, platformName );
        if ( !dependencyModule.IsNULL() )
        {
            TModuleType dependencyType = dependencyModule->GetModuleType( platformName );
            if ( MODULETYPE_HEADER_INCLUDE_LOCATION == dependencyType )
            {
                headerModules.insert( dependencyName );
            }
            else
            if ( IsCMakeLibraryModuleType( dependencyType ) && linkedLibraries.find( dependencyName ) == linkedLibraries.end() )
            {
                includeOnlyModules.insert( dependencyName );
            }
        }
        ++d;
    }
    if ( !headerModules.empty() || !includeOnlyModules.empty() )
    {
        lines += "GUCEF_module_uses( ${MODULE_NAME}";
        if ( !headerModules.empty() )
        {
            lines += " HEADER_MODULES";
            TStringSet::iterator i = headerModules.begin();
            while ( i != headerModules.end() )
            {
                lines += ' ' + (*i);
                ++i;
            }
        }
        if ( !includeOnlyModules.empty() )
        {
            lines += " INCLUDE_ONLY_MODULES";
            TStringSet::iterator i = includeOnlyModules.begin();
            while ( i != includeOnlyModules.end() )
            {
                lines += ' ' + (*i);
                ++i;
            }
        }
        lines += " )\n";
    }

    return lines;
}

/*---------------------------------------------------------------------------*/

/**
 *  Usage requirements of a module: the include dirs it offers to its dependents and the header only dependencies it
 *  uses. These make the module usable as a target with the same usage from an installed build as from the source tree.
 */
CORE::CString
GenerateCMakeModuleUsageSection( const CProjectInfo& projectInfo            ,
                                 const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    CORE::CString sectionContent;

    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        TModuleType moduleType = moduleInfoEntry->GetModuleType( KnownPlatforms::AllPlatforms );
        if ( IsCMakeTargetModuleType( moduleType ) )
            sectionContent += GenerateCMakeModuleUsageLines( projectInfo, (*i).second, moduleType, KnownPlatforms::AllPlatforms );
    }

    i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            TModuleType moduleType = moduleInfoEntry->GetModuleType( platformName );
            if ( IsCMakeTargetModuleType( moduleType ) )
            {
                CORE::CString platformLines = GenerateCMakeModuleUsageLines( projectInfo, (*i).second, moduleType, platformName );
                if ( !platformLines.IsNULLOrEmpty() )
                {
                    sectionContent += "if ( " + platformName.Uppercase() + " )\n  " + platformLines + "endif( " + platformName.Uppercase() + " )\n";
                }
            }
        }
        ++i;
    }

    if ( !sectionContent.IsNULLOrEmpty() )
    {
        sectionContent = "\n# Usage requirements: what dependents need from this module, from the source tree or from an installed build\n" + sectionContent;
    }
    return sectionContent;
}

/*---------------------------------------------------------------------------*/

/**
 *  Lines setting MODULE_MIN_CPP_STANDARD to the minimum C++ standard of the module including what the modules it
 *  depends on need, per platform where that differs. Empty if there is no minimum.
 */
CORE::CString
GenerateCMakeModuleMinCppStandardLines( const CProjectInfo& projectInfo            ,
                                        const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    UInt32 allPlatformsMinYear = projectInfo.GetEffectiveMinCppStandardYear( moduleInfoEntry, KnownPlatforms::AllPlatforms );
    CORE::CString lines;
    if ( 0 != allPlatformsMinYear )
        lines += "set( MODULE_MIN_CPP_STANDARD " + CppStandardYearToName( allPlatformsMinYear ) + " )\n";
    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            UInt32 platformMinYear = projectInfo.GetEffectiveMinCppStandardYear( moduleInfoEntry, platformName );
            if ( platformMinYear > allPlatformsMinYear )
            {
                lines += "if ( " + platformName.Uppercase() + " )\n  set( MODULE_MIN_CPP_STANDARD " +
                         CppStandardYearToName( platformMinYear ) + " )\nendif( " + platformName.Uppercase() + " )\n";
            }
        }
        ++i;
    }
    return lines;
}

/*---------------------------------------------------------------------------*/

/**
 *  Section which skips the module when the selected C++ standard (CMAKE_CXX_STANDARD) is below the minimum the
 *  module and the modules it depends on need. The GUCEF modules of one build share an ABI which depends on the C++
 *  standard, so such a module is not built with a raised standard. The name remains as an empty target so that
 *  dependencies on it as a runtime plugin still resolve.
 */
CORE::CString
GenerateCMakeModuleMinCppStandardSkipSection( const CProjectInfo& projectInfo            ,
                                              const CModuleInfoEntryPtr& moduleInfoEntry ,
                                              const CORE::CString& moduleName            )
{GUCEF_TRACE;

    CORE::CString minLines = GenerateCMakeModuleMinCppStandardLines( projectInfo, moduleInfoEntry );
    if ( minLines.IsNULLOrEmpty() )
        return CORE::CString::Empty;

    return "# The minimum C++ standard of " + moduleName + " and the modules it depends on\n" + minLines +
           "GUCEF_cpp_standard_is_below( \"${MODULE_MIN_CPP_STANDARD}\" MODULE_CPP_STANDARD_TOO_LOW )\n"
           "if ( MODULE_CPP_STANDARD_TOO_LOW )\n"
           "  GUCEF_add_skipped_module( " + moduleName + " \"${MODULE_MIN_CPP_STANDARD}\" )\n"
           "  return()\n"
           "endif()\n\n";
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeListsFileContent( const CProjectInfo& projectInfo            ,
                               const CModuleInfoEntryPtr& moduleInfoEntry ,
                               bool treatTagsAsOptions                    ,
                               bool addCompileDate = false                )
{GUCEF_TRACE;

    // Set file header comment section
    CORE::CString fileContent = GetCMakeListsFileHeader( addCompileDate );

    // Determine the general consensus module name
    CORE::CString consensusModuleName = moduleInfoEntry->GetConsensusName();

    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Generating CMakeLists content for module " + consensusModuleName );

    // Set project name comment section
    fileContent += "\n# Configuration for module: " + consensusModuleName + "\n\n";

    // Add all the general include files
    fileContent += GenerateCMakeListsFileIncludeSection( moduleInfoEntry, consensusModuleName );

    // Add all the source files
    fileContent += GenerateCMakeListsFileSrcSection( moduleInfoEntry, consensusModuleName );

    // Add all platform files, headers and source
    fileContent += GenerateCMakeListsFilePlatformFilesSection( moduleInfoEntry );

    fileContent += "# For ease of use make a variable that has all files for this module\nset( ALL_FILES ${HEADER_FILES} ${SOURCE_FILES} ${PLATFORM_HEADER_FILES} ${PLATFORM_SOURCE_FILES} )\n\n";

    // Skip the module when the selected C++ standard is below its minimum
    fileContent += GenerateCMakeModuleMinCppStandardSkipSection( projectInfo, moduleInfoEntry, consensusModuleName );

    // Check if we need to add a legacy suffix file section
    CORE::CString suffixFileContent = LoadLegacyCMakeListsSuffixFileFromDisk( moduleInfoEntry );
    if ( suffixFileContent.Length() > 0 )
    {
        fileContent += GenerateAutoGenertedSeperator( true );
        fileContent += suffixFileContent;
        fileContent += GenerateAutoGenertedSeperator( false );

        // Add all the include directories for this module
        fileContent += GenerateCMakeModuleIncludesSection( moduleInfoEntry );
    }
    else
    {
        // Since we are not using a legacy suffix file we have to auto generate more info then before
        // mainly the module description, dependencies, definitions, etc.
        fileContent += GenerateCMakeListsModuleInfoSection( projectInfo, moduleInfoEntry );

        CORE::CString additionFileContent = LoadCMakeListsAdditionFileFromDisk( moduleInfoEntry );
        if ( !additionFileContent.IsNULLOrEmpty() )
        {
            fileContent += GenerateAutoGenertedSeperator( true );
            fileContent += additionFileContent;
            fileContent += GenerateAutoGenertedSeperator( false );
        }

        // Add all the include directories for this module
        fileContent += GenerateCMakeModuleIncludesSection( moduleInfoEntry );

        // Add the usage requirements which make the module usable from an installed build
        fileContent += GenerateCMakeModuleUsageSection( projectInfo, moduleInfoEntry );

        // Add the templated addition section which is halfway between a completely manually defined
        // addition and completely autogenerated content
        fileContent += GenerateCMakeTemplatedAdditionSection( moduleInfoEntry );
    }

    // We are done generating the content for the CMake file
    return fileContent;
}

/*---------------------------------------------------------------------------*/

void
WriteCMakeListsFilesToDisk( const CProjectInfo& projectInfo  ,
                            const CORE::CString& logFilename ,
                            bool treatTagsAsOptions          ,
                            bool addCompileDate = false      )
{GUCEF_TRACE;

    // Write all the CMakeLists.txt files
    TStringToModuleInfoEntryPtrMap::const_iterator i = projectInfo.modules.begin();
    while ( i != projectInfo.modules.end() )
    {
        const CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;
        if ( moduleInfoEntry->IsExternalModule() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "No CMakeLists.txt for module " + moduleInfoEntry->GetConsensusName() + ", it comes from a package or another project" );
        }
        else
        if ( IsBinaryPackageOnlyModule( moduleInfoEntry ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "No CMakeLists.txt for module " + moduleInfoEntry->GetConsensusName() + ", it only describes binary packages" );
        }
        else
        if ( !moduleInfoEntry->HasOnlyLogicalModuleType() )
        {
            CORE::CString fileContent = GenerateCMakeListsFileContent( projectInfo, moduleInfoEntry, treatTagsAsOptions, addCompileDate );
            if ( logFilename.Length() > 0 )
            {
                fileContent += "\n# Generator logfile can be found at: " + logFilename;
            }

            CORE::CString pathToCMakeListsFile = moduleInfoEntry->GetAbsolutePathToModuleRootDir();
            CORE::AppendToPath( pathToCMakeListsFile, "CMakeLists.txt" );

            if ( CORE::WriteStringAsTextFile( pathToCMakeListsFile, fileContent, true, "\n", true ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created CMakeLists.txt file for project dir: " + moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write CMakeLists.txt file content to disk at path " + moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
            }
        }
        else
        {
            TModuleType allPlatformsType = moduleInfoEntry->GetModuleType( KnownPlatforms::AllPlatforms );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skipping CMakeLists.txt generation for module of type \"" + ModuleTypeToString( allPlatformsType ) + "\"" );
        }
        ++i;
    }
}
/*--------------------------------------------------------------------------*/

void
WriteCMakeOptionsListToDisk( const CProjectInfo& projectInfo       ,
                             const CORE::CString& outputDir        ,
                             const CORE::CString& targetsOutputDir ,
                             bool addCompileDate                   ,
                             bool treatTagsAsOptions               ,
                             bool taggedOptionsEnabledDefault      )
{GUCEF_TRACE;

    // Creates a list with all the options
    // They can be explicitly defined but then you have no overview and the intial value would always be OFF
    // option(<option_variable> "help string describing option" [initial value])

    bool hasOptions = false;
    CORE::CString fileContent;
    if ( treatTagsAsOptions )
    {
        TStringSet tagsUsed;
        projectInfo.GetAllTagsUsed( tagsUsed );
        if ( !tagsUsed.empty() )
        {
            hasOptions = true;
            CORE::CString optionValue = taggedOptionsEnabledDefault ? "ON" : "OFF";

            // Define default CMake option states for all tags
            TStringSet::iterator i = tagsUsed.begin();
            while ( i != tagsUsed.end() )
            {
                fileContent += "option( TAGGED_BUILD_OPTION_" + (*i) + " \"build option based on tag " + (*i) + "\" " + optionValue + ")\n";
                ++i;
            }
            fileContent += "\n\n";

            // Make the build print out the available options to help the devs reviewing build logs
            // The settings above are just defaults, this will print out the actual state when CMake runs
            i = tagsUsed.begin();
            while ( i != tagsUsed.end() )
            {
                fileContent += "message( STATUS \"TAGGED_BUILD_OPTION_" + (*i) + ": ${TAGGED_BUILD_OPTION_" + (*i) + "} )\n";
                ++i;
            }
        }
    }

    // @TODO: Alternate option management? scripts?

    if ( hasOptions )
    {        
        fileContent = GetCMakeListsFileHeader( addCompileDate ) + "\n\n" + fileContent;

        CORE::CString pathToOptionsListFile = CORE::CombinePath( targetsOutputDir, projectInfo.GetProjectName() + "_OptionsList.cmake" );
        if ( CORE::WriteStringAsTextFile( pathToOptionsListFile, fileContent, true, "\n", true ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created OptionsList.cmake file in output dir: " + outputDir );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write OptionsList.cmake file content to disk at path " + outputDir );
        }
    }
}

/*--------------------------------------------------------------------------*/

void
GetCMakeModuleRootDependencies( const CProjectInfo& projectInfo   ,
                                const CModuleInfoPtr& moduleInfo  ,
                                const CORE::CString& platformName ,
                                TStringSet& dependencies          );

TModuleType
GetCMakeModuleRootType( const CModuleInfoEntryPtr& moduleInfoEntry );

/*--------------------------------------------------------------------------*/

/**
 *  The modules a module needs for building on any platform
 */
static void
GetCMakeModuleDependenciesOnAnyPlatform( const CProjectInfo& projectInfo            ,
                                         const CModuleInfoEntryPtr& moduleInfoEntry ,
                                         TStringSet& dependencies                   )
{GUCEF_TRACE;

    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        GetCMakeModuleRootDependencies( projectInfo, (*i).second, (*i).first, dependencies );
        ++i;
    }
    dependencies.erase( moduleInfoEntry->GetConsensusName() );
}

/*--------------------------------------------------------------------------*/

/**
 *  Whether a target holds modules of another root than its own, see cmakegen:RootVariable. The modules of such a
 *  target are added with GUCEF_add_module(), which takes each from source or from a package.
 */
static bool
HasCMakeForeignModules( const CProjectTargetInfoBundle::TProjectTargetInfoPtrMap& targetPlatforms ,
                        const CORE::CString& targetOutputDir                                       )
{GUCEF_TRACE;

    CProjectTargetInfoBundle::TProjectTargetInfoPtrMap::const_iterator p = targetPlatforms.begin();
    while ( p != targetPlatforms.end() )
    {
        TModuleInfoEntryPtrSet::const_iterator i = (*p).second->modules.begin();
        while ( i != (*p).second->modules.end() )
        {
            if ( IsModuleBuiltForPlatform( (*i), (*p).first ) &&
                 IsInForeignCMakeRoot( targetOutputDir, (*i)->GetAbsolutePathToModuleRootDir() ) )
                return true;
            ++i;
        }
        ++p;
    }
    return false;
}

/*--------------------------------------------------------------------------*/

/**
 *  The GUCEF_add_module() line of a module in a target
 */
static CORE::CString
GenerateCMakeAddModuleLine( const CProjectInfo& projectInfo            ,
                            const CModuleInfoEntryPtr& moduleInfoEntry ,
                            const CORE::CString& targetOutputDir       ,
                            bool isHeaderModule                        )
{GUCEF_TRACE;

    const CORE::CString& moduleDir = moduleInfoEntry->GetAbsolutePathToModuleRootDir();
    CORE::CString path = GetCrossRootCMakePath( targetOutputDir, moduleDir );
    bool isForeign = !path.IsNULLOrEmpty();
    if ( !isForeign )
        path = "${CMAKE_CURRENT_SOURCE_DIR}/" + CORE::GetRelativePathToOtherPathRoot( targetOutputDir, moduleDir ).ReplaceChar( '\\', '/' );

    CORE::CString line = "GUCEF_add_module( " + moduleInfoEntry->GetConsensusName() + " \"" + path + "\"";
    if ( isHeaderModule )
        line += " HEADERS";
    if ( !isForeign )
        line += " LOCAL";

    TStringSet dependencies;
    GetCMakeModuleDependenciesOnAnyPlatform( projectInfo, moduleInfoEntry, dependencies );
    if ( !dependencies.empty() )
    {
        line += " DEPENDS";
        TStringSet::const_iterator d = dependencies.begin();
        while ( d != dependencies.end() )
        {
            line += ' ' + (*d);
            ++d;
        }
    }
    line += " )\n";
    return line;
}

/*--------------------------------------------------------------------------*/

/**
 *  Adds the GUCEF_add_module() lines of the header modules of other roots that a module depends on, directly or not.
 *  They are not built, but a build from packages takes their headers from their package.
 */
static void
AddCMakeHeaderModuleLines( const CProjectInfo& projectInfo            ,
                           const CModuleInfoEntryPtr& moduleInfoEntry ,
                           const CORE::CString& targetOutputDir       ,
                           TStringSet& visitedModules                 ,
                           CORE::CStringSet& lines                    )
{GUCEF_TRACE;

    TStringSet dependencies;
    GetCMakeModuleDependenciesOnAnyPlatform( projectInfo, moduleInfoEntry, dependencies );
    TStringSet::const_iterator d = dependencies.begin();
    while ( d != dependencies.end() )
    {
        if ( visitedModules.insert( (*d) ).second )
        {
            CModuleInfoEntryPtr dependency = projectInfo.GetModuleInfoEntry( (*d) );
            if ( !dependency.IsNULL() )
            {
                if ( MODULETYPE_HEADER_INCLUDE_LOCATION == GetCMakeModuleRootType( dependency ) &&
                     IsInForeignCMakeRoot( targetOutputDir, dependency->GetAbsolutePathToModuleRootDir() ) )
                    lines.insert( GenerateCMakeAddModuleLine( projectInfo, dependency, targetOutputDir, true ) );
                AddCMakeHeaderModuleLines( projectInfo, dependency, targetOutputDir, visitedModules, lines );
            }
        }
        ++d;
    }
}

/*--------------------------------------------------------------------------*/

void
WriteCMakeTargetsToDisk( const CProjectInfo& projectInfo              ,
                         const CORE::CString& projectName             ,
                         const CORE::CString& targetName              ,
                         const CProjectTargetInfoBundle::TProjectTargetInfoPtrMap& targetPlatforms ,
                         const CORE::CString& outputDir               ,
                         const CORE::CString& targetsOutputDir        ,
                         bool addCompileDate                          )
{GUCEF_TRACE;

    CORE::CString fileContent = GetCMakeListsFileHeader( addCompileDate );
    fileContent += GenerateCMakeProjectRootLines( projectInfo );
    CORE::CString targetOutputDir = CORE::CombinePath( targetsOutputDir, projectName );
    
    bool useModuleResolution = HasCMakeForeignModules( targetPlatforms, targetOutputDir );
    CORE::CStringSet headerModuleLines;
    TStringSet visitedModules;

    CORE::CStringMap platformSections;
    CProjectTargetInfoBundle::TProjectTargetInfoPtrMap::const_iterator p = targetPlatforms.begin();
    while ( p != targetPlatforms.end() )
    {
        const CORE::CString& targetPlatform = (*p).first;
        const CProjectTargetInfoPtr targetProjectInfo = (*p).second;
        CORE::CString platformSection;

        // We want the ordering to stay consistent in the output file
        // Since the output file will be based around paths we first generate the paths into an alphabetically ordered list
        // before generating the final order for the file section at large

        CORE::CStringSet cmakeLines;

        TModuleInfoEntryPtrSet::const_iterator i = targetProjectInfo->modules.begin();
        while ( i != targetProjectInfo->modules.end() )
        {
            const CModuleInfoEntryPtr& moduleInfoEntry = (*i);

            if ( IsModuleBuiltForPlatform( moduleInfoEntry, targetPlatform ) && useModuleResolution )
            {
                cmakeLines.insert( GenerateCMakeAddModuleLine( projectInfo, moduleInfoEntry, targetOutputDir, false ) );
                AddCMakeHeaderModuleLines( projectInfo, moduleInfoEntry, targetOutputDir, visitedModules, headerModuleLines );
            }
            else
            if ( IsModuleBuiltForPlatform( moduleInfoEntry, targetPlatform ) )
            {
                CORE::CString pathToModuleDir = CORE::GetRelativePathToOtherPathRoot( targetOutputDir, moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
                    
                // Check to see if the target output files will be a sub-dir of the module.
                // If not we have to also specify a binary output as per CMake rules to avoid an error like this:
                //     "add_subdirectory not given a binary directory but the given source directory "<dir name>" is not
                //      a subdirectory of "<dir name 2>".
                //      When specifying an out-of-tree source a binary directory must be explicitly specified."
                if ( targetOutputDir.HasSubstr( moduleInfoEntry->GetAbsolutePathToModuleRootDir(), true ) == 0 )
                {
                    // The target dir is a sub-dir of the module so no need to specify a binary dir
                    pathToModuleDir = pathToModuleDir.ReplaceChar( '\\', '/' );
                    CORE::CString cmakeLine = "add_subdirectory( ${CMAKE_CURRENT_SOURCE_DIR}/" + pathToModuleDir + " )\n";
                    cmakeLines.insert( cmakeLine );
                }
                else
                {
                    // The target dir is NOT a sub-dir of the module so we are required to specify a binary dir
                    CORE::CString moduleName = moduleInfoEntry->GetConsensusName();
                    pathToModuleDir = pathToModuleDir.ReplaceChar( '\\', '/' );
                    CORE::CString cmakeLine = "add_subdirectory( ${CMAKE_CURRENT_SOURCE_DIR}/" + pathToModuleDir + " ${CMAKE_BINARY_DIR}/" + moduleName + " )\n";
                    cmakeLines.insert( cmakeLine );
                }
            }
            ++i;
        }

        // Now that the lines are automatically ordered alphabetically by the container (and thus consistent)
        // we will generate the actual file content section
        CORE::CStringSet::iterator c = cmakeLines.begin();
        while ( c != cmakeLines.end() )
        {
            platformSection += (*c);
            ++c;
        }
        if ( !platformSection.IsNULLOrEmpty() )
            platformSections[ targetPlatform ] = platformSection;

        ++p;
    }

    CORE::CStringSet::iterator h = headerModuleLines.begin();
    while ( h != headerModuleLines.end() )
    {
        fileContent += (*h);
        ++h;
    }

    // Anything that applies to all platforms comes first before the platform specific sections and thus clutter
    CORE::CStringMap::iterator s = platformSections.find( KnownPlatforms::AllPlatforms );
    if ( s != platformSections.end() )
    {
        const CORE::CString& allPlatformsSection = (*s).second;
        fileContent += allPlatformsSection;
    }

    // Now add the platform specific sections if any
    bool specificPlatformsAdded = false;
    bool firstSpecificPlatform = true;
    s = platformSections.begin();
    while ( s != platformSections.end() )
    {
        const CORE::CString& targetPlatform = (*s).first;
        const CORE::CString& platformSection = (*s).second;

        if ( targetPlatform != KnownPlatforms::AllPlatforms )
        {
            if ( firstSpecificPlatform )
            {
                fileContent += "\n\nif (" + targetPlatform.Uppercase() + ")\n" + platformSection;
                firstSpecificPlatform = false;
            }
            else
            {
                fileContent += "elseif (" + targetPlatform.Uppercase() + ")\n" + platformSection;
            }                
            specificPlatformsAdded = true;
        }

        ++s;
    }
    if ( specificPlatformsAdded )
    {
        fileContent += "endif()\n";
    }
    if ( useModuleResolution )
    {
        fileContent += "\n# Takes each module from source or from a package, see GUCEF_DEPENDENCIES\nGUCEF_resolve_modules()\n";
    }
        
    if ( CORE::CreateDirs( targetOutputDir ) )
    {        
        CORE::CString qualifiedName = projectName + "_ModuleDirs.cmake";
        CORE::CString pathToCMakeModuleDirsFile = CORE::CombinePath( targetOutputDir, qualifiedName );
        if ( CORE::WriteStringAsTextFile( pathToCMakeModuleDirsFile, fileContent, true, "\n", true ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created " + qualifiedName + " file in output dir: " + targetOutputDir );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write " + qualifiedName + " file content to disk at path " + pathToCMakeModuleDirsFile );
        }

        // Now also take care of the main project file for this target.....
        // Note that the reason we do it this way is because CMake requires a singular CMakeLists.txt to be in the "root" for your project
        // You cannot name it anything else and it can only define a singular project in such a file.
        // To work around this limitation we create targets in target sub dirs so that each dir can have a CMakeLists.txt per target without stepping
        // on eachother. It all still works because the ModuleDirs file will actually pull in the directories containing the modules which can actually
        // live in a different part of the directory tree which is perfectly legal per CMake.
            
        CORE::CStringMap::iterator i = cmakeAdditionTemplates.find( "cmakelists" );
        if ( i != cmakeAdditionTemplates.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processing CMakeLists.cmt template for target \"" + projectName + "\"" );

            // Pull a copy based on the template
            CORE::CString projectfileContent = (*i).second;

            // resolve template variables
            projectfileContent = projectfileContent.ReplaceSubstr( "$#$PROJECTNAME$#$", projectName );
            projectfileContent = projectfileContent.ReplaceSubstr( "$#$TARGETNAME$#$", targetName );
            // ... Add additional variables here to resolve

            CORE::CString pathToCMakeListsFile = CORE::CombinePath( targetOutputDir, "CMakeLists.txt" );
            if ( CORE::WriteStringAsTextFile( pathToCMakeListsFile, projectfileContent, true, "\n", true ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created CMakeLists.txt file for project " + projectName + " in output dir: " + targetOutputDir );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write CMakeLists.txt file for project " + projectName + " in output dir: " + targetOutputDir );
            }
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to obtain template for a CMakeLists.txt for project target \"" + projectName + "\". This file cannot be auto-generated in its entirety" );
        }

        i = cmakeAdditionTemplates.find( "packaging" );
        if ( i != cmakeAdditionTemplates.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processing Packaging.cmt template for target \"" + projectName + "\"" );

            // Pull a copy based on the template
            CORE::CString packagingfileContent = (*i).second;

            // resolve template variables
            packagingfileContent = packagingfileContent.ReplaceSubstr( "$#$PROJECTNAME$#$", projectName );
            packagingfileContent = packagingfileContent.ReplaceSubstr( "$#$TARGETNAME$#$", targetName );
            // ... Add additional variables here to resolve

            CORE::CString qualifiedName = projectName + "_Packaging.cmake";
            CORE::CString pathToCMakeListsFile = CORE::CombinePath( targetOutputDir, qualifiedName );
            if ( CORE::WriteStringAsTextFile( pathToCMakeListsFile, packagingfileContent, true, "\n", true ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created \"" + qualifiedName + "\" file for project " + projectName + " in output dir: " + targetOutputDir );
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write \"" + qualifiedName + "\" file for project " + projectName + " in output dir: " + targetOutputDir );
            }
        }
        else
        {
            // Using the auto generated packing file is an optional feature, inform only...
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "There is no template for a \"" + qualifiedName + "\" for project target \"" + projectName + "\". This file cannot be auto-generated" );
        }
    }
}

/*--------------------------------------------------------------------------*/

void
WriteCMakeTargetsToDisk( const CProjectInfo& projectInfo         ,
                         const CProjectTargetInfoBundle& targets ,
                         const CORE::CString& outputDir          ,
                         const CORE::CString& targetsOutputDir   ,
                         bool addCompileDate                     ,
                         bool splitCMakeTargets                  )
{GUCEF_TRACE;

    if ( splitCMakeTargets )
    {
        CProjectTargetInfoBundle::TProjectTargetInfoPtrMapMap::const_iterator t = targets.GetAllTargets().begin();
        while ( t != targets.GetAllTargets().end() )
        {
            CORE::CString targetName = CProjectTargetInfoBundle::GetConsensusTargetName( (*t).second );
            if ( targetName.IsNULLOrEmpty() )
                targetName = (*t).first;
            
            WriteCMakeTargetsToDisk( projectInfo      ,
                                     (*t).first       ,
                                     targetName       ,
                                     (*t).second      ,   
                                     outputDir        ,
                                     targetsOutputDir ,
                                     addCompileDate   );
            ++t;
        }
    }
    else
    {
        CProjectTargetInfoBundle::TProjectTargetInfoPtrMapMap::const_iterator t = targets.GetAllTargets().find( projectInfo.GetProjectName() );
        if ( t != targets.GetAllTargets().end() )
        {
            WriteCMakeTargetsToDisk( projectInfo                  ,
                                     projectInfo.GetProjectName() ,
                                     projectInfo.GetProjectName() ,
                                     (*t).second                  ,
                                     outputDir                    ,
                                     outputDir                    ,
                                     addCompileDate               );
        }
    }
}

/*-------------------------------------------------------------------------*/

struct SCMakePresetGeneratorConfig
{
    CORE::CString presetKey;       /**< unique key used in preset names, e.g. "VS2026-ARM64"           */
    CORE::CString generator;       /**< CMake generator string                                          */
    CORE::CString architecture;    /**< VS -A value: x64, Win32, ARM, ARM64 (empty for Ninja/cross)    */
    CORE::CString toolset;         /**< e.g. "ClangCL", empty if none                                  */
    CORE::CString toolchainFile;   /**< CMake toolchainFile preset field, empty if none                */
    CORE::CString platform;        /**< Value for PLATFORM cache variable (e.g. "wasm"), empty if none */
    CORE::CString androidAbi;      /**< ANDROID_ABI cache variable, e.g. "arm64-v8a", empty if none   */
    CORE::CString androidPlatform; /**< ANDROID_PLATFORM minimum API level, e.g. "android-26"         */
    bool buildSharedLibs;          /**< Value for BUILD_SHARED_LIBS: modules are shared libraries or static libraries */

    SCMakePresetGeneratorConfig( void ) : buildSharedLibs( true ) {}
};

/*-------------------------------------------------------------------------*/

struct SPlatformDefault
{
    CORE::CString hostSystemName; /**< CMake ${hostSystemName} value: "Windows", "Linux", "Darwin" */
    CORE::CString compPresetKey;  /**< Matches a _comp-{key} preset, e.g. "VS2026-x64"            */
};

/*-------------------------------------------------------------------------*/

/**
 *  Builds a generator config from a generator name and an explicit architecture.
 *
 *  @param generatorName  One of: VS2026, VS2022, VS2019, ClangCL, Ninja
 *  @param cpuArch        Target CPU architecture: x64, x86, ARM, ARM64
 *                        For Ninja this is informational only (no -A flag);
 *                        cross-compilation requires a separate toolchain file.
 *
 *  The resulting presetKey is "{generatorName}-{cpuArch}".
 */
static SCMakePresetGeneratorConfig
GetPresetGeneratorConfig( const CORE::CString& generatorName            ,
                          const CORE::CString& cpuArch                  ,
                          const CORE::CString& androidPlatform          ,
                          const CORE::CString& androidToolchainFile     )
{GUCEF_TRACE;

    // Map user-facing arch name to the CMake VS architecture string
    CORE::CString cmakeArch;
    if      ( cpuArch == "x64"   ) cmakeArch = "x64";
    else if ( cpuArch == "x86"   ) cmakeArch = "Win32";
    else if ( cpuArch == "ARM"   ) cmakeArch = "ARM";
    else if ( cpuArch == "ARM64" ) cmakeArch = "ARM64";
    else if ( !cpuArch.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GetPresetGeneratorConfig: Unknown CPU architecture \"" + cpuArch + "\", using as-is" );
        cmakeArch = cpuArch;
    }

    SCMakePresetGeneratorConfig config;
    config.presetKey = generatorName + "-" + cpuArch;

    if ( generatorName == "VS2026" )
    {
        config.generator    = "Visual Studio 18 2026";
        config.architecture = cmakeArch.IsNULLOrEmpty() ? "x64" : cmakeArch;
    }
    else if ( generatorName == "VS2022" )
    {
        config.generator    = "Visual Studio 17 2022";
        config.architecture = cmakeArch.IsNULLOrEmpty() ? "x64" : cmakeArch;
    }
    else if ( generatorName == "VS2019" )
    {
        config.generator    = "Visual Studio 16 2019";
        config.architecture = cmakeArch.IsNULLOrEmpty() ? "x64" : cmakeArch;
    }
    else if ( generatorName == "ClangCL" )
    {
        // ClangCL pairs with the VS generator to use the MSVC linker/CRT
        config.generator    = "Visual Studio 18 2026";
        config.architecture = cmakeArch.IsNULLOrEmpty() ? "x64" : cmakeArch;
        config.toolset      = "ClangCL";
    }
    else if ( generatorName == "Ninja" )
    {
        // Ninja does not use the VS -A architecture field.
        // Cross-compilation to non-host architectures requires a CMake toolchain file.
        config.generator = "Ninja";
    }
    else if ( generatorName == "Emscripten" )
    {
        // Emscripten is cross-compilation to WebAssembly via Ninja + the Emscripten toolchain.
        // The arch axis is irrelevant (always wasm32); presetKey has no arch suffix.
        // Requires EMSDK environment variable to be set before CMake configure.
        config.presetKey     = "Emscripten";
        config.generator     = "Ninja";
        config.toolchainFile = "${sourceDir}/projects/CMake/Emscripten.toolchain.cmake";
        config.platform      = "wasm";

        // WebAssembly has no dynamic loading to speak of, so everything is linked statically into the one module
        config.buildSharedLibs = false;
    }
    else if ( generatorName == "Android-arm64" )
    {
        config.presetKey       = "Android-arm64";
        config.generator       = "Ninja";
        config.toolchainFile   = androidToolchainFile;
        config.androidAbi      = "arm64-v8a";
        config.androidPlatform = androidPlatform;
    }
    else if ( generatorName == "Android-arm32" )
    {
        config.presetKey       = "Android-arm32";
        config.generator       = "Ninja";
        config.toolchainFile   = androidToolchainFile;
        config.androidAbi      = "armeabi-v7a";
        config.androidPlatform = androidPlatform;
    }
    else if ( generatorName == "Android-x86_64" )
    {
        config.presetKey       = "Android-x86_64";
        config.generator       = "Ninja";
        config.toolchainFile   = androidToolchainFile;
        config.androidAbi      = "x86_64";
        config.androidPlatform = androidPlatform;
    }
    else if ( generatorName == "Android-x86" )
    {
        config.presetKey       = "Android-x86";
        config.generator       = "Ninja";
        config.toolchainFile   = androidToolchainFile;
        config.androidAbi      = "x86";
        config.androidPlatform = androidPlatform;
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GetPresetGeneratorConfig: Unknown generator name \"" + generatorName + "\", passing through as-is" );
        config.generator    = generatorName;
        config.architecture = cmakeArch;
    }
    return config;
}

/*-------------------------------------------------------------------------*/

static void
WriteCMakePresetsFileToDisk( const CProjectTargetInfoBundle& targets     ,
                             const CORE::CString& presetsRootDir         ,
                             const CORE::CString& binaryDirBase          ,
                             const CORE::CString& generatorsParam        ,
                             const CORE::CString& architecturesParam     ,
                             const CORE::CString& platformDefaultsParam  ,
                             const CORE::CString& androidPlatform        ,
                             const CORE::CString& androidToolchainFile   )
{GUCEF_TRACE;

    // Parse semicolon-separated generator list, e.g. "VS2026;ClangCL;Ninja"
    TStringVector generatorNames = generatorsParam.Trim( true ).Trim( false ).ParseElements( ';', true );
    if ( generatorNames.empty() )
    {
        generatorNames.push_back( "VS2026" );
        generatorNames.push_back( "ClangCL" );
        generatorNames.push_back( "Ninja" );
    }

    // Parse semicolon-separated CPU architecture list, e.g. "x64;ARM64"
    TStringVector cpuArchitectures = architecturesParam.Trim( true ).Trim( false ).ParseElements( ';', true );
    if ( cpuArchitectures.empty() )
        cpuArchitectures.push_back( "x64" );

    // Build the (generator x architecture) matrix — these become hidden _comp-* presets
    typedef GUCEF::vector< SCMakePresetGeneratorConfig > TGenConfigVec;
    TGenConfigVec genConfigs;
    TStringVector::const_iterator gn = generatorNames.begin();
    while ( gn != generatorNames.end() )
    {
        const CORE::CString genName = (*gn).Trim( true ).Trim( false );
        if ( !genName.IsNULLOrEmpty() )
        {
            TStringVector::const_iterator an = cpuArchitectures.begin();
            while ( an != cpuArchitectures.end() )
            {
                const CORE::CString archName = (*an).Trim( true ).Trim( false );
                if ( !archName.IsNULLOrEmpty() )
                {
                    SCMakePresetGeneratorConfig cfg = GetPresetGeneratorConfig( genName, archName, androidPlatform, androidToolchainFile );
                    // Deduplicate by presetKey (e.g. "Emscripten" ignores the arch axis)
                    bool duplicate = false;
                    TGenConfigVec::const_iterator di = genConfigs.begin();
                    while ( di != genConfigs.end() )
                    {
                        if ( (*di).presetKey == cfg.presetKey ) { duplicate = true; break; }
                        ++di;
                    }
                    if ( !duplicate )
                        genConfigs.push_back( cfg );
                }
                ++an;
            }
        }
        ++gn;
    }
    if ( genConfigs.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WriteCMakePresetsFileToDisk: No valid generator configs - skipping CMakePresets.json" );
        return;
    }

    // Parse platform defaults, format: "HostSystemName:CompPresetKey" pairs separated by semicolons
    // e.g. "Windows:VS2026-x64;Linux:Ninja-x64;Darwin:Ninja-x64"
    typedef GUCEF::vector< SPlatformDefault > TPlatformDefaultVec;
    TPlatformDefaultVec platformDefaults;
    {
        TStringVector pairs = platformDefaultsParam.Trim( true ).Trim( false ).ParseElements( ';', true );
        TStringVector::const_iterator p = pairs.begin();
        while ( p != pairs.end() )
        {
            TStringVector parts = (*p).Trim( true ).Trim( false ).ParseElements( ':', true );
            if ( parts.size() == 2 )
            {
                SPlatformDefault pd;
                pd.hostSystemName = parts[ 0 ].Trim( true ).Trim( false );
                pd.compPresetKey  = parts[ 1 ].Trim( true ).Trim( false );
                if ( !pd.hostSystemName.IsNULLOrEmpty() && !pd.compPresetKey.IsNULLOrEmpty() )
                    platformDefaults.push_back( pd );
            }
            ++p;
        }
    }

    // Fall back to sensible defaults using available compilers when none are configured
    if ( platformDefaults.empty() )
    {
        bool hasVS2026x64 = false, hasNinjax64 = false;
        TGenConfigVec::const_iterator gi = genConfigs.begin();
        while ( gi != genConfigs.end() )
        {
            if ( (*gi).presetKey == "VS2026-x64" ) hasVS2026x64 = true;
            if ( (*gi).presetKey == "Ninja-x64"  ) hasNinjax64  = true;
            ++gi;
        }

        if ( hasVS2026x64 )
        {
            SPlatformDefault pd; pd.hostSystemName = "Windows"; pd.compPresetKey = "VS2026-x64";
            platformDefaults.push_back( pd );
        }
        if ( hasNinjax64 )
        {
            { SPlatformDefault pd; pd.hostSystemName = "Linux";  pd.compPresetKey = "Ninja-x64"; platformDefaults.push_back( pd ); }
            { SPlatformDefault pd; pd.hostSystemName = "Darwin"; pd.compPresetKey = "Ninja-x64"; platformDefaults.push_back( pd ); }
        }
        if ( platformDefaults.empty() )
        {
            SPlatformDefault pd; pd.hostSystemName = "Windows"; pd.compPresetKey = genConfigs.front().presetKey;
            platformDefaults.push_back( pd );
        }
    }

    const CORE::CString binaryBase = binaryDirBase.IsNULLOrEmpty()
        ? CORE::CString( "${sourceDir}/common/bin" )
        : binaryDirBase.ReplaceChar( '\\', '/' );

    CORE::CString json = "{\n";
    json += "    \"version\": 3,\n";
    json += "    \"cmakeMinimumRequired\": { \"major\": 3, \"minor\": 20, \"patch\": 0 },\n\n";
    json += "    \"configurePresets\": [\n\n";

    // Hidden _comp-* presets: compiler/toolchain building blocks, one per generator x architecture
    bool firstEntry = true;
    TGenConfigVec::const_iterator g = genConfigs.begin();
    while ( g != genConfigs.end() )
    {
        if ( !firstEntry ) json += ",\n";
        firstEntry = false;

        json += "        {\n";
        json += "            \"name\": \"_comp-" + (*g).presetKey + "\",\n";
        json += "            \"hidden\": true,\n";
        json += "            \"generator\": \"" + (*g).generator + "\"";
        if ( !(*g).architecture.IsNULLOrEmpty() )
            json += ",\n            \"architecture\": \"" + (*g).architecture + "\"";
        if ( !(*g).toolset.IsNULLOrEmpty() )
            json += ",\n            \"toolset\": \"" + (*g).toolset + "\"";
        if ( !(*g).toolchainFile.IsNULLOrEmpty() )
            json += ",\n            \"toolchainFile\": \"" + (*g).toolchainFile + "\"";
        json += ",\n";
        json += "            \"cacheVariables\": {\n";
        json += (*g).buildSharedLibs ? "                \"BUILD_SHARED_LIBS\": \"ON\",\n" : "                \"BUILD_SHARED_LIBS\": \"OFF\",\n";
        json += "                \"CMAKE_POLICY_VERSION_MINIMUM\": \"3.5\"";
        if ( !(*g).platform.IsNULLOrEmpty() )
            json += ",\n                \"PLATFORM\": \"" + (*g).platform + "\"";
        if ( !(*g).androidAbi.IsNULLOrEmpty() )
            json += ",\n                \"ANDROID_ABI\": \"" + (*g).androidAbi + "\"";
        if ( !(*g).androidPlatform.IsNULLOrEmpty() )
            json += ",\n                \"ANDROID_PLATFORM\": \"" + (*g).androidPlatform + "\"";
        json += "\n";
        json += "            }\n";
        json += "        }";
        ++g;
    }

    // Hidden _target-* presets: target building blocks, one per build target
    const CProjectTargetInfoBundle::TProjectTargetInfoPtrMapMap& allTargets = targets.GetAllTargets();
    CProjectTargetInfoBundle::TProjectTargetInfoPtrMapMap::const_iterator t = allTargets.begin();
    while ( t != allTargets.end() )
    {
        const CORE::CString& targetKey = (*t).first;
        json += ",\n";
        json += "        {\n";
        json += "            \"name\": \"_target-" + targetKey + "\",\n";
        json += "            \"hidden\": true,\n";
        json += "            \"cacheVariables\": {\n";
        json += "                \"GUCEF_BUILD_TARGET\": \"" + targetKey + "\"\n";
        json += "            }\n";
        json += "        }";
        ++t;
    }

    // Visible default presets: one per target per platform, gated by condition.
    // Each preset combines a _target-* and a _comp-* via multi-inheritance.
    // The displayName shows only the target name since only one entry is visible per platform.
    t = allTargets.begin();
    while ( t != allTargets.end() )
    {
        const CORE::CString& targetKey = (*t).first;
        const CORE::CString binaryDir = ( binaryBase + "/preset-" + targetKey ).ReplaceChar( '\\', '/' );

        TPlatformDefaultVec::const_iterator pd = platformDefaults.begin();
        while ( pd != platformDefaults.end() )
        {
            // Validate that the referenced _comp-* preset was actually generated
            bool compFound = false;
            g = genConfigs.begin();
            while ( g != genConfigs.end() )
            {
                if ( (*g).presetKey == (*pd).compPresetKey ) { compFound = true; break; }
                ++g;
            }
            if ( !compFound )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WriteCMakePresetsFileToDisk: Platform default \"" + (*pd).hostSystemName
                    + "\" references unknown compiler preset \"_comp-" + (*pd).compPresetKey + "\" - skipping" );
                ++pd;
                continue;
            }

            json += ",\n";
            json += "        {\n";
            json += "            \"name\": \"" + targetKey + "-" + (*pd).hostSystemName + "\",\n";
            json += "            \"displayName\": \"" + targetKey + "\",\n";
            json += "            \"inherits\": [ \"_target-" + targetKey + "\", \"_comp-" + (*pd).compPresetKey + "\" ],\n";
            json += "            \"binaryDir\": \"" + binaryDir + "\",\n";
            json += "            \"condition\": {\n";
            json += "                \"type\": \"equals\",\n";
            json += "                \"lhs\": \"${hostSystemName}\",\n";
            json += "                \"rhs\": \"" + (*pd).hostSystemName + "\"\n";
            json += "            }\n";
            json += "        }";
            ++pd;
        }
        ++t;
    }

    json += "\n    ],\n\n";

    // Build presets: Debug + Release for every visible configure preset
    json += "    \"buildPresets\": [\n";

    bool firstBuildEntry = true;
    t = allTargets.begin();
    while ( t != allTargets.end() )
    {
        const CORE::CString& targetKey = (*t).first;

        TPlatformDefaultVec::const_iterator pd = platformDefaults.begin();
        while ( pd != platformDefaults.end() )
        {
            // Skip if _comp-* doesn't exist (same check as above)
            bool compFound = false;
            g = genConfigs.begin();
            while ( g != genConfigs.end() )
            {
                if ( (*g).presetKey == (*pd).compPresetKey ) { compFound = true; break; }
                ++g;
            }
            if ( !compFound ) { ++pd; continue; }

            CORE::CString configurePreset = targetKey + "-" + (*pd).hostSystemName;

            if ( !firstBuildEntry ) json += ",\n";
            firstBuildEntry = false;

            json += "        { \"name\": \"" + configurePreset + "-Debug\""
                  + ", \"displayName\": \"" + targetKey + " | Debug\""
                  + ", \"configurePreset\": \"" + configurePreset + "\""
                  + ", \"configuration\": \"Debug\" }";

            json += ",\n";
            json += "        { \"name\": \"" + configurePreset + "-Release\""
                  + ", \"displayName\": \"" + targetKey + " | Release\""
                  + ", \"configurePreset\": \"" + configurePreset + "\""
                  + ", \"configuration\": \"Release\" }";
            ++pd;
        }
        ++t;
    }

    json += "\n    ]\n";
    json += "}\n";

    CORE::CString presetsFilePath = CORE::CombinePath( presetsRootDir, "CMakePresets.json" );
    if ( CORE::WriteStringAsTextFile( presetsFilePath, json, true, "\n", true ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Created CMakePresets.json at: " + presetsFilePath );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to write CMakePresets.json to: " + presetsFilePath );
    }
}

/*-------------------------------------------------------------------------*/

bool
CCMakeProjectGenerator::GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const
{GUCEF_TRACE;

    capabilities = m_capabilities;
    return true;
}

/*--------------------------------------------------------------------------*/

CCMakeProjectGenerator::CCMakeProjectGenerator( void )
    : CIProjectGenerator()
    , m_capabilities()
{GUCEF_TRACE;

    m_capabilities.AddSupportedPlatform( KnownPlatforms::AllPlatforms );
}

/*--------------------------------------------------------------------------*/

CCMakeProjectGenerator::~CCMakeProjectGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/**
 *  The type which decides how a module root builds the module: the type for all platforms when defined,
 *  otherwise the first type of a platform specific definition which is a CMake target or a header location
 */
TModuleType
GetCMakeModuleRootType( const CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    TModuleType moduleType = moduleInfoEntry->GetModuleType( KnownPlatforms::AllPlatforms );
    if ( IsCMakeTargetModuleType( moduleType ) || MODULETYPE_HEADER_INCLUDE_LOCATION == moduleType )
        return moduleType;

    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        moduleType = moduleInfoEntry->GetModuleType( (*i).first );
        if ( IsCMakeTargetModuleType( moduleType ) || MODULETYPE_HEADER_INCLUDE_LOCATION == moduleType )
            return moduleType;
        ++i;
    }
    return MODULETYPE_UNDEFINED;
}

/*---------------------------------------------------------------------------*/

/**
 *  The modules a module depends on for building, which a module root finds as packages:
 *  dependencies and linked libraries which are CMake targets or header locations
 */
void
GetCMakeModuleRootDependencies( const CProjectInfo& projectInfo   ,
                                const CModuleInfoPtr& moduleInfo  ,
                                const CORE::CString& platformName ,
                                TStringSet& dependencies          )
{GUCEF_TRACE;

    // Dependencies on header locations have been moved to the logical dependencies during processing
    TStringSet candidates = moduleInfo->GetNamesOfDependencies();
    candidates.insert( moduleInfo->GetNamesOfLogicalDependencies().begin(), moduleInfo->GetNamesOfLogicalDependencies().end() );
    TLinkedLibrarySettingsPtrMap::const_iterator l = moduleInfo->linkerSettings.GetLinkedLibraries().begin();
    while ( l != moduleInfo->linkerSettings.GetLinkedLibraries().end() )
    {
        candidates.insert( (*l).first );
        ++l;
    }

    TStringSet::iterator i = candidates.begin();
    while ( i != candidates.end() )
    {
        const CModuleInfoEntryPtr dependencyModule = projectInfo.GetModuleInfoEntry( (*i), platformName );
        if ( !dependencyModule.IsNULL() )
        {
            TModuleType dependencyType = dependencyModule->GetModuleType( platformName );
            if ( IsCMakeTargetModuleType( dependencyType ) || MODULETYPE_HEADER_INCLUDE_LOCATION == dependencyType )
                dependencies.insert( (*i) );
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

CORE::CString
GenerateCMakeModuleRootFileContent( const CProjectInfo& projectInfo            ,
                                    const CModuleInfoEntryPtr& moduleInfoEntry ,
                                    const CORE::CString& moduleName            ,
                                    const TModuleType moduleType               ,
                                    bool addCompileDate                        )
{GUCEF_TRACE;

    // Every GUCEF build has the GUCEF common headers on its include path, see GUCEFBuildSetup.cmake
    static const CORE::CString commonHeadersModule = "gucefHeaders";
    bool isCommonHeadersModule = moduleName == commonHeadersModule;

    CORE::CString fileContent = GetCMakeListsFileHeader( addCompileDate );
    fileContent += GenerateCMakeProjectRootLines( projectInfo );
    fileContent += "\n# Packages of the modules " + moduleName + " depends on\n";

    // Dependencies for all platforms
    TStringSet allPlatformsDependencies;
    if ( !isCommonHeadersModule )
        allPlatformsDependencies.insert( commonHeadersModule );
    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
        GetCMakeModuleRootDependencies( projectInfo, (*i).second, KnownPlatforms::AllPlatforms, allPlatformsDependencies );
    allPlatformsDependencies.erase( moduleName );

    fileContent += "set( MODULE_DEPENDENCIES";
    TStringSet::iterator d = allPlatformsDependencies.begin();
    while ( d != allPlatformsDependencies.end() )
    {
        fileContent += ' ' + (*d);
        ++d;
    }
    fileContent += " )\n";

    // Additional dependencies per platform
    i = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platformName = (*i).first;
        if ( platformName != KnownPlatforms::AllPlatforms )
        {
            TStringSet platformDependencies;
            GetCMakeModuleRootDependencies( projectInfo, (*i).second, platformName, platformDependencies );
            platformDependencies.erase( moduleName );
            d = allPlatformsDependencies.begin();
            while ( d != allPlatformsDependencies.end() )
            {
                platformDependencies.erase( (*d) );
                ++d;
            }
            if ( !platformDependencies.empty() )
            {
                fileContent += "if ( " + platformName.Uppercase() + " )\n  list( APPEND MODULE_DEPENDENCIES";
                d = platformDependencies.begin();
                while ( d != platformDependencies.end() )
                {
                    fileContent += ' ' + (*d);
                    ++d;
                }
                fileContent += " )\nendif( " + platformName.Uppercase() + " )\n";
            }
        }
        ++i;
    }
    // The minimum C++ standard of the module including what the modules it depends on need
    CORE::CString minCppStandardSection = GenerateCMakeModuleMinCppStandardLines( projectInfo, moduleInfoEntry );
    if ( !minCppStandardSection.IsNULLOrEmpty() )
    {
        fileContent += "\n# The minimum C++ standard of " + moduleName + " and the modules it depends on\n" + minCppStandardSection +
                       "GUCEF_check_min_cpp_standard( " + moduleName + " \"${MODULE_MIN_CPP_STANDARD}\" )\n\n";
    }

    fileContent += "list( REMOVE_DUPLICATES MODULE_DEPENDENCIES )\n"
                   "foreach( MODULE_DEPENDENCY ${MODULE_DEPENDENCIES} )\n"
                   "  find_package( ${MODULE_DEPENDENCY} CONFIG REQUIRED )\n"
                   "endforeach()\n";

    // The sources of a project that depends on other projects are below its own root variable: GUCEF_SOURCE_DIR holds
    // the GUCEF build files then, see ProjectModuleRoot.cmt
    CORE::CString sourceRootVariable = "GUCEF_SOURCE_DIR";
    if ( !projectInfo.GetDependencyProjects().empty() )
        sourceRootVariable = CProjectInfo::GetProjectRootVariableName( projectInfo.GetProjectName() );
    CORE::CString moduleDir = "${" + sourceRootVariable + "}/" + moduleInfoEntry->GetProjectRelativePathToModuleRootDir().ReplaceChar( '\\', '/' );
    if ( MODULETYPE_HEADER_INCLUDE_LOCATION == moduleType )
    {
        // A header location has no build of its own, it is an interface target over its include dirs
        TStringSet includeDirs;
        includeDirs.insert( "." );
        i = moduleInfoEntry->GetModulesPerPlatform().begin();
        while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
        {
            GetCMakeModuleOwnIncludeDirs( (*i).second, includeDirs );
            ++i;
        }

        fileContent += "\n# The header module itself\n"
                       "add_library( " + moduleName + " INTERFACE )\n"
                       "GUCEF_module_usage( " + moduleName + " BASE_DIR \"" + moduleDir + "\" INCLUDE_DIRS";
        d = includeDirs.begin();
        while ( d != includeDirs.end() )
        {
            fileContent += ' ' + (*d);
            ++d;
        }
        fileContent += " )\n"
                       "foreach( MODULE_DEPENDENCY ${MODULE_DEPENDENCIES} )\n"
                       "  target_link_libraries( " + moduleName + " INTERFACE ${MODULE_DEPENDENCY} )\n"
                       "endforeach()\n"
                       "GUCEF_install_target( " + moduleName + " \"\" )\n";
    }
    else
    {
        fileContent += "\n# The module itself\n"
                       "add_subdirectory( \"" + moduleDir + "\" \"${CMAKE_BINARY_DIR}/" + moduleName + "\" )\n"
                       "if ( NOT TARGET " + moduleName + " )\n"
                       "  message( FATAL_ERROR \"Module " + moduleName + " is not available for target platform ${GUCEF_TARGET_PLATFORM}\" )\n"
                       "endif()\n";
        if ( !isCommonHeadersModule )
            fileContent += "target_link_libraries( " + moduleName + " PUBLIC " + commonHeadersModule + " )\n";
    }

    fileContent += "\n# The package of the module, for building dependents against it\n"
                   "GUCEF_install_module_package( " + moduleName + " DEPENDENCIES ${MODULE_DEPENDENCIES} )\n";
    return fileContent;
}

/*---------------------------------------------------------------------------*/

/**
 *  Writes a standalone CMake root per module which builds, installs and packages that single module against the
 *  installed packages of the modules it depends on. This is what per module packaging builds use.
 */
void
WriteCMakeModuleRootsToDisk( const CProjectInfo& projectInfo     ,
                             const CORE::CString& modulesOutputDir ,
                             bool addCompileDate                 )
{GUCEF_TRACE;

    // A project that depends on other projects gets its GUCEF build files from elsewhere than its own root
    const bool hasDependencyProjects = !projectInfo.GetDependencyProjects().empty();
    const char* templateName = hasDependencyProjects ? "projectmoduleroot" : "moduleroot";
    CORE::CStringMap::iterator t = cmakeAdditionTemplates.find( templateName );
    if ( t == cmakeAdditionTemplates.end() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, CORE::CString( "WriteCMakeModuleRootsToDisk: There is no " ) +
            ( hasDependencyProjects ? "ProjectModuleRoot.cmt" : "ModuleRoot.cmt" ) + " template, module roots cannot be generated" );
        return;
    }
    CORE::CString rootTemplate = (*t).second;
    if ( hasDependencyProjects )
        rootTemplate = rootTemplate.ReplaceSubstr( "$#$PROJECTROOTVARIABLE$#$", CProjectInfo::GetProjectRootVariableName( projectInfo.GetProjectName() ) );

    UInt32 rootCount = 0;
    TStringToModuleInfoEntryPtrMap::const_iterator m = projectInfo.modules.begin();
    while ( m != projectInfo.modules.end() )
    {
        const CModuleInfoEntryPtr& moduleInfoEntry = (*m).second;
        TModuleType moduleType = GetCMakeModuleRootType( moduleInfoEntry );
        if ( MODULETYPE_UNDEFINED != moduleType && !moduleInfoEntry->IsExternalModule() && !ShouldModuleBeIgnored( moduleInfoEntry, KnownPlatforms::AllPlatforms ) )
        {
            const CORE::CString& moduleName = moduleInfoEntry->GetConsensusName();
            CORE::CString rootDir = CORE::CombinePath( modulesOutputDir, moduleName );
            if ( CORE::CreateDirs( rootDir ) )
            {
                CORE::CString rootFileContent = GenerateCMakeModuleRootFileContent( projectInfo, moduleInfoEntry, moduleName, moduleType, addCompileDate );
                CORE::CString rootFilePath = CORE::CombinePath( rootDir, moduleName + "_ModuleRoot.cmake" );
                CORE::CString listsFilePath = CORE::CombinePath( rootDir, "CMakeLists.txt" );
                if ( CORE::WriteStringAsTextFile( rootFilePath, rootFileContent, true, "\n", true ) &&
                     CORE::WriteStringAsTextFile( listsFilePath, rootTemplate.ReplaceSubstr( "$#$PROJECTNAME$#$", moduleName ), true, "\n", true ) )
                {
                    ++rootCount;
                }
                else
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WriteCMakeModuleRootsToDisk: Failed to write the module root for module " + moduleName + " in dir: " + rootDir );
                }
            }
            else
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "WriteCMakeModuleRootsToDisk: Failed to create the module root dir: " + rootDir );
            }
        }
        ++m;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "WriteCMakeModuleRootsToDisk: Wrote " + CORE::ToString( rootCount ) + " module roots to: " + modulesOutputDir );
}

/*-------------------------------------------------------------------------*/

bool
CCMakeProjectGenerator::GenerateProject( const CProjectInfo& projectInfo      ,
                                         const CORE::CString& outputDir       ,
                                         bool addGeneratorCompileTimeToOutput ,
                                         const CORE::CValueList& params       )
{GUCEF_TRACE;

    // Prepare by loading up templates if any were provided

    CORE::CString templateDir = params.GetValueAlways( "cmakegen:TemplateDir" ).AsString( CORE::CString::Empty, true );
    if ( !templateDir.IsNULLOrEmpty() )
    {
        LoadCMakeFileAdditionTemplates( templateDir );
    }
    
    // Gather some settings of relevance to this backend
    
    CORE::CString logfilePath;
    bool addLogfilePathToOutput = params.GetValueAlways( "writeLogLocationToOutput" ).AsBool( false, true );
    if ( addLogfilePathToOutput )
    {
        logfilePath = params.GetValueAlways( "logfile" );
    }

    bool treatTagsAsTargets = params.GetValueAlways( "TreatTagsAsTargets" ).AsBool( true, true );
    bool treatTagsAsOptions = params.GetValueAlways( "TreatTagsAsOptions" ).AsBool( true, true );
    bool taggedOptionsEnabledDefault = params.GetValueAlways( "TaggedOptionsEnabledDefault" ).AsBool( true, true );
    bool splitTargets = params.GetValueAlways( "cmakegen:SplitTargets" ).AsBool( true, true );

    LoadCMakeRootVariables( projectInfo, params );
    LoadCMakeModuleDirOwners( projectInfo );

    // Write the gathered info to disk in CMakeList.txt format per module

    WriteCMakeListsFilesToDisk( projectInfo                     , 
                                logfilePath                     , 
                                treatTagsAsOptions              , 
                                addGeneratorCompileTimeToOutput );

    // Now we tie the different modules together into different CMake projects as targets
    // This next step is especially usefull for large codebases where various projects are intertwined but
    // someone who obtained the code repository might only be interested in a much smaller subset
    // This functionality allows this audience to only have to deal with the smaller cross section

    CORE::CString targetsOutputDir = params.GetValueAlways( "cmakegen:TargetsDir" ).AsString( CORE::CString::Empty, true );
    if ( targetsOutputDir.IsNULLOrEmpty() )
        targetsOutputDir = outputDir;    
    targetsOutputDir = CORE::RelativePath( targetsOutputDir, true );
    if ( !CORE::CreateDirs( targetsOutputDir ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to create CMake project targets output folder: " + targetsOutputDir );
    
    WriteCMakeOptionsListToDisk( projectInfo                     , 
                                 outputDir                       , 
                                 targetsOutputDir                ,
                                 addGeneratorCompileTimeToOutput , 
                                 treatTagsAsOptions              , 
                                 taggedOptionsEnabledDefault     );

    // Standalone roots per module, for building and packaging a single module against packages of its dependencies
    CORE::CString modulesOutputDir = params.GetValueAlways( "cmakegen:ModulesDir" ).AsString( CORE::CString::Empty, true );
    if ( !modulesOutputDir.IsNULLOrEmpty() )
    {
        modulesOutputDir = CORE::RelativePath( modulesOutputDir, true );
        WriteCMakeModuleRootsToDisk( projectInfo, modulesOutputDir, addGeneratorCompileTimeToOutput );
    }

    CProjectTargetInfoBundle targets;
    projectInfo.GetAllTargets( targets, treatTagsAsTargets, true );

    WriteCMakeTargetsToDisk( projectInfo                     ,
                             targets                         ,
                             outputDir                       ,
                             targetsOutputDir                ,
                             addGeneratorCompileTimeToOutput ,
                             splitTargets                    );

    // Generate CMakePresets.json at the repo root for VS Code / CMake Tools integration.
    // Requires cmakegen:PresetsRootDir to be set to the root where CMakeLists.txt lives.
    CORE::CString presetsRootDir = params.GetValueAlways( "cmakegen:PresetsRootDir" ).AsString( CORE::CString::Empty, true );
    if ( !presetsRootDir.IsNULLOrEmpty() )
    {
        presetsRootDir = CORE::RelativePath( presetsRootDir, true );
        CORE::CString binaryDirBase        = params.GetValueAlways( "cmakegen:PresetBinaryDirBase" ).AsString( CORE::CString::Empty, true );
        CORE::CString presetGenerators     = params.GetValueAlways( "cmakegen:PresetGenerators" ).AsString( CORE::CString::Empty, true );
        CORE::CString presetArchitectures  = params.GetValueAlways( "cmakegen:PresetArchitectures" ).AsString( CORE::CString::Empty, true );
        CORE::CString presetPlatformDefs   = params.GetValueAlways( "cmakegen:PlatformDefaults" ).AsString( CORE::CString::Empty, true );
        // The minimum Android API level and the toolchain file of the Android presets
        CORE::CString androidPlatform      = params.GetValueAlways( "cmakegen:AndroidPlatform" ).AsString( "android-26", true );
        CORE::CString androidToolchainFile = params.GetValueAlways( "cmakegen:AndroidToolchainFile" ).AsString( "${sourceDir}/projects/CMake/Android.cmake", true );
        WriteCMakePresetsFileToDisk( targets                ,
                                     presetsRootDir         ,
                                     binaryDirBase          ,
                                     presetGenerators       ,
                                     presetArchitectures    ,
                                     presetPlatformDefs     ,
                                     androidPlatform        ,
                                     androidToolchainFile   );
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
