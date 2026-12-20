/*
 *  ProjectGenerator: Tool to generate module/project files
 *
 *  Copyright (C) 1998 - 2024.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CONFIGSTORE_H
#include "CConfigStore.h"
#define GUCEF_CORE_CONFIGSTORE_H
#endif /* GUCEF_CORE_CONFIGSTORE_H ? */

#ifndef GUCEF_CORE_CGUCEFAPPLICATION_H
#include "CGUCEFApplication.h"
#define GUCEF_CORE_CGUCEFAPPLICATION_H
#endif /* GUCEF_CORE_CGUCEFAPPLICATION_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "ProjectGenerator.h"

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#include "gucefProjectGen_CIProjectGenerator.h"
#define GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H
#include "gucefProjectGen_CIProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H
#include "gucefProjectGen_CXmlProjectGenerator.h"
#define GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#include "gucefProjectGen_CCMakeProjectGenerator.h"
#define GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#include "gucefProjectGen_CAndroidMakefileGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#include "gucefProjectGen_CAndroidGradleProjectGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake4ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake5ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CARDUINOCLIGENERATOR_H
#include "gucefProjectGen_CArduinoCLIGenerator.h"
#define GUCEF_PROJECTGEN_CARDUINOCLIGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CARDUINOCLIGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H
#include "gucefProjectGen_CCIHelperGenerator.h"
#define GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCHIHELPERGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#include "gucefProjectGen_CConanRecipeGenerator.h"
#define GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H
#include "gucefProjectGen_CNsisInstallerGenerator.h"
#define GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CNSISINSTALLERGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTPREPROCESSORMANAGER_H
#include "gucefProjectGen_CProjectPreprocessorManager.h"
#define GUCEF_PROJECTGEN_CPROJECTPREPROCESSORMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPROJECTPREPROCESSORMANAGER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

using namespace GUCEF::PROJECTGEN;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

ProjectGenerator::ProjectGenerator( void )
    : CORE::CObservingNotifier()
    , m_workStartTrigger()
    , m_console( GUCEF_NULL )
    , m_params()
    , m_config()
    , m_returnCode( 0 )
{GUCEF_TRACE;

    RegisterEventHandlers();
}

/*-------------------------------------------------------------------------*/

ProjectGenerator::~ProjectGenerator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

int
ProjectGenerator::GetReturnCode( void ) const
{GUCEF_TRACE;

    return m_returnCode;
}

/*-------------------------------------------------------------------------*/

void
ProjectGenerator::OnWorkStartTrigger( CORE::CNotifier* notifier    ,
                                      const CORE::CEvent& eventId  ,
                                      CORE::CICloneable* eventData )
{GUCEF_TRACE;

    PerformWork();
}

/*-------------------------------------------------------------------------*/

void 
ProjectGenerator::RegisterEventHandlers( void )
{GUCEF_TRACE;

    // Get access to the systems this application depends on
    CORE::CGUCEFApplication& app = CORE::CCoreGlobal::Instance()->GetApplication();

    // Set our trigger criteria for starting work
    // depending on the application needs you want different systems to be ready and initialized before starting work
    m_workStartTrigger.SubscribeAndAddEventToTriggerCriterea( &app, CORE::CGUCEFApplication::FirstCycleEvent );
    
    // Now hook up the actual trigger for starting work
    TEventCallback callback( this, &ProjectGenerator::OnWorkStartTrigger );
    SubscribeTo( &m_workStartTrigger                                 ,
                 CORE::CEventAggregateTrigger::AggregateTriggerEvent ,
                 callback                                            );
}

/*-------------------------------------------------------------------------*/

void 
ProjectGenerator::SetConsoleAccess( CORE::CPlatformNativeConsoleLogger& console )
{GUCEF_TRACE;

    m_console = &console;
}

/*-------------------------------------------------------------------------*/

void 
ProjectGenerator::SetParams( const CORE::CValueList& keyValueList )
{GUCEF_TRACE;

    m_params = keyValueList;
}

/*-------------------------------------------------------------------------*/

void
ProjectGenerator::SetConfig( CORE::CDataNode& config )
{GUCEF_TRACE;

    m_config = config;
}

/*-------------------------------------------------------------------------*/

bool
ProjectGenerator::ManagePackages( const CORE::CString& command )
{GUCEF_TRACE;

    CORE::CString packagesDir = m_params.GetValueAlways( "packagesDir" ).AsString( CORE::CString::Empty, true );
    if ( packagesDir.IsNULLOrEmpty() )
        packagesDir = "$CURWORKDIR$/dependencies/external";
    packagesDir = CORE::RelativePath( packagesDir );

    CPackageManager packageManager( packagesDir );
    packageManager.SetTargetPlatforms( m_params.GetValueAlways( "packagePlatforms" ).AsString( CORE::CString::Empty, true ) );
    if ( command == "fetch" )
        return packageManager.Fetch();
    if ( command == "update" )
        return packageManager.Update( m_params.GetValueAlways( "packageFeed" ).AsString(), m_params.GetValueAlways( "packageSet" ).AsString() );
    if ( command == "status" )
        return packageManager.Status();

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "Unknown packages command \"" + command + "\", use fetch, update or status" );
    return false;
}

/*-------------------------------------------------------------------------*/

int 
ProjectGenerator::PerformWork( void )
{GUCEF_TRACE;

    // "packages=fetch|update|status" manages the packages of a repository instead of generating build files
    CORE::CString packagesCommand = m_params.GetValueAlways( "packages" ).AsString().Lowercase();
    if ( !packagesCommand.IsNULLOrEmpty() )
    {
        m_returnCode = ManagePackages( packagesCommand ) ? 0 : 1;
        CORE::CCoreGlobal::Instance()->GetApplication().Stop();
        return m_returnCode;
    }

    CORE::CString outputDir = m_params.GetValueAlways( "outputDir" );

    CORE::CValueList::TStringVector rootDirs;
    try
    {
        rootDirs = m_params.GetValueStringVector( "rootDir" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Number of rootDir arguments passed from command line: " + CORE::ToString( rootDirs.size() ) );
    }
    catch ( CORE::CValueList::EUnknownKey& )
    {
        rootDirs.push_back( CORE::RelativePath( "$CURWORKDIR$" ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Using current working directory since no rootDir arguments where passed from the command line" );
    }

    bool addToolCompileTimeToOutput = CORE::StringToBool( m_params.GetValueAlways( "addToolCompileTimeToOutput" ) );

    // Get the generators to use
    TStringVector generatorList = m_params.GetValueAlways( "generators" ).AsString().ParseElements( ';', false );
    if ( generatorList.size() == 0  )
    {
        // No specific generators where specified, defaulting...
        generatorList.push_back( "xml" );
    }

    CProjectInfoPtr projectInfo = CProjectInfo::CreateSharedObj();
    if ( projectInfo.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to create ProjectInfo" );
        return -1;
    }

    projectInfo->ApplyConfig( m_config );
    projectInfo->SetSetttings( m_params );

    // The fingerprint of everything the project information is gathered from. It is stored with the project information
    // so that a later run can tell whether the stored project information is still valid
    CDirCrawlingProjectInfoGatherer infoGatherer;
    CORE::CString inputFingerprint;
    if ( !infoGatherer.ComputeInputFingerprint( rootDirs, *projectInfo, inputFingerprint ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Failed to compute the input fingerprint, stored project information cannot be validated nor reused" );
        inputFingerprint.Clear();
    }

    bool useProjectInfoCache = m_params.GetValueAlways( "useProjectInfoCache", false ).AsBool( false, true );
    if ( useProjectInfoCache && !projectInfo->GetProjectDependencies().empty() )
    {
        // The stored Project.xml holds only the own modules: the dependency projects are loaded on each run
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Not using the stored project information since the project has project dependencies" );
        useProjectInfoCache = false;
    }
    bool projectInfoLoadedFromCache = false;
    if ( useProjectInfoCache && !inputFingerprint.IsNULLOrEmpty() )
    {
        CORE::CString cachedInfoPath = CORE::CombinePath( CORE::RelativePath( outputDir ), "Project.xml" );
        if ( CORE::FileExists( cachedInfoPath ) )
        {
            // Load into a separate object so that stale project information never mixes with freshly gathered information
            CProjectInfoPtr cachedProjectInfo = CProjectInfo::CreateSharedObj();
            cachedProjectInfo->ApplyConfig( m_config );
            cachedProjectInfo->SetSetttings( m_params );

            // Root the stored project information at the resolved root dirs, the same as gathering does
            TStringVector resolvedRootDirs;
            TStringVector::iterator r = rootDirs.begin();
            while ( r != rootDirs.end() )
            {
                resolvedRootDirs.push_back( CORE::RelativePath( (*r), true ) );
                ++r;
            }
            cachedProjectInfo->SetRootDirs( resolvedRootDirs );
            if ( cachedProjectInfo->Deserialize( cachedInfoPath ) )
            {
                if ( cachedProjectInfo->GetInputFingerprint() == inputFingerprint )
                {
                    projectInfo = cachedProjectInfo;
                    projectInfoLoadedFromCache = true;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Using the stored project information from " + cachedInfoPath + " since its input fingerprint matches" );
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Not using the stored project information from " + cachedInfoPath + ": its input fingerprint \"" +
                        cachedProjectInfo->GetInputFingerprint() + "\" differs from the current \"" + inputFingerprint + "\"" );
                }
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Failed to load the stored project information from " + cachedInfoPath );
            }
        }
    }

    if ( !projectInfoLoadedFromCache )
    {
        // Use an info gatherer to get all the project information for us
        infoGatherer.GatherInfo( rootDirs    ,
                                 projectInfo ,
                                 m_params    );
        projectInfo->SetInputFingerprint( inputFingerprint );
        if ( infoGatherer.HasDependencyProjectError() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "Unable to load the project dependencies, see the errors above. No build files are generated" );
            m_returnCode = 1;
            CORE::CCoreGlobal::Instance()->GetApplication().Stop();
            return m_returnCode;
        }
    }

    // Before we hand the data we collected and generated to the generator(s) for the desired output we will check
    // for preprocessors which can be executed before any output generator. These apply changes to the project data
    // that will apply to all output generators
    const CProjectPreprocessorManager::TProjectPreprocessorsList& projectPreProcessors = CProjectGenGlobal::Instance()->GetProjectPreprocessorManager().GetProjectPreprocessors();
    CProjectPreprocessorManager::TProjectPreprocessorsList::const_iterator n = projectPreProcessors.begin();
    while ( n != projectPreProcessors.end() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Invoking project preprocessor" );
        (*n)->ProccessProjects( *projectInfo.GetPointerAlways()  ,
                                outputDir  ,
                                m_params   );
        ++n;
    }

    // Now we output the project info using all generators specified
    TStringVector::iterator i = generatorList.begin();
    while ( i != generatorList.end() )
    {
        if ( (*i).Lowercase() == "xml" )
        {
            if ( !projectInfoLoadedFromCache )
            {
                CXmlProjectGenerator xmlGenerator;
                xmlGenerator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                              outputDir                  ,
                                              addToolCompileTimeToOutput ,
                                              m_params                   );
            }
        }
        else
        if ( (*i).Lowercase() == "androidmake" )
        {
            CAndroidMakefileGenerator androidMakefileGenerator;
            androidMakefileGenerator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                                      outputDir                  ,
                                                      addToolCompileTimeToOutput ,
                                                      m_params                   );
        }
        else
        if ( (*i).Lowercase() == "androidgradle" )
        {
            CAndroidGradleProjectGenerator androidGradleGenerator;
            androidGradleGenerator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                                    outputDir                  ,
                                                    addToolCompileTimeToOutput ,
                                                    m_params                   );
        }
        else
        if ( (*i).Lowercase() == "cmake" )
        {
            CCMakeProjectGenerator cmakeGenerator;
            cmakeGenerator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                            outputDir                  ,
                                            addToolCompileTimeToOutput ,
                                            m_params                   );
        }
        else
        if ( (*i).Lowercase() == "premake4" )
        {
            CPremake4ProjectGenerator premake4Generator;
            premake4Generator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                               outputDir                  ,
                                               addToolCompileTimeToOutput ,
                                               m_params                   );
        }
        else
        if ( (*i).Lowercase() == "premake5" )
        {
            CPremake5ProjectGenerator premake5Generator;
            premake5Generator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                               outputDir                  ,
                                               addToolCompileTimeToOutput ,
                                               m_params                   );
        }
        else
        if ( (*i).Lowercase() == "conan" )
        {
            CConanRecipeGenerator conanGenerator;
            conanGenerator.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                            outputDir                  ,
                                            addToolCompileTimeToOutput ,
                                            m_params                   );
        }
        else
        if ( (*i).Lowercase() == "nsis" )
        {
            CNsisInstallerGenerator nsisGenerator;
            nsisGenerator.GenerateProject( *projectInfo.GetPointerAlways() ,
                                           outputDir                       ,
                                           addToolCompileTimeToOutput      ,
                                           m_params                        );
        }
        else
        if ( (*i).Lowercase() == "cihelper" )
        {
            CCIHelperGenerator ciHelper;
            ciHelper.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                      outputDir                  ,
                                      addToolCompileTimeToOutput ,
                                      m_params                   );
        }
        else
        if ( (*i).Lowercase() == "arduinocli" )
        {
            CArduinoCLIGenerator cliHelper;
            cliHelper.GenerateProject( *projectInfo.GetPointerAlways()                ,
                                       outputDir                  ,
                                       addToolCompileTimeToOutput ,
                                       m_params                   );
        }        
        ++i;
    }

    CORE::CCoreGlobal::Instance()->GetApplication().Stop();
    return 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
