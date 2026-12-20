/*
 *  assetpluginGODOT: the declarations of a GDScript class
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

#ifndef GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H
#define GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <utility>

#ifndef GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#include "gucefBEHAVETREE_CBehaveTypeDescriptor.h"
#define GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETYPEDESCRIPTOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_GODOT_MACROS_H
#include "assetpluginGODOT_macros.h"
#define GUCEF_ASSETPLUGIN_GODOT_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_GODOT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads what a GDScript file declares about a node class: its name, its base class, its documentation comments and its
 *  exported variables with their types, defaults, limits and choices. Only declarations are read, no code.
 */
class GUCEF_ASSETPLUGIN_GODOT_EXPORT_CPP CGodotScriptTypeReader
{
    public:

    /**
     *  @param type gets the title, the help and the properties; the class name when the script declares one; the role is left alone
     *  @param baseClass what follows "extends": the name of a class, or the path of a script with its scheme; empty for none
     */
    static void Read( const CORE::CString& text, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass );

    /** The value type of a property descriptor for a GDScript type */
    static CORE::CString GetValueType( const CORE::CString& typeName );

    private:

    /** The names of the entries of an enumeration and what each is set to, by the name of the enumeration */
    typedef std::pair< CORE::CString::StringVector, CORE::CString::StringVector >   TChoices;
    typedef GUCEF::map< CORE::CString, TChoices >                                   TChoiceMap;

    static void SplitLines( const CORE::CString& text, CORE::CString::StringVector& lines );

    static CORE::CString StripComment( const CORE::CString& line, CORE::CString& documentation );

    static void SplitArguments( const CORE::CString& text, CORE::CString::StringVector& arguments );

    static CORE::CString GetWord( const CORE::CString& text );

    static CORE::CString GetLiteral( const CORE::CString& text );

    static void ReadChoices( const CORE::CString& declaration, TChoiceMap& choices );

    static void ReadVariable( const CORE::CString& declaration, const CORE::CString& documentation, const TChoiceMap& choices, BEHAVETREE::CBehaveTypeDescriptor& type );

    CGodotScriptTypeReader( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_GODOT_CGODOTSCRIPTTYPEREADER_H ? */
