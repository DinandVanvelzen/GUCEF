/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reading and writing of the members of the behaviour definitions as members of a data node.
 *  A member is an attribute or a child value of the node, the reading side accepts both.
 *  The writing side leaves out members that equal their default.
 *  A vector is a child node of the given name with the attributes x, y and z.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveConfigSupport
{
    public:

    static Float32 ReadFloat( const CORE::CDataNode& node, const char* name, const Float32 defaultValue );

    static Int32 ReadInt32( const CORE::CDataNode& node, const char* name, const Int32 defaultValue );

    static UInt32 ReadUInt32( const CORE::CDataNode& node, const char* name, const UInt32 defaultValue );

    static UInt64 ReadUInt64( const CORE::CDataNode& node, const char* name, const UInt64 defaultValue );

    static bool ReadBool( const CORE::CDataNode& node, const char* name, const bool defaultValue );

    static CString ReadString( const CORE::CDataNode& node, const char* name, const CString& defaultValue = CString::Empty );

    static MATH::TFloat32Vector3D ReadVector( const CORE::CDataNode& node, const char* name, const MATH::TFloat32Vector3D& defaultValue );

    static bool WriteFloat( CORE::CDataNode& node, const char* name, const Float32 value, const Float32 defaultValue );

    static bool WriteInt32( CORE::CDataNode& node, const char* name, const Int32 value, const Int32 defaultValue );

    static bool WriteUInt32( CORE::CDataNode& node, const char* name, const UInt32 value, const UInt32 defaultValue );

    static bool WriteUInt64( CORE::CDataNode& node, const char* name, const UInt64 value, const UInt64 defaultValue );

    static bool WriteBool( CORE::CDataNode& node, const char* name, const bool value, const bool defaultValue );

    /** Writes the value when it is not empty */
    static bool WriteString( CORE::CDataNode& node, const char* name, const CString& value );

    /** Writes the text of the value when it differs from the text of the default */
    static bool WriteText( CORE::CDataNode& node, const char* name, const CString& value, const CString& defaultValue );

    static bool WriteVector( CORE::CDataNode& node, const char* name, const MATH::TFloat32Vector3D& value, const MATH::TFloat32Vector3D& defaultValue );

    /** Makes the child of the given name hold a copy of the contents of the source, nothing is written for a source without contents */
    static bool WriteTree( CORE::CDataNode& node, const char* name, const CORE::CDataNode& source );

    /** Makes the target a copy of the child of the given name, or an empty node of that name when there is no such child */
    static void ReadTree( const CORE::CDataNode& node, const char* name, CORE::CDataNode& target );

    private:

    CBehaveConfigSupport( void );    /**< not implemented, only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */
