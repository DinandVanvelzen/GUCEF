/*
 *  assetpluginUNITY: reads the properties of behavior tree nodes from C# scripts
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#include "gucefBEHAVETREE_CBehaveTypeDescriptor.h"
#define GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H ? */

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
 *  Reads what a C# source file says about a class whose objects the editor shows: its base class, its serialised fields with
 *  their types, literal defaults, ranges and tool tips, and the title, category and description that the attributes of the
 *  behavior tree packages give it. It reads declarations, it is no compiler: what it does not understand it skips.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityScriptTypeReader
{
    public:

    /**
     *  @param className the class without its namespace
     *  @param type gets the class name, title, category, help and properties; the role is left alone
     *  @param baseClass the first type of the base list without its type arguments, empty for none
     *  @return false when the text does not declare the class
     */
    static bool Read( const CORE::CString& text, const CORE::CString& className, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass );

    /** The value type of a property descriptor for a C# type: "float" for "Single", "SharedFloat" and "BBParameter<float>" */
    static CORE::CString GetValueType( const CORE::CString& typeName );

    /** The type that a variable type of a behavior tree package holds: "float" for "BlackboardVariable<float>", "Float" for "SharedFloat"; other types as they are */
    static CORE::CString GetHeldType( const CORE::CString& typeName );

    private:

    typedef CORE::CString::StringVector     TTokenVector;

    static void Tokenize( const CORE::CString& text, TTokenVector& tokens );

    static size_t SkipBlock( const TTokenVector& tokens, size_t index );

    static CORE::CString GetLiteral( const CORE::CString& token );

    static bool ReadAttribute( const TTokenVector& tokens, const size_t begin, const size_t end, const char* name, TTokenVector& arguments );

    static void ReadField( const TTokenVector& tokens, const size_t begin, const size_t end, BEHAVETREE::CBehaveTypeDescriptor& type );

    static void ReadChoices( const TTokenVector& tokens, BEHAVETREE::CBehaveTypeDescriptor& type );

    CUnityScriptTypeReader( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSCRIPTTYPEREADER_H ? */
