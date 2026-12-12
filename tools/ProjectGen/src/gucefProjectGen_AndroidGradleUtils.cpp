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

#include "gucefProjectGen_AndroidGradleUtils.h"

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

CORE::CString
XmlEscape( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result = text.ReplaceSubstr( "&", "&amp;" );
    result = result.ReplaceSubstr( "<", "&lt;" );
    result = result.ReplaceSubstr( ">", "&gt;" );
    result = result.ReplaceSubstr( "\"", "&quot;" );
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
KotlinEscape( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result = text.ReplaceSubstr( "\\", "\\\\" );
    result = result.ReplaceSubstr( "\"", "\\\"" );
    result = result.ReplaceSubstr( "$", "\\$" );
    return result;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CORE::CString
ToForwardSlashes( const CORE::CString& path )
{GUCEF_TRACE;

    return path.ReplaceChar( '\\', '/' );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
