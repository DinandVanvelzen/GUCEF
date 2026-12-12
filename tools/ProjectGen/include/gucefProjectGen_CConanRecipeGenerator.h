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

#ifndef GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#define GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#include "gucefProjectGen_CIProjectGenerator.h"
#define GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CIPROJECTGENERATOR_H ? */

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

/**
 *  Writes a Conan 2 recipe (conanfile.py) into the module root of every library, plugin, static library and header
 *  location, next to the CMakeLists.txt of the module root that CCMakeProjectGenerator writes. The recipe builds that
 *  module root, so the Conan package carries the same CMake config package as the other package feeds.
 *
 *  Parameters:
 *    conangen:ModulesDir     where the module roots are (default: cmakegen:ModulesDir)
 *    conangen:TemplateDir    dir with ConanRecipe.cnt, the recipe template (default: cmakegen:TemplateDir). A project
 *                            that depends on other projects ("projectDependencies") uses ProjectConanRecipe.cnt
 *    conangen:PackageNamePrefix  prefix of the package names of the modules of this project (default: gucef-)
 *    conangen:KeepNamePrefixes   ';' or ',' separated module name prefixes that get no package name prefix (default:
 *                                gucef,gup)
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CConanRecipeGenerator : public CIProjectGenerator
{
    public:

    CConanRecipeGenerator( void );

    virtual ~CConanRecipeGenerator();

    virtual bool GetCapabilities( CProjectGeneratorCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GenerateProject( const CProjectInfo& projectInfo      ,
                                  const CORE::CString& outputDir       ,
                                  bool addGeneratorCompileTimeToOutput ,
                                  const CORE::CValueList& params       ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The Conan package name of a module: lowercase, as Conan requires, and named like the Debian package of the module
     *  (projects/CI/scripts/ci_names.sh): gucefCORE gives gucefcore, dstorepluginJSONPARSER gives gucef-dstorepluginjsonparser
     */
    static CORE::CString GetPackageName( const CORE::CString& moduleName );

    /**
     *  The Conan package name of a module with the given prefix: lowercase, '_' becomes '-', and the prefix is put in
     *  front unless the name already starts with one of the kept prefixes
     */
    static CORE::CString GetPackageName( const CORE::CString& moduleName        ,
                                         const CORE::CString& packageNamePrefix ,
                                         const TStringVector& keepNamePrefixes  );

    /**
     *  The recipe of a module made from the template, empty when the module has no recipe: executables, and modules
     *  that are not CMake modules
     */
    static CORE::CString GenerateRecipe( const CProjectInfo& projectInfo            ,
                                         const CModuleInfoEntryPtr& moduleInfoEntry ,
                                         const CORE::CString& recipeTemplate        );

    /**
     *  As GenerateRecipe() above, with the package naming of the modules of this project. The modules of the projects
     *  this project depends on keep the GUCEF naming of GetPackageName( moduleName )
     */
    static CORE::CString GenerateRecipe( const CProjectInfo& projectInfo            ,
                                         const CModuleInfoEntryPtr& moduleInfoEntry ,
                                         const CORE::CString& recipeTemplate        ,
                                         const CORE::CString& packageNamePrefix     ,
                                         const TStringVector& keepNamePrefixes      );

    private:

    CConanRecipeGenerator( const CConanRecipeGenerator& src );

    CConanRecipeGenerator& operator=( const CConanRecipeGenerator& src );

    CProjectGeneratorCapabilities m_capabilities;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H ? */
