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

#ifndef GUCEF_PROJECTGEN_CPACKAGEDEFINITIONRESOLVER_H
#define GUCEF_PROJECTGEN_CPACKAGEDEFINITIONRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

class CProjectInfo;

/**
 *  Makes the BinaryPackage modules that name a package of a package feed (see CPackageReference) usable: the packages that
 *  modules depend on are fetched when they are not in place, and what the provider of the feed wrote about the package
 *  (the ModuleInfo.xml in the dir of the package) is added to the module. The paths in it are relative to the dir of the
 *  package and are given relative to the module, which is the dir with the listing of the packages.
 *
 *  The generator parameter packagesOnGenerate chooses what happens with a package that is not in place:
 *    lock    the package is locked on first use (the checksum comes from the feed) and fetched, the default
 *    fetch   the package has to be in the lock file already and is fetched
 *    off     nothing is fetched, the package has to be in place
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageDefinitionResolver
{
    public:

    static bool ResolvePackageDefinitions( CProjectInfo& projectInfo );

    private:

    CPackageDefinitionResolver( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CPACKAGEDEFINITIONRESOLVER_H ? */
