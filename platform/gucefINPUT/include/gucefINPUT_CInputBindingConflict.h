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

#ifndef GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#define GUCEF_INPUT_CINPUTBINDINGCONFLICT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Two mappings of one control, with the same chord, to different actions in contexts that can be active at the same
 *  time, where neither is an intended override by a context of higher priority.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputBindingConflict
{
    public:

    CInputBindingConflict( void );

    CInputBindingConflict( const CString& contextName         ,
                           const CString& actionName          ,
                           const CInputControlPath& control   ,
                           const CString& otherContextName    ,
                           const CString& otherActionName     ,
                           const CInputControlPath& otherControl );

    const CString& GetContextName( void ) const;
    const CString& GetActionName( void ) const;
    const CInputControlPath& GetControl( void ) const;

    const CString& GetOtherContextName( void ) const;
    const CString& GetOtherActionName( void ) const;
    const CInputControlPath& GetOtherControl( void ) const;

    /** A line for logs and error lists */
    CString ToString( void ) const;

    private:

    CString m_contextName;
    CString m_actionName;
    CInputControlPath m_control;
    CString m_otherContextName;
    CString m_otherActionName;
    CInputControlPath m_otherControl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTBINDINGCONFLICT_H ? */
