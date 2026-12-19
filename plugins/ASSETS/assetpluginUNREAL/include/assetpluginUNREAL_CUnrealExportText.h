/*
 *  assetpluginUNREAL: Parser of the text form in which the engine exports property values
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The text form of the engine for the value of a property (ExportText): a number or a word as it is, a string in double quotes,
 *  and a parenthesised list of members, "(X=1.0,Y=2.0)", whose members are "Name=Value" or only a value. The editor writes it
 *  as the default value of the variables of Blueprint structures and Blueprints.
 *
 *  Parse() gives a tree: a list is a node with the attribute "list" and one child per member, named after the member ("X") or
 *  with an empty name and the attribute "positional" for a member without a name; any other value is a node whose value is the
 *  text (without the quotes) and whose attribute "quoted" tells that it was quoted.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealExportText
{
    public:

    /** The deepest nesting of lists that is read */
    static const UInt32 MaxDepth = 32;

    /** Parses the text into 'root'; false for text that is not well formed (unbalanced parentheses or quotes, trailing text), 'root' is then left empty */
    static bool Parse( const CORE::CString& text, CORE::CDataNode& root );

    /** The path in an object reference with a class prefix: Class'/Game/A.B' gives /Game/A.B; text without a quote is returned as it is */
    static CORE::CString StripObjectPrefix( const CORE::CString& text );

    private:

    CUnrealExportText( void );      /**< not implemented: only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H ? */
