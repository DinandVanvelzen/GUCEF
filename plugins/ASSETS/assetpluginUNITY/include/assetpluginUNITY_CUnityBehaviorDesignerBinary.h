/*
 *  assetpluginUNITY: reads the binary form of Behavior Designer trees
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H
#include "assetpluginUNITY_CUnityBehaviorDesignerData.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H ? */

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
 *  Reads the binary form of a serialised tree of the "Behavior Designer" package. The form names no property: it holds a number
 *  made of the names of the type and of the property, and where the bytes of the value are. The names that the tasks of the
 *  package have are known here; the property of another task is found by its script in the pack, otherwise it keeps the
 *  name "field_" with the number. The value of a shared variable tells its type itself, so it is read without a name too.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorDesignerBinary
{
    public:

    static bool Read( const CORE::CDataNode& taskData, CUnityBehaviorDesignerData& data, CORE::CString& problem );

    /**
     *  The number of a property: the sums of the numbers of both names, modulo 2^32.
     *  @param isDigest true for the way of version 1.5.8 and later, a digest; false for the older way, a polynomial
     */
    static UInt32 HashOf( const CORE::CString& typeName, const CORE::CString& name, const bool isDigest );

    /** Gives a property that Read() could not name its name, when it is the number of these; false when it is not */
    static bool NameField( BEHAVETREE::CBehaveSourceField& field, const CORE::CString& typeName, const CORE::CString& name );

    /** The value of a type whose bytes are given as the hexadecimal text of a property without a name */
    static CORE::CVariant DecodeValue( const CORE::CString& hexText, const CORE::CString& typeName );

    private:

    typedef GUCEF::vector< UInt8 >                                          TByteVector;
    typedef GUCEF::vector< Int32 >                                          TInt32Vector;
    typedef GUCEF::map< UInt32, std::pair< CORE::CString, CORE::CString > > TNameMap;

    CUnityBehaviorDesignerBinary( void );

    static UInt32 HashOfName( const CORE::CString& name, const bool isDigest );

    static bool ReadBytes( const CORE::CDataNode& mapping, const CORE::CString& member, TByteVector& bytes );

    static bool ReadNumbers( const CORE::CDataNode& mapping, const CORE::CString& member, TInt32Vector& numbers );

    void MakeNames( void );

    /** The bytes of an entry; false when they are outside of the data */
    bool GetBytes( const size_t entry, const UInt8*& bytes, UInt32& size ) const;

    CORE::CString GetText( const size_t entry ) const;

    /** Finds the entry of a property among those from 'begin' to 'end' */
    bool Find( const size_t begin, const size_t end, const UInt32 hash, size_t& entry ) const;

    CORE::CVariant GetValue( const size_t entry, const CORE::CString& typeName ) const;

    static CORE::CVariant MakeValue( const UInt8* bytes, const UInt32 size, const CORE::CString& typeName );

    /** Reads a shared variable whose entry is 'entry'; 'last' is the last entry that belongs to it */
    bool ReadVariable( const size_t entry, const size_t end, const UInt32 parentHash, BEHAVETREE::CBehaveSourceField& field, size_t& last ) const;

    void ReadTask( BEHAVETREE::CBehaveSourceNode& task, const size_t begin, const size_t end, const UInt32 parentHash, const BEHAVETREE::CBehaveSourceNode* parent ) const;

    TInt32Vector m_hashes;
    TInt32Vector m_entryPositions;
    TInt32Vector m_dataPositions;
    TByteVector m_bytes;
    TNameMap m_names;
    bool m_isDigest;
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERBINARY_H ? */
