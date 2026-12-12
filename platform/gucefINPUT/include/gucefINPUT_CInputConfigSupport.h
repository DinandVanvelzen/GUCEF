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

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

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
 *  Reading and writing of the members of the binding definitions as members of a data node.
 *  A member is an attribute or a child value of the node, the reading side accepts both.
 *  The writing side leaves out members that equal their default.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputConfigSupport
{
    public:

    static Float32 ReadFloat( const CORE::CDataNode& node, const char* name, const Float32 defaultValue );

    static Int32 ReadInt32( const CORE::CDataNode& node, const char* name, const Int32 defaultValue );

    static UInt32 ReadUInt32( const CORE::CDataNode& node, const char* name, const UInt32 defaultValue );

    static bool ReadBool( const CORE::CDataNode& node, const char* name, const bool defaultValue );

    static CString ReadString( const CORE::CDataNode& node, const char* name, const CString& defaultValue = CString::Empty );

    static bool WriteFloat( CORE::CDataNode& node, const char* name, const Float32 value, const Float32 defaultValue );

    static bool WriteInt32( CORE::CDataNode& node, const char* name, const Int32 value, const Int32 defaultValue );

    static bool WriteUInt32( CORE::CDataNode& node, const char* name, const UInt32 value, const UInt32 defaultValue );

    static bool WriteBool( CORE::CDataNode& node, const char* name, const bool value, const bool defaultValue );

    /** Writes the value when it is not empty */
    static bool WriteString( CORE::CDataNode& node, const char* name, const CString& value );

    private:

    CInputConfigSupport( void );    /**< not implemented, only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */
