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

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H
#include "gucefProjectGen_CIProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CIPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class GUCEF_PROJECTGEN_PUBLIC_CPP CDirCrawlingProjectInfoGatherer : public CIProjectInfoGatherer
{
    public:
    
    CDirCrawlingProjectInfoGatherer( void );
    
    virtual ~CDirCrawlingProjectInfoGatherer();
    
    virtual bool GatherInfo( const TStringVector& rootDirs                               ,
                             CProjectInfoPtr projectInfo                                 ,
                             const CORE::CValueList& params                              ,
                             const CORE::CString& threadPoolToUse = CORE::CString::Empty ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Computes a fingerprint over everything GatherInfo() derives project information from: the gathering settings
     *  of the project info, the directory structure below the root dirs, the names of the source and header files and
     *  the content of the definition files (ModuleInfo.xml, processing instructions, legacy CMake suffix files,
     *  license and semver files). Paths are relative to the root dirs so the fingerprint is the same on every machine.
     *  Equal fingerprints mean GatherInfo() produces the same project information.
     */
    bool ComputeInputFingerprint( const TStringVector& rootDirs   ,
                                  const CProjectInfo& projectInfo ,
                                  CORE::CString& fingerprint      );
                              
    typedef GUCEF::map< CORE::CString, TStringToModuleInfoEntryPtrMap > TModuleDirEntriesMap;

    /**
     *  The steps of GatherInfo() on their own, for callers that keep the result per module dir and redo only the module
     *  dirs that changed (see CIncrementalProjectInfo). The module information that comes out of GatherModuleDirs() is the
     *  information as read from disk: the post processing of the project (CProjectInfo::BulkPostProcessAllModuleInfo())
     *  has not been applied to it.
     */

    /**
     *  Loads the processing instructions of the root dirs into the project info and finds the module dirs below
     *  the root dirs and the dirs with fetched packages. The root dirs are added to the project info.
     */
    bool LocateModuleDirs( CProjectInfoPtr projectInfo           ,
                           const TStringVector& rootDirs         ,
                           CORE::CStringSet& moduleDirs          ,
                           CORE::CStringSet& packageFeedDirs     ,
                           bool loadProcessingInstructions       );

    /**
     *  Reads the module information of each of the module dirs. The module dirs are processed in parallel.
     *  The processing instructions that are found on the way are merged into the project info.
     *  The work goes to the thread pool 'threadPoolToUse', or when empty to the pool GatherThreadPoolName, which is made
     *  with a worker per logical CPU when it does not exist yet; the size of an existing pool is left as it is. Only the
     *  tasks of this call are waited for. When the calling thread is a thread of that pool the module dirs are read on
     *  the calling thread: waiting for tasks of the pool one runs in can wait forever.
     */
    bool GatherModuleDirs( CProjectInfoPtr projectInfo                               ,
                           const CORE::CStringSet& moduleDirs                        ,
                           TModuleDirEntriesMap& entriesPerModuleDir                 ,
                           const CORE::CString& threadPoolToUse = CORE::CString::Empty );

    /** The thread pool GatherModuleDirs() uses when it is given none */
    static const CORE::CString GatherThreadPoolName;

    /**
     *  Loads the projects named in the generator param "projectDependencies", and the projects they depend on, from
     *  the Project.xml in their roots. Their modules are added to the project info, marked with their project.
     *  The root of a project is the env var PROJECT_ROOT_<NAME>, else the env var <NAME>_HOME, else the dir below the
     *  parent of the own project root (the generator param "outputDir") down to "projectDependencySearchDepth"
     *  (default 3) that has a Project.xml with that name, else a dir of fetched packages under "packagesDir" with
     *  share/<x>/Project.xml of that name. Does nothing when the param is not set.
     */
    bool LoadDependencyProjects( CProjectInfoPtr projectInfo    ,
                                 const CORE::CValueList& params );

    /** Whether the last GatherInfo() failed to load the dependency projects, see LoadDependencyProjects() */
    bool HasDependencyProjectError( void ) const;

    /** Adds the modules of fetched packages that are not defined by the sources */
    bool AddPackagedModules( CProjectInfoPtr projectInfo               ,
                             const CORE::CStringSet& packageFeedDirs   ,
                             const CORE::CValueList& params            );

    /**
     *  A fingerprint of everything the module information of one module dir is read from: the names of the source and header
     *  files, the definition files and the dirs below the module dir.
     *  Equal fingerprints mean that GatherModuleDirs() produces the same module information.
     */
    bool ComputeModuleFingerprint( const CProjectInfo& projectInfo    ,
                                   const CORE::CString& moduleDir     ,
                                   CORE::CString& fingerprint         );

    private:
    
    CDirCrawlingProjectInfoGatherer( const CDirCrawlingProjectInfoGatherer& src );
    CDirCrawlingProjectInfoGatherer& operator=( const CDirCrawlingProjectInfoGatherer& src );

    private:

    CORE::ThreadPoolPtr m_threadPool;
    bool m_dependencyProjectError;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

