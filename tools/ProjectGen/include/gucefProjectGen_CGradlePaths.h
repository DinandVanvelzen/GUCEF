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

#ifndef GUCEF_PROJECTGEN_CGRADLEPATHS_H
#define GUCEF_PROJECTGEN_CGRADLEPATHS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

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
 *  Expresses directories as Kotlin string expressions that hold no absolute path: relative to the Gradle project
 *  directory for directories of the own project, relative to the root variable of the project for directories of
 *  the projects the own project depends on
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CGradlePaths
{
    public:

    typedef GUCEF::map< CORE::CString, const TDependencyProject* > TRootMap;

    CGradlePaths( const CProjectInfo& projectInfo, const CORE::CString& gradleDir );

    /** Relative path from the Gradle project directory, with forward slashes */
    CORE::CString RelativeToGradleDir( const CORE::CString& absDir ) const;

    /** The content of a Kotlin string literal (without quotes) for the directory */
    CORE::CString Expr( const CORE::CString& absDir );

    /** The root variables of the dependency projects that Expr() made use of */
    const TRootMap& GetUsedRoots( void ) const;

    private:

    CGradlePaths( const CGradlePaths& src );
    CGradlePaths& operator=( const CGradlePaths& src );

    const CProjectInfo& m_projectInfo;
    CORE::CString m_gradleDir;
    TRootMap m_usedRoots;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CGRADLEPATHS_H ? */
