/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#include "gucefINPUT_CInputBindingConflict.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputBindingConflict::CInputBindingConflict( void )
    : m_contextName()
    , m_actionName()
    , m_control()
    , m_otherContextName()
    , m_otherActionName()
    , m_otherControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputBindingConflict::CInputBindingConflict( const CString& contextName         ,
                                              const CString& actionName          ,
                                              const CInputControlPath& control   ,
                                              const CString& otherContextName    ,
                                              const CString& otherActionName     ,
                                              const CInputControlPath& otherControl )
    : m_contextName( contextName )
    , m_actionName( actionName )
    , m_control( control )
    , m_otherContextName( otherContextName )
    , m_otherActionName( otherActionName )
    , m_otherControl( otherControl )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingConflict::GetContextName( void ) const
{GUCEF_TRACE;

    return m_contextName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingConflict::GetActionName( void ) const
{GUCEF_TRACE;

    return m_actionName;
}

/*-------------------------------------------------------------------------*/

const CInputControlPath&
CInputBindingConflict::GetControl( void ) const
{GUCEF_TRACE;

    return m_control;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingConflict::GetOtherContextName( void ) const
{GUCEF_TRACE;

    return m_otherContextName;
}

/*-------------------------------------------------------------------------*/

const CString&
CInputBindingConflict::GetOtherActionName( void ) const
{GUCEF_TRACE;

    return m_otherActionName;
}

/*-------------------------------------------------------------------------*/

const CInputControlPath&
CInputBindingConflict::GetOtherControl( void ) const
{GUCEF_TRACE;

    return m_otherControl;
}

/*-------------------------------------------------------------------------*/

CString
CInputBindingConflict::ToString( void ) const
{GUCEF_TRACE;

    return "\"" + m_control.GetPath() + "\" maps to \"" + m_actionName + "\" in \"" + m_contextName + "\" and to \"" +
           m_otherActionName + "\" in \"" + m_otherContextName + "\" (\"" + m_otherControl.GetPath() + "\")";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
