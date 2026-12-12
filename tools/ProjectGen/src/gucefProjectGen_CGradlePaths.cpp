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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H
#include "gucefProjectGen_AndroidGradleUtils.h"
#define GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H
#endif /* GUCEF_PROJECTGEN_ANDROIDGRADLEUTILS_H ? */

#include "gucefProjectGen_CGradlePaths.h"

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

CGradlePaths::CGradlePaths( const CProjectInfo& projectInfo, const CORE::CString& gradleDir )
    : m_projectInfo( projectInfo )
    , m_gradleDir( gradleDir )
    , m_usedRoots()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGradlePaths::RelativeToGradleDir( const CORE::CString& absDir ) const
{GUCEF_TRACE;

    CORE::CString rel = ToForwardSlashes( CORE::GetRelativePathToOtherPathRoot( m_gradleDir, absDir, false ) );
    return rel.IsNULLOrEmpty() ? CORE::CString( "." ) : rel;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGradlePaths::Expr( const CORE::CString& absDir )
{GUCEF_TRACE;

    const TDependencyProject* dependencyProject = m_projectInfo.FindDependencyProjectForDir( absDir );
    if ( GUCEF_NULL != dependencyProject )
    {
        m_usedRoots[ dependencyProject->rootVariable ] = dependencyProject;
        CORE::CString rest = ToForwardSlashes( CORE::GetRelativePathToOtherPathRoot( dependencyProject->rootDir, absDir, false ) );
        if ( rest.IsNULLOrEmpty() || rest == "." )
            return "$" + dependencyProject->rootVariable;
        return "$" + dependencyProject->rootVariable + "/" + KotlinEscape( rest );
    }
    return KotlinEscape( RelativeToGradleDir( absDir ) );
}

/*-------------------------------------------------------------------------*/

const CGradlePaths::TRootMap&
CGradlePaths::GetUsedRoots( void ) const
{GUCEF_TRACE;

    return m_usedRoots;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
