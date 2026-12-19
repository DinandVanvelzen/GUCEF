/*
 *  assetpluginUNITY: the persistent calls of UnityEvents as event bindings of a layout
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#include "assetpluginUNITY_CUnityUiComponent.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The persistent calls of a UnityEvent (the m_OnClick of a button) as event bindings of the layout, "Event=Handler(argument,...)",
 *  the entries of the Bindings property of a widget: the handler is the class the call targets and its method,
 *  "Namespace.Class.Method", without the assembly. The arguments are those of the call as Unity stores them (mode 3 an integer,
 *  4 a float, 5 a string, 6 a boolean); a call that takes the value of the event (mode 0) has none, and a call with an object
 *  argument (mode 2) has the argument left out. A call that is switched off (m_CallState 0) is not bound.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiEvents
{
    public:

    /**
     *  Adds the bindings of the UnityEvent member 'eventMember' of the component for the layout event 'eventName'. Returns the number
     *  of calls that were switched off or had an object argument, which are reported through 'notes' (one text per case).
     */
    static UInt32 GetBindings( const CUnityUiComponent& component    ,
                               const char* eventMember               ,
                               const CORE::CString& eventName        ,
                               CORE::CString::StringVector& bindings ,
                               CORE::CString::StringVector& notes    );

    /** "Namespace.Class" of an assembly qualified type name ("Ns.Class, Assembly-CSharp, Version=0.0.0.0"); the type name unchanged without assembly */
    static CORE::CString GetTypeNameWithoutAssembly( const CORE::CString& assemblyTypeName );

    /** The argument as text for a binding entry: in double quotes when it holds a comma, a quote, a parenthesis or spaces at its ends */
    static CORE::CString QuoteArgument( const CORE::CString& argument );

    private:

    CUnityUiEvents( void );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H ? */
